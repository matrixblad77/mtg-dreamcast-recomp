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
        const unsigned stages[] = {0,1,2,3,5,6,7,9,10,11,13,14,15,17,18,19,21,22};
        put(0x8C273633,opponent < 18 ? stages[opponent] : 26);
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
    if (argc == 7 && std::string(argv[2]) == "--harkoon") {
        // The lab controlled duel termination. QUEST performed the actual
        // result and both rewards. Repeat snapshots across the measured gaps.
        Memory game;
        DuelEligibility duel, interrupted, late;
        CampaignProgressObserver campaign;
        for (int i = 3; i <= 6; ++i) {
            game.load(argv[i]);
            CHECK(game.read8(0x8C273631) == 4 && game.read8(0x8C273632) == 13 &&
                  game.read8(0x8C273633) == 17);
            CHECK(owned_stones(game) == (i < 5 ? 0u : 0x800u));
            const int samples = i == 4 ? 2 : i == 5 ? 339 : 16;
            for (int tick = 0; tick < samples; ++tick) {
                Awards expected;
                if (i == 4 && tick == 0) expected = mask({ATrialAnswered, TheHarkoonTrial});
                if (i == 5 && tick == 0) expected.set(AStoneAwakens);
                // Collection scans run every eight samples. Cards arrived
                // 341 frames after settlement, so the next scan is at 344.
                if (i == 6 && tick == 3) expected.set(RoomInTheBinder);
                CHECK(duel.sample(game,true) == expected);
                CHECK(campaign.sample(game,true).none());
                CHECK(interrupted.sample(game,i != 4).none());
                if (i > 3) CHECK(late.sample(game,true).none());
            }
        }
        std::cout << "PASS captured Harkoon result, delayed stone and card, disabled and late entry\n";
        return 0;
    }
    if (argc == 10 && (std::string(argv[2]) == "--training-series" ||
                       std::string(argv[2]) == "--check-series")) {
        const fs::path path = argv[1];
        const bool restart = std::string(argv[2]) == "--check-series";
        const auto damage = mask({FirstStrikeOfTheJourney});
        const auto win = mask({PracticePaysOff, RoomInTheBinder, OverTheirHeads, SafePassage});
        const auto verify = [&] {
            CHECK(read(path) == (damage | win));
            CHECK(training_decks(path) == 1 && opposing_decks(path) == 1);
        };
        if (restart) verify();
        else CHECK(fs::create_directory(path));
        Memory game;
        DuelEligibility duel, interrupted;
        for (int i = 3; i <= 9; ++i) {
            game.load(argv[i]);
            // A provisional win in DUEL must not settle the match before QUEST.
            if (i == 5) CHECK(game.read16(0x8C273E60) == 0x21 && game.read8(0x8C273A5E) == 2);
            DeckEvents decks, blocked;
            CHECK(interrupted.sample(game, i != 4, &blocked).none() && !blocked.any());
            const auto awards = duel.sample(game, true, &decks);
            CHECK(awards == (i == 7 ? damage : i == 8 ? win : Awards{}));
            if (i == 8) CHECK(decks.training && decks.training == decks.victory && decks.opposing);
            else CHECK(!decks.any());
            if (!restart && i == 8) CHECK(read(path) == damage);
            if (awards.any()) {
                if (restart) {
                    // Keep the restart check read-only, even with a user-supplied path.
                    CHECK((awards & ~read(path)).none());
                    CHECK(present(path / "progress/deck" / std::to_string(decks.training)) || !decks.training);
                    CHECK(present(path / "progress/opposing" / std::to_string(decks.opposing)) || !decks.opposing);
                } else {
                    CHECK(commit_progress(path, awards, {}, decks).created == awards);
                    CHECK(commit_progress(path, awards, {}, decks).created.none());
                }
            }
        }
        verify();
        std::cout << (restart ? "PASS Training replay after restart, same awards and both deck keys\n"
                             : "PASS one Training duel, five awards, disabled interval and duplicate writes\n");
        return 0;
    }
    if (argc == 6 && std::string(argv[2]) == "--damage-timing") {
        Memory game;
        for (int repeats : {1, 4, 30}) {
            DuelEligibility duel;
            game.load(argv[3]);
            const auto life = game.read8(game.read32(0x8C0B24F8)+1);
            CHECK(game.read32(0x8C0B252C) && duel.sample(game,true).none());
            game.load(argv[4]);
            CHECK(game.read32(0x8C0B252C) && game.read8(game.read32(0x8C0B24F8)+1) < life);
            for (int i=0; i<repeats; ++i) CHECK(duel.sample(game,true).none());
            game.load(argv[5]);
            CHECK(!game.read32(0x8C0B252C));
            CHECK(duel.sample(game,true) == mask({FirstStrikeOfTheJourney}));
            CHECK(duel.sample(game,true).none());
        }
        std::cout << "PASS captured damage applied before queue clearance with 1, 4 and 30 repeats\n";
        return 0;
    }
    if (argc == 3 && std::string(argv[2]) == "--check-block") {
        CHECK(read(fs::path(argv[1]))[SafePassage]);
        std::cout << "PASS Safe Passage persisted across processes\n";
        return 0;
    }
    if (argc == 7 && std::string(argv[2]) == "--block") {
        const fs::path path = argv[1];
        CHECK(fs::create_directory(path));
        Memory game;
        enum Scenario { OpponentOnly, DisabledDuringBlock, PlayerBlock };
        for (auto scenario : {OpponentOnly, DisabledDuringBlock, PlayerBlock}) {
            DuelEligibility duel;
            CHECK(!read(path)[SafePassage]);
            for (int i = 3; i <= 5; ++i) {
                if (i == 5 && scenario == OpponentOnly) continue;
                game.load(argv[i]);
                if (i != 3) {
                    // The active side attacks. Only the second pair is our block.
                    CHECK(game.read32(0x8C0B2504) == game.read32(i == 4 ? 0x8C0B24F4 : 0x8C0B24F8));
                    CHECK(game.read16(game.read32(0x8C0B2518) + 2) > 0);
                }
                CHECK(duel.sample(game, i != 5 || scenario != DisabledDuringBlock).none());
                CHECK(duel.sample(game, true).none());
            }
            game.load(argv[6]);
            const auto awards = duel.sample(game, true);
            CHECK(awards[PracticePaysOff] == (scenario != DisabledDuringBlock));
            CHECK(awards[SafePassage] == (scenario == PlayerBlock));
            CHECK(duel.sample(game, true).none());
            CHECK(commit_progress(path, awards, {}).created[SafePassage] == (scenario == PlayerBlock));
            CHECK(commit_progress(path, awards, {}).created.none());
        }
        std::cout << "PASS captured Training blocks, opposing side, disabled interval and settled win\n";
        return 0;
    }
    if (argc == 8 && std::string(argv[2]) == "--tower") {
        const fs::path path = argv[1];
        CHECK(fs::create_directory(path));
        Memory game;
        for (bool enabled : {false,true}) {
            CampaignProgressObserver campaign;
            DuelEligibility duel;
            for (unsigned i=0; i<5; ++i) {
                game.load(argv[3+i]);
                const auto index = i<2 ? 0u : 2u;
                CHECK(game.read8(0x8C273631)==6 && game.read8(0x8C273632)==index &&
                      game.read8(0x8C273633)==index);
                auto results = duel.sample(game,enabled);
                CHECK(results[ATrialAnswered] == (enabled && i%2==1));
                CHECK(!results[AStoneAwakens]);
                auto ending = campaign.sample(game,enabled);
                CHECK(ending[AJourneysEnd] == (enabled && i==4));
                CHECK(campaign.sample(game,enabled).none());
                const auto write = commit_progress(path,ending | results,{});
                CHECK(write.created[AJourneysEnd] == (enabled && i==4));
                CHECK(commit_progress(path,ending | results,{}).created.none());
            }
        }
        CHECK(read(path)[AJourneysEnd]);
        std::cout << "PASS controlled Tower terminal states, first and last results and ending\n";
        return 0;
    }
    if (argc == 6 && std::string(argv[2]) == "--removal") {
        const fs::path path = argv[1];
        CHECK(fs::create_directory(path));
        Memory game;
        for (int mode=0; mode<9; ++mode) {
            DuelEligibility guard;
            for (int i=3; i<=5; ++i) {
                game.load(argv[i]);
                const unsigned enemy = game.read32(0x8C0B24F8);
                const unsigned slot = game.read32(0x8C0B24E8)+24;
                const unsigned creature = game.read32(slot);
                const unsigned grave = game.read32(enemy+12);
                if (i<5) {
                    CHECK(creature && game.read32(creature+8)==0x9C00B6 && !game.read16(grave+2));
                    if (mode==4) game.put(creature+36,0x80,4);
                    if (mode==5) game.put(creature+16,0);
                } else {
                    CHECK(!creature && game.read16(grave+2)==1 && game.read32(grave+4)==0x9C00B6);
                    if (mode==6) game.put(grave+4,0x9D00B6,4);
                }
                if (mode==2) game.put(0x8C273E60,0x24,2);
                if (mode==7 && i==4) game.put(0x8C2D6E08,0,2);
                if (mode==8 && i>=4) game.put(game.read32(0x8C0B2510)+24,1);
                const auto current = guard.sample(game,mode!=3);
                CHECK(!current[TheRightReply]);
                if (!mode) CHECK(current[TheSpellIsCast]==(i==5));
            }
            game.end(mode==1 ? 0x43 : 0x42,mode==1 ? 1 : 2);
            const auto win = guard.sample(game,true);
            CHECK(win[TheRightReply]==(mode==0));
            CHECK(guard.sample(game,true).none());
            CHECK(commit_progress(path,win,{}).created[TheRightReply]==(mode==0));
            CHECK(commit_progress(path,win,{}).created.none());
        }
        std::cout << "PASS actual spell removal and graveyard transfer with controlled win and loss\n";
        return 0;
    }
    if (argc == 7 && std::string(argv[2]) == "--consecutive") {
        Memory game;
        DuelEligibility guard;
        for (int i=3; i<=6; ++i) {
            game.load(argv[i]);
            if (i==5) CHECK(game.read8(0x8C273A5E)==2);
            CHECK(guard.sample(game,true)[ATrialAnswered] == (i==4 || i==6));
            CHECK(guard.sample(game,true).none());
        }
        std::cout << "PASS consecutive battles with prior result carried into opening turn\n";
        return 0;
    }
    if (argc == 6 && std::string(argv[2]) == "--third-deck") {
        // Resume from two wins recorded by the previous process. Never write
        // to its profile or to an existing directory supplied by a caller.
        const fs::path fresh = argv[1];
        CHECK(fs::create_directory(fresh));
        const auto before = receipts(fresh.parent_path() / "trophies/routes/settings.ini");
        const auto after = receipts(fresh / "settings.ini");
        fs::create_directories(after);
        fs::copy(before,after,fs::copy_options::recursive);
        CHECK(opposing_decks(after) == 1 && !read(after)[ReadyForRematch]);
        CHECK(training_decks(after) == 2 && !read(after)[ThreeWaysToWin]);
        Memory game;
        for (int i : {3,4,4}) {
            game.load(argv[i]);
            DuelEligibility guard;
            DeckEvents events;
            CHECK(guard.sample(game,true,&events).none());
            game.end(0x42,2);
            const auto win = guard.sample(game,true,&events);
            CHECK(win[PracticePaysOff] && events.training);
            const bool third = i == 4 && !read(after)[ThreeWaysToWin];
            const auto created = commit_progress(after,win,{},events).created;
            CHECK(created == (third ? mask({ThreeWaysToWin}) : Awards{}));
            CHECK(training_decks(after) == (i==3 ? 2u : 3u));
        }
        CHECK(read(after)[ThreeWaysToWin] && training_decks(before)==2);
        CHECK(opposing_decks(after)==1);
        // Replace only the descriptor and index with other lists from the
        // game's table, leaving the same trainer and player deck in place.
        for (unsigned mode=0; mode<8; ++mode) {
            game.load(argv[5]); // full DUEL snapshot includes the opposing deck table
            DuelEligibility guard;
            DeckEvents events;
            const unsigned index = mode==0 ? 2 : 27;
            const auto list = game.read32(0x8C26AB94+4*index);
            game.put(0x8C273633,index);
            if (mode!=1) game.put(0x8C271BDC,list,4);
            if (mode==2) game.put(0x8C273E60,0x24,2);
            CHECK(guard.sample(game,mode!=3,&events).none());
            if (mode==4) game.put(0x8C271BDC,0,4);
            game.end(mode==5 ? 0x43 : 0x42,mode==5 ? 1 : 2);
            const auto win = guard.sample(game,true,&events);
            CHECK(bool(events.opposing)==(mode>=6));
            const auto created = commit_progress(after,win,{},events).created;
            CHECK(created[ReadyForRematch]==(mode==6));
            CHECK(opposing_decks(after)==(mode>=6 ? 2u : 1u));
            CHECK(!read(before)[ReadyForRematch]);
        }
        std::cout << "PASS restarted opposing Training progress, same trainer, changed deck, loss and repeats\n";
        std::cout << "PASS restarted with White and Blue, rejected Blue repeat, accepted Red once\n";
        return 0;
    }
    if (argc == 3 && std::string(argv[2]) == "--check-restart") {
        // Read-only, separate process after the previous test executable exits.
        const auto profile = receipts(fs::path(argv[1]) / "decks/settings.ini");
        CHECK(training_decks(profile) == 3);
        const auto rematch = receipts(fs::path(argv[1]) / "rematch/settings.ini");
        CHECK(opposing_decks(rematch) == 2 && read(rematch)[ReadyForRematch]);
        CHECK(read(receipts(fs::path(argv[1]) / "reply/settings.ini"))[TheRightReply]);
        CHECK(read(receipts(fs::path(argv[1]) / "platinum/settings.ini")).all());
        const auto lessons = receipts(fs::path(argv[1]) / "lessons/settings.ini");
        CHECK(read_lessons(lessons).all());
        CHECK(read(lessons) == mask({ADuelistsFirstDay, ColorScholar}));
        CHECK(read(profile) == mask({PracticePaysOff, ATrialAnswered, PaperAndPlans, ADeckOfYourOwn,
                                     ThreeWaysToWin, MoreThanOneColor, OutsideTheGates}));
        std::cout << "PASS independent restart with saved deck and travel progress\n";
        return 0;
    }
    CHECK(argc == 2 || argc == 7 || argc == 12 || argc == 17 || argc == 19 || argc == 23);
    // Refuse existing paths, including ordinary profiles.
    const fs::path sandbox = argv[1];
    CHECK(fs::create_directory(sandbox));
    const auto root = receipts(sandbox / "settings.ini");
    Memory m;
    Observer o;
    const auto profile = receipts(sandbox / "decks/settings.ini");
    {
        Memory game;
        const auto map = [] { return true; };
        const auto closed = [] { return false; };
        TownObserver travel;
        game.end(0x41, 0);
        game.put(0x8C28472C,0x8C2937A8,4);
        game.put(0x8C2937A8,4,2);
        game.put(0x8C273631,4);
        CHECK(travel.sample(game,true,map).none()); // load already in town
        // Changing the highlighted destination leaves the player in Magic
        // Heart. Only the final accepted area can count, even after a demo.
        for (unsigned destination=1; destination<=5; ++destination) {
            TownObserver trip;
            game.put(0x8C273631,0);
            game.put(0x8C2937A8,destination,2);
            CHECK(trip.sample(game,true,map).none());
            game.end(0x24,0);
            CHECK(trip.sample(game,true,map).none());
            game.end(0x41,0);
            game.put(0x8C273631,destination);
            CHECK(trip.sample(game,true,closed).none());
            game.put(0x8C273631,0);
            for (unsigned preview=1; preview<=5; ++preview) {
                game.put(0x8C2937A8,preview,2);
                CHECK(trip.sample(game,true,map).none());
            }
            game.put(0x8C2937A8,destination,2);
            CHECK(trip.sample(game,true,closed).none());
            game.put(0x8C273631,destination);
            CHECK(trip.sample(game,true,closed) == mask({OutsideTheGates}));
            CHECK(trip.sample(game,true,closed).none());
        }
        game.put(0x8C2937A8,4,2);
        for (unsigned target : {0u, 2u, 6u, 7u}) {
            game.put(0x8C273631,0);
            CHECK(travel.sample(game,true,map).none());
            game.put(0x8C273631,target);
            CHECK(travel.sample(game,true,closed).none());
        }
        game.put(0x8C273631,0);
        CHECK(travel.sample(game,true,map).none());
        CHECK(travel.sample(game,false,map).none());
        game.put(0x8C273631,4);
        CHECK(travel.sample(game,true,closed).none());
        game.put(0x8C273631,0);
        if (argc >= 12) game.load(argv[10]);
        CHECK(travel.sample(game,true,map).none());
        CHECK(travel.sample(game,true,closed).none());
        if (argc >= 12) game.load(argv[11]);
        else game.put(0x8C273631,4);
        const auto town = travel.sample(game,true,closed);
        CHECK(town == mask({OutsideTheGates}));
        CHECK(commit_progress(profile,town,{}).created == town);
        CHECK(travel.sample(game,true,closed).none());
        CHECK(commit_progress(profile,town,{}).created.none());
    }
    {
        Memory game;
        const auto base = slot_base(0);
        const auto deck = [&](unsigned spell) {
            game.live();
            game.put(0x8C271BD0,base+40,4);
            game.put(base,'D');
            game.put(base+42,2,2);
            game.put(base+44,331,2);
            game.put(base+46,20);
            game.put(base+48,spell,2);
            game.put(base+50,20);
            game.put(0x8C26B810+44*331,0x42,2); // colored land never contributes
            game.put(0x8C26B810+44*spell,0x84,2);
        };
        deck(56);
        const auto original = selected_deck(game);
        CHECK(original.key && original.colors == 1);
        game.put(base,'X');
        CHECK(selected_deck(game) == original);
        game.put(base+47,1);
        CHECK(!selected_deck(game).key);
        game.put(base+47,15);
        CHECK(selected_deck(game) == original);
        game.put(base+47,0);
        for (unsigned count : {19u,61u}) {
            game.put(base+46,count);
            CHECK(!selected_deck(game).key);
        }
        deck(56);
        game.put(0x8C273530,5);
        CHECK(!selected_deck(game).key);
        game.put(0x8C273530,0);
        game.put(base+48,359,2);
        CHECK(!selected_deck(game).key);
        deck(56);
        const auto editor = [&] {
            game.put(0x8C279BAC,0x8C27B7D4,4);
            game.put(0x8C27BA4C,0x8C2835E4,4);
            game.put(0x8C28337C,1,4);
            game.put(0x8C283380,0,4);
            game.put(0x8C283384,6,4);
        };
        EditorObserver edit;
        editor();
        DeckEvents saved;
        constexpr unsigned caller = 0x8C27F8BE;
        edit.sample(game,true);
        edit.saved(game,caller,base,true,saved);
        CHECK(!saved.any());
        edit.sample(game,false);
        deck(57);
        edit.saved(game,caller,base,true,saved);
        CHECK(!saved.any());
        edit = {};
        edit.sample(game,true);
        deck(56);
        edit.saved(game,caller+2,base,true,saved);
        edit.saved(game,caller,slot_base(1),true,saved);
        edit.saved(game,caller,base,false,saved);
        CHECK(!saved.any());
        edit.saved(game,caller,base,true,saved);
        CHECK(saved.edit == original.key);
        CHECK(commit_progress(profile,{},{},saved).created == mask({PaperAndPlans}));
        CHECK(commit_progress(profile,{},{},saved).created.none());
        DeckEvents repeat;
        edit.saved(game,caller,base,true,repeat);
        CHECK(!repeat.any());
        const auto play = [&](bool enabled, bool win, bool change = false) {
            DuelEligibility guard;
            DeckEvents events;
            CHECK(guard.sample(game,enabled,&events).none() && !events.any());
            if (change) game.put(0x8C271BD0,0,4);
            game.end(win ? 0x42 : 0x43,win ? 2 : 1);
            const auto result = guard.sample(game,true,&events);
            CHECK(guard.sample(game,true,&repeat).none() && !repeat.any());
            if (!enabled || !win || change) CHECK(!events.any());
            return commit_progress(profile,result,{},events).created;
        };
        CHECK(play(false,true).none());
        deck(56);
        CHECK(play(true,false).none());
        deck(56);
        CHECK(play(true,true,true) == mask({PracticePaysOff}));
        CHECK(training_decks(profile) == 0);
        for (auto bad : {"0","01","x","1a","18446744073709551616"})
            fs::create_directories(profile / "progress/deck" / bad);
        std::ofstream(profile / "progress/deck/10") << "not a receipt";
        CHECK(training_decks(profile) == 0);
        deck(56);
        CHECK(play(true,true) == mask({ADeckOfYourOwn}));
        deck(56);
        const auto land = game.read32(base+44);
        game.put(base+44,game.read32(base+48),4);
        game.put(base+48,land,4);
        CHECK(selected_deck(game) == original);
        CHECK(play(true,true).none() && training_decks(profile) == 1);
        deck(56);
        game.live(4,12);
        CHECK(play(true,true) == mask({ATrialAnswered}));
        CHECK(training_decks(profile) == 1);
        // The optional captures supply real selected decks. Only the final
        // QUEST result transition below is controlled for these three duels.
        for (int i = 7; i <= 9; ++i) {
            if (argc >= 12) game.load(argv[i]);
            else {
                deck(i+50);
                if (i == 8) game.put(0x8C26B810+44*(i+50),0x86,2);
            }
            const auto selected = selected_deck(game);
            CHECK(selected.key && selected.colors == (i == 8 ? 2u : 1u));
            const auto result = play(true,true);
            CHECK(result == (i == 7 ? Awards{} : mask({i == 8 ? MoreThanOneColor : ThreeWaysToWin})));
            CHECK(training_decks(profile) == (i == 9 ? 3u : 2u));
            game.live();
            CHECK(play(true,true).none());
        }
        CHECK(read(profile)[ThreeWaysToWin]);
        const auto copy = receipts(sandbox / "portable/settings.ini");
        fs::create_directories(copy);
        for (int repeat_copy = 0; repeat_copy < 2; ++repeat_copy)
            fs::copy(profile,copy,fs::copy_options::recursive | fs::copy_options::skip_existing);
        CHECK(training_decks(copy) == 3 && read(copy) == read(profile));
        std::cout << "PASS deck edits, selected compositions, Training wins, map, loss, disable and portable union\n";
    }
    {
        Memory game;
        const auto rematch = receipts(sandbox / "rematch/settings.ini");
        for (unsigned mode=0; mode<10; ++mode) {
            const unsigned index = mode==0 ? 26 : 27;
            const unsigned list = 0x8C26A000 + (index-26)*20;
            game.live();
            game.put(0x8C273633,index);
            game.put(0x8C271BDC,list,4);
            game.put(0x8C26AB94+4*index,list,4);
            game.put(0x8C26AB94+4*index+4,list+20,4);
            game.put(list,4,2);
            game.put(list+2,2,2);
            const unsigned spell = mode<2 ? 1 : 2;
            const auto entry = [&](unsigned pos,unsigned id) {
                game.put(list+4+4*pos,id,2);
                game.put(list+6+4*pos,20);
                game.put(0x8C26B810+44*id,id==331 ? 0x40 : 0x82,2);
            };
            entry(mode==1 ? 1 : 0,331);
            entry(mode==1 ? 0 : 1,spell);
            if (mode==2) game.put(0x8C273E60,0x24,2);
            if (mode==3) game.put(0x8C271BDC,0x8CFFFFFF,4);
            if (mode==4) game.put(list+2,100,2);
            DuelEligibility guard;
            DeckEvents facts;
            CHECK(guard.sample(game,mode!=5,&facts).none());
            if (mode==6) game.put(0x8C273633,26);
            game.end(mode==7 ? 0x43 : 0x42,mode==7 ? 1 : 2);
            const auto rewards = guard.sample(game,true,&facts);
            const auto write = commit_progress(rematch,rewards,{},facts);
            CHECK(write.created[ReadyForRematch]==(mode==8));
            CHECK(opposing_decks(rematch)==(mode<8 ? 1u : 2u));
            CHECK(guard.sample(game,true).none());
        }
        std::cout << "PASS opposing lists, reorder, invalid descriptors, demo, loss and repeat\n";
    }
    {
        Memory game;
        const auto battles = receipts(sandbox / "battles/settings.ini");
        const unsigned pool = 0x8C500000, p = pool + 1024, ai = p + 0x2DC, hand = p + 232;
        const auto actor = [&](unsigned turn, unsigned life, bool mine) {
            game.put(0x8C2B2A1C,0x031CC609,4);
            game.put(0x8C0B24E8,pool,4);
            game.put(0x8C0B24F4,p,4);
            game.put(0x8C0B24F8,ai,4);
            game.put(0x8C0B2504,mine ? p : ai,4);
            game.put(0x8C0B2508,mine ? ai : p,4);
            game.put(p+1,life);
            game.put(p+2,turn);
            game.put(p+4,0x8C2C5D04,4);
            game.put(p+8,hand,4);
            game.put(ai,1);
        };
        for (unsigned mode=0; mode<7; ++mode) {
            DuelEligibility guard;
            game.live(6,1);
            actor(0,20,false);
            game.put(ai+1,20);
            game.put(ai+2,mode==2 ? 2 : 1);
            game.put(ai+4,0x8C2C5D08,4);
            game.put(ai+52,mode==3 ? 2 : 0);
            game.put(0x8C273A5E,mode==4 ? 3 : mode==1 ? 1 : 2);
            if (mode==5) game.put(0x8C273E60,0x24,2);
            CHECK(guard.sample(game,true).none());
            game.end(mode==6 ? 0x43 : 0x42,mode==6 ? 1 : 2);
            CHECK(guard.sample(game,true)[ATrialAnswered] == (mode<2));
        }
        for (unsigned life : {0u,1u,5u,6u,255u}) {
            for (unsigned scenario = 0; scenario < 6; ++scenario) {
                DuelEligibility guard;
                game.live();
                actor(2,life,false);
                CHECK(guard.sample(game,true).none());
                actor(scenario == 2 ? 2 : 3,scenario == 3 ? 4 : life,scenario != 4);
                CHECK(guard.sample(game,scenario != 5).none());
                game.end(scenario == 1 ? 0x43 : 0x42,scenario == 1 ? 1 : 2);
                const auto result = guard.sample(game,true);
                CHECK(result[HeldTheLine] == (scenario == 0 && life >= 1 && life <= 5));
                CHECK(guard.sample(game,true).none());
                if (result[HeldTheLine]) {
                    const auto write = commit_progress(battles,result,{});
                    CHECK(write.created[HeldTheLine] == (life == 1));
                    CHECK(read(battles)[HeldTheLine]);
                }
            }
        }
        for (unsigned scenario = 0; scenario < 9; ++scenario) {
            DuelEligibility guard;
            game.live();
            actor(1,20,true);
            const unsigned land = 331, instance = land | (13u << 16), card = pool + 0x9B8;
            game.put(0x8C26B810+44*land,scenario == 3 ? 0x82 : 0x40,2);
            const unsigned list = scenario == 8 ? hand + 112 : hand;
            if (scenario == 8) {
                game.put(p+8,list,4);
                game.put(0x8C0B24F8,ai+448,4);
                game.put(0x8C0B2508,ai+448,4);
                game.put(ai+448,1);
            }
            game.put(list+2,1,2);
            game.put(list+4,instance,4);
            game.put(0x8C0B24FC,0,4);
            CHECK(guard.sample(game,scenario != 6).none());
            game.put(list+2,scenario == 1 ? 1 : 0,2);
            game.put(0x8C0B24FC,card,4);
            game.put(card+8,scenario == 2 ? instance + 65536 : instance,4);
            game.put(card+14,4,2);
            game.put(card+16,scenario == 4 ? 1 : 0);
            game.put(pool+16,scenario == 5 ? 0 : card,4);
            if (scenario == 7) game.end(0x24,0);
            const auto result = guard.sample(game,true);
            CHECK(result[ManaOnTheTable] == (scenario == 0 || scenario == 8));
            CHECK(guard.sample(game,true).none());
            CHECK(commit_progress(battles,result,{}).created == (scenario == 8 ? Awards{} : result));
            CHECK(commit_progress(battles,result,{}).created.none());
        }
        CHECK(read(battles)[ManaOnTheTable]);
        for (unsigned scenario=0; scenario<7; ++scenario) {
            Memory casting;
            SpellObserver spell;
            const unsigned item = pool+0x1300, instance = 0x170023;
            casting.put(0x8C28DE7C,0x880184E8,4);
            casting.put(0x8C0B2510,item,4);
            casting.put(item+8,scenario==1 ? 2 : 1);
            casting.put(item+10,7,2);
            casting.put(item+16,instance,4);
            casting.put(item+20,scenario==2 ? 0x40 : 0x82,4);
            casting.put(item+24,scenario==3);
            casting.put(0x8C2D6DFC,scenario==4 ? 0 : 0x10000000 | instance,4);
            CHECK(spell.sample(casting).none()); // removed outside normal dispatch
            casting.put(0x8C2D6E08,scenario==5 ? 6 : 7,2);
            CHECK(spell.sample(casting).none());
            if (scenario == 6) casting.put(item+10,8,2);
            casting.put(0x8C2D6E08,0,2);
            const auto result = spell.sample(casting);
            CHECK(result[TheSpellIsCast] == (scenario==0));
            CHECK(spell.sample(casting).none());
            CHECK(commit_progress(battles,result,{}).created == result);
            CHECK(commit_progress(battles,result,{}).created.none());
        }
        CHECK(read(battles)[TheSpellIsCast]);
        {
            // Follow the resolver through a real removal, then independently
            // settle the duel. A cast, an assignment or a death alone is insufficient.
            const auto reply = receipts(sandbox / "reply/settings.ini");
            const unsigned victim = pool+0xC00, item = pool+0x1300, node = pool+0x1400;
            const unsigned grave = pool+0x1500, target = 0x20000006, goblin = 0x9C00B6;
            for (unsigned s=0; s<=18; ++s) {
                DuelEligibility guard;
                game.live();
                actor(3,19,true);
                game.put(ai+12,grave,4);
                game.put(ai+8,grave+512,4);
                const unsigned zone = s==16 ? grave+512 : grave;
                game.put(zone,40,2);
                game.put(zone+2,0,2);
                game.put(pool+24,victim,4);
                game.put(victim+8,goblin,4);
                game.put(victim+14,6,2);
                game.put(victim+16,s==2 ? 0 : 1);
                game.put(victim+18,s==3 ? 0x40 : 0x110,2);
                const unsigned handler = s==15 ? 13 : s==16 ? 17 : s==17 ? 32 : 75;
                game.put(0x8C28DE7C,0x880184E8,4);
                game.put(0x8C0B250C,item,4);
                game.put(0x8C0B2510,0,4);
                game.put(0x8C2D6DFC,0x101700D3,4);
                game.put(0x8C2D6E08,0,2);
                game.put(item+8,1);
                game.put(item+10,7,2);
                game.put(item+12,handler,2);
                game.put(item+16,0x1700D3,4);
                game.put(item+20,0x10,4);
                game.put(item+24,s==1 ? 1 : 0);
                game.put(item+28,target,4);
                if (s==8) game.end(0x24,0);
                CHECK(guard.sample(game,true).none());
                game.put(0x8C0B250C,0,4);
                game.put(0x8C0B2510,item,4);
                game.put(0x8C2D6E08,s==4 ? 8 : 7,2);
                game.put(0x8C2D6DF4,0x8C2D74FC,4);
                game.put(0x8C2D74FC,handler==75 ? node : 0,4);
                game.put(node+14,s==5 ? 0 : 1);
                game.put(node+16,s==6 ? target+1 : target,4);
                game.put(node+20,s==7 ? 0x40000006 : 0x40000007,4);
                CHECK(!guard.sample(game,s!=9)[TheRightReply]);
                if (s==18) {
                    game.put(node+14,0);
                    CHECK(!guard.sample(game,true)[TheRightReply]);
                }
                if (s!=10) game.put(pool+24,0,4);
                game.put(zone+2,s==11 ? 0 : 1,2);
                game.put(zone+4,s==12 ? goblin+65536 : goblin,4);
                game.put(0x8C2D74FC,0,4);
                game.put(0x8C2D6E08,s==13 ? 8 : 0,2);
                CHECK(!guard.sample(game,true)[TheRightReply]);
                game.end(s==14 ? 0x43 : 0x42,s==14 ? 1 : 2);
                const auto awards = guard.sample(game,true);
                CHECK(awards[TheRightReply] == (s==0 || (s>=15 && s<=17)));
                CHECK(guard.sample(game,true).none());
                CHECK(commit_progress(reply,awards,{}).created[TheRightReply] == (s==0));
            }
            std::cout << "PASS spell removal attribution, destination, prevention, loss, demo and duplicate\n";
        }
        if (argc == 23) {
            Memory spell_game;
            for (bool enabled : {false,true}) {
                DuelEligibility guard;
                for (int i = 19; i <= 22; ++i) {
                    spell_game.load(argv[i]);
                    const auto awards = guard.sample(spell_game,enabled);
                    CHECK(awards[TheSpellIsCast] == (enabled && i==22));
                    CHECK(guard.sample(spell_game,enabled).none());
                }
            }
            std::cout << "PASS opponent, player stack, dispatch and actual creature arrival\n";
        }
        const unsigned attackers = pool+0x2000, blockers = attackers+16, targets = blockers+16;
        const unsigned source = pool+0x1100, defender = source+72, damage = targets+16;
        const auto combat = [&](bool mine) {
            game.live();
            actor(3,10,mine);
            game.put(0x8C2D6DD8,0x100,2);
            game.put(0x8C2D6DF4,0x8C0B252C,4);
            game.put(0x8C0B2514,attackers,4);
            game.put(0x8C0B2518,blockers,4);
            game.put(0x8C0B251C,targets,4);
            game.put(0x8C0B252C,mine ? damage : 0,4);
            game.put(pool+72,source,4);
            game.put(pool+76,defender,4);
            for (auto list : {attackers,blockers,targets}) {
                game.put(list,3,2);
                game.put(list+2,(list == attackers || !mine) ? 1 : 0,2);
                game.put(list+4,list == blockers ? 19 : 18,2);
            }
            game.put(source+14,18,2);
            game.put(source+16,!mine);
            game.put(source+18,0x102,2);
            game.put(source+36,0xC1,4);
            game.put(defender+14,19,2);
            game.put(defender+16,mine);
            game.put(defender+18,0x110,2);
            game.put(ai+1,5);
            game.put(damage,0,4);
            game.put(damage+14,5);
            game.put(damage+16,0x30000001,4);
            game.put(damage+20,0x20000012,4);
        };
        for (unsigned example=0; example<11; ++example) {
            combat(true);
            DuelEligibility guard;
            switch (example) {
            case 1: game.put(source+36,0x41,4); break; // grounded
            case 2: game.put(damage+14,0); break; // prevented
            case 3: game.put(damage+16,0x30000000,4); break;
            case 4: game.put(damage+20,0x10000012,4); break;
            case 5: game.put(0x8C2D6DD8,8,2); break;
            case 6: game.put(source+16,1); break;
            case 7: game.put(damage,damage,4); break;
            }
            CHECK(guard.sample(game,example!=8).none());
            game.put(0x8C0B252C,0,4);
            game.put(ai+1,example == 9 ? 5 : 0);
            const auto immediate = guard.sample(game,true);
            CHECK(immediate[FirstStrikeOfTheJourney] == (example<=1 || example==10));
            CHECK(guard.sample(game,true).none());
            game.end(example==10 ? 0x43 : 0x42,example==10 ? 1 : 2);
            const auto awards = guard.sample(game,true);
            CHECK(awards[OverTheirHeads] == (example==0));
            CHECK(!awards[SafePassage] && guard.sample(game,true).none());
            const auto earned = immediate | awards;
            commit_progress(battles,earned,{});
            CHECK(commit_progress(battles,earned,{}).created.none());
        }
        enum Dispatch { Combat, Spell, WrongSequence, WrongTag, Prevented, Reduced, Disabled };
        const auto dispatch = [&](Dispatch kind) {
            const unsigned item = damage+48;
            game.put(0x8C0B2510,item,4);
            game.put(item+8,kind==Spell ? 1 : 5);
            game.put(item+10,kind==WrongSequence ? 15 : 16,2);
            game.put(0x8C2D6E08,16,2);
            game.put(0x8C2D6DFC,kind==WrongTag ? 0x10000001 : 0x50000000,4);
        };
        // Damage can already be visible while the combat item is still
        // resolving. Other dispatches must not preserve an earlier life value.
        for (auto kind : {Combat, Spell, WrongSequence, WrongTag, Prevented, Reduced, Disabled}) {
            combat(true);
            DuelEligibility guard;
            game.put(ai+1,10);
            game.put(0x8C2D6E08,0,2);
            CHECK(guard.sample(game,true).none());
            dispatch(kind);
            if (kind==Prevented) game.put(damage+14,0);
            if (kind==Reduced) game.put(damage+14,3);
            game.put(ai+1,kind==Reduced ? 7 : 5);
            for (int i=0; i<8; ++i) CHECK(guard.sample(game,kind!=Disabled).none());
            game.put(0x8C0B252C,0,4);
            game.put(0x8C2D6E08,0,2);
            const bool hit = kind==Combat || kind==Reduced;
            CHECK(guard.sample(game,true)[FirstStrikeOfTheJourney] == hit);
            CHECK(guard.sample(game,true).none());
            game.end(0x42,2);
            CHECK(guard.sample(game,true)[OverTheirHeads] == hit);
        }
        // A flying attacker only qualifies if its own damage reaches the
        // opponent. The other attacker can still earn the first hit.
        for (bool prevent_flyer : {true,false}) {
            combat(true);
            DuelEligibility guard;
            const unsigned ground = defender+72, second = damage+24;
            game.put(pool+80,ground,4);
            game.put(ground+14,20,2);
            game.put(ground+16,0);
            game.put(ground+18,0x102,2);
            game.put(ground+36,0,4);
            game.put(attackers+2,2,2);
            game.put(attackers+6,20,2);
            game.put(damage,second,4);
            game.put(second,0,4);
            game.put(second+14,2);
            game.put(second+16,0x30000001,4);
            game.put(second+20,0x20000014,4);
            game.put(ai+1,12);
            game.put(0x8C2D6E08,0,2);
            CHECK(guard.sample(game,true).none());
            dispatch(Combat);
            if (prevent_flyer) game.put(damage+14,0);
            game.put(ai+1,prevent_flyer ? 12 : 7);
            CHECK(guard.sample(game,true).none());
            game.put(ai+1,prevent_flyer ? 10 : 5);
            CHECK(guard.sample(game,true).none());
            game.put(0x8C0B252C,0,4);
            game.put(0x8C2D6E08,0,2);
            CHECK(guard.sample(game,true) == mask({FirstStrikeOfTheJourney}));
            game.end(0x42,2);
            CHECK(guard.sample(game,true)[OverTheirHeads] == !prevent_flyer);
        }
        for (unsigned example=0; example<7; ++example) {
            combat(false);
            DuelEligibility guard;
            if (example==1) game.put(0x8C2D6DD8,0x40,2); // choice only
            if (example==2) game.put(defender+16,1);
            if (example==3) game.put(blockers+2,0,2);
            if (example==4) game.put(attackers+4,12,2);
            CHECK(guard.sample(game,example!=5).none());
            game.end(example==6 ? 0x43 : 0x42,example==6 ? 1 : 2);
            const auto awards = guard.sample(game,true);
            CHECK(awards[SafePassage] == (example==0));
            CHECK(!awards[OverTheirHeads] && guard.sample(game,true).none());
            commit_progress(battles,awards,{});
            CHECK(commit_progress(battles,awards,{}).created.none());
        }
        for (auto id : {FirstStrikeOfTheJourney, OverTheirHeads, SafePassage}) CHECK(read(battles)[id]);
        std::cout << "PASS damage, prevention, ownership, flight and committed blocker pairs\n";
        if (argc >= 19) {
            DuelEligibility guard;
            game.load(argv[2]);
            CHECK(guard.sample(game,true).none());
            game.load(argv[17]);
            CHECK(guard.sample(game,true).none());
            game.load(argv[18]);
            CHECK(guard.sample(game,true) == mask({FirstStrikeOfTheJourney}));
            CHECK(guard.sample(game,true).none());
            game.load(argv[3]);
            CHECK(guard.sample(game,true) == mask({PracticePaysOff,RoomInTheBinder,OverTheirHeads}));
            CHECK(guard.sample(game,true).none());
            std::cout << "PASS recorded flying damage and settled Training win\n";
        }
        if (argc >= 17) {
            DuelEligibility guard;
            for (int i = 12; i <= 16; ++i) {
                game.load(argv[i]);
                const auto result = guard.sample(game,true);
                CHECK(result == (i == 13 ? mask({ManaOnTheTable}) : Awards{}));
                CHECK(guard.sample(game,true).none());
            }
            game.end(0x42,2);
            CHECK(!guard.sample(game,true)[HeldTheLine]);
            // Alter only life in two captured turns, then supply a settled win.
            for (int i = 15; i <= 16; ++i) {
                game.load(argv[i]);
                game.put(game.read32(0x8C0B24F4)+1,5);
                CHECK(guard.sample(game,true).none());
            }
            game.end(0x42,2);
            CHECK(guard.sample(game,true)[HeldTheLine]);
            std::cout << "PASS captured land play, opponent exclusion, low-life turn fixture\n";
        }
        std::cout << "PASS land ownership and turn-start boundaries, loss, disable, duplicate and persistence\n";
    }
    const auto practice = mask({PracticePaysOff});
    const auto campaign = mask({ATrialAnswered, TheHarkoonTrial});
    const auto card = mask({RoomInTheBinder});
    const auto stone = mask({AStoneAwakens});
    const auto tutorials = mask({ADuelistsFirstDay,ColorScholar});
    const auto stones = mask({StonesAlongTheWay});
    CHECK(publishable(~Awards{}) == (practice | campaign | card | stone | tutorials | stones | mask({PickAColor, PaperAndPlans,
        ADeckOfYourOwn, MoreThanOneColor, ThreeWaysToWin, OutsideTheGates, ManaOnTheTable, HeldTheLine,
        FirstStrikeOfTheJourney, OverTheirHeads, SafePassage, TheSpellIsCast, ReadyForRematch,
        TheRightReply, AJourneysEnd, DreamcastPlaneswalker})));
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
        tutorial.reset();
        load_movie(1,2);
        CHECK(tutorial.poll(m,caller,true).none());
        CHECK(tutorial.poll(m,caller,false).none());
        load_movie(1,3);
        CHECK(tutorial.poll(m,caller,true).none());

        // Finish the last menu entry early, then replay a completed video.
        Lessons expected;
        for (unsigned lesson : {1u,0u,1u,4u,2u,3u}) {
            tutorial.reset();
            load_movie(lesson,2);
            CHECK(tutorial.poll(m,caller,true).none());
            load_movie(lesson,3);
            const auto seen = tutorial.poll(m,caller,true);
            CHECK(seen == Lessons{}.set(lesson));
            CHECK(tutorial.poll(m,caller,true).none());
            const auto result = commit_progress(lessons_root, {}, seen);
            expected.set(lesson);
            CHECK(result.lessons == expected);
            CHECK(result.created[ADuelistsFirstDay] == (expected.count() == 1));
            CHECK(result.created[ColorScholar] == expected.all());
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
        const auto final = commit_progress(platinum_root,{},Lessons{}.set(0));
        CHECK(final.created == mask({ADuelistsFirstDay,DreamcastPlaneswalker}));
        CHECK(commit_progress(platinum_root,{},Lessons{}.set(0)).created.none());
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
        // Independent expected flag IDs in QUEST reward-index order.
        constexpr unsigned flags[] = {
            0,0,0, 0,0x58C,0x591,0x592, 0,0x58D,0x593,0x594, 0,0x58E,0x595,0x596,
            0,0x58F,0x597,0x598, 0,0x590,0x599,0x59A};
        constexpr unsigned opponents[] = {0,1,2,3,3,4,5,6,6,7,8,9,9,10,11,12,12,13,14,15,15,16,17};
        if (argc >= 7) {
            Memory quest;
            quest.load(argv[3]);
            const auto table = quest.read32(0x8C2834A8);
            CHECK(table == 0x8C2904D8);
            for (unsigned index=0; index<23; ++index) {
                CHECK(quest.read8(table+8*index) == opponents[index]);
                CHECK(quest.read8(table+8*index+1) == index);
                CHECK(quest.read16(table+8*index+6) == flags[index]);
            }
        }
        unsigned seen = 0;
        for (unsigned index = 0; index < 23; ++index) {
            const unsigned area = index < 3 ? 6 : 1 + (index - 3) / 4;
            const unsigned bit = flags[index] ? 1u << (flags[index] - 0x58C) : 0;
            CHECK(!(seen & bit));
            seen |= bit;
            Observer single;
            CampaignProgressObserver completion;
            m.live(area, opponents[index]);
            m.put(0x8C273633,index);
            set_stones(all_stones ^ (bit ? bit : 1u));
            CHECK(single.sample(m).none() && completion.sample(m,true).none());
            m.end(0x42,2);
            CHECK(single.sample(m)[ATrialAnswered]);
            CHECK(completion.sample(m,true).none());
            set_stones(all_stones);
            CHECK(single.sample(m)[AStoneAwakens] == (bit != 0));
            CHECK(completion.sample(m,true)[StonesAlongTheWay] == (bit != 0));
            CHECK(single.sample(m).none() && completion.sample(m,true).none());
        }
        CHECK(seen == all_stones);
        std::cout << "PASS all 23 encounter indices, 15 stone awards and both regional boss stages\n";
        const auto complete = all_stones;
        const auto one_missing = complete ^ 1;
        set_stones(one_missing);
        CHECK(owned_stones(m) == one_missing); // Boss and other flags are outside the mask.
        m.live(1,3);
        m.put(0x8C273633,4);
        CHECK(observer.sample(m,true).none());
        m.end(0x42,2);
        CHECK(observer.sample(m,true).none()); // 14 of 15.
        set_stones(complete);
        CHECK(observer.sample(m,true) == stones);
        CHECK(observer.sample(m,true).none());
        m.end(0x41,0);
        CHECK(observer.sample(m,true).none()); // Load or already complete.
        m.live(1,3);
        m.put(0x8C273633,4);
        CHECK(observer.sample(m,true).none());
        set_stones(one_missing);
        m.end(0x42,2);
        CHECK(observer.sample(m,true).none());
        set_stones(complete);
        CHECK(observer.sample(m,true).none()); // Clearing and restoring does not duplicate.
        m.end(0x24,2);
        CHECK(observer.sample(m,true).none()); // Demo.
        set_stones(one_missing);
        m.live(1,3);
        m.put(0x8C273633,4);
        CHECK(observer.sample(m,true).none());
        m.end(0x43,1);
        set_stones(complete);
        CHECK(observer.sample(m,true).none()); // Loss.
        set_stones(one_missing);
        m.live(1,3);
        m.put(0x8C273633,4);
        CHECK(observer.sample(m,true).none());
        CHECK(observer.sample(m,false).none());
        m.end(0x42,2);
        set_stones(complete);
        CHECK(observer.sample(m,true).none()); // Disabled win.

        // An ending scene without this duel, a loss or either earlier stage is insufficient.
        for (unsigned mode=0; mode<6; ++mode) {
            CampaignProgressObserver ending;
            m.live(6,mode<2 ? mode : 2);
            if (mode==4) m.put(0x8C273E60,0x24,2);
            CHECK(ending.sample(m,mode!=3).none());
            m.end(mode==2 ? 0x43 : 0x42, mode==2 ? 1 : 2);
            m.put(0x8C28325A,0xA09B,2);
            m.put(0x8C288CA0,0x8C293924,4);
            m.put(0x8C293924,mode==5 ? 0x8C280003 : 0x8C280000,4);
            CHECK(ending.sample(m,true).none());
        }
        m.put(0x8C293924,0,4);
        m.end(0x41,0);
        CHECK(observer.sample(m,true).none());
        m.live(6,2);
        CHECK(observer.sample(m,true).none());
        m.end(0x42,2);
        m.put(0x8C28325A,0xA09B,2);
        m.put(0x8C288CA0,0x8C293924,4);
        CHECK(observer.sample(m,true).none()); // win by itself
        m.put(0x8C293924,0x8C280000,4);
        CHECK(observer.sample(m,true) == mask({AJourneysEnd}));
        CHECK(publishable(mask({AJourneysEnd}))[AJourneysEnd]);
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
        m.live(match.area, match.opponent);
        const auto bits = match.stone_mask(m.read8(0x8C273633)) >> 4;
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
    for (unsigned tick = 9; tick < 4200; ++tick) CHECK(o.sample(m).none());
    m.put(0x8C2735E3,0x180,2);
    CHECK(o.sample(m) == stone && o.sample(m).none());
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
    if (argc >= 7) {
        for (int i = 2; i < 7; ++i) {
            m.load(argv[i]);
            auto expected = i == 3 ? practice | card : i == 5 ? card : Awards{};
            DeckEvents events;
            CHECK(o.sample(m, &events) == expected);
            CHECK((events.training != 0) == (i == 3));
            CHECK((events.victory != 0) == (i == 3));
            CHECK(o.sample(m).none());
        }
        if (argc >= 12) {
            const auto captured = receipts(sandbox / "routes/settings.ini");
            m.load(argv[2]);
            CHECK(m.read8(0x8C273632)==18 && m.read8(0x8C273633)==26);
            CHECK(opposing_deck(m,26));
            for (unsigned index=3; index<=33; ++index) {
                m.put(0x8C271BDC,m.read32(0x8C26AB94+4*index),4);
                CHECK(opposing_deck(m,index));
            }
            std::cout << "PASS all 31 Training deck descriptors\n";
            const auto replay = [&](int index, unsigned expected) {
                DuelEligibility guard;
                DeckEvents facts;
                m.load(argv[index]);
                CHECK(guard.sample(m,true,&facts).none());
                if (index == 2) m.load(argv[3]);
                else m.end(0x42,2);
                const auto result = guard.sample(m,true,&facts);
                CHECK(result[PracticePaysOff]);
                CHECK(result[MoreThanOneColor] == (index == 8));
                const auto written = commit_progress(captured,result,{},facts);
                CHECK(!written.created[ThreeWaysToWin]);
                CHECK(training_decks(captured) == expected);
                CHECK(commit_progress(captured,result,{},facts).created.none());
            };
            replay(2,1); // captured White win
            replay(7,2); // Blue and Red use controlled result transitions
            replay(7,2);
            replay(8,2); // White/Blue
            CHECK(!read(captured)[ThreeWaysToWin]);
            std::cout << "PASS captured White win, Blue repeat and mixed-deck exclusion\n";
        }
        std::cout << "PASS captured Training win, loss and attract demo\n";
    }
}
