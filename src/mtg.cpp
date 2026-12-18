// Magic: The Gathering: game registration for dreamcomp.
// Durable project-authored hooks and fixes belong in this repository; translated
// SH-4 output is generated during the build and must not be edited by hand.
#include <string_view>

#include "dreamcomp/hook.h"
#include "dreamcomp/port.h"
#include "dream/runtime/system.h"
#include "dream/runtime/mouse_context.h"
#include "mtg_button_prompts.h"
#include "mtg_trophies.h"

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

// The hand renderer stays on the stack while the Command popup is open.
// Identify the popup by its live BOOT hit list before routing the wheel or
// sending a click. The normal hand has three different hit targets.
std::uint32_t hand_command_rows(dream::System& system) {
    auto& ram = system.memory;
    const auto valid_node = [](std::uint32_t a) {
        return a >= 0x8C000000 && a <= 0x8CFFFFDC && !(a & 3u);
    };
    const auto head = ram.read32(0x8C1A5644);
    if (!valid_node(head))
        return 0;
    const auto first = ram.read32(head + 4);
    if (!valid_node(first))
        return 0;
    const auto info = ram.read32(first + 4);
    if (!valid_node(info) || ram.read32(info + 4) != 0 ||
        ram.read16(info + 30) != 22)
        return 0;
    const auto action = ram.read16(first + 30);
    if (action != 23 && action != 25)  // Play land or Spell
        return 0;
    // The two rectangles are stacked at x=278..362 with heights of 32.
    if (ram.read32(first + 12) != 0x00D20116 || ram.read32(first + 20) != 0x00F2016A ||
        ram.read32(info + 12) != 0x00F20116 || ram.read32(info + 20) != 0x0112016A)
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

dream::mouse::ChoiceClick click_guest_choice(dream::System& system, int x, int y) {
    using dream::mouse::ChoiceClick;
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
    const bool hand = duel_hand_selector(system);
    if (!hand && dream::mouse::free_blue_cursor && battlefield_card_view(system)) {
        // Motion only updates the cursor. A deliberate click sends native Confirm,
        // and the guest's live hit test decides whether a card was under it.
        return x >= 0 && y >= 0 && move_guest_cursor(system, x, y)
            ? ChoiceClick::Confirm : ChoiceClick::Miss;
    }
    const bool commands = hand ? hand_command_rows(system) != 0 : main_duel_command_rows(system);
    if (hand && !commands && hand_card_targets(system)) {
        if (x < 0 && y < 0)
            return ChoiceClick::OptionalPointer;
        for (const auto& target : hand_targets)
            if (target.contains(x, y))
                return move_guest_cursor(system, x, y) ? ChoiceClick::Confirm : ChoiceClick::Miss;
        return ChoiceClick::Miss;
    }
    if (!commands)
        return ChoiceClick::Inactive;

    // Confirm only within the visible command rows. A click outside them
    // must not activate the current selection (such as Pass or Resign).
    const bool inside = hand ? x >= 278 && x < 362 && y >= 210 && y < 274
                             : x >= 38 && x < 122 && y >= 176 && y < 304;
    if (!inside)
        return ChoiceClick::Miss;
    return move_guest_cursor(system, x, y) ? ChoiceClick::Confirm : ChoiceClick::Miss;
}

// Yeluk's six-row Command menu uses the original BOOT hit list and cursor.
// Match the live list, since QUEST reuses its selector and hit list for other menus.
bool town_command_menu(dream::System& system) {
    auto& ram = system.memory;
    if (ram.read32(0x8C27CA44) != 0x8C017D7A ||
        ram.read32(0x8C2870D4) != 0x8C273E60 ||
        ram.read16(0x8C273E60) != 0x41 ||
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
dream::mouse::PointerStep point_at_deck_action(
    dream::System& system, float x, float y, float previous_x, float previous_y) {
    using Step = dream::mouse::PointerStep;
    auto& memory = system.memory;
    // The Delete dialog leaves DECK in state 3 but sets BOOT's modal flag.
    // DECK clears the original hit list before handing control to Rename.
    if (!deck_action_selector(system) || memory.read8(0x8C1A0FD8) != 0 ||
        memory.read32(0x8C1A5644) == 0)
        return Step::None;

    const auto side_card = [](float px, float py) {
        if (py >= 166 && py < 297) {
            if (px >= 124 && px < 224) return Step::Left;
            if (px >= 416 && px < 516) return Step::Right;
        }
        return Step::None;
    };
    const auto side = side_card(x, y);
    if (side == Step::None || side == side_card(previous_x, previous_y))
        return Step::None;

    // BOOT's choice dialog can leave the game cursor outside the carousel.
    // DECK only accepts the D-pad step when its hit test finds the center
    // rectangle (x=256..384, y=196..364, registered at 0x8C27B642–0x8C27B65E).
    const auto input = memory.read32(0x8C188044);
    if (input < 0x8C000000 || input > 0x8CFFFFE8 || (input & 3u))
        return Step::None;
    memory.write16(input + 20, 320);
    memory.write16(input + 22, 280);
    return side;
}

dream::mouse::PointerStep highlight_guest_menu(
    dream::System& system, float x, float y, float previous_x, float previous_y) {
    if (dream::mouse::guest_pointer_active) {
        if (deck_card_grid(system))
            point_at_deck_card(system, static_cast<int>(x), static_cast<int>(y));
        else
            move_guest_cursor(system, static_cast<int>(x), static_cast<int>(y));
        return dream::mouse::PointerStep::None;
    }
    if (dream::mouse::point_at_town_menu)
        highlight_town_command(system, static_cast<int>(x), static_cast<int>(y));
    if (dream::mouse::point_at_deck_actions)
        return point_at_deck_action(system, x, y, previous_x, previous_y);
    return dream::mouse::PointerStep::None;
}

mtg::PracticePaysOff trophy;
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
    space_duel_hand_label(system, settings);
    dream::mouse::choice_picker = click_guest_choice;
    dream::mouse::highlight_at_pointer = highlight_guest_menu;
    button_prompts.deck_active = deck_action_selector(system);
    button_prompts.duel_active = english_duel_overlay(system);
    // The DUEL Skip handler at 0x8C2809AA reads the mode at +8. Modes 1–3
    // can be canceled when the held-button word contains B (0x8C280A7C).
    const auto skip_mode = button_prompts.duel_active &&
        system.memory.read32(0x8C280A54) == 0x8C2D6A70
        ? system.memory.read32(0x8C2D6A78) : 0;
    dream::mouse::hold_back = skip_mode >= 1 && skip_mode <= 3;
    const bool hand = button_prompts.duel_active && duel_hand_selector(system);
    const bool hand_commands = hand && hand_command_rows(system);
    const bool hand_carousel = hand && !hand_commands && hand_card_targets(system);
    dream::mouse::prepare_wheel_direction = hand_carousel ? focus_duel_hand_for_wheel : nullptr;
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
    set_press_start_cursor(system, press_start && dream::mouse::free_blue_cursor);
    dream::mouse::guest_pointer_active = dream::mouse::free_blue_cursor &&
        (button_prompts.duel_active
            ? (hand_commands || hand_carousel || dream::mouse::wide_guest_pointer_active ||
               (!hand && main_duel_command_rows(system)))
            : (deck_card_grid(system) || (!dream::mouse::opening_movie &&
               click_guest_choice(system, -1, -1) != dream::mouse::ChoiceClick::Inactive)));
    const auto vmu_dialog = english_start_overlay(system) ? vmu_choice_dialog(system) : 0;
    const bool vmu_choices_side_by_side = vmu_dialog &&
        system.memory.read16(vmu_dialog + 44) != system.memory.read16(vmu_dialog + 48) &&
        system.memory.read16(vmu_dialog + 46) == system.memory.read16(vmu_dialog + 50);
    dream::mouse::horizontal_wheel = button_prompts.deck_active || (hand && !hand_commands) ||
        about_magic_exit_prompt(system) || training_entry_prompt(system) || vmu_choices_side_by_side;
}

const dreamcomp::PortInfo kInfo = [] {
    dreamcomp::PortInfo p;
    p.id = "mtg";
    p.title = "Magic: The Gathering";
    p.on_vblank = on_vblank;
    return p;
}();

dreamcomp::RegisterPort g_register(kInfo);

}  // namespace

DC_HOOK_ENTRY(starter_deck_label) {
    // QUEST calls the shared BOOT text routine with a formatted label on its
    // stack. Other screens and other modules reuse these addresses.
    if ((c.pr & 0x1fffffffu) != 0x0c286c74u) return false;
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
