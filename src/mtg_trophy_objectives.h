#pragma once
#include "mtg_trophy_rules.h"
#include <charconv>
#include <set>
#include <type_traits>

// Domain rules awaiting verified English v1.2 event producers. This header has
// no guest memory access or debug controls. Do not publish a rule by changing
// the catalog flag alone. See docs/TROPHY-VERIFICATION.md.
namespace mtg::trophies {
struct Progress {
    std::bitset<5> lessons;
    std::set<std::uint64_t> opposing_lists;
    std::set<std::uint64_t> single_color_decks;

    void merge(const Progress& other) {
        lessons |= other.lessons;
        opposing_lists.insert(other.opposing_lists.begin(), other.opposing_lists.end());
        single_color_decks.insert(other.single_color_decks.begin(), other.single_color_decks.end());
    }

    // A new fact is written once. Merging two offline copies is a union,
    // even if the same lesson, opponent or deck was seen on both PCs.
    bool save(const fs::path& root) const {
        if (root.empty()) return false;
        const auto record = [&](const char* group, auto key) {
            std::error_code ec;
            const auto path = root / "progress" / group / std::to_string(key);
            fs::create_directories(path, ec);
            return !ec && present(path);
        };
        for (unsigned i = 0; i < lessons.size(); ++i)
            if (lessons[i] && !record("lesson", i + 1)) return false;
        for (auto id : opposing_lists)
            if (!record("opposing", id)) return false;
        for (auto id : single_color_decks)
            if (!record("deck", id)) return false;
        return true;
    }

    static Progress load(const fs::path& root) {
        Progress state;
        if (root.empty()) return state;
        for (unsigned i = 0; i < state.lessons.size(); ++i)
            state.lessons[i] = present(root / "progress/lesson" / std::to_string(i + 1));
        const auto collect = [&](const char* group, auto& values) {
            std::error_code ec;
            fs::directory_iterator it(root / "progress" / group, ec);
            for (; !ec && it != fs::directory_iterator{}; it.increment(ec)) {
                if (!it->is_directory(ec) || ec) continue;
                const auto s = it->path().filename().u8string();
                const auto* begin = reinterpret_cast<const char*>(s.data());
                typename std::decay_t<decltype(values)>::value_type value{};
                const auto result = std::from_chars(begin, begin + s.size(), value);
                if (!s.empty() && s.front() != u8'0' && result.ec == std::errc{} &&
                    result.ptr == begin + s.size()) values.insert(value);
            }
        };
        collect("opposing", state.opposing_lists);
        collect("deck", state.single_color_decks);
        return state;
    }

    Awards milestones() const {
        Awards out;
        out[ADuelistsFirstDay] = lessons.any();
        out[ColorScholar] = lessons.all();
        out[ReadyForRematch] = opposing_lists.size() >= 2;
        out[ThreeWaysToWin] = single_color_decks.size() >= 3;
        return out;
    }
};

struct Deck {
    std::uint64_t identity = 0; // Stable composition ID, not an editable slot number.
    bool legal = false, edited = false;
    unsigned spell_colors = 0; // Distinct spell colors, not land types.
};

struct Objectives {
    Progress progress;
    Awards earned;

    Awards evaluate(Awards events) {
        events |= progress.milestones();
        events.reset(DreamcastPlaneswalker);
        const auto previous = earned;
        earned |= events;
        if (platinum_qualified(earned)) earned.set(DreamcastPlaneswalker);
        return earned & ~previous;
    }

    Awards lesson(unsigned number, bool reached_end) {
        if (!reached_end || number < 1 || number > progress.lessons.size()) return {};
        progress.lessons.set(number - 1);
        return evaluate({});
    }

    Awards training_win(std::uint64_t opposing, const Deck& deck) {
        if (!opposing) return {};
        progress.opposing_lists.insert(opposing);
        if (deck.legal && deck.spell_colors == 1 && deck.identity)
            progress.single_color_decks.insert(deck.identity);
        return evaluate(Awards{}.set(PracticePaysOff));
    }

    Awards starter(bool choice_committed) {
        return choice_committed ? evaluate(Awards{}.set(PickAColor)) : Awards{};
    }

    Awards deck_saved(const Deck& d, bool committed) {
        return committed && d.legal && d.edited ? evaluate(Awards{}.set(PaperAndPlans)) : Awards{};
    }

    Awards town_arrival(bool left_magic_heart, bool first_campaign_town) {
        return left_magic_heart && first_campaign_town ? evaluate(Awards{}.set(OutsideTheGates)) : Awards{};
    }

    Awards campaign(std::uint64_t previous, std::uint64_t current,
                    std::uint64_t required, bool ending_confirmed) {
        // The complete required mask must come from a verified profile.
        // Never assume the observed subset is the full game.
        Awards out;
        out[AStoneAwakens] = (current & ~previous) != 0;
        out[StonesAlongTheWay] = required && (previous & required) != required &&
                                  (current & required) == required;
        out[AJourneysEnd] = ending_confirmed;
        return evaluate(out);
    }

    // Construct once per eligible live player duel. Discard on interruption,
    // opponent change, resignation or demo. Only the owner's actions count.
    struct Duel {
        Deck deck;
        bool replayable = false;
        bool blocked = false, removed = false, flying_hit = false, low_life = false;
        bool finished = false;
        std::uint64_t opposing = 0;

        void player_turn_started(int life) {
            low_life |= life > 0 && life <= 5;
        }
        Awards play(bool land_entered, bool nonland_resolved, unsigned combat_to_opponent,
                    bool flying_source) {
            if (finished) return {};
            Awards out;
            out[ManaOnTheTable] = land_entered;
            out[TheSpellIsCast] = nonland_resolved;
            out[FirstStrikeOfTheJourney] = combat_to_opponent > 0;
            flying_hit |= flying_source && combat_to_opponent > 0;
            return out;
        }
        Awards finish(Objectives& profile, const Result& result) {
            if (finished) return {};
            finished = true;
            Awards out = rewards(result);
            if (result.won) {
                out[ADeckOfYourOwn] = deck.legal && deck.edited;
                out[MoreThanOneColor] = deck.legal && deck.spell_colors >= 2 && deck.spell_colors <= 5;
                out[OverTheirHeads] = flying_hit;
                out[TheRightReply] = removed;
                out[SafePassage] = blocked;
                out[HeldTheLine] = replayable && low_life;
                if (result.match.training()) {
                    const auto training = profile.training_win(opposing, deck);
                    return training | profile.evaluate(out);
                }
            }
            return profile.evaluate(out);
        }
    };
};
} // namespace mtg::trophies
