#pragma once

#include "mtg_trophy_catalog.h"
#include <bitset>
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

inline Written commit_progress(const fs::path& root, Awards requested, Lessons watched) {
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

struct Match {
    unsigned area = 0, opponent = 0;
    bool operator==(const Match&) const = default;
    bool training() const { return area == 0 && opponent == 0x12; }
    bool harkoon() const { return area == 4 && opponent == 0x0d; }
    bool campaign() const {
        // Observed English campaign pairs only. Zero is also used outside a duel.
        return (area == 4 && opponent >= 0x0c && opponent <= 0x0e) ||
               (area == 5 && opponent >= 0x0f && opponent <= 0x11) ||
               (area == 2 && opponent >= 6 && opponent <= 8);
    }
    unsigned stone_mask() const {
        // VMS offsets A43..A44, verified separately against each saved map.
        // Boss wins did not add another stone. Do not extrapolate to other towns.
        if (area == 4 && opponent == 13) return 0x0080;
        if (area == 4 && opponent == 14) return 0x0100;
        if (area == 5 && opponent == 16) return 0x0200;
        if (area == 5 && opponent == 17) return 0x0400;
        if (area == 2 && opponent == 7) return 0x0008;
        if (area == 2 && opponent == 8) return 0x0010;
        return 0;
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

// Sample only stable English DUEL -> QUEST transitions. A result byte alone can
// change during play. Neither death, a menu selector nor a previous save suffices.
class Observer {
    Match active_{};
    Collection before_{};
    bool armed_ = false;
    unsigned stones_ = 0;
    unsigned reward_selector_ = 0;
    unsigned remaining_ = 0;
    bool check_card_ = false;

    template<class Ram>
    static unsigned stones(Ram& ram) {
        return ram.read8(0x8C2735E3) | (static_cast<unsigned>(ram.read8(0x8C2735E4)) << 8);
    }

    template<class Ram>
    static Collection collection(Ram& ram) {
        Collection counts;
        for (unsigned i = 0; i < counts.size(); ++i)
            counts[i] = static_cast<std::uint8_t>(ram.read8(0x8C272E39 + i));
        return counts;
    }

public:
    template<class Ram>
    Awards sample(Ram& ram) {
        const auto selector = ram.read16(0x8C273E60);
        // In particular, 0x24 is the title demo even though it uses DUEL.
        if (selector != reward_selector_) remaining_ = 0;
        if (selector != 0x21 && selector != 0x42 && selector != 0x43) {
            armed_ = false;
            return {};
        }
        const Match match{ram.read8(0x8C273631), ram.read8(0x8C273632)};
        const auto result = ram.read8(0x8C273A5E);
        if (match != active_) {
            armed_ = false;
            remaining_ = 0;
        }
        if (selector == 0x21) {
            if ((!match.training() && !match.campaign()) ||
                ram.read32(0x8C2811F0) != 0x8C27B4D0 ||
                ram.read32(0x8C27B600) != 0x8C2774F8) {
                armed_ = false;
            } else if (!armed_ && result == 0) {
                active_ = match;
                before_ = collection(ram);
                stones_ = stones(ram);
                armed_ = true;
            }
            return {};
        }
        if (!armed_ && !remaining_) return {};
        if (ram.read32(0x8C27CA44) != 0x8C017D7A ||
            ram.read32(0x8C2870D4) != 0x8C273E60) {
            remaining_ = 0;
            return {};
        }
        const bool won = selector == 0x42 && result == 2;
        const bool first = armed_;
        armed_ = false;
        if (!won && !(selector == 0x43 && result == 1)) {
            remaining_ = 0;
            return {};
        }
        // Loading QUEST and crediting rewards need not happen in one frame.
        // Recheck only this same result, for at most four guest seconds.
        if (first) {
            reward_selector_ = selector;
            remaining_ = 240;
            check_card_ = true;
        }
        Awards out = first ? rewards({match, won, false}) : Awards{};
        if (check_card_ && remaining_ % 8 == 0) {
            const auto after = collection(ram);
            for (unsigned i = 0; i < after.size(); ++i) {
                if (before_[i] == 0 && after[i] > 0) {
                    out.set(RoomInTheBinder);
                    check_card_ = false;
                    break;
                }
            }
        }
        const auto bit = won ? match.stone_mask() : 0;
        if (bit && !(stones_ & bit) && (stones(ram) & bit)) {
            out.set(AStoneAwakens);
            stones_ |= bit;
        }
        --remaining_;
        if (!check_card_ && (!bit || (stones_ & bit))) remaining_ = 0;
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
    Awards sample(Ram& ram, bool enabled) {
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
        return observer_.sample(ram);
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
            if (!playing_ && match.area != 0 && match.opponent < 34 && index < 23 && result == 0 &&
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
        out[StonesAlongTheWay] = previous_stones_ != all_stones && after == all_stones;
        previous_stones_ |= after;

        // The non-Training win dispatcher returns 9 for index 2 and opens the ending.
        // The screen object is assigned only after the ending resource opens.
        if (index == 2 && ram.read16(0x8C28325A) == 0xA09B &&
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
