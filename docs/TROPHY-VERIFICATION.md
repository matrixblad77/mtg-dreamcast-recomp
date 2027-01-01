# Native trophy verification

The published v0.9.20-beta includes Practice Pays Off. This unreleased work uses the 24 names and current conditions in the [project plan](TROPHY-IDEAS.md). The tiers are 10 Bronze, 9 Silver, 4 Gold and 1 Platinum. No hidden entries were specified. The owner approved a change to Ready for Rematch from a different opponent to a different opposing deck because there is only one Training opponent.

## Reading the results

- **Reader** indicates native evaluation in the English v1.2 development player. All 24 are connected. Platinum depends on the successful storage of the other 23 awards. The milestone is open pending further gameplay and compatibility checks.
- **Event** indicates a memory-transition test. **Store** indicates a production receipt test starting with 22 existing award directories. Both passed at the stated level. Negative tests include incomplete sets and the wrong result. Duplicate and persistence columns cover receipt creation and rereading a disposable profile. They do not certify cloud backup.
- **Earned** means the player wrote the award through normal game controls using the indicated launch method. **Menu** means a native player displayed the test profile. **Local** means the rule and receipt store need no service. **Preview** means the notification renderer displayed the badge in a separate executable without granting an award. **Popup** means the badge also appeared during scripted gameplay in an isolated development build. **Scripted input** means ordinary game controls reached the original event in an isolated build. No game-state writes or award calls were injected for scripted input. A dash means untested. Training has historical game-result evidence and a separate captured-state unlock test.
- The leftmost identifier is the stable receipt name. Names in the source column are C++ functions.

| ID | Name | Requirement | Source | State | Positive | Negative | Duplicate | Persistence | Standalone | RecompLauncher | Offline | Visual | Gameplay | Limitation |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| a-duelists-first-day | A Duelist's First Day | Finish a tutorial lesson. | TutorialObserver::poll | Reader | Event | Event | Pass | Pass | Earned | Menu | Local | Popup | Scripted input | A1 natural end and an early exit were observed in separate runs. |
| pick-a-color | Pick a Color | Choose a starter deck. | StarterObserver::sample | Reader | Event | Event | Pass | Pass | Menu | Menu | Local | Popup | Scripted input | White choice observed through original confirmation. Color variants have reader tests. |
| mana-on-the-table | Mana on the Table | Play your first land in a regular duel. | TurnObserver::sample | Reader | Event | Event | Pass | Pass | Menu | Earned | Local | Popup | Scripted input | Played a Plains at 2×. A second Plains gave no duplicate. Visible after a direct restart. |
| the-spell-is-cast | The Spell Is Cast | Resolve your first nonland spell. | SpellObserver::sample | Reader | Event | Event | Pass | Pass | Menu | Earned | Local | Popup | Scripted input | Infantry Veteran on the stack stayed locked. Resolution at 2× earned the trophy. Test a real counterspell. |
| first-strike-of-the-journey | First Strike of the Journey | Deal combat damage to the opponent. | CombatObserver::sample | Reader | Event | Event | Pass | Pass | Menu | Menu | Local | Popup | Scripted input | A flying attacker dealt two damage. Later hits gave no duplicate. Production restart showed Earned. Mixed creature and player damage also passed capture replay. |
| practice-pays-off | Practice Pays Off | Win a Training duel. | rewards | Reader | Event | Event | Pass | Pass | Menu | Menu | Local | Preview | Prior result | Yagoche only. Historical Training result and captured unlock test. |
| paper-and-plans | Paper and Plans | Save your first legal deck edit. | EditorObserver::saved | Reader | Event | Event | Pass | Pass | Earned | Menu | Local | Popup | Scripted input | White deck saved at 41 cards. Exiting again without edits gave no duplicate. VMU reload of the edit remains untested. |
| room-in-the-binder | Room in the Binder | Obtain your first new card from a duel. | Observer::sample | Reader | Event | Event | Pass | Pass | Menu | Menu | Local | Preview | Capture | New card observed on a recorded win and a loss. Result alone is insufficient. |
| outside-the-gates | Outside the Gates | Reach the first campaign town after Magic Heart. | TownObserver::sample | Reader | Event | Event | Pass | Pass | Earned | Menu | Local | Popup | Scripted input | Magic Heart to Murg at 2×. Preview and confirmation stayed locked until acceptance. Portable client showed the transferred award. Yeluk separately replayed with map visibility supplied. |
| a-trial-answered | A Trial Answered | Win your first campaign duel. | rewards | Reader | Event | Event | Pass | Pass | Menu | Menu | Local | Preview | Capture + fixture | All 23 encounter indices tested. Regional bosses have two stages. Tower has three. |
| a-stone-awakens | A Stone Awakens | Earn your first Mana Stone through ordinary play. | Observer::sample | Reader | Event | Event | Pass | Pass | Menu | Menu | Local | Preview | — | All 15 flags tested against the original table. Six historical stone gains and three first-stage boss wins compared. Native timing still needs observation. |
| ready-for-rematch | Ready for Rematch | Win Training against two different opposing decks. | Observer::sample and commit_progress | Reader | Event | Event | Pass | Pass | Menu | Menu | Local | Preview | Capture + fixture | One trainer. Different opposing deck descriptors tested across restarts. Two natural wins pending. |
| a-deck-of-your-own | A Deck of Your Own | Win a duel using a deck you edited. | commit_progress | Reader | Event | Event | Pass | Pass | Menu | Menu | Local | Preview | — | Needs prior committed edit with the same main deck. Controlled save and win transitions. |
| more-than-one-color | More Than One Color | Win a duel with a legal deck containing spells of two colors. | Observer::sample | Reader | Event | Event | Pass | Pass | Menu | Menu | Local | Preview | Capture + fixture | Mixed deck loaded in Training. Controlled win. Lands and sideboard excluded. |
| over-their-heads | Over Their Heads | Win a duel after dealing combat damage with a flying creature. | CombatObserver::victory | Reader | Event | Event | Pass | Pass | Menu | Menu | Local | Preview | Capture | Recorded flying attack, five applied damage, then settled Training win. More ability changes need coverage. |
| the-right-reply | The Right Reply | Win a duel after one of your spells removes an opposing creature. | RemovalObserver::sample and TurnObserver::victory | Reader | Event | Event | Pass | Pass | Menu | Menu | Local | Preview | Capture + fixture | Tremor removed a grounded creature. Win and loss controlled. Destruction, mass removal and return-to-hand use fixtures. Additional effects and a natural winning run need coverage. |
| safe-passage | Safe Passage | Win a duel after blocking at least once. | CombatObserver::victory | Reader | Event | Event | Pass | Pass | Menu | Menu | Local | Preview | Capture | Player block and settled Training victory from the same duel. Opponent-only block and disabled interval excluded. Live popup pending. |
| the-harkoon-trial | The Harkoon Trial | Win the Yeluk campaign fight against Harkoon. | rewards | Reader | Event | Event | Pass | Pass | Menu | Menu | Local | Preview | — | Yeluk pair observed. A natural end-to-end winning unlock remains open. |
| color-scholar | Color Scholar | Finish the available tutorial lessons. | TutorialObserver::poll | Reader | Event | Event | Pass | Pass | Earned | Menu | Local | Popup | Scripted input | Lessons 2, 2, 3, 4, 5, 1 across three sessions. Locked at four distinct completions. One popup on the fifth. Standalone restart retained both tutorial awards. |
| stones-along-the-way | Stones Along the Way | Complete all verified Mana Stone progression milestones. | CampaignProgressObserver::sample | Reader | Event | Event | Pass | Pass | Menu | Menu | Local | Preview | — | All 15 possible final flags tested. Final acquisition and late reward timing still need a native play capture. |
| a-journeys-end | A Journey's End | Finish the main campaign. | CampaignProgressObserver::sample | Reader | Event | Event | Pass | Pass | Menu | Menu | Local | Preview | Capture + fixture | Controlled final encounter and outcome. Original ending scene and credits observed. First and middle stages excluded. |
| three-ways-to-win | Three Ways to Win | Win Training with three different single-color decks. | Observer::sample and commit_progress | Reader | Event | Event | Pass | Pass | Menu | Menu | Local | Preview | Capture + fixture | White win recorded. Controlled Blue and Red victories with separate VMU captures and process restart. Mixed decks and repeats rejected. Three natural wins pending. |
| held-the-line | Held the Line | Win a replayable duel after starting one of your turns at 5 life or less. | TurnObserver::sample | Reader | Event | Event | Pass | Pass | Menu | Menu | Local | Preview | Capture + fixture | Real turn change with controlled life and win. Training only. Confirm other replayable modes before extending. |
| dreamcast-planeswalker | Dreamcast Planeswalker | Earn the other 23 base trophies. | commit_progress and commit_platinum | Reader | Store | Store | Pass | Pass | Menu | Menu | Local | Preview | — | Verified 22 prior awards, then a lesson completion and Platinum. Restart and repeat checked. Full natural collection pending. |

**Capture** means the production C++ reader consumed snapshots from an actual game session in order. No new unassisted trophy playthrough is implied. **Capture + fixture** includes a controlled condition, such as a result or life value. For the new readers, popup tests check the new receipt that feeds the notification queue. Visual verification is separate.

## Developer checks

Use Python and a C++20 compiler on the development PC. No disc or VMU is needed for the two test executables.

    python scripts/Test-Trophies.py
    python scripts/Test-Trophies.py --compiler "path/to/x86_64-w64-mingw32-clang++.exe"

The runner uses a new temporary directory and refuses to use an existing directory as a test profile. To replay private 16 MiB RAM captures, append "--captures LIVE WIN NEXT LOSS DEMO" with five paths in that order. Use an eligible Training start, its settled reward with a new card, another Training start, its settled loss with a new card, and an attract-mode frame. Never commit captures.

The player samples guest vblanks. A previous result can persist into the next match. In that case, only a validated opening turn with two live players can establish the new duel. A matching active duel must precede the final QUEST reward. It rejects draw, resignation flags, stale results, player/opponent changes and the idle demo. Normal fast-forward remains eligible. The test groups vblanks into 1×, 2×, 3× and 4× batches. Regression playback is excluded. The reader follows delayed credits while the same verified result stays active. A 4,200-frame delay is tested. A change of scene, opponent, stage or result ends that check.

Add private capture groups in order to expand the replay. Use 16 MiB snapshots and keep them outside the repository.

- "--routes BLUE MIXED RED MAP TOWN" supplies three Training decks and departure and arrival snapshots. The alternate decks use a controlled settled result.
- "--turns HAND LAND AI_HAND AI_LAND NEXT_TURN" follows the same duel through both land plays and a new player turn.
- "--combat ASSIGNED APPLIED" uses the captured Training win with damage assignment and application between the live and reward snapshots.
- "--spell OPPONENT CAST RESOLVING IN_PLAY" checks an opponent spell, then the player spell from stack to permanent.

Five optional groups can be run independently.

- "--damage-timing PENDING RESOLVING CLEARED" takes three consecutive stages of one player attack. Include a nonlethal hit where opponent life has fallen while the damage queue is still present. Repeat this intermediate state for 1, 4 and 30 samples. The award must appear only once, after clearance.
- "--block LIVE AI_BLOCK PLAYER_BLOCK WIN" takes four snapshots from one Training win. Capture each side blocking during damage, then the settled victory. The test also replays the victory with only the opponent blocking and with trophies disabled during the player's block. A new process checks the earned receipt.
- "--consecutive LIVE WIN NEXT SECOND_WIN" verifies successive fights when the previous result byte persists.
- "--removal CAST DISPATCH GRAVE" follows a player spell through removal of the same opposing creature. The replay supplies the subsequent win or loss. The targeting, ownership, dispatch, destination and result negatives are separate.
- "--tower LIVE1 WIN1 LIVE3 WIN3 ENDING" follows the first and last stages into the original ending. Both results used controlled terminal states. A separate test rejects the middle stage, loss, demo and invalid scene.

The test runner reopens the profile in a separate process and checks stored deck progress. A second run without captures exercises the portable fixtures. The player build excludes the test executables and these arguments.

## Catalog and release build

Edit [the catalog](../src/trophy_definitions.json) and run "python scripts/Generate-Trophies.py". The generator updates the compiled catalog and Windows header copies. Review the diff, run the tests, and keep unverified rows disabled. The menu counts only enabled rows. A new rule needs a mapped production source and positive, negative and replay evidence before it can be enabled.

Run the staging helper with an unmodified [v0.9.20-beta Corresponding Source ZIP](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.9.20-beta) and a new directory outside the checkout.

    python scripts/Stage-Trophy-Source.py "path/to/Corresponding-Source.zip" "path/to/new-source"

The helper checks the archive digest, overlays the reviewed files and updates the source inventory. Follow CORRESPONDING-SOURCE.md in that directory. This local build retains the base version number. Keep the new output separate from published packages. Neither test program nor any RAM capture belongs in the archive.

## Profiles and transfers

**Settings → General → Trophies** is On for profiles without a saved preference. Choose Off to open the confirmation. **Keep Enabled** receives focus first. Confirming **Disable Trophies** saves the setting immediately. Choose On to resume earning without a confirmation. The Trophies tab continues to show receipts while earning is disabled.

**Ready for Rematch** counts wins against different opposing Training deck lists, even though the same trainer is on screen. Your deck can stay the same. **Three Ways to Win** counts three Training victories with different single-color main decks. You can quit between wins and use different VMU saves under one trophy profile. Different card lists of the same color count. Names, order, slot changes and sideboard changes do not create a new main deck. Lands do not add spell colors. A deck save alone adds no victory. For **Held the Line**, start one of your turns in Training at 1–5 life and win the duel. Healing afterward is fine.

The observer discards evidence from an interrupted duel when it encounters the disabled setting. After re-enabling during a duel or its rewards, the player must leave that duel before the observer can track a new result. Previously completed writes and earned receipts are preserved. Regression tests cover disabled rewards, re-enabling during the same result, resuming in a new duel, and an intervening demo.

The original About Magic menu offers five video lessons. Lesson progress advances only after the original video status query reports natural completion while its selected lesson is playing. Finishing a lesson twice still counts as one. The starter reader requires an empty slot observed in the original chooser, followed by a committed 40-card deck in the same scene. Previewing the starter leaves it locked. The Gold stone reader requires an eligible campaign win and the original 15-flag inventory going from incomplete to complete during the result. Opening a save that already owns the full set leaves the trophy locked.

The local store keeps the original per-ID directories under "Local trophies/v1" beside settings.ini. Only a successful new directory creation queues a notice. A malformed file in place of a receipt is preserved and does not count. There is no second writable trophies.json requiring reconciliation. Settings, trophy receipts and VMU data are independent.

The standalone Builder can use its prepared portable recompdata folder or a separate local profile. Easy Setup supplies its own data directory. Both paths use the same settings-relative store. To retain awards on a manual transfer, close the game, back up both profiles and include the entire Local trophies directory, **including empty directories**. Copy only within one intended profile. A VMU-only copy does not carry receipts. The shipped launcher manifest lists the VMU only. Cloud transfer and conflict resolution remain unqualified. No external account or launcher service is needed for local awards.

The Three Ways to Win rule uses three distinct legal deck compositions, each with spells of one color. Two compositions may share a color. Repeat wins with the same deck and moving it to a different slot contribute at most one entry. The planned progress belongs to the trophy profile and can span VMU saves and game restarts. The rule passes isolated reload tests. Reading the actual Training deck from the game remains open.

## Evidence and open checks

The 24-trophy Windows build passed the isolated event suite and the fixture-only suite. The 23 gameplay readers and the Platinum receipt rule have different evidence. No full unassisted run of the list was performed.

In a fresh standalone profile, finishing the first About Magic video earned A Duelist's First Day. After loading an isolated VMU, adding one Plains to the 40-card White deck left Paper and Plans locked until Save and Exit. The player showed its bronze popup and recorded one edited deck. Reopening and exiting the unchanged deck added no award or chime. Both awards remained on disk after shutdown. This checks the editor commit independently of saving the campaign to VMU.

A separate portable RecompLauncher run used an empty trophy profile and an unavailable catalog endpoint. Playing a Plains and resolving Infantry Veteran during held 2× fast-forward earned one trophy each. A second land and another creature produced no extra notices. The badges cleared the bottom command hints. Two direct executable restarts retained both awards and the original VMU. The second restart showed both rows as Earned with scripted shoulder-button and keyboard navigation. No physical controller input was verified.

In that run, Unsummon returned an attacker before damage and correctly earned nothing. Subsequent attacks did deal damage but the earlier reader missed them at both 1× and 2×. The game can apply damage before clearing the pending record. The revised reader retains the earlier life total during combat resolution and still checks the final amount. The captured nonlethal hit failed before the fix and passed afterward. The live launcher results above predate this combat change.

After the combat fix, a separate lab player replayed recorded Training inputs. Two damage from Armored Pegasus earned First Strike of the Journey once. The standalone production menu retained all three earned awards after restart without new notices. This replay stopped before victory. It provides no win evidence.

In a fresh standalone profile, hovering over Murg and viewing its entry prompt produced no award. Accepting travel at 2× earned Outside the Gates once. A manual copy of the isolated trophy folder into an empty portable test profile appeared as one earned award through RecompLauncher with the catalog unavailable. Both VMUs remained unchanged. This verifies a manual transfer only. Physical controller input and live cloud synchronization remain open.

An earlier portable RecompLauncher client with an unavailable catalog endpoint launched the native player. A direct executable restart used the same settings-relative profile. Both menus showed nine earned entries, one lesson finished and one of three Training decks. The test used saved evidence from prior runs. Neither launch changed the VMU or trophy inventory. This covers viewing and retaining progress. It does not establish live earning through both launch methods. The direct run had zero guest traps and zero VMU block writes. No cloud provider was used.

All 24 badge designs were reviewed in a separate video overlay preview on the title screen. That test did not touch trophy receipts. Four unlocks have separate scripted gameplay popup evidence in earlier builds. Paper and Plans, First Strike of the Journey and Outside the Gates brought that total to seven. Color Scholar is the eighth. The isolated build allowed scripted controls and observed the game’s own video endings. The standard player reopened the same profile without another notification. In the current player the confirmation defaults to Keep Enabled and the disabled menu still shows earned and locked entries. Physical controllers and device-specific prompts need player checks.

The earlier 20-reader Windows candidate passed a portable client launch with the external catalog unavailable, followed by a direct executable restart. Both displayed 7 of 20 earned and one lesson finished. The seven previously copied receipts came from isolated tests. Both runs preserved the VMU and receipt paths. Menu checks cover visible rows in this run or previous menu checks. No live cloud transfer was attempted. The earlier scripted Training build reached an actual land play and displayed Mana on the Table. Its badge briefly overlapped lower help text. The later launcher run confirmed the updated placement for the first land and spell. The player build excludes that input harness.

The opposing list is compared with the selected Training descriptor at entry and settlement. All 31 table entries were checked against a captured Training session. A changed opposing list on the same trainer uses a controlled transition. Changing your own list cannot advance this objective.

The deck replay exits after storing White and Blue wins. A new process copies the partial profile to a fresh location and uses the Blue and Red VMU captures. Another Blue victory leaves the count at two. A Red victory completes the set once. These are controlled result tests for the alternate decks. The White result came from a recorded duel.

The previous Windows 10 development build displayed seven of nine trophies as earned in portable RecompLauncher 0.95.0-beta.1 and on direct restart using the same test profile. The copied receipts came from the five-reward fixture and the tutorial and starter game-event runs. The client launched the game with its external catalog unavailable. The VMU and receipts matched before and after both launches. The older visual fixture showed the five reward badges in sequence. Scripted click, keyboard and SDL gamepad events opened the tab and changed its selection. Live catalog setup, optional cloud sync, physical controller handoff and adaptive prompts still need review.

The Training test replays captured game data. The campaign test combines historical save differences with simulated result transitions. Assisted outcomes remain ineligible as proof of ordinary gameplay. Check real reward timing before release. The later Tower tests use an isolated end-of-duel condition and the original result handler. They do not establish unassisted campaign completion.

Separate scripted-input runs started the first original tutorial clip and chose the White starter through the game menus. Letting the clip end earned one lesson receipt and A Duelist's First Day. Returning early in a separate profile earned nothing. The starter confirmation earned Pick a Color. The fixture sent ordinary controls and used the same award implementation as the development player. The desktop builds use disposable profiles and keep the original game data and existing profiles separate from fixture runs.

Both 4,200-frame idle runs produced zero awards, guest traps and VMU writes. With Attract Demo Off the game stayed at the title. With it On the demo reached its own selector. In the On run the configured F8 key entered 2× speed and returned to 1× on release. This is a negative eligibility check. A real scoring duel during fast-forward and physical R3 input remain unverified.
