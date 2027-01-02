#include "typing.h"
#include "mtg_trace.h"
#include "dream/render/vk/present.h"
// Magic: The Gathering: game registration for dreamcomp.
// Durable project-authored hooks and fixes belong in this repository; translated
// SH-4 output is generated during the build and must not be edited by hand.
#include <string_view>

#include "dreamcomp/hook.h"
#include "dreamcomp/port.h"
#include "dreamcomp/settings.h"
#include "dream/runtime/system.h"
#include "dream/runtime/mouse_context.h"
#include "mtg_button_prompts.h"
#include "mtg_trophies.h"
#include "mtg_rom_font.h"

namespace {

void space_duel_hand_label(dream::System& system, dreamcomp::Settings&) {
    // DUEL is loaded into the shared module window at runtime. Match its
    // exact English v1.2 format string and padding before updating guest RAM.
    constexpr std::uint32_t label = 0x8C2C3354;
    constexpr char original[] = "%s`sHand\0\0\0";
    constexpr char spaced[] = "%s`s Hand";
    static_assert(sizeof(spaced) <= sizeof(original));
    for (std::uint32_t i = 0; i < sizeof(original); ++i) {
        if (system.memory.read8(label + i) != static_cast<std::uint8_t>(original[i])) {
            return;
        }
    }
    for (std::uint32_t i = 0; i < sizeof(spaced); ++i) {
        system.memory.write8(label + i, static_cast<std::uint8_t>(spaced[i]));
    }
}

// Both English v1.2 overlays share the same load address. Guard each layout with
// the actual instructions, then check whether its selection loop is active.
bool english_deck_overlay(dream::System& system) {
    auto& memory = system.memory;
    return memory.read32(0x8C279BAC) == 0x8C27B7D4 &&  // state 3 dispatches here
           memory.read32(0x8C27BA4C) == 0x8C2835E4 &&  // action index used by its renderer
           memory.read32(0x8C28337C) == 1;             // DECK task active
}

bool deck_action_selector(dream::System& system) {
    return english_deck_overlay(system) &&
           system.memory.read32(0x8C283384) == 3;      // Edit / Rename / Delete selector
}

bool deck_card_grid(dream::System& system) {
    auto& memory = system.memory;
    return english_deck_overlay(system) &&
           memory.read32(0x8C283384) == 6 &&           // Card editor
           memory.read8(0x8C1A0FD8) == 0 &&            // No card menu, text or other modal
           memory.read32(0x8C27E288) == 0x8C188044 &&  // Grid hit tester reads BOOT's cursor
           memory.read8(0x8C2837BC) <= 60 && memory.read8(0x8C2837C4) <= 60;
}

bool english_duel_overlay(dream::System& system) {
    auto& memory = system.memory;
    return memory.read32(0x8C2811F0) == 0x8C27B4D0 &&
           memory.read32(0x8C27B600) == 0x8C2774F8;
}

bool duel_hand_selector(dream::System& system) {
    auto& memory = system.memory;

    // 0x8C281176 calls the hand renderer before processing directional input.
    // A confirmation over that hand can still accept a direction but never Confirm. Inspect
    // the current task's live stack only; old frames below SP could be stale.
    const auto sp = system.ctx.r[15] & 0x1FFFFFFFu;
    if ((sp & 3u) || sp < 0x0C00F000u || sp >= 0x0C00F400u)
        return false;

    for (auto address = sp; address < 0x0C00F400u; address += 4) {
        if (memory.read32(address) == 0x8C28117A)
            return true;
    }
    return false;
}

// BOOT's live menu list starts with a sentinel. Entries hold four corners
// and an action ID. Require room for a whole entry before reading its fields.
bool valid_hit_node(std::uint32_t address) {
    return address >= 0x8C000000 && address <= 0x8CFFFFDC && !(address & 3u);
}

std::uint32_t first_hit(dream::System& system) {
    auto& ram = system.memory;
    const auto head = ram.read32(0x8C1A5644);
    if (!valid_hit_node(head))
        return 0;
    const auto first = ram.read32(head + 4);
    return valid_hit_node(first) ? first : 0;
}

bool contains_hit(dream::System& system, std::uint32_t node, int x, int y) {
    // The map can use quadrilaterals. Test the live corners in winding order.
    auto& ram = system.memory;
    bool positive = false, negative = false;
    for (unsigned i = 0; i < 4; ++i) {
        const auto from = node + 12 + i * 4;
        const auto to = node + 12 + ((i + 1) % 4) * 4;
        const int ax = static_cast<std::int16_t>(ram.read16(from));
        const int ay = static_cast<std::int16_t>(ram.read16(from + 2));
        const int bx = static_cast<std::int16_t>(ram.read16(to));
        const int by = static_cast<std::int16_t>(ram.read16(to + 2));
        const auto cross = (static_cast<std::int64_t>(bx) - ax) * (y - ay) -
                           (static_cast<std::int64_t>(by) - ay) * (x - ax);
        positive |= cross > 0;
        negative |= cross < 0;
    }
    return positive != negative;
}

bool hit_row(dream::System& system, std::uint32_t node,
             unsigned left, unsigned top, unsigned width) {
    auto& ram = system.memory;
    return valid_hit_node(node) && ram.read16(node + 12) == left &&
           ram.read16(node + 14) == top && ram.read16(node + 20) == left + width &&
           ram.read16(node + 22) == top + 32;
}

// BOOT registers compact Command rows at the selected card's position.
// The opening hand can expose Info alone, while play and Field add an action.
std::uint32_t duel_card_commands(dream::System& system) {
    auto& ram = system.memory;
    if (ram.read16(0x8C273E60) != 0x21 || ram.read8(0x8C1A0FD8) != 0)
        return 0;
    const auto first = first_hit(system);
    if (!first)
        return 0;
    const auto left = ram.read16(first + 12);
    const auto top = ram.read16(first + 14);
    if (left > 556 || top > 448 || !hit_row(system, first, left, top, 84))
        return 0;
    const auto action = ram.read16(first + 30);
    const auto next = ram.read32(first + 4);
    if (action == 22 && next == 0)
        return first;
    if ((action != 23 && action != 24 && action != 25) || top > 416 ||
        !hit_row(system, next, left, top + 32, 84) ||
        ram.read16(next + 30) != 22 || ram.read32(next + 4) != 0)
        return 0;
    return first;
}

// The card detail selector is separate from Command. The opening hand can
// show only Card Text and Flavor Text. Field can show an Info row above both.
std::uint32_t card_detail_rows(dream::System& system) {
    auto& ram = system.memory;
    if (ram.read8(0x8C1A0FD8) != 0 || ram.read8(0x8C1A2CA4) != 1 ||
        ram.read8(0x8C1A564D) != 1)
        return 0;
    const auto mode = ram.read16(0x8C273E60);
    if (mode != 0x21 && mode != 0x11)
        return 0;
    const auto first = first_hit(system);
    if (!first)
        return 0;
    auto row = first;
    const auto action = ram.read16(row + 30);
    if (action == 1) {
        if (!hit_row(system, row, 320, 188, 256))
            return 0;
        row = ram.read32(row + 4);
    } else if (action != 2) {
        return 0;
    }
    const unsigned top = action == 1 ? 236 : 188;
    if (!hit_row(system, row, 320, top, 256) || ram.read16(row + 30) != 2)
        return 0;
    row = ram.read32(row + 4);
    if (!hit_row(system, row, 320, top + 48, 256) || ram.read16(row + 30) != 3 ||
        ram.read32(row + 4) != 0)
        return 0;
    return first;
}

struct HandTarget {
    int id, left, top, right, bottom;

    bool contains(int x, int y) const {
        return x >= left && x < right && y >= top && y < bottom;
    }
};

// Native BOOT hit targets for the unexpanded hand carousel. The side arrows
// move the carousel and the center card opens its action menu.
constexpr HandTarget hand_targets[] = {
    {13, 396, 176, 488, 224},
    {15, 152, 176, 244, 224},
    {17, 240, 98, 400, 302},
};

bool hand_card_targets(dream::System& system) {
    auto& ram = system.memory;
    if (ram.read8(0x8C1A0FD8) != 0)
        return false;
    const auto valid_node = [](std::uint32_t address) {
        return address >= 0x8C000000 && address <= 0x8CFFFFDC && !(address & 3u);
    };
    auto node = ram.read32(0x8C1A5644);
    if (!valid_node(node))
        return false;
    for (const auto& target : hand_targets) {
        node = ram.read32(node + 4);
        if (!valid_node(node) || ram.read16(node + 30) != target.id ||
            ram.read16(node + 12) != target.left || ram.read16(node + 14) != target.top ||
            ram.read16(node + 20) != target.right || ram.read16(node + 22) != target.bottom)
            return false;
    }
    return ram.read32(node + 4) == 0;
}

// Main Phase's four commands have a different native hit list. Check
// the complete list so a duel prompt or a battlefield target cannot match.
bool main_duel_command_rows(dream::System& system) {
    auto& ram = system.memory;
    if (ram.read16(0x8C273E60) != 0x21 || ram.read8(0x8C1A0FD8) != 0)
        return false;
    const auto valid_node = [](std::uint32_t a) {
        return a >= 0x8C000000 && a <= 0x8CFFFFDC && !(a & 3u);
    };
    auto node = ram.read32(0x8C1A5644);
    if (!valid_node(node))
        return false;
    constexpr std::uint16_t commands[] = {44, 36, 38, 43};  // Pass, Hand, Field, Resign
    std::uint32_t top = 176;
    for (const auto command : commands) {
        node = ram.read32(node + 4);
        if (!valid_node(node) || ram.read16(node + 30) != command ||
            ram.read32(node + 12) != ((top << 16) | 38u) ||
            ram.read32(node + 20) != (((top + 32) << 16) | 122u))
            return false;
        top += 32;
    }
    return ram.read32(node + 4) == 0;
}

// The combat picker uses the same BOOT card hit test as Field, but can
// keep other entries in the list. Only allow that layout while the corresponding
// DUEL header is live. The header is created by 0x8C2817EE.
bool combat_card_picker(dream::System& system) {
    auto& ram = system.memory;
    const auto header = ram.read32(0x8C2D69E8);
    if (header < 0x8C000000 || header > 0x8CFFFFFC || (header & 3u))
        return false;
    switch (ram.read32(0x8C2D69EC)) {
        case 4:   // Select Attackers
        case 19:  // Declare Blockers
        case 20:  // Pick attacking Creature when assigning a block
            return true;
        default:
            return false;
    }
}

// DUEL tags its projected card quadrilaterals with 0x4000 at 0x8C27F93A.
// Field requires a card-only list. The combat picker itself filters out
// non-card hits at 0x8C27A730.
bool battlefield_card_view(dream::System& system) {
    auto& ram = system.memory;
    if (ram.read16(0x8C273E60) != 0x21 || ram.read8(0x8C1A0FD8) != 0)
        return false;
    const bool combat = combat_card_picker(system);
    const auto valid_node = [](std::uint32_t address) {
        return address >= 0x8C000000 && address <= 0x8CFFFFDC && !(address & 3u);
    };
    const auto head = ram.read32(0x8C1A5644);
    if (!valid_node(head))
        return false;
    bool has_card = false;
    auto node = ram.read32(head + 4);
    for (unsigned count = 0; count < 256 && valid_node(node); ++count) {
        const auto target = ram.read16(node + 30);
        const bool card = (target & 0xF000u) == 0x4000u;
        if (!card && !combat)
            return false;
        has_card |= card;
        node = ram.read32(node + 4);
        if (node == 0)
            return has_card;
    }
    return false;
}

// START owns the opening choices and the memory-card screen. Other overlays
// share these addresses, so check the START literals before reading its UI.
bool english_start_overlay(dream::System& system) {
    auto& ram = system.memory;
    return ram.read32(0x8C27CA44) == 0x8C27EDF8 &&
           ram.read32(0x8C27CC44) == 0x8C27EF74;
}

bool start_menu_mode(dream::System& system) {
    const auto mode = system.memory.read16(0x8C273E60);
    return mode == 1 || mode == 2; // First title visit or return from About Magic.
}

void apply_attract_demo_setting(dream::System& system, const dreamcomp::Settings& settings) {
    if (!english_start_overlay(system) || !start_menu_mode(system))
        return;

    auto& ram = system.memory;
    constexpr std::uint32_t idle_countdown = 0x8C27A212;
    constexpr std::uint16_t decrement = 0x7EFF;  // ADD #-1,R14
    constexpr std::uint16_t paused = 0x0009;     // NOP
    const auto current = ram.read16(idle_countdown);
    // START's wait loop polls the pad before decrementing the demo timer.
    // Leave its frame wait and Start branch intact when pausing the timer.
    if ((current != decrement && current != paused) ||
        ram.read32(0x8C279CF4) != 0x8C27A1A8 ||
        ram.read16(idle_countdown + 2) != 0x2EE8 || ram.read16(idle_countdown + 4) != 0x8BEF)
        return;

    const auto desired = settings.get_bool("attract_demo", false) ? decrement : paused;
    if (current != desired)
        ram.write16(idle_countdown, desired);
}

// START registers the blinking prompt's object and callback at 0x8C27A358
// and 0x8C27A364, then clears the object before opening the title choices.
bool press_start_screen(dream::System& system) {
    auto& ram = system.memory;
    const auto text = ram.read32(0x8C27F594);
    return english_start_overlay(system) && start_menu_mode(system) &&
           ram.read8(0x8C1A0FD8) == 0 && ram.read32(0x8C280AAC) == 0x8C278640 &&
           text >= 0x8C000000 && text <= 0x8CFFFFFC && !(text & 3u);
}

// START calls its opening presentation at 0x8C279C02, before it creates
// the title screen or handles About Magic. Its normal return value is zero.
// Bypass only that call in the resident English overlay and leave the usual
// title initialization and input handling intact.
void skip_startup_presentation(dream::System& system, bool enabled) {
    auto& ram = system.memory;
    constexpr std::uint32_t call = 0x8C279C02;
    constexpr std::uint16_t play_opening = 0xB26E;  // BSR 0x8C27A0E2
    constexpr std::uint16_t opening_done = 0xE000;  // MOV #0,R0
    if (!english_start_overlay(system) || ram.read16(call + 2) != 0x0009)
        return;
    if (enabled && ram.read16(call) == play_opening)
        ram.write16(call, opening_done);
    else if (!enabled && ram.read16(call) == opening_done)
        ram.write16(call, play_opening);
}

void set_press_start_cursor(dream::System& system, bool visible) {
    auto& ram = system.memory;
    // BOOT draws its animated pointer only when both the UI and cursor gates
    // are enabled (0x8C016F9C). START normally enables them after Start.
    constexpr std::uint32_t ui_gate = 0x8C1A2CA4;
    constexpr std::uint32_t cursor_gate = 0x8C1A564D;
    static bool overriding = false;
    static std::uint8_t saved_ui = 0, saved_cursor = 0;
    if (system.spg.frames() == 0)
        overriding = false;
    if (visible) {
        if (!overriding) {
            saved_ui = ram.read8(ui_gate);
            saved_cursor = ram.read8(cursor_gate);
            overriding = true;
        }
        ram.write8(ui_gate, 1);
        ram.write8(cursor_gate, 1);
    } else if (overriding) {
        // The title dialog takes over both gates when Start was pressed.
        // On timeout or when the option is disabled, restore BOOT's values.
        if (!english_start_overlay(system) || ram.read8(0x8C1A0FD8) != 1) {
            ram.write8(ui_gate, saved_ui);
            ram.write8(cursor_gate, saved_cursor);
        }
        overriding = false;
    }
}

void enable_native_cursor(dream::System& system, bool uses_native_cursor) {
    // These screens keep BOOT's UI enabled and its cursor loaded, but turn
    // off the cursor gate while showing a non-choice message or the demo.
    constexpr std::uint32_t cursor_gate = 0x8C1A564D;
    static bool enabled_by_port = false;
    auto& ram = system.memory;
    if (!uses_native_cursor) {
        enabled_by_port = false;
        return;
    }
    if (dream::mouse::free_blue_cursor && ram.read8(cursor_gate) == 0) {
        ram.write8(cursor_gate, 1);
        enabled_by_port = true;
    } else if (!dream::mouse::free_blue_cursor && enabled_by_port) {
        ram.write8(cursor_gate, 0);
        enabled_by_port = false;
    }
}

bool vmu_load_notice(dream::System& system) {
    auto& ram = system.memory;
    if (ram.read8(0x8C1A0FD8) != 1)
        return false;
    const auto begins_with = [&](std::string_view message) {
        for (std::uint32_t i = 0; i < message.size(); ++i) {
            if (ram.read8(0x8C1A0FDA + i) != static_cast<std::uint8_t>(message[i]))
                return false;
        }
        return true;
    };
    return begins_with("Load successful") || begins_with("This card will");
}

std::uint32_t vmu_choice_dialog(dream::System& system) {
    auto& memory = system.memory;
    constexpr std::uint32_t dialog_text = 0x8C1A0FDA;
    const auto begins_with = [&](std::string_view expected) {
        for (std::uint32_t i = 0; i < expected.size(); ++i) {
            if (memory.read8(dialog_text + i) != static_cast<std::uint8_t>(expected[i]))
                return false;
        }
        return true;
    };
    if (memory.read8(0x8C1A0FD8) != 1 ||
        (!begins_with("Found save.") && !begins_with("Create a ")))
        return 0;
    const auto dialog = memory.read32(0x8C26AF08);
    return dialog >= 0x8C000000 && dialog < 0x8CFFFF00 && !(dialog & 3u) &&
           memory.read16(dialog + 40) == 2 ? dialog : 0;
}

// BOOT's two-choice routine uses the live dialog handle and the player-one
// cursor. The original code still performs the hit test and processes Confirm.
dream::mouse::ChoiceClick click_vmu_choice(dream::System& system, int x, int y) {
    using dream::mouse::ChoiceClick;
    auto& memory = system.memory;
    const auto dialog = vmu_choice_dialog(system);
    const auto input = memory.read32(0x8C188044);
    if (!dialog || input < 0x8C000000 || input >= 0x8CFFFF00 || (input & 3u))
        return ChoiceClick::Inactive;

    for (unsigned i = 0; i < 2; ++i) {
        const auto position = dialog + 44 + i * 4;
        const int left = static_cast<std::int16_t>(memory.read16(position));
        const int top = static_cast<std::int16_t>(memory.read16(position + 2));
        if (x >= left && x < left + 44 && y >= top && y < top + 24 && x >= 0 && y >= 0) {
            memory.write16(input + 20, static_cast<std::uint16_t>(x));
            memory.write16(input + 22, static_cast<std::uint16_t>(y));
            return ChoiceClick::Confirm;
        }
    }
    return ChoiceClick::Miss;
}

// This is player one's original BOOT cursor position, drawn by the guest.
bool move_guest_cursor(dream::System& system, int x, int y) {
    auto& ram = system.memory;
    const auto input = ram.read32(0x8C188044);
    if (input < 0x8C000000 || input > 0x8CFFFFE8 || (input & 3u))
        return false;
    ram.write16(input + 20, static_cast<std::uint16_t>(x));
    ram.write16(input + 22, static_cast<std::uint16_t>(y));
    return true;
}

struct InlineChoice {
    std::uint32_t dialog = 0;
    unsigned count = 0;
    int width = 0;
};

InlineChoice inline_choice(dream::System& system) {
    auto& ram = system.memory;
    // About Magic leaves its six choices live while BOOT clears the modal
    // flag between help messages. Only accept that exact non-modal list.
    const auto modal = ram.read8(0x8C1A0FD8);
    const bool about_list = !modal && ram.read16(0x8C273E60) == 0x47 &&
        ram.read32(0x8C2870D4) == 0x8C273E60;
    if ((!about_list && modal != 1) || ram.read8(0x8C1A2CA4) != 1 ||
        ram.read8(0x8C1A564D) != 1)
        return {};

    // BOOT links its menu highlight task into this renderer list. The task
    // records the active dialog and option width used by the native hit test.
    const auto valid_node = [](std::uint32_t address) {
        return address >= 0x8C000000 && address <= 0x8CFFFF00 && !(address & 3u);
    };
    auto node = ram.read32(0x8C1A2CB8);
    for (unsigned i = 0; i < 32 && valid_node(node); ++i) {
        node = ram.read32(node + 4);
        if (!valid_node(node))
            break;
        if (ram.read32(node + 8) != 0x8C015278)
            continue;
        const auto dialog = ram.read32(node + 12);
        const auto columns = ram.read32(node + 20);
        if (!valid_node(dialog) || columns == 0 || columns > 26)
            return {};
        const auto count = ram.read16(dialog + 40);
        if (count == 0 || count > 32)
            return {};
        if (about_list) {
            if (count != 6 || columns != 7)
                return {};
            for (unsigned row = 0; row < count; ++row) {
                const auto xy = dialog + 44 + row * 4;
                if (ram.read16(xy) != 348 || ram.read16(xy + 2) != 148 + 24 * row)
                    return {};
            }
        }
        return {dialog, count, static_cast<int>(columns) * 24};
    }
    return {};
}

dream::mouse::ChoiceClick click_inline_choice(dream::System& system, int x, int y) {
    using dream::mouse::ChoiceClick;
    const auto choice = inline_choice(system);
    if (!choice.dialog)
        return ChoiceClick::Inactive;
    auto& ram = system.memory;
    for (unsigned i = 0; i < choice.count; ++i) {
        const auto position = choice.dialog + 44 + i * 4;
        const auto left = static_cast<std::int16_t>(ram.read16(position));
        const auto top = static_cast<std::int16_t>(ram.read16(position + 2));
        if (x >= left && x < left + choice.width && y >= top && y < top + 24 && x >= 0 && y >= 0)
            return move_guest_cursor(system, x, y) ? ChoiceClick::Confirm : ChoiceClick::Miss;
    }
    return ChoiceClick::Miss;
}

void focus_duel_hand_for_wheel(dream::System& system) {
    // The native D-pad path only scrolls the hand while BOOT hits the center
    // card (17). An earlier arrow click can leave the blue cursor on 13 or 15.
    move_guest_cursor(system, 320, 200);
}

bool point_at_deck_card(dream::System& system, int x, int y) {
    // DECK's hit tester at 0x8C27E212 scans the two live card position tables.
    // Limit targeting to the visible grid above the information panel.
    if (x < 0 || x >= 640 || y < 0 || y >= 376)
        return false;
    auto& memory = system.memory;
    const auto hits_card = [&](std::uint32_t table, unsigned count) {
        const auto positions = memory.read32(table);
        if (positions < 0x8C000000 || positions > 0x8D000000u - count * 4 || (positions & 3u))
            return false;
        for (unsigned i = 0; i < count; ++i) {
            const int cx = static_cast<std::int16_t>(memory.read16(positions + i * 4));
            const int cy = static_cast<std::int16_t>(memory.read16(positions + i * 4 + 2));
            if (x > cx - 32 && x < cx + 32 && y >= cy - 40 && y <= cy + 40)
                return true;
        }
        return false;
    };
    if (!hits_card(0x8C2837B8, memory.read8(0x8C2837BC)) &&
        !hits_card(0x8C2837C0, memory.read8(0x8C2837C4)))
        return false;
    return move_guest_cursor(system, x, y);
}

dream::mouse::ChoiceClick click_startup_choice(dream::System& system, int x, int y) {
    using dream::mouse::ChoiceClick;
    if (!english_start_overlay(system))
        return ChoiceClick::Inactive;
    auto& ram = system.memory;
    if (dream::mouse::opening_movie || press_start_screen(system))
        return x >= 0 && y >= 0 ? ChoiceClick::Start : ChoiceClick::Miss;
    // START leaves the memory-card hit list alive under both notices.
    // They wait for native Back. Let a normal left-click acknowledge either.
    if (vmu_load_notice(system))
        return x >= 0 && y >= 0 ? ChoiceClick::Dismiss : ChoiceClick::Miss;
    // START uses BOOT's choice renderer too. Prefer its active rows over
    // stale card targets, English message prefixes and fixed title bounds.
    // Keep the legacy checks during transitions without a highlight task.
    if (dream::mouse::free_blue_cursor) {
        const auto active = inline_choice(system);
        if (active.dialog && (active.count == 2 || active.count == 3))
            return click_inline_choice(system, x, y);
    }
    const auto dialog = click_vmu_choice(system, x, y);
    if (dialog != ChoiceClick::Inactive)
        return dialog;
    if (!dream::mouse::free_blue_cursor || !start_menu_mode(system))
        return ChoiceClick::Inactive;

    // The memory-card picker can inherit BOOT's dialog flag from the title
    // menu. Identify it by the single live target for Port A / Socket 1.
    const auto valid_node = [](std::uint32_t address) {
        return address >= 0x8C000000 && address <= 0x8CFFFFDC && !(address & 3u);
    };
    const auto head = ram.read32(0x8C1A5644);
    const auto slot = valid_node(head) ? ram.read32(head + 4) : 0;
    if (valid_node(slot) && ram.read32(slot + 4) == 0 && ram.read16(slot + 30) == 16 &&
        ram.read32(slot + 12) == 0x009000D0 && ram.read32(slot + 20) == 0x01100120) {
        if (x < 208 || x >= 288 || y < 144 || y >= 272)
            return ChoiceClick::Miss;
        return move_guest_cursor(system, x, y) ? ChoiceClick::Confirm : ChoiceClick::Miss;
    }

    if (ram.read8(0x8C1A0FD8) != 1)
        return ChoiceClick::Inactive;
    // START passes the title dialog's three choices to BOOT at 0x8C27A304.
    // Verify the live menu and exclude the panel border.
    constexpr std::string_view title = "New Game";
    for (std::uint32_t i = 0; i < title.size(); ++i) {
        if (ram.read8(0x8C1A0FDB + i) != static_cast<std::uint8_t>(title[i]))
            return ChoiceClick::Inactive;
    }
    if (x < 224 || x >= 416 || y < 282 || y >= 354)
        return ChoiceClick::Miss;
    return move_guest_cursor(system, x, y) ? ChoiceClick::Confirm : ChoiceClick::Miss;
}

constexpr int town_left = 42;
constexpr int town_right = 170;
constexpr int town_top = 58;
constexpr int town_row_height = 32;
constexpr int town_row_count = 6;

bool inside_town_command(int x, int y) {
    return x >= town_left && x < town_right && y >= town_top &&
           y < town_top + town_row_count * town_row_height;
}

bool town_command_menu(dream::System& system);

dream::mouse::ChoiceClick click_deck_picker(dream::System& system, int x, int y) {
    using dream::mouse::ChoiceClick;
    auto& ram = system.memory;
    if (!english_deck_overlay(system) || ram.read32(0x8C283384) != 1 ||
        ram.read8(0x8C1A0FD8) != 0)
        return ChoiceClick::Inactive;

    // Deck Construction's initial picker registers five slanted rows in BOOT.
    // Use their live hit rectangles so a click in a gap never opens a deck.
    const auto valid_node = [](std::uint32_t address) {
        return address >= 0x8C000000 && address <= 0x8CFFFFDC && !(address & 3u);
    };
    auto node = ram.read32(0x8C1A5644);
    bool hit = false;
    for (unsigned row = 0; row < 5; ++row) {
        if (!valid_node(node))
            return ChoiceClick::Inactive;
        node = ram.read32(node + 4);
        const int left = 18 + static_cast<int>(row) * 14;
        const int top = 146 + static_cast<int>(row) * 64;
        if (!valid_node(node) || ram.read16(node + 30) != 0xFFFFu - row ||
            ram.read16(node + 12) != left || ram.read16(node + 14) != top ||
            ram.read16(node + 20) != left + 428 || ram.read16(node + 22) != top + 43)
            return ChoiceClick::Inactive;
        hit |= x >= left && x < left + 428 && y >= top && y < top + 43;
    }
    if (ram.read32(node + 4) != 0)
        return ChoiceClick::Inactive;
    if (x < 0 && y < 0)
        return ChoiceClick::OptionalPointer;
    return hit && move_guest_cursor(system, x, y) ? ChoiceClick::Confirm : ChoiceClick::Miss;
}

// Recognize the active destination list even when QUEST reorders it.
// QUEST's starting decks use BOOT targets distinct from DECK's editor.
std::uint32_t starter_targets(dream::System& system) {
    auto& ram = system.memory;
    if (ram.read32(0x8C27CA44) != 0x8C017D7A ||
        ram.read32(0x8C2870D4) != 0x8C273E60 ||
        (ram.read16(0x8C273E60) != 0x40 && ram.read16(0x8C273E60) != 0x41) || ram.read8(0x8C1A0FD8))
        return 0;
    const auto first = first_hit(system);
    if (!first) return 0;
    const auto id = ram.read16(first + 30);
    if (id != 16 && id != 1) return 0;
    const bool decks = id == 16;
    // Confirm / Info follows the selected deck. The guest supplies the
    // current anchor. Check both action IDs, sizes and adjacency below.
    const unsigned top = ram.read16(first + 14);
    if (!decks && top + 64 > 480)
        return 0;
    const unsigned count = decks ? 5 : 2;
    auto node = first;
    for (unsigned i = 0; i < count; ++i) {
        if (!valid_hit_node(node) || ram.read16(node + 30) != id + i)
            return 0;
        if (decks) {
            const unsigned y = 128 + 56 * i;
            if (ram.read16(node + 12) != 96 || ram.read16(node + 14) != y ||
                ram.read16(node + 20) != 528 || ram.read16(node + 22) != y + 48)
                return 0;
        } else if (!hit_row(system, node, 438, top + 32 * i, 80)) {
            return 0;
        }
        node = ram.read32(node + 4);
    }
    return node == 0 ? first : 0;
}

// Collection has BOOT card rectangles, unlike DECK Edit's projected cards.
std::uint32_t collection_targets(dream::System& system) {
    auto& ram = system.memory;
    if (ram.read16(0x8C273E60) != 0x12 || ram.read8(0x8C1A0FD8) ||
        ram.read32(0x8C27E288) != 0x8C188044 || ram.read32(0x8C28337C) != 1)
        return 0;
    const auto first = first_hit(system);
    if (!first || ram.read16(first + 30) != 0xffff ||
        ram.read16(first + 12) != 22 || ram.read16(first + 14) != 97 ||
        ram.read16(first + 20) != 102 || ram.read16(first + 22) != 199)
        return 0;
    return first;
}

// Town Options is another BOOT command list. The Music row is narrower.
std::uint32_t town_options(dream::System& system) {
    auto& ram = system.memory;
    if (ram.read32(0x8C27CA44) != 0x8C017D7A ||
        ram.read32(0x8C2870D4) != 0x8C273E60 || ram.read8(0x8C1A0FD8))
        return 0;
    const auto first = first_hit(system);
    auto node = first;
    for (unsigned i = 0; i < 4; ++i) {
        if (!hit_row(system, node, 118, 218 + i * 32, i == 3 ? 120 : 128) ||
            ram.read16(node + 30) != 9 + i)
            return 0;
        node = ram.read32(node + 4);
    }
    return node == 0 ? first : 0;
}

std::uint32_t world_map_first_hit(dream::System& system) {
    auto& ram = system.memory;
    if (ram.read32(0x8C27CA44) != 0x8C017D7A ||
        ram.read32(0x8C2870D4) != 0x8C273E60 ||
        ram.read8(0x8C1A0FD8) != 0)
        return 0;

    const auto first = first_hit(system);
    if (!first)
        return 0;
    struct Destination {
        unsigned action, left, top, right, bottom;
    };
    constexpr Destination destinations[] = {
        {1, 308, 61, 516, 149},
        {2, 407, 130, 591, 226},
        {3, 385, 220, 593, 348},
        {4, 29, 198, 229, 342},
        {5, 81, 102, 273, 206},
        {7, 232, 360, 352, 424},
    };
    unsigned matched = 0;
    auto node = first;
    for (unsigned i = 0; i < 32 && valid_hit_node(node); ++i) {
        for (unsigned j = 0; j < sizeof(destinations) / sizeof(destinations[0]); ++j) {
            const auto& target = destinations[j];
            if (ram.read16(node + 30) == target.action &&
                ram.read16(node + 12) == target.left && ram.read16(node + 14) == target.top &&
                ram.read16(node + 20) == target.right && ram.read16(node + 22) == target.bottom) {
                matched |= 1u << j;
                if ((matched & (matched - 1)) != 0)
                    return first;
                break;
            }
        }
        node = ram.read32(node + 4);
    }
    return 0;
}

dream::mouse::ChoiceClick click_native_rows(
    dream::System& system, std::uint32_t first, int x, int y, unsigned limit = 32) {
    using dream::mouse::ChoiceClick;
    if (x < 0 || y < 0)
        return ChoiceClick::OptionalPointer;
    for (unsigned i = 0; i < limit && valid_hit_node(first); ++i) {
        if (contains_hit(system, first, x, y))
            return move_guest_cursor(system, x, y) ? ChoiceClick::Confirm : ChoiceClick::Miss;
        first = system.memory.read32(first + 4);
    }
    return ChoiceClick::Miss;
}

void focus_card_menu_for_wheel(dream::System& system) {
    auto& ram = system.memory;
    auto first = card_detail_rows(system);
    if (!first)
        first = duel_card_commands(system);
    const auto input = ram.read32(0x8C188044);
    if (!first || !valid_hit_node(input))
        return;
    const int x = static_cast<std::int16_t>(ram.read16(input + 20));
    const int y = static_cast<std::int16_t>(ram.read16(input + 22));
    for (auto node = first; valid_hit_node(node); node = ram.read32(node + 4))
        if (contains_hit(system, node, x, y))
            return;
    // Re-enter the live selection list if the mouse is in empty space.
    const int center = (ram.read16(first + 12) + ram.read16(first + 20)) / 2;
    move_guest_cursor(system, center, ram.read16(first + 14) + 16);
}

// DECK keeps state 3 during Rename. Distinguish the live BOOT lists
// before taking ownership of the pointer. Delete uses a separate modal.
bool deck_box(dream::System& system, std::uint32_t node, unsigned index,
              unsigned x, unsigned y, unsigned size) {
    auto& ram = system.memory;
    return valid_hit_node(node) && ram.read16(node + 30) == 65536u - index &&
        ram.read16(node + 12) == x && ram.read16(node + 14) == y &&
        ram.read16(node + 20) == x + size && ram.read16(node + 22) == y + size;
}

std::uint32_t deck_carousel(dream::System& system) {
    auto& ram = system.memory;
    if (!deck_action_selector(system) || ram.read8(0x8C1A0FD8))
        return 0;
    const auto first = first_hit(system);
    if (!valid_hit_node(first) || ram.read16(first + 30) != 0xffff ||
        ram.read32(first + 12) != (196u << 16 | 256u) ||
        ram.read32(first + 20) != (364u << 16 | 384u))
        return 0;
    const auto left = ram.read32(first + 4);
    if (!deck_box(system, left, 2, 184, 262, 40))
        return 0;
    return deck_box(system, ram.read32(left + 4), 3, 418, 262, 40) ? first : 0;
}

std::uint32_t deck_controls(dream::System& system) {
    if (const auto carousel = deck_carousel(system))
        return carousel;
    auto& ram = system.memory;
    // Registration can retain picker mode 1. Rename keeps mode 3. Require all four tab/
    // OK rectangles and the first character before taking pointer ownership.
    if (!english_deck_overlay(system) || ram.read8(0x8C1A0FD8))
        return 0;
    const auto mode = ram.read32(0x8C283384);
    if (mode != 1 && mode != 3 && mode != 4)
        return 0;

    auto node = first_hit(system);
    const auto first = node;
    for (unsigned i = 0; i < 4; ++i) {
        if (!deck_box(system, node, i + 1, i == 3 ? 552 : 26, i == 3 ? 340 : 216 + 62 * i, 48))
            return 0;
        node = ram.read32(node + 4);
    }
    return deck_box(system, node, 5, 104, 216, 24) ? first : 0;
}

void center_deck_for_wheel(dream::System& system) {
    if (deck_carousel(system))
        move_guest_cursor(system, 320, 280);
}

dream::mouse::ChoiceClick click_guest_choice(dream::System& system, int x, int y) {
    using dream::mouse::ChoiceClick;
    if (dream::mouse::free_blue_cursor && !english_start_overlay(system)) {
        if (const auto details = card_detail_rows(system))
            return click_native_rows(system, details, x, y);
        const auto choice = click_inline_choice(system, x, y);
        if (choice != ChoiceClick::Inactive)
            return choice;
        if (const auto controls = deck_controls(system)) {
            // Three carousel targets or four commands plus up to 90 character cells.
            const unsigned count = system.memory.read16(controls + 12) == 256 ? 3 : 94;
            return click_native_rows(system, controls, x, y, count);
        }
        const auto deck = click_deck_picker(system, x, y);
        if (deck != ChoiceClick::Inactive)
            return deck;
        if (const auto collection = collection_targets(system))
            return click_native_rows(system, collection, x, y);
        if (const auto options = town_options(system))
            return click_native_rows(system, options, x, y);
        if (const auto starter = starter_targets(system))
            return click_native_rows(system, starter, x, y);
        if (const auto map = world_map_first_hit(system))
            return click_native_rows(system, map, x, y);
    }
    if (deck_card_grid(system)) {
        if (x < 0 && y < 0)
            return ChoiceClick::OptionalPointer;
        return point_at_deck_card(system, x, y) ? ChoiceClick::Confirm : ChoiceClick::Miss;
    }
    if (dream::mouse::free_blue_cursor && dream::mouse::point_at_town_menu && town_command_menu(system)) {
        if (x < 0 && y < 0)
            return ChoiceClick::OptionalPointer;
        return inside_town_command(x, y) && move_guest_cursor(system, x, y)
            ? ChoiceClick::Confirm : ChoiceClick::Miss;
    }
    if (!english_duel_overlay(system))
        return click_startup_choice(system, x, y);
    // The attract duel uses mode 0x24, separate from the player's duels.
    if (system.memory.read16(0x8C273E60) == 0x24)
        return x >= 0 && y >= 0 ? ChoiceClick::Start : ChoiceClick::OptionalPointer;
    // The opening-hand viewer and Main Phase hand share the same three
    // live targets. Only the Main Phase path has the usual stack marker.
    if (const auto commands = duel_card_commands(system))
        return click_native_rows(system, commands, x, y);
    const bool hand_carousel = hand_card_targets(system);
    const bool hand = hand_carousel || duel_hand_selector(system);
    if (!hand && dream::mouse::free_blue_cursor && battlefield_card_view(system)) {
        // Motion only updates the cursor. A deliberate click sends native Confirm,
        // and the guest's live hit test decides whether a card was under it.
        return x >= 0 && y >= 0 && move_guest_cursor(system, x, y)
            ? ChoiceClick::Confirm : ChoiceClick::Miss;
    }
    if (hand_carousel) {
        if (x < 0 && y < 0)
            return ChoiceClick::OptionalPointer;
        for (const auto& target : hand_targets)
            if (target.contains(x, y))
                return move_guest_cursor(system, x, y) ? ChoiceClick::Confirm : ChoiceClick::Miss;
        return ChoiceClick::Miss;
    }
    return !hand && main_duel_command_rows(system)
        ? click_native_rows(system, first_hit(system), x, y)
        : ChoiceClick::Inactive;
}

// Magic Heart's six-row Command menu uses the original BOOT hit list and cursor.
// Match the live list, since QUEST reuses its selector and hit list for other menus.
bool town_command_menu(dream::System& system) {
    auto& ram = system.memory;
    // QUEST keeps the same Command menu after loading, after a Training loss,
    // and after closing Deck Building. The result screen also uses 0x43,
    // so verify the live six-row hit list before allowing town pointing.
    const auto mode = ram.read16(0x8C273E60);
    if (ram.read32(0x8C27CA44) != 0x8C017D7A ||
        ram.read32(0x8C2870D4) != 0x8C273E60 ||
        (mode != 0x40 && mode != 0x41 && mode != 0x43 && mode != 0x45) ||
        ram.read8(0x8C1A0FD8) != 0)
        return false;

    // BOOT 0x8C01724E walks the list at 0x8C1A5644. Each 36-byte
    // hit rectangle has next at +4, four XY corners at +12 and its action at +30.
    const auto valid_node = [](std::uint32_t address) {
        return address >= 0x8C000000 && address <= 0x8CFFFFDC && !(address & 3u);
    };
    const auto corner = [](int px, int py) {
        return static_cast<std::uint32_t>(px) | (static_cast<std::uint32_t>(py) << 16);
    };
    auto node = ram.read32(0x8C1A5644);
    if (!valid_node(node))
        return false;
    for (int row = 0; row < town_row_count; ++row) {
        const auto prev = node;
        node = ram.read32(prev + 4);
        const int row_top = town_top + row * town_row_height;
        if (!valid_node(node) || ram.read32(node) != prev ||
            ram.read32(node + 12) != corner(town_left, row_top) ||
            ram.read32(node + 16) != corner(town_right, row_top) ||
            ram.read32(node + 20) != corner(town_right, row_top + town_row_height) ||
            ram.read32(node + 24) != corner(town_left, row_top + town_row_height) ||
            ram.read16(node + 30) != 3 + row)
            return false;
    }
    return ram.read32(node + 4) == 0;
}

void highlight_town_command(dream::System& system, int x, int y) {
    if (!inside_town_command(x, y) || !town_command_menu(system))
        return;
    const int row = (y - town_top) / town_row_height;
    // Match BOOT's directional snap at 0x8C017362. The guest still performs
    // hit testing, draws the highlight, and waits for a separate Confirm.
    move_guest_cursor(system, town_right - 8, town_top + (row + 1) * town_row_height - 8);
}

// Pointing at a side card brings it to the center via DECK's usual
// directional input. Count entering the card once: the three cards rotate,
// so continuing motion over that same slot must not spin the carousel.
void highlight_guest_menu(dream::System& system, float x, float y) {
    if (dream::mouse::guest_pointer_active) {
        static int last_x = -1, last_y = -1;
        if (int(x) != last_x || int(y) != last_y) {
            last_x = int(x); last_y = int(y);
            trace_mtg::log("hover",system.spg.frames(),last_x,last_y,system.memory.read16(0x8C273E60));
        }
        move_guest_cursor(system, static_cast<int>(x), static_cast<int>(y));
        return;
    }
    if (dream::mouse::point_at_town_menu)
        highlight_town_command(system, static_cast<int>(x), static_cast<int>(y));
}

mtg::LocalTrophies trophy(world_map_first_hit);
dream::host::Register register_trophy(trophy);

mtg::ButtonPrompts button_prompts;
dream::host::Register register_button_prompts(button_prompts);

bool about_magic_exit_prompt(dream::System& system) {
    auto& ram = system.memory;
    // QUEST mode 0x47 is About Magic. At 0x8C289FCE it opens the horizontal
    // Yes / No dialog after Title Screen is selected or Back is pressed.
    return ram.read32(0x8C2870D4) == 0x8C273E60 &&
           ram.read16(0x8C273E60) == 0x47 &&
           ram.read32(0x8C1A0FD8) == 0x65591201 &&  // Active dialog, then Yes choice
           ram.read32(0x8C1A0FE0) == 0x1220202F;    // Separator and No choice marker
}

bool training_entry_prompt(dream::System& system) {
    auto& ram = system.memory;
    // The Training invitation is an inline BOOT dialog. Its Yes and No options
    // share one row, unlike the preceding single-choice messages.
    return ram.read32(0x8C27CA44) == 0x8C017D7A &&
           ram.read32(0x8C2870D4) == 0x8C273E60 &&
           ram.read16(0x8C273E60) == 0x41 &&
           ram.read32(0x8C1A0FD8) == 0x57458101 &&
           ram.read8(0x8C1A0FF7) == 0x12 &&
           ram.read32(0x8C1A0FF8) == 0x20736559 &&    // Yes and padding
           ram.read8(0x8C1A0FFE) == '/' &&
           ram.read32(0x8C1A1000) == 0x6F4E1220;     // No choice marker and label
}

void on_vblank(dream::System& system, dreamcomp::Settings& settings) {
    // English v1.2 DECK name dialog, shared by registration and Rename.
    // Reuse the already computed stack pointer in r10, freeing one instruction
    // to set saved scratch register r9 to Latin page 2. Keep r8 zero for
    // the caret and cell index. Select the matching grid renderer as well.
    auto& deck = system.memory;
    constexpr unsigned entry = 0x8C27C54C;
    if (english_deck_overlay(system) &&
        deck.read32(entry + 0x14) == 0x61F3D243 &&
        deck.read32(entry + 0x1c) == 0x71147A14 &&
        deck.read32(entry + 0x36) == 0x2382BDE3 &&
        deck.read32(entry + 0x9a) == 0x64B3B19C &&
        deck.read32(0x8C27C684) == 0x8C2836D4) {
        deck.write16(entry + 0x16, 0xE902);
        deck.write16(entry + 0x1e, 0x61A3);
        deck.write16(entry + 0x38, 0x2392);
        deck.write16(entry + 0x9a, 0xB1A4);
    }
    space_duel_hand_label(system, settings);
    apply_attract_demo_setting(system, settings);
    dream::mouse::choice_picker = click_guest_choice;
    dream::mouse::highlight_at_pointer = highlight_guest_menu;
    button_prompts.video = system.memory.vram();
#ifdef _WIN32
    // Only the DECK and QUEST display code reads this display copy. Never redirect
    // the editor or the VMU serializer. The HLE ROM is private to this player.
    const bool editor = deck.read32(0x8C279BAC)==0x8C27B7D4 && deck.read32(0x8C27A98C)==0x8C281DB8 &&
        deck.read32(0x8C27A854)==0x8C0141A2 &&
        deck.read32(0x8C27A85C)==0x8C272E20 &&
        deck.read16(0x8C27A97A)==0x184 && deck.read16(0x8C27A83A)==0x11c;
    const bool quest = !editor && deck.read32(0x8C279A18)==0x8C283110 && deck.read32(0x8C2870D4)==0x8C273E60 && deck.read32(0x8C286F98)==0x8C272E20 &&
        deck.read32(0x8C286F90)==0x8C0141A2 && deck.read32(0x8C286F9C)==0x8C274466 &&
        deck.read32(0x8C286F72)==0x011C0184 && deck.read16(0x8C286F76)==0x58C;
    if (editor || quest) {
        constexpr unsigned addr = 0x8C27A8C8;
        constexpr unsigned rows=0x8C286ED6;
        const bool original = quest ? deck.read32(rows)==0x69436A43 && deck.read16(rows+0x30)==0x2F96 :
            deck.read32(addr)==0x60B39257 && deck.read32(addr+4)==0x031A32AC;
        const bool redirected = quest ? deck.read32(rows)==0x4A28EA1F && deck.read16(rows+0x30)==0x2FA6 :
            deck.read32(addr)==0x60B3E21F && deck.read32(addr+4)==0x031A4228;
        auto* display = deck.bios()+0x1f0000;
        constexpr unsigned end = 5 * 0x11c;
        constexpr char tag[]="MTG_DECK_UI_1";
        const bool available=std::memcmp(display+end,tag,sizeof(tag))==0 ||
            std::all_of(display,display+end+sizeof(tag),[](auto b){return b==0;});
        if ((redirected || original) && available) {
            std::memcpy(display+end,tag,sizeof(tag));
            for (unsigned slot=0;slot<5;++slot) {
                const auto src=0x8C272FA4+slot*0x11c;
                auto* dst=display+slot*0x11c;
                for(unsigned j=0;j<16;++j) dst[j]=deck.read8(src+j);
                dst[16]=0;
                // Starter saves use a padded ASCII letter. Leave full-width typed names alone.
                if (dst[1]!=0x20 || dst[2]!=0) continue;
                const char* color=nullptr;
                switch(dst[0]){
                    case 'W': color="White"; break;
                    case 'U': color="Blue"; break;
                    case 'B': color="Black"; break;
                    case 'R': color="Red"; break;
                    case 'G': color="Green"; break;
                }
                if(color) std::memcpy(dst,color,std::strlen(color)+1);
            }
            // Two additional display-only %s calls draw the action carousel
            // and deck summary. Leave validation, Rename and deletion alone.
            if (editor && deck.read32(0x8C27B944)==0x8C281F44 &&
                deck.read32(0x8C27B948)==0x8C0141A2 &&
                deck.read32(0x8C27B84A)==0x0297935D &&
                deck.read32(0x8C27B84E)==0xD13C338C) {
                deck.write16(0x8C27B84A,0xE31F);
                deck.write16(0x8C27B84E,0x4328);
            }
            if (editor && deck.read32(0x8C27B1A0)==0x8C281F38 &&
                deck.read32(0x8C27B1A4)==0x8C0141A2 &&
                deck.read32(0x8C27B0E4)==0xD2259143 &&
                deck.read32(0x8C27B0E8)==0x312C53F1) {
                deck.write16(0x8C27B0E4,0xE11F);
                deck.write16(0x8C27B0EA,0x4128);
            }
            if (original && quest) {
                // QUEST tests the real deck via r11. Both text styles can use
                // r10 as their shared display pointer. r13 advances it by one slot.
                deck.write16(rows,0xEA1F);
                deck.write16(rows+2,0x4A28);
                deck.write16(rows+0x30,0x2FA6);
            } else if(original) {
                // mov #31,r2 / shll16 r2 selects the HLE display table.
                deck.write16(addr,0xE21F);
                deck.write16(addr+4,0x4228);
            }
        }
    }
#endif





    button_prompts.name_dialog = deck_controls(system) && !deck_carousel(system);
    mtg_name::active = button_prompts.name_dialog;
    // Keep translated artwork behind the modal, but never type through it.
    static bool name_background = false;
    if (!english_deck_overlay(system) || !system.memory.read8(0x8C1A0FD8))
        name_background = mtg_name::active;
    button_prompts.name_dialog = name_background || mtg_name::active;
    button_prompts.deck_active = deck_action_selector(system);
    button_prompts.duel_active = english_duel_overlay(system);
    // The DUEL Skip handler at 0x8C2809AA reads the mode at +8. Modes 1–3
    // can be canceled when the held-button word contains B (0x8C280A7C).
    const auto skip_mode = button_prompts.duel_active &&
        system.memory.read32(0x8C280A54) == 0x8C2D6A70
        ? system.memory.read32(0x8C2D6A78) : 0;
    static unsigned last=~0u;
    auto& mem=system.memory;
    unsigned mode=mem.read16(0x8C273E60);
    unsigned state=(mode<<16)|(mem.read8(0x8C1A0FD8)<<8)|inline_choice(system).count;
    if(last!=state){
        last=state;
        trace_mtg::log("scene",mode,mem.read32(0x8C283384),state&65535,first_hit(system),true);
        auto node=first_hit(system);
        for(int i=0;i<10 && valid_hit_node(node);++i,node=mem.read32(node+4))
            trace_mtg::log("hit",node,mem.read16(node+30),mem.read32(node+12),mem.read32(node+20));
    }
    dream::mouse::hold_back = skip_mode >= 1 && skip_mode <= 3;
    const bool hand_carousel = button_prompts.duel_active && hand_card_targets(system);
    const bool hand = hand_carousel || (button_prompts.duel_active && duel_hand_selector(system));
    const bool card_commands = button_prompts.duel_active && duel_card_commands(system);
    const bool card_details = card_detail_rows(system);
    const bool demo = button_prompts.duel_active && system.memory.read16(0x8C273E60) == 0x24;
    dream::mouse::prepare_wheel_direction = card_commands || card_details ? focus_card_menu_for_wheel :
        hand_carousel ? focus_duel_hand_for_wheel : deck_carousel(system) ? center_deck_for_wheel : nullptr;
    const bool press_start = press_start_screen(system);
    static bool opening_finished = false;
    if (system.spg.frames() == 0)
        opening_finished = false;
    opening_finished |= press_start || system.memory.read8(0x8C1A0FD8) == 1;
    dream::mouse::hide_startup_presentation = !opening_finished && dream::mouse::skip_opening_movies;
    skip_startup_presentation(system, dream::mouse::hide_startup_presentation);
    dream::mouse::wide_guest_pointer_active = dream::mouse::free_blue_cursor &&
        button_prompts.duel_active && !hand && battlefield_card_view(system);
    // START's opening player polls BOOT's movie-active byte at 0x8C018BFE.
    // Stop recognizing movies once startup reaches its menu, including on
    // later trips through the title screen.
    dream::mouse::opening_movie = !opening_finished && english_start_overlay(system) &&
        system.memory.read16(0x8C273E60) == 1 && system.memory.read8(0x8C1A56D4) != 0;
    const bool title_navigation = english_start_overlay(system) && start_menu_mode(system) &&
        !dream::mouse::opening_movie;
    // START keeps the card hit list under the Yes/No and result dialogs.
    // Focus only the live singleton, once per entry. Never synthesize Confirm.
    const auto slot = title_navigation ? first_hit(system) : 0u;
    const bool card_picker = dream::mouse::free_blue_cursor && slot &&
        system.memory.read32(slot+4)==0 && system.memory.read16(slot+30)==16 &&
        system.memory.read32(slot+12)==0x009000D0 && system.memory.read32(slot+20)==0x01100120 &&
        !vmu_choice_dialog(system) && !vmu_load_notice(system) && !inline_choice(system).dialog;
    if (card_picker && !mtg_card_input::picker) {
        move_guest_cursor(system,248,208);
        mtg_card_input::entered=true;
    }
    mtg_card_input::picker=card_picker;
    set_press_start_cursor(system, press_start && dream::mouse::free_blue_cursor);
    enable_native_cursor(system, demo || (title_navigation && vmu_load_notice(system)));
    dream::mouse::guest_pointer_active = dream::mouse::free_blue_cursor &&
        (demo || card_details || inline_choice(system).dialog || (button_prompts.duel_active
            ? (card_commands || hand_carousel || dream::mouse::wide_guest_pointer_active ||
               (!hand && main_duel_command_rows(system)))
            : (deck_card_grid(system) || (!dream::mouse::opening_movie &&
               click_guest_choice(system, -1, -1) != dream::mouse::ChoiceClick::Inactive))));
    // Trace the logical surface even when Town and world map share a mode.
    static int previous_surface = -1;
    const int surface = button_prompts.duel_active ? (battlefield_card_view(system) ? 6 : 5) :
        english_start_overlay(system) ? 1 : town_command_menu(system) ? 2 :
        world_map_first_hit(system) ? 3 : starter_targets(system) ? 4 : town_options(system) ? 7 : collection_targets(system) ? 9 : deck_card_grid(system) ? 8 : 0;
    // Retain protection through nested views where the parent hit list disappears.
    auto& protect = dream::render::vk::mtg_aa::protect_cards;
    if (!button_prompts.duel_active || surface == 6)
        protect = false;
    if (hand || card_commands || card_details)
        protect = true;
    if (surface != previous_surface) {
        trace_mtg::log("surface",surface,dream::mouse::guest_pointer_active,
            dream::mouse::point_at_town_menu,0,true);
        previous_surface = surface;
    }
    const auto vmu_dialog = english_start_overlay(system) ? vmu_choice_dialog(system) : 0;
    const bool vmu_choices_side_by_side = vmu_dialog &&
        system.memory.read16(vmu_dialog + 44) != system.memory.read16(vmu_dialog + 48) &&
        system.memory.read16(vmu_dialog + 46) == system.memory.read16(vmu_dialog + 50);
    dream::mouse::horizontal_wheel = button_prompts.deck_active || (hand && !card_commands && !card_details) ||
        about_magic_exit_prompt(system) || training_entry_prompt(system) || vmu_choices_side_by_side;
}

const dreamcomp::PortInfo kInfo = [] {
    dreamcomp::PortInfo p;
    p.id = "mtg";
    p.title = "Magic: The Gathering";
    p.on_vblank = on_vblank;
#ifdef _WIN32
    p.on_start = [](dream::System& system, dreamcomp::Settings&) {
        mtg_rom_font::install(system.memory.bios());
    };
#endif
    return p;
}();

dreamcomp::RegisterPort g_register(kInfo);

}  // namespace

DC_HOOK_ENTRY(deck_save) {
    trophy.on_deck_save(m, c.pr, c.r[4]);
    return false;
}

DC_HOOK_ENTRY(tutorial_poll) {
    trophy.on_tutorial_poll(m, c.pr);
    return false;
}

DC_HOOK_ENTRY(starter_deck_label) {
    // QUEST calls the shared BOOT text routine with a formatted label on its
    // stack. Other screens and other modules reuse these addresses.
    if ((c.pr & 0x1fffffffu) != 0x0c286c74u) return false;
    trophy.on_starter_picker(m);
    const auto label = m.read32(c.r[15]);
    if (label != c.r[15] + 16 || m.read8(label) != '%' || m.read8(label + 1) != 'C' ||
        m.read8(label + 2) != 0x82 || m.read8(label + 4) != 0) return false;

    // The patched game uses the Shift-JIS fullwidth W, U, B, R and G here.
    // Expand those codes in QUEST's 32-byte display buffer. Keep the %C
    // layout command and leave the separately stored deck name alone.
    const char* color;
    switch (m.read8(label + 3)) {
        case 0x76: color = "White"; break;
        case 0x74: color = "Blue"; break;
        case 0x61: color = "Black"; break;
        case 0x71: color = "Red"; break;
        case 0x66: color = "Green"; break;
        default: return false;
    }
    // Leave the normal guest text routine in control after updating its input.
    for (std::size_t i = 0; i <= std::strlen(color); ++i) {
        m.write8(label + 2 + static_cast<std::uint32_t>(i), color[i]);
    }
    return false;
}
