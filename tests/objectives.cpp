// Pure domain checks. Deliberately separate from guest-signal qualification.
#include "mtg_trophy_objectives.h"
#include <iostream>
#include <stdexcept>

using namespace mtg::trophies;
#define CHECK(cond) do { if (!(cond)) throw std::runtime_error(#cond); } while (false)

int main(int argc, char** argv) {
    CHECK(argc == 2);
    const fs::path dir(argv[1]);
    CHECK(fs::create_directory(dir));
    const auto root = receipts(dir / "settings.ini");
    Objectives p;
    using Duel = Objectives::Duel;
    const Result loss{{4,13}, false, false}, win{{4,13}, true, true};
    const Deck edited{5, true, true, 2};
    CHECK(p.lesson(0,true).none() && p.lesson(6,true).none() && p.lesson(1,false).none());
    CHECK(p.starter(false).none());
    CHECK(p.deck_saved(edited,false).none() && p.deck_saved({1,false,true,1},true).none());
    CHECK(p.town_arrival(true,false).none() && p.town_arrival(false,true).none());
    CHECK(p.campaign(1,1,0,false).none());
    CHECK(p.training_win(0,edited).none());
    Duel defeated{edited,true,true,true};
    defeated.player_turn_started(5);
    CHECK(defeated.play(false,false,0,true).none());
    CHECK(defeated.finish(p,loss).none() && defeated.finish(p,win).none());
    CHECK(p.earned.none());
    for (int life : {0,5,6}) {
        Objectives isolated;
        Duel basic{{6,false,true,2},true};
        basic.player_turn_started(life);
        basic.play(false,false,0,true);
        auto outcome = basic.finish(isolated,{{4,12},true,false});
        CHECK(outcome[HeldTheLine] == (life == 5));
        CHECK(outcome.count() == (life == 5 ? 2u : 1u));
    }
    Duel once;
    once.player_turn_started(1);
    CHECK(!once.finish(p,{{4,12},true,false})[HeldTheLine]);
    CHECK(p.lesson(1,true)[ADuelistsFirstDay]);
    CHECK(p.lesson(1,true).none());
    for (unsigned i = 2; i <= 4; ++i) CHECK(p.lesson(i,true).none());
    CHECK(p.starter(true)[PickAColor]);
    CHECK(p.deck_saved(edited,true)[PaperAndPlans]);
    CHECK(p.town_arrival(true,true)[OutsideTheGates]);
    // Fictional mask and trainer/deck identities. No assertion about game IDs.
    CHECK(p.campaign(0,1,7,false)[AStoneAwakens]);
    CHECK(p.campaign(1,3,7,false).none());
    CHECK(p.training_win(1,{1,true,false,1})[PracticePaysOff]);
    CHECK(p.training_win(1,{1,true,false,1}).none());
    CHECK(p.training_win(1,{2,true,false,1}).none());
    CHECK(p.progress.save(root));
    CHECK(commit(root,p.earned).saved == p.earned);
    Objectives resumed{Progress::load(root), read(root)};
    resumed.progress.merge(p.progress);
    CHECK(resumed.progress.lessons.count() == 4);
    CHECK(resumed.progress.single_color_decks.size() == 2 && resumed.progress.opposing_lists.size() == 1);
    CHECK(resumed.training_win(1,{1,true,false,1}).none());
    CHECK(resumed.training_win(1,{4,true,false,2}).none());
    CHECK(resumed.lesson(5,true)[ColorScholar]);
    CHECK(resumed.training_win(2,edited)[ReadyForRematch]);
    CHECK(resumed.training_win(2,{3,true,false,1})[ThreeWaysToWin]);
    CHECK(resumed.campaign(3,7,7,false)[StonesAlongTheWay]);
    Duel duel{edited,true};
    CHECK(resumed.evaluate(duel.play(true,false,0,false))[ManaOnTheTable]);
    CHECK(resumed.evaluate(duel.play(false,true,0,false))[TheSpellIsCast]);
    CHECK(resumed.evaluate(duel.play(false,false,1,true))[FirstStrikeOfTheJourney]);
    duel.player_turn_started(5);
    duel.blocked = duel.removed = true;
    auto result = duel.finish(resumed,win);
    for (Id id : {ADeckOfYourOwn, MoreThanOneColor, OverTheirHeads, TheRightReply,
                   SafePassage, TheHarkoonTrial, HeldTheLine, RoomInTheBinder}) CHECK(result[id]);
    CHECK(duel.finish(resumed,win).none());
    CHECK(resumed.earned.count() == 22 && !resumed.earned[DreamcastPlaneswalker]);
    const auto final = resumed.campaign(7,7,7,true);
    CHECK(final.count() == 2 && final[AJourneysEnd] && final[DreamcastPlaneswalker]);
    CHECK(resumed.earned.all() && resumed.campaign(7,7,7,true).none());
    CHECK(resumed.progress.save(root));
    CHECK(commit(root,resumed.earned).saved.all());
    CHECK(commit(root,resumed.earned).created.none());
    CHECK(read(root).all() && Progress::load(root).milestones().count() == 4);
    CHECK(publishable(read(root)).count() == Count);
    std::cout << "PASS 24 domain rules including distinct sets and Platinum, no guest input\n";
}
