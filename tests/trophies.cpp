// Separate test program. Never linked into the game or Builder.
#include "mtg_trophy_rules.h"
#include <fstream>
#include <future>
#include <iostream>
#include <stdexcept>
#include <vector>

using namespace mtg::trophies;
#define CHECK(cond) do { if (!(cond)) throw std::runtime_error(#cond); } while (false)

struct Memory {
    std::vector<unsigned char> data = std::vector<unsigned char>(0x1000000);
    unsigned read8(unsigned a) const { return data.at(a - 0x8C000000); }
    unsigned read16(unsigned a) const { return read8(a) | read8(a+1) << 8; }
    unsigned read32(unsigned a) const { return read16(a) | read16(a+2) << 16; }
    void put(unsigned address, unsigned value, unsigned bytes = 1) {
        for (unsigned i = 0; i < bytes; ++i)
            data.at(address - 0x8C000000 + i) = static_cast<unsigned char>(value >> (8*i));
    }
    void load(const char* path) {
        CHECK(fs::file_size(path) == data.size());
        CHECK(std::ifstream(path, std::ios::binary).read(reinterpret_cast<char*>(data.data()), data.size()));
    }
    void live(unsigned area = 0, unsigned opponent = 18) {
        put(0x8C273E60, 0x21, 2);
        put(0x8C273631, area);
        put(0x8C273632, opponent);
        put(0x8C273A5E, 0);
        put(0x8C2811F0, 0x8C27B4D0, 4);
        put(0x8C27B600, 0x8C2774F8, 4);
        put(0x8C27CA44, 0, 4);
    }
    void end(unsigned selector, unsigned result) {
        put(0x8C273E60, selector, 2);
        put(0x8C273A5E, result);
        put(0x8C27CA44, 0x8C017D7A, 4);
        put(0x8C2870D4, 0x8C273E60, 4);
    }
};

Awards mask(std::initializer_list<Id> ids) {
    Awards a;
    for (auto id : ids) a.set(id);
    return a;
}

int main(int argc, char** argv) {
    CHECK(argc == 2 || argc == 7);
    // Refuse existing paths, including ordinary profiles.
    const fs::path sandbox = argv[1];
    CHECK(fs::create_directory(sandbox));
    const auto root = receipts(sandbox / "settings.ini");
    Memory m;
    Observer o;
    const auto practice = mask({PracticePaysOff});
    const auto campaign = mask({ATrialAnswered, TheHarkoonTrial});
    const auto card = mask({RoomInTheBinder});
    const auto stone = mask({AStoneAwakens});
    const auto tutorials = mask({ADuelistsFirstDay,ColorScholar});
    const auto stones = mask({StonesAlongTheWay});
    CHECK(publishable(~Awards{}) == (practice | campaign | card | stone | tutorials | stones | mask({PickAColor})));
    {
        DuelEligibility eligibility;
        m.live(4,13);
        CHECK(eligibility.sample(m, true).none());
        CHECK(eligibility.sample(m, false).none());
        m.put(0x8C2735E3,128,2);
        m.put(0x8C272E39,1);
        m.end(0x42,2);
        CHECK(eligibility.sample(m, false).none());
        CHECK(eligibility.sample(m, true).none());
        m.live(4,13);
        CHECK(eligibility.sample(m, true).none());
        m.end(0x42,2);
        CHECK(eligibility.sample(m, true).none());
        m.end(0x41,0);
        CHECK(eligibility.sample(m, true).none());
        m.live(4,13);
        m.put(0x8C2735E3,0,2);
        m.put(0x8C272E39,0);
        CHECK(eligibility.sample(m, true).none());
        m.put(0x8C2735E3,128,2);
        m.put(0x8C272E39,1);
        m.end(0x42,2);
        CHECK(eligibility.sample(m, true) == (campaign | stone | card));
        m.end(0x24,0);
        CHECK(eligibility.sample(m, true).none());
        m.put(0x8C2735E3,0,2);
        m.put(0x8C272E39,0);
    }
    CHECK(read(root).none());
    CHECK(commit({}, practice).saved.none());
    {
        TutorialObserver tutorial;
        constexpr unsigned caller = 0x8C28A11C;
        constexpr unsigned player = 0x8C1B7024;
        const auto load_movie = [&](unsigned lesson, unsigned status) {
            m.put(0x8C273E60,0x47,2);
            m.put(0x8C28A0FC,0x8C018AC8,4);
            m.put(0x8C1A56D4,1);
            m.put(0x8C1A56D8,player,4);
            m.put(player,0x8C0A4F14,4);
            m.put(player+8,status,4);
            m.put(0x8C292050,lesson,4);
        };
        const auto lessons_root = receipts(sandbox / "lessons/settings.ini");
        load_movie(0,3);
        CHECK(tutorial.poll(m,caller,true).none());
        tutorial.reset();
        load_movie(0,2);
        CHECK(tutorial.poll(m,caller+2,true).none());
        load_movie(0,3);
        CHECK(tutorial.poll(m,caller,true).none());
        tutorial.reset();
        for (unsigned stopped : {0u,4u,5u}) {
            load_movie(0,2);
            CHECK(tutorial.poll(m,caller,true).none());
            load_movie(0,stopped);
            CHECK(tutorial.poll(m,caller,true).none());
            tutorial.reset();
        }
        load_movie(0,2);
        CHECK(tutorial.poll(m,caller,false).none());
        load_movie(0,3);
        CHECK(tutorial.poll(m,caller,true).none());
        for (unsigned lesson = 0; lesson < Lessons{}.size(); ++lesson) {
            tutorial.reset();
            load_movie(lesson,2);
            CHECK(tutorial.poll(m,caller,true).none());
            load_movie(lesson,3);
            const auto seen = tutorial.poll(m,caller,true);
            CHECK(seen == Lessons{}.set(lesson));
            CHECK(tutorial.poll(m,caller,true).none());
            const auto result = commit_progress(lessons_root, {}, seen);
            CHECK(result.lessons.count() == lesson + 1);
            CHECK(result.created[ADuelistsFirstDay] == (lesson == 0));
            CHECK(result.created[ColorScholar] == (lesson == 4));
            CHECK(commit_progress(lessons_root, {}, seen).created.none());
        }
        CHECK(read_lessons(lessons_root).all());
        CHECK(read(lessons_root) == mask({ADuelistsFirstDay,ColorScholar}));
        m.put(0x8C1A56D4,0);
    }
    {
        const auto platinum_root = receipts(sandbox / "platinum/settings.ini");
        auto base = ~mask({DreamcastPlaneswalker,ADuelistsFirstDay});
        CHECK(commit(platinum_root,base).saved == base);
        CHECK(commit_platinum(platinum_root).created.none());
        CHECK(commit(platinum_root,mask({ADuelistsFirstDay})).saved[ADuelistsFirstDay]);
        CHECK(commit_platinum(platinum_root).created == mask({DreamcastPlaneswalker}));
        CHECK(commit_platinum(platinum_root).created.none());
        CHECK(read(platinum_root).all());
    }
    {
        StarterObserver starter;
        m.put(0x8C273E60,0x40,2);
        m.put(0x8C2870D4,0x8C273E60,4);
        m.put(0x8C286852,0xB053,2);
        m.put(0x8C272FCE,0,2);
        starter.picker(m,true);
        CHECK(starter.sample(m,true).none()); // Entering the picker or Info.
        m.put(0x8C272E35,1);
        m.put(0x8C272FCE,2,2);
        m.put(0x8C272FD2,20);
        m.put(0x8C272FD6,19);
        CHECK(starter.sample(m,true).none()); // Incomplete initialization.
        m.put(0x8C272FD6,20);
        CHECK(starter.sample(m,true) == mask({PickAColor}));
        CHECK(starter.sample(m,true).none()); // Same completed deck.
        starter.picker(m,true);
        CHECK(starter.sample(m,true).none()); // Existing deck from a load.
        m.put(0x8C272FCE,0,2);
        starter.picker(m,true);
        CHECK(starter.sample(m,false).none());
        m.put(0x8C272FCE,2,2);
        CHECK(starter.sample(m,true).none()); // Confirmation while disabled.
    }
    {
        CampaignProgressObserver observer;
        const auto set_stones = [&](unsigned mask) {
            m.put(0x8C2735E2,(mask & 15) << 4 | 15);
            m.put(0x8C2735E3,(mask >> 4) & 255);
            m.put(0x8C2735E4,(mask >> 12) | 0xF8);
        };
        const auto complete = all_stones;
        const auto one_missing = complete ^ 1;
        set_stones(one_missing);
        CHECK(owned_stones(m) == one_missing); // Boss and other flags are outside the mask.
        m.live(1,9);
        m.put(0x8C273633,9);
        CHECK(observer.sample(m,true).none());
        m.end(0x42,2);
        CHECK(observer.sample(m,true).none()); // 14 of 15.
        set_stones(complete);
        CHECK(observer.sample(m,true) == stones);
        CHECK(observer.sample(m,true).none());
        m.end(0x41,0);
        CHECK(observer.sample(m,true).none()); // Load or already complete.
        m.live(1,9);
        CHECK(observer.sample(m,true).none());
        set_stones(one_missing);
        m.end(0x42,2);
        CHECK(observer.sample(m,true).none());
        set_stones(complete);
        CHECK(observer.sample(m,true).none()); // Clearing and restoring does not duplicate.
        m.end(0x24,2);
        CHECK(observer.sample(m,true).none()); // Demo.
        set_stones(one_missing);
        m.live(1,9);
        CHECK(observer.sample(m,true).none());
        m.end(0x43,1);
        set_stones(complete);
        CHECK(observer.sample(m,true).none()); // Loss.
        set_stones(one_missing);
        m.live(1,9);
        CHECK(observer.sample(m,true).none());
        CHECK(observer.sample(m,false).none());
        m.end(0x42,2);
        set_stones(complete);
        CHECK(observer.sample(m,true).none()); // Disabled win.

        // Ending probe stays out of the player catalog pending a Tower result trace.
        m.end(0x41,0);
        CHECK(observer.sample(m,true).none());
        m.live(1,9);
        m.put(0x8C273633,2);
        CHECK(observer.sample(m,true).none());
        m.end(0x42,2);
        m.put(0x8C28325A,0xA09B,2);
        m.put(0x8C288CA0,0x8C293924,4);
        CHECK(observer.sample(m,true).none()); // win by itself
        m.put(0x8C293924,0x8C280000,4);
        CHECK(observer.sample(m,true) == mask({AJourneysEnd}));
        CHECK(publishable(mask({AJourneysEnd})).none());
        CHECK(observer.sample(m,true).none());
        set_stones(0);
    }
    m.end(0x42, 2);
    CHECK(o.sample(m).none());
    for (unsigned result : {0u, 1u, 3u, 6u, 10u, 255u}) {
        m.live();
        CHECK(o.sample(m).none());
        m.end(0x42, result);
        CHECK(o.sample(m).none());
        m.end(0x42, 2);
        CHECK(o.sample(m).none());
    }
    for (unsigned interrupt : {0x24, 0x40, 0x44, 0x12}) {
        m.live();
        CHECK(o.sample(m).none());
        m.end(interrupt, 2);
        CHECK(o.sample(m).none());
        m.end(0x42, 2);
        CHECK(o.sample(m).none());
    }
    for (unsigned field : {0x8C2811F0, 0x8C27B600, 0x8C273631, 0x8C273632}) {
        m.live();
        m.put(field, 0xff);
        CHECK(o.sample(m).none());
        m.live();
        m.end(0x42, 2);
        CHECK(o.sample(m).none());
    }
    for (unsigned field : {0x8C273631, 0x8C273632, 0x8C27CA44, 0x8C2870D4}) {
        m.live(4, 13);
        CHECK(o.sample(m).none());
        m.end(0x42, 2);
        m.put(field, 0xff);
        CHECK(o.sample(m).none());
        m.end(0x44, 3);
        CHECK(o.sample(m).none());
    }
    m.live(4, 12);
    CHECK(o.sample(m).none());
    m.end(0x42, 2);
    CHECK(o.sample(m) == mask({ATrialAnswered}));
    m.live(4, 13);
    CHECK(o.sample(m).none());
    m.end(0x43, 1);
    CHECK(o.sample(m).none());
    m.live(4, 13);
    CHECK(o.sample(m).none());
    m.end(0x42, 2);
    const auto won = o.sample(m);
    CHECK(won == campaign && o.sample(m).none());
    CHECK(commit(root, won).created == campaign);
    CHECK(commit(root, won).created.none());
    // The runtime calls each guest vblank even if several elapse per presentation.
    for (unsigned speed : {1, 2, 3, 4}) {
        m.live();
        m.put(0x8C272E39, 0);
        m.put(0x8C272E39 + 353, 1);
        Awards out;
        unsigned events = 0;
        for (unsigned display = 0; display < 8; ++display) {
            for (unsigned tick = 0; tick < speed; ++tick) {
                switch (display*speed + tick) {
                case 1: m.put(0x8C273A5E, 2); break;
                case 2: m.put(0x8C273A5E, 0); break;
                case 3: m.put(0x8C273E60, 0x42); break;
                case 4: m.end(0x42, 2); m.put(0x8C272E39, 1); break;
                }
                auto emitted = o.sample(m);
                if (emitted.any()) ++events;
                out |= emitted;
            }
        }
        CHECK(events == 1 && out == (practice | card));
        CHECK(commit(root, out).created == (speed == 1 ? out : Awards{}));
    }
    m.live();
    CHECK(o.sample(m).none());
    m.put(0x8C272E39 + 353, 2);
    m.put(0x8C272E39 + 354, 1);
    m.end(0x43, 1);
    CHECK(o.sample(m).none());
    m.live();
    m.put(0x8C272E39 + 353, 0);
    CHECK(o.sample(m).none());
    m.put(0x8C272E39 + 353, 1);
    m.end(0x43, 1);
    CHECK(o.sample(m) == card);
    CHECK(read(receipts(sandbox / "settings.ini")) == (campaign | card | practice));
    const auto other = receipts(sandbox / "separate/settings.ini");
    CHECK(read(other).none());
    fs::create_directories(other / "practice-pays-off");
    std::ofstream(other / "room-in-the-binder") << "bad";
    CHECK(read(other) == practice);
    CHECK(commit(other, practice | card).created.none());
    CHECK(fs::is_regular_file(other / "room-in-the-binder"));
    auto writer = std::async(std::launch::async, commit, other, campaign);
    const auto a = commit(other, campaign);
    const auto b = writer.get();
    CHECK((a.created ^ b.created) == campaign);
    CHECK(read(other) == (practice | campaign));
    for (auto match : {Match{4,13}, Match{4,14}, Match{5,16}, Match{5,17}, Match{2,7}, Match{2,8}}) {
        const auto bits = match.stone_mask();
        m.live(match.area, match.opponent);
        m.put(0x8C2735E3,0,2);
        CHECK(o.sample(m).none());
        m.end(0x42,2);
        CHECK(!o.sample(m)[AStoneAwakens]);
        m.put(0x8C2735E3,bits,2);
        const auto received = o.sample(m);
        CHECK(received == stone && o.sample(m).none());
        CHECK(commit(root, received).saved == stone && commit(root,received).created.none());
        m.live(match.area,match.opponent);
        CHECK(o.sample(m).none());
        m.end(0x42,2);
        CHECK(!o.sample(m)[AStoneAwakens]);
    }
    CHECK(read(root) == (practice | campaign | card | stone));
    // Delayed credit, wrong stone, an existing card increasing, then a new one.
    m.live(4,14);
    m.put(0x8C2735E3,0,2);
    m.put(0x8C272E39,1);
    m.put(0x8C272E39+3,0);
    CHECK(o.sample(m).none());
    m.end(0x42,2);
    m.put(0x8C2735E3,0x80,2);
    m.put(0x8C272E39,2);
    CHECK(o.sample(m) == mask({ATrialAnswered}));
    m.put(0x8C272E39+3,1);
    for (unsigned tick = 1; tick < 8; ++tick) CHECK(o.sample(m).none());
    CHECK(o.sample(m) == card);
    for (unsigned tick = 9; tick < 240; ++tick) CHECK(o.sample(m).none());
    m.put(0x8C2735E3,0x180,2);
    CHECK(o.sample(m).none());
    m.live(4,13);
    m.put(0x8C2735E3,0,2);
    CHECK(o.sample(m).none());
    m.end(0x43,1);
    m.put(0x8C2735E3,128,2);
    CHECK(o.sample(m).none());
    m.end(0x24,0);
    CHECK(o.sample(m).none());
    m.end(0x42,2);
    CHECK(o.sample(m).none());
    std::cout << "PASS five reward rules, negative transitions, speed batches, profile isolation and race\n";
    if (argc == 7) {
        for (int i = 2; i < argc; ++i) {
            m.load(argv[i]);
            auto expected = i == 3 ? practice | card : i == 5 ? card : Awards{};
            CHECK(o.sample(m) == expected);
            CHECK(o.sample(m).none());
        }
        std::cout << "PASS captured Training win, loss and attract demo\n";
    }
}
