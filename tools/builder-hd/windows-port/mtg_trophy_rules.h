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

inline fs::path receipts(const fs::path& settings) {
    return settings.empty() ? fs::path{} : settings.parent_path() / "Local trophies" / "v1";
}

inline bool present(const fs::path& path) {
    std::error_code ec;
    return fs::is_directory(path, ec);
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
