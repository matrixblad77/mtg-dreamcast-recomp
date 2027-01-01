#pragma once

#include "mtg_trophy_catalog.h"
#include <bitset>
#include <charconv>
#include <utility>
#include <cstdint>
#include <filesystem>
#include <string>

namespace mtg::trophies {
namespace fs = std::filesystem;
inline constexpr char enabled_setting[] = "trophies_enabled";
using Awards = std::bitset<Count>;
using Collection = std::array<std::uint8_t, 354>;
using Lessons = std::bitset<5>;

inline fs::path receipts(const fs::path& settings) {
    return settings.empty() ? fs::path{} : settings.parent_path() / "Local trophies" / "v1";
}

inline bool present(const fs::path& path) {
    std::error_code ec;
    return fs::is_directory(path, ec);
}

inline fs::path lesson_receipt(const fs::path& root, unsigned lesson) {
    return root / "progress" / "lesson" / std::to_string(lesson + 1);
}

inline Lessons read_lessons(const fs::path& root) {
    Lessons lessons;
    if (!root.empty())
        for (unsigned i = 0; i < lessons.size(); ++i)
            lessons[i] = present(lesson_receipt(root, i));
    return lessons;
}

inline Awards read(const fs::path& root) {
    Awards result;
    if (!root.empty())
        for (std::size_t i = 0; i < Count; ++i)
            result[i] = present(root / catalog[i].key);
    return result;
}

struct Written {
    Awards saved, created;
    Lessons lessons;
};

// Immutable v1 directory receipts. Only the process that created one may notify.
// A file in place of a directory is never removed or treated as an unlock.
inline Written commit(const fs::path& root, Awards requested) {
    Written result;
    if (root.empty()) return result;
    std::error_code ec;
    fs::create_directories(root, ec);
    if (ec) return result;
    for (std::size_t i = 0; i < Count; ++i) {
        if (!requested[i]) continue;
        const auto path = root / catalog[i].key;
        result.created[i] = fs::create_directory(path, ec);
        result.saved[i] = result.created[i] || present(path);
    }
    return result;
}

inline Awards publishable(Awards proposed) {
    for (std::size_t i = 0; i < Count; ++i)
        if (!catalog[i].live) proposed.reset(i);
    return proposed;
}

inline bool platinum_qualified(Awards earned) {
    earned.reset(DreamcastPlaneswalker);
    return earned.count() == Count - 1;
}

inline Written commit_platinum(const fs::path& root) {
    return platinum_qualified(read(root)) ? commit(root, Awards{}.set(DreamcastPlaneswalker)) : Written{};
}

struct DeckEvents {
    std::uint64_t edit = 0, victory = 0, training = 0, opposing = 0;
    bool any() const { return edit || victory || training || opposing; }
};

inline unsigned distinct_decks(const fs::path& root, const char* group, unsigned limit) {
    if (root.empty()) return 0;
    std::error_code error;
    unsigned count = 0;
    fs::directory_iterator it(root / "progress" / group, error);
    for (; !error && it != fs::directory_iterator{}; it.increment(error)) {
        if (!it->is_directory(error) || error) continue;
        const auto name = it->path().filename().u8string();
        if (name.empty() || name.front() == u8'0') continue;
        const auto* first = reinterpret_cast<const char*>(name.data());
        std::uint64_t id = 0;
        const auto parsed = std::from_chars(first, first + name.size(), id);
        if (parsed.ec == std::errc{} && parsed.ptr == first + name.size() && ++count == limit) break;
    }
    return count;
}

inline unsigned training_decks(const fs::path& root) { return distinct_decks(root,"deck",3); }
inline unsigned opposing_decks(const fs::path& root) { return distinct_decks(root,"opposing",2); }

inline Written commit_progress(const fs::path& root, Awards requested, Lessons watched, DeckEvents decks = {}) {
    if (root.empty()) return {};
    const auto remember = [&](const char* group, std::uint64_t key) {
        std::error_code error;
        const auto path = root / "progress" / group / std::to_string(key);
        fs::create_directories(path, error);
        return !error && present(path);
    };
    if (decks.edit && remember("edited", decks.edit)) requested.set(PaperAndPlans);
    if (decks.victory && present(root / "progress/edited" / std::to_string(decks.victory)))
        requested.set(ADeckOfYourOwn);
    if (decks.training && remember("deck", decks.training) && training_decks(root) == 3)
        requested.set(ThreeWaysToWin);
    if (decks.opposing && remember("opposing", decks.opposing) && opposing_decks(root) == 2)
        requested.set(ReadyForRematch);
    Lessons lessons;
    if (!root.empty() && watched.any()) {
        for (unsigned i = 0; i < watched.size(); ++i) {
            if (!watched[i]) continue;
            std::error_code error;
            fs::create_directories(lesson_receipt(root, i), error);
        }
        lessons = read_lessons(root);
        requested[ADuelistsFirstDay] = lessons.any();
        requested[ColorScholar] = lessons.all();
    }
    // Completion depends on successfully stored receipts. Derive it after
    // the other write so a failed award or a concurrent repeat cannot count.
    requested.reset(DreamcastPlaneswalker);
    auto result = commit(root, requested);
    if (catalog[DreamcastPlaneswalker].live) {
        const auto completion = commit_platinum(root);
        result.saved |= completion.saved;
        result.created |= completion.created;
    }
    result.lessons = lessons;
    return result;
}

template<class Ram>
bool lesson_playing(Ram& ram) {
    return ram.read16(0x8C273E60) == 0x47 &&
           ram.read32(0x8C28A0FC) == 0x8C018AC8 && ram.read8(0x8C1A56D4) != 0;
}

// This samples the original movie-status call before QUEST can close the
// decoder. A title or a file read alone is never a completed lesson.
class TutorialObserver {
    unsigned active_ = 5;
    bool blocked_ = false;
public:
    void reset() { active_ = 5; blocked_ = false; }
    void disable() { active_ = 5; blocked_ = true; }

    template<class Ram>
    Lessons poll(Ram& ram, std::uint32_t return_address, bool enabled) {
        if ((return_address & 0x1FFFFFFFu) != 0x0C28A11C || !lesson_playing(ram))
            return {};
        if (!enabled) disable();
        if (blocked_) return {};
        const auto lesson = ram.read32(0x8C292050);
        const auto player = ram.read32(0x8C1A56D8);
        if (lesson >= Lessons{}.size() || player < 0x8C000000 ||
            player > 0x8CFFFFF4 || (player & 3) || ram.read32(player) != 0x8C0A4F14) {
            disable();
            return {};
        }
        const auto status = ram.read32(player + 8);
        if (status == 1 || status == 2) {
            if (active_ == 5) active_ = lesson;
            if (active_ != lesson) disable();
            return {};
        }
        const bool complete = active_ == lesson && status == 3;
        disable();
        return complete ? Lessons{}.set(lesson) : Lessons{};
    }
};

class StarterObserver {
    bool choosing_ = false;

    template<class Ram>
    static bool starter_scene(Ram& ram) {
        const auto selector = ram.read16(0x8C273E60);
        return (selector == 0x40 || selector == 0x41) &&
               ram.read32(0x8C2870D4) == 0x8C273E60 &&
               ram.read16(0x8C286852) == 0xB053;  // QUEST's confirmed starter branch
    }

public:
    template<class Ram>
    void picker(Ram& ram, bool enabled) {
        if (enabled && starter_scene(ram) && ram.read16(0x8C272FCE) == 0)
            choosing_ = true;
    }

    template<class Ram>
    Awards sample(Ram& ram, bool enabled) {
        if (!choosing_) return {};
        if (!enabled || !starter_scene(ram)) {
            choosing_ = false;
            return {};
        }
        const auto color = ram.read8(0x8C272E35);
        const auto entries = ram.read16(0x8C272FCE);
        if (color < 1 || color > 5 || entries == 0 || entries > 40) return {};
        unsigned cards = 0;
        // The confirmed stock deck is built out of card/quantity entries.
        // Wait for the full 40-card starter rather than the temporary preview.
        for (unsigned i = 0; i < entries; ++i)
            cards += ram.read8(0x8C272FD2 + i * 4);
        if (cards != 40) return {};
        choosing_ = false;
        return Awards{}.set(PickAColor);
    }
};

// BOOT stores up to five slots. Only main-deck quantities determine the
// composition. Slot, name, entry order, timestamp and sideboard are immaterial.
struct Composition {
    std::uint64_t key = 0;
    unsigned colors = 0;
    bool operator==(const Composition&) const = default;
};

inline constexpr unsigned slot_base(unsigned slot) { return 0x8C272FA4 + slot * 0x11C; }

template<class Ram>
Composition deck_list(Ram& ram, unsigned list) {
    const unsigned entries = ram.read16(list + 2);
    if (!entries || entries > 60) return {};
    unsigned main = 0, side = 0, colors = 0;
    std::array<unsigned char, 359> quantities{};
    for (unsigned i = 0; i < entries; ++i) {
        const auto entry = list + 4 + i * 4;
        const unsigned id = ram.read16(entry);
        if (!id || id >= quantities.size()) return {};
        const unsigned count = ram.read8(entry + 2);
        main += count;
        side += ram.read8(entry + 3);
        if (main > 80 || side > 15) return {};
        if (!count) continue;
        quantities[id] += count;
        const auto flags = ram.read16(0x8C26B810 + id * 44);
        if (!flags) return {};
        if (!(flags & 0x40)) colors |= flags & 0x3E;
    }
    if (main < 40 || (side && side != 15)) return {};
    // FNV-1a over the canonical card histogram. Independent of host byte order.
    std::uint64_t key = 14695981039346656037ull;
    for (auto quantity : quantities) key = (key ^ quantity) * 1099511628211ull;
    return {key, static_cast<unsigned>(std::bitset<6>(colors).count())};
}

template<class Ram>
Composition composition(Ram& ram, unsigned slot) {
    if (slot >= 5 || !ram.read8(slot_base(slot))) return {};
    return deck_list(ram,slot_base(slot) + 40);
}

// Training always uses opponent 18. QUEST chooses a different deck from
// its unlock table. Confirm the live opponent descriptor, then compare
// actual card quantities so reordered or repeated lists count only once.
template<class Ram>
std::uint64_t opposing_deck(Ram& ram, unsigned index) {
    if (index < 3 || index > 33) return 0;
    const unsigned list = ram.read32(0x8C271BDC);
    if (list < 0x8C269EE0 || list >= 0x8C26AB94 || (list & 3) ||
        list != ram.read32(0x8C26AB94 + 4*index) ||
        ram.read16(list) != ram.read16(list+2) + 2u ||
        list + 4u + 4u*ram.read16(list) != ram.read32(0x8C26AB94 + 4*(index+1))) return 0;
    return deck_list(ram,list).key;
}

template<class Ram>
Composition selected_deck(Ram& ram) {
    const unsigned slot = ram.read8(0x8C273530);
    if (slot >= 5 || ram.read32(0x8C271BD0) != slot_base(slot) + 40) return {};
    return composition(ram, slot);
}

class EditorObserver {
    unsigned slot_ = 5;
    std::uint64_t original_ = 0;
    bool blocked_ = false;
public:
    template<class Ram>
    void sample(Ram& ram, bool enabled) {
        if (ram.read32(0x8C279BAC) != 0x8C27B7D4 || ram.read32(0x8C27BA4C) != 0x8C2835E4 ||
            ram.read32(0x8C28337C) != 1 || ram.read32(0x8C283384) != 6) {
            *this = {};
            return;
        }
        if (!enabled) blocked_ = true;
        const unsigned slot = ram.read32(0x8C283380);
        if (slot_ != slot) {
            slot_ = slot;
            original_ = composition(ram, slot).key;
        }
    }

    // DECK calls BOOT to stamp the destination after copying the accepted
    // list. The cancel, preview, rename and delete paths do not use this call.
    template<class Ram>
    void saved(Ram& ram, unsigned caller, unsigned destination, bool enabled, DeckEvents& events) {
        if ((caller & 0x1FFFFFFF) != 0x0C27F8BE || !enabled || blocked_ ||
            slot_ >= 5 || destination != slot_base(slot_) || ram.read32(0x8C283380) != slot_ ||
            ram.read32(0x8C279BAC) != 0x8C27B7D4 || ram.read32(0x8C27BA4C) != 0x8C2835E4) return;
        const auto deck = composition(ram, slot_);
        if (deck.key && deck.key != original_) events.edit = deck.key;
        original_ = deck.key;
    }
};

// QUEST writes the area byte only on the accepted map branch. A highlighted
// destination, loading in town and returning to Magic Heart do not qualify.
class TownObserver {
    bool departing_ = false;
public:
    template<class Ram, class MapVisible>
    Awards sample(Ram& ram, bool enabled, MapVisible visible) {
        if (!enabled || ram.read16(0x8C273E60) != 0x41 ||
            ram.read32(0x8C27CA44) != 0x8C017D7A || ram.read32(0x8C2870D4) != 0x8C273E60 ||
            ram.read32(0x8C28472C) != 0x8C2937A8) {
            departing_ = false;
            return {};
        }
        const auto area = ram.read8(0x8C273631);
        if (area == 0) {
            if (!departing_ && visible()) departing_ = true;
            return {};
        }
        const bool arrived = departing_ && area <= 5 && area == ram.read16(0x8C2937A8);
        departing_ = false;
        return arrived ? Awards{}.set(OutsideTheGates) : Awards{};
    }
};

// QUEST's Mana Stones menu enumerates flag IDs 0x58C through 0x59A.
inline constexpr unsigned all_stones = 0x7FFF;
template<class Ram>
unsigned owned_stones(Ram& ram) {
    return (ram.read8(0x8C2735E2) >> 4) |
           (static_cast<unsigned>(ram.read8(0x8C2735E3)) << 4) |
           (static_cast<unsigned>(ram.read8(0x8C2735E4) & 7) << 12);
}

struct Match {
    unsigned area = 0, opponent = 0;
    bool operator==(const Match&) const = default;
    bool training() const { return area == 0 && opponent == 0x12; }
    bool harkoon() const { return area == 4 && opponent == 0x0d; }
    bool campaign() const {
        if (area == 6) return opponent < 3;
        return area >= 1 && area <= 5 && opponent / 3 == area;
    }
    // QUEST has three Tower entries, then four fights per region. A regional
    // boss occupies two successive entries with the same opponent number.
    bool encounter(unsigned index) const {
        if (!campaign()) return false;
        if (area == 6) return index == opponent;
        const unsigned first = 3 + (area - 1) * 4;
        if (index < first || index > first + 3) return false;
        const auto step = index - first;
        return opponent % 3 == (step ? step - 1 : 0);
    }
    unsigned stone_mask(unsigned index) const {
        if (!encounter(index) || area == 6) return 0;
        const auto step = (index - 3) % 4;
        if (step == 0) return 0;
        // Flags 0x58C..0x590 for boss stage two, 0x591..0x59A for
        // the two individual opponents in each of the five regions.
        const auto bit = step == 1 ? area - 1 : 5 + (area - 1) * 2 + (step - 2);
        return 1u << bit;
    }
};

struct Result {
    Match match;
    bool won;
    bool new_card;
};

inline Awards rewards(const Result& result) {
    Awards out;
    out[RoomInTheBinder] = result.new_card;
    if (!result.won) return out;
    out[PracticePaysOff] = result.match.training();
    out[ATrialAnswered] = result.match.campaign();
    out[TheHarkoonTrial] = result.match.harkoon();
    return out;
}

inline bool valid_object(unsigned address, unsigned bytes) {
    return address >= 0x8C000000 && address <= 0x8D000000 - bytes && !(address & 3);
}

template<class Ram>
unsigned creature(Ram& ram, unsigned arena, unsigned slot, unsigned owner) {
    if (slot >= 256) return 0;
    const unsigned card = ram.read32(arena + slot * 4);
    if (!valid_object(card,72) || card < arena + 0x400 || ram.read16(card+14) != slot ||
        ram.read8(card+16) != owner || !(ram.read16(card+18) & 0x100)) return 0;
    return card;
}

// DUEL commits blocker pairs before its first-strike and ordinary damage
// phases. Damage assignment alone is provisional until prevention is over.
class CombatObserver {
    unsigned assigned_ = 0, life_ = 0, phase_ = 0;
    bool flying_ = false, hit_ = false, flying_hit_ = false, blocked_ = false;

    template<class Ram>
    static unsigned list_size(Ram& ram, unsigned list) {
        if (!valid_object(list,4)) return 0;
        const unsigned size = ram.read16(list + 2);
        return size <= 256 && size <= ram.read16(list) && valid_object(list,4+size*2) ? size : 0;
    }

    template<class Ram>
    static bool contains(Ram& ram, unsigned list, unsigned size, unsigned slot) {
        for (unsigned i = 0; i < size; ++i)
            if (ram.read16(list + 4 + i*2) == slot) return true;
        return false;
    }

public:
    void interrupt() { assigned_ = 0; }

    Awards victory() const {
        Awards out;
        out[SafePassage] = blocked_;
        out[OverTheirHeads] = flying_hit_;
        return out;
    }

    template<class Ram>
    Awards sample(Ram& ram, unsigned arena, bool mine, unsigned opponent) {
        const unsigned phase = ram.read16(0x8C2D6DD8);
        if ((phase != 0x80 && phase != 0x100) || ram.read32(0x8C2D6DF4) != 0x8C0B252C) {
            assigned_ = 0;
            return {};
        }
        const unsigned attackers = ram.read32(0x8C0B2514);
        const unsigned count = list_size(ram, attackers);
        if (!mine) {
            assigned_ = 0;
            if (blocked_ || !count) return {};
            const unsigned left = ram.read32(0x8C0B2518), right = ram.read32(0x8C0B251C);
            const unsigned pairs = list_size(ram,left);
            if (!pairs || list_size(ram,right) != pairs) return {};
            for (unsigned i = 0; i < pairs; ++i) {
                unsigned a = ram.read16(left + 4 + i*2), b = ram.read16(right + 4 + i*2);
                if (!contains(ram,attackers,count,a)) std::swap(a,b);
                if (contains(ram,attackers,count,a) && creature(ram,arena,a,1) &&
                    creature(ram,arena,b,0)) {
                    blocked_ = true;
                    break;
                }
            }
            return {};
        }

        const unsigned head = ram.read32(0x8C0B252C);
        const unsigned life = ram.read8(opponent+1);
        if (!head) {
            const bool applied = assigned_ && phase_ == phase && life_ > 0 && life_ <= 127 &&
                ((life_ - assigned_) & 255u) == life;
            assigned_ = 0;
            if (!applied) return {};
            flying_hit_ |= flying_;
            if (hit_) return {};
            hit_ = true;
            return Awards{}.set(FirstStrikeOfTheJourney);
        }

        // The original combat builder writes a 24-byte record per source.
        // Re-read amounts while pending, including reductions to zero.
        const bool tracking = assigned_ && phase_ == phase;
        assigned_ = 0;
        if (!count) return {};
        unsigned total = 0, node = head;
        bool flying = false;
        for (unsigned i = 0; node && i < 256; ++i) {
            if (!valid_object(node,24)) return {};
            if (ram.read32(node+16) == 0x30000001) {
                const unsigned source = ram.read32(node+20);
                const unsigned slot = source & 0xFF;
                if (source != (0x20000000 | slot) || !contains(ram,attackers,count,slot)) return {};
                const auto attacker = creature(ram,arena,slot,0);
                if (!attacker) return {};
                const unsigned amount = ram.read8(node+14);
                if (amount > 127) return {};
                total += amount;
                flying |= amount && (ram.read32(attacker+36) & 0x80);
            }
            node = ram.read32(node);
        }
        if (!node && total && total <= 127) {
            // DUEL can subtract life several vblanks before it frees the
            // damage queue. Preserve the pre-hit value only during dispatch
            // of the combat item. A response spell may also change life
            // while damage waits on the stack.
            const unsigned sequence = ram.read16(0x8C2D6E08);
            const unsigned item = ram.read32(0x8C0B2510);
            const bool resolving = sequence && valid_object(item,12) &&
                ram.read8(item+8) == 5 && ram.read16(item+10) == sequence &&
                ram.read32(0x8C2D6DFC) == 0x50000000;
            if (!tracking || !resolving) life_ = life;
            assigned_ = total;
            phase_ = phase;
            flying_ = flying;
        }
        return {};
    }
};

template<class Ram>
bool player_spell(Ram& ram, unsigned item) {
    if (!valid_object(item,56) || ram.read8(item+8) != 1 || ram.read8(item+24) != 0 ||
        !ram.read16(item+10) || ram.read32(0x8C28DE7C) != 0x880184E8) return false;
    const unsigned instance = ram.read32(item+16);
    const unsigned id = instance & 0xFFFF;
    const unsigned flags = ram.read32(item+20);
    return id && id < 359 && (instance >> 16) < 128 && flags && !(flags & 0x40) &&
           ram.read32(0x8C2D6DFC) == (0x10000000 | instance);
}

// Normal resolution records the stack sequence for the duration of dispatch.
// A countered item can also leave the stack, but never enters this dispatch.
class SpellObserver {
    unsigned sequence_ = 0, instance_ = 0;
    bool complete_ = false;
public:
    template<class Ram>
    Awards sample(Ram& ram) {
        if (complete_) return {};
        const unsigned current = ram.read16(0x8C2D6E08);
        const unsigned last = ram.read32(0x8C0B2510);
        if (!player_spell(ram,last)) {
            sequence_ = 0;
            return {};
        }
        const unsigned instance = ram.read32(last+16);
        const unsigned sequence = ram.read16(last+10);
        if (sequence == current) {
            sequence_ = sequence;
            instance_ = instance;
            const unsigned card = ram.read32(0x8C0B24FC);
            if (card < 0x8C000000 || card > 0x8CFFFFB8 || (card & 3) ||
                ram.read32(card+8) != instance || ram.read8(card+16) != 0) return {};
        } else if (current || sequence_ != sequence || instance_ != instance) {
            sequence_ = 0;
            return {};
        }
        complete_ = true;
        return Awards{}.set(TheSpellIsCast);
    }
};

// Bind a departure to a particular player spell. A graveyard delta by
// itself could also be combat, a sacrifice, or an unrelated discard.
class RemovalObserver {
    unsigned sequence_ = 0, spell_ = 0;
    std::array<unsigned,256> victims_{};
    bool dispatching_ = false, removed_ = false;

    template<class Ram>
    static bool arrived(Ram& ram, unsigned zone, unsigned instance) {
        if (!valid_object(zone,4)) return false;
        const unsigned count = ram.read16(zone+2);
        if (count > 80 || count > ram.read16(zone) || !valid_object(zone,4+4*count))
            return false;
        for (unsigned i=0; i<count; ++i)
            if (ram.read32(zone+4+4*i) == instance) return true;
        return false;
    }

    template<class Ram>
    void remember(Ram& ram, unsigned arena, unsigned slot) {
        const auto card = creature(ram,arena,slot,1);
        if (card) victims_[slot] = ram.read32(card+8);
    }

public:
    bool removed() const { return removed_; }
    void interrupt() { sequence_ = 0; dispatching_ = false; }

    template<class Ram>
    void sample(Ram& ram, unsigned arena, unsigned opponent) {
        if (removed_) return;
        const unsigned seq = ram.read16(0x8C2D6E08);
        const bool resolving = seq || dispatching_;
        const unsigned item = ram.read32(resolving ? 0x8C0B2510 : 0x8C0B250C);
        if (!player_spell(ram,item)) return interrupt();
        const unsigned instance = ram.read32(item+16);
        const unsigned number = ram.read16(item+10);
        const unsigned handler = ram.read16(item+12);
        if (seq && seq != number) return interrupt();
        if (number!=sequence_ || instance!=spell_) {
            if (dispatching_ && !seq) return interrupt();
            sequence_ = number;
            spell_ = instance;
            victims_.fill(0);
            // Direct destruction, return to hand, or destroy all creatures.
            const unsigned target = ram.read32(item+28);
            if ((handler==13 || handler==17) && (target>>8)==0x200000)
                remember(ram,arena,target&255);
            if (handler==32)
                for (unsigned slot=0; slot<256; ++slot) remember(ram,arena,slot);
        }
        if (!resolving) return;
        // Tremor can build, apply and free the entire queue between two
        // vblanks. Handler 75 enumerates nonfliers (selector 46). Capture
        // them at dispatch, never by scanning freed damage records. Require
        // the exact instance to leave play for the graveyard by dispatch exit.
        if (!dispatching_ && handler == 75 && (instance & 0xFFFF) == 211 &&
            ram.read32(0x8C2D8910 + 75*4) == 0x8C2A29E8) {
            for (unsigned slot=0; slot<256; ++slot) {
                const auto card = creature(ram,arena,slot,1);
                if (card && !(ram.read32(card+36) & 0x80))
                    victims_[slot] = ram.read32(card+8);
            }
        }
        dispatching_ = true;
        // Noncombat damage nodes use the resolving sequence as source.
        // Replace assignments as prevention or redirection changes them.
        if (seq && ram.read32(0x8C2D6DF4)==0x8C2D74FC && ram.read32(0x8C2D74FC)) {
            victims_.fill(0);
            unsigned node = ram.read32(0x8C2D74FC);
            for (unsigned i=0; node && i<256; ++i) {
                if (!valid_object(node,24)) return interrupt();
                const unsigned target = ram.read32(node+16);
                if ((target>>8)==0x200000 && ram.read32(node+20)==(0x40000000|number) &&
                    ram.read8(node+14)>0 && ram.read8(node+14)<=127)
                    remember(ram,arena,target&255);
                node = ram.read32(node);
            }
            if (node) return interrupt();
        }
        for (unsigned slot=0; slot<256; ++slot) {
            const auto victim = victims_[slot];
            if (!victim || ram.read32(arena+slot*4)) continue;
            if (arrived(ram,ram.read32(opponent+(handler==17 ? 8 : 12)),victim)) {
                removed_ = true;
                break;
            }
        }
        if (!seq) interrupt();
    }
};

// DUEL relocates its arena during a turn. Reacquire both actors, the active
// side and the hand from the current snapshot. Never retain guest pointers.
class TurnObserver {
    std::array<std::uint32_t, 80> hand_{};
    unsigned hand_size_ = 0, turn_ = 0, life_ = 0;
    bool previous_ = false, low_start_ = false, land_ = false;
    CombatObserver combat_;
    SpellObserver spells_;
    RemovalObserver removal_;

    template<class Ram>
    bool played_land(Ram& ram, unsigned arena, unsigned hand, unsigned size) const {
        const unsigned card = ram.read32(0x8C0B24FC);
        if (card < arena + 0x400 || card > 0x8CFFFFB8 || (card & 3)) return false;
        const auto slot = ram.read16(card + 14);
        if (slot >= 256 || ram.read32(arena + slot * 4) != card || ram.read8(card + 16) != 0)
            return false;
        const auto instance = ram.read32(card + 8);
        const auto id = instance & 0xFFFFu;
        if (!id || id >= 359 || !(ram.read16(0x8C26B810 + id * 44) & 0x40)) return false;
        for (unsigned i = 0; i < size; ++i)
            if (ram.read32(hand + 4 + i * 4) == instance) return false;
        for (unsigned i = 0; i < hand_size_; ++i)
            if (hand_[i] == instance) return true;
        return false;
    }

public:
    bool low_start() const { return low_start_; }
    Awards victory() const {
        auto awards = combat_.victory();
        awards[TheRightReply] = removal_.removed();
        return awards;
    }

    template<class Ram>
    Awards sample(Ram& ram) {
        const unsigned arena = ram.read32(0x8C0B24E8);
        const unsigned player = ram.read32(0x8C0B24F4);
        const unsigned opponent = ram.read32(0x8C0B24F8);
        const unsigned active = ram.read32(0x8C0B2504);
        // The four actor lists depend on deck size and cards removed from
        // play. The actor and hand offsets from a 40-card snapshot are not fixed.
        const bool valid_actors = arena >= 0x8C000000 && arena <= 0x8CFFF000 && !(arena & 3) &&
            player == arena + 0x400 && opponent > player + 68 &&
            opponent <= 0x8CFFFFBC && !(opponent & 3);
        const unsigned hand = valid_actors ? ram.read32(player + 8) : 0;
        if (!valid_actors ||
            (active != player && active != opponent) ||
            ram.read32(0x8C0B2508) != (active == player ? opponent : player) ||
            ram.read32(0x8C2B2A1C) != 0x031CC609 || ram.read32(player + 4) != 0x8C2C5D04 ||
            ram.read8(player) != 0 || ram.read8(opponent) != 1 ||
            hand < player + 68 || (hand & 3) || hand > opponent - 4 ||
            ram.read16(hand + 2) > hand_.size() || hand + 4 + 4 * ram.read16(hand + 2) > opponent) {
            previous_ = false;
            combat_.interrupt();
            removal_.interrupt();
            return {};
        }
        const unsigned turn = ram.read8(player + 2);
        const unsigned life = ram.read8(player + 1);
        const unsigned size = ram.read16(hand + 2);
        // The player counter advances at the start of each of their turns.
        // A later loss of life in that turn cannot satisfy this objective.
        if (previous_ && active == player && turn == turn_ + 1 &&
            life_ >= 1 && life_ <= 5 && life == life_)
            low_start_ = true;
        Awards out;
        if (previous_ && !land_ && active == player && turn && turn == turn_ &&
            size + 1 == hand_size_ && played_land(ram, arena, hand, size)) {
            land_ = true;
            out.set(ManaOnTheTable);
        }
        if (!land_ && (!previous_ || size != hand_size_ || turn != turn_))
            for (unsigned i = 0; i < size; ++i) hand_[i] = ram.read32(hand + 4 + i * 4);
        hand_size_ = size;
        turn_ = turn;
        life_ = life;
        previous_ = true;
        removal_.sample(ram,arena,opponent);
        return out | spells_.sample(ram) | combat_.sample(ram, arena, active == player, opponent);
    }
};

// QUEST can leave the previous result intact across consecutive battles.
// Accept a carried win/loss only during a confirmed opening turn with two
// live actors. Never treat the carried byte as the outcome of this duel.
template<class Ram>
bool duel_started(Ram& ram, unsigned result) {
    if (!result) return true;
    if (result != 1 && result != 2) return false;
    const unsigned a = ram.read32(0x8C0B24F4), b = ram.read32(0x8C0B24F8);
    if (!valid_object(a,68) || !valid_object(b,68) || a < 0x8C000400 ||
        a-0x400 != ram.read32(0x8C0B24E8) || b <= a+68 ||
        ram.read32(a+4) != 0x8C2C5D04 || ram.read32(b+4) != 0x8C2C5D08 ||
        ram.read8(a) || ram.read8(b)!=1 || !ram.read8(a+1) || !ram.read8(b+1) ||
        ram.read8(a+52) || ram.read8(b+52)) return false;
    const auto active = ram.read32(0x8C0B2504);
    const auto other = ram.read32(0x8C0B2508);
    return ((active==a && other==b) || (active==b && other==a)) &&
           ram.read8(active+2)==1 && ram.read8(other+2)==0;
}

// Sample only stable English DUEL -> QUEST transitions. A result byte alone can
// change during play. Neither death, a menu selector nor a previous save suffices.
class Observer {
    Match active_{};
    Collection before_{};
    Composition deck_{};
    std::uint64_t opposing_ = 0;
    TurnObserver turns_;
    bool armed_ = false;
    unsigned stones_ = 0;
    unsigned reward_selector_ = 0;
    unsigned reward_tick_ = 0;
    bool check_card_ = false;

    unsigned index_ = 0;

    template<class Ram>
    static Collection collection(Ram& ram) {
        Collection counts;
        for (unsigned i = 0; i < counts.size(); ++i)
            counts[i] = static_cast<std::uint8_t>(ram.read8(0x8C272E39 + i));
        return counts;
    }

public:
    template<class Ram>
    Awards sample(Ram& ram, DeckEvents* decks = nullptr) {
        const auto selector = ram.read16(0x8C273E60);
        // In particular, 0x24 is the title demo even though it uses DUEL.
        if (selector != reward_selector_) reward_selector_ = 0;
        if (selector != 0x21 && selector != 0x42 && selector != 0x43) {
            armed_ = false;
            return {};
        }
        const Match match{ram.read8(0x8C273631), ram.read8(0x8C273632)};
        const auto result = ram.read8(0x8C273A5E);
        const unsigned index = ram.read8(0x8C273633);
        if (match != active_ || index != index_) {
            armed_ = false;
            reward_selector_ = 0;
        }
        if (selector == 0x21) {
            if ((!match.training() && !match.encounter(index)) ||
                ram.read32(0x8C2811F0) != 0x8C27B4D0 ||
                ram.read32(0x8C27B600) != 0x8C2774F8) {
                armed_ = false;
            } else if (!armed_ && duel_started(ram,result)) {
                active_ = match;
                before_ = collection(ram);
                deck_ = selected_deck(ram);
                opposing_ = match.training() ? opposing_deck(ram,index) : 0;
                turns_ = {};
                stones_ = owned_stones(ram);
                index_ = index;
                armed_ = true;
            }
            if (armed_) return turns_.sample(ram);
            return {};
        }
        if (!armed_ && !reward_selector_) return {};
        if (ram.read32(0x8C27CA44) != 0x8C017D7A ||
            ram.read32(0x8C2870D4) != 0x8C273E60) {
            reward_selector_ = 0;
            return {};
        }
        const bool won = selector == 0x42 && result == 2;
        const bool first = armed_;
        armed_ = false;
        if (!won && !(selector == 0x43 && result == 1)) {
            reward_selector_ = 0;
            return {};
        }
        // Loading QUEST and crediting rewards need not happen in one frame.
        // Dialogue can last thousands of guest frames. Follow the same
        // identified result only, regardless of display rate or reading time.
        if (first) {
            reward_selector_ = selector;
            reward_tick_ = 0;
            check_card_ = true;
        }
        Awards out = first ? rewards({match, won, false}) : Awards{};
        if (first && won) out |= turns_.victory();
        if (first && won && match.training() && turns_.low_start()) out.set(HeldTheLine);
        if (first && won && decks && opposing_ && opposing_deck(ram,index) == opposing_)
            decks->opposing = opposing_;
        if (first && won && deck_.key && selected_deck(ram) == deck_) {
            if (deck_.colors >= 2) out.set(MoreThanOneColor);
            if (decks) {
                decks->victory = deck_.key;
                if (match.training() && deck_.colors == 1) decks->training = deck_.key;
            }
        }
        if (check_card_ && reward_tick_++ % 8 == 0) {
            const auto after = collection(ram);
            for (unsigned i = 0; i < after.size(); ++i) {
                if (before_[i] == 0 && after[i] > 0) {
                    out.set(RoomInTheBinder);
                    check_card_ = false;
                    break;
                }
            }
        }
        const auto bit = won ? match.stone_mask(index) : 0;
        if (bit && !(stones_ & bit) && (owned_stones(ram) & bit)) {
            out.set(AStoneAwakens);
            stones_ |= bit;
        }
        if (!check_card_ && (!bit || (stones_ & bit))) reward_selector_ = 0;
        return out;
    }
};

// After a disabled interval, require a fresh duel boundary. Otherwise turning
// trophies back on just before rewards would credit the match played while off.
class DuelEligibility {
    Observer observer_;
    bool wait_for_exit_ = false;
public:
    template<class Ram>
    Awards sample(Ram& ram, bool enabled, DeckEvents* decks = nullptr) {
        if (!enabled) {
            observer_ = {};
            wait_for_exit_ = true;
            return {};
        }
        if (wait_for_exit_) {
            const auto selector = ram.read16(0x8C273E60);
            if (selector == 0x21 || selector == 0x42 || selector == 0x43)
                return {};
            wait_for_exit_ = false;
        }
        return observer_.sample(ram, decks);
    }
};

class CampaignProgressObserver {
    Match active_{};
    unsigned previous_stones_ = 0;
    unsigned index_ = 0;
    bool playing_ = false;
    bool reward_ = false;
    bool wait_for_exit_ = false;

public:
    template<class Ram>
    Awards sample(Ram& ram, bool enabled) {
        if (!enabled) {
            playing_ = reward_ = false;
            wait_for_exit_ = true;
            return {};
        }
        const auto selector = ram.read16(0x8C273E60);
        if (selector != 0x21 && selector != 0x42) {
            playing_ = reward_ = false;
            wait_for_exit_ = false;
            return {};
        }
        if (wait_for_exit_) return {};
        const Match match{ram.read8(0x8C273631), ram.read8(0x8C273632)};
        const auto index = ram.read8(0x8C273633);
        const auto result = ram.read8(0x8C273A5E);
        if (match != active_ || index != index_) playing_ = reward_ = false;
        if (selector == 0x21) {
            reward_ = false;
            // QUEST uses a different branch for the zero-mode Training matches.
            if (!playing_ && match.encounter(index) && duel_started(ram,result) &&
                ram.read32(0x8C2811F0) == 0x8C27B4D0 && ram.read32(0x8C27B600) == 0x8C2774F8) {
                active_ = match;
                index_ = index;
                previous_stones_ = owned_stones(ram);
                playing_ = true;
            }
            return {};
        }
        if (!playing_ && !reward_) return {};
        if (ram.read32(0x8C27CA44) != 0x8C017D7A ||
            ram.read32(0x8C2870D4) != 0x8C273E60) return {};
        reward_ = result == 2;
        playing_ = false;
        if (!reward_) return {};

        Awards out;
        const auto after = owned_stones(ram);
        const auto bit = match.stone_mask(index);
        out[StonesAlongTheWay] = bit && previous_stones_ == (all_stones ^ bit) && after == all_stones;
        previous_stones_ |= after;

        // The non-Training win dispatcher returns 9 for index 2 and opens the ending.
        // The screen object is assigned only after the ending resource opens.
        if (match.area == 6 && index == 2 && ram.read16(0x8C28325A) == 0xA09B &&
            ram.read32(0x8C288CA0) == 0x8C293924) {
            const auto credits = ram.read32(0x8C293924);
            if (credits >= 0x8C000000 && credits < 0x8CFFFFE0 && !(credits & 3u)) {
                out.set(AJourneysEnd);
                reward_ = false;
            }
        }
        return out;
    }
};

inline const char* tier_name(Tier tier) {
    switch (tier) {
    case Tier::Bronze: return "Bronze";
    case Tier::Silver: return "Silver";
    case Tier::Gold: return "Gold";
    case Tier::Platinum: return "Platinum";
    }
    return "";
}
}  // namespace mtg::trophies
