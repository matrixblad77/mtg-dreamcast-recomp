# Native trophy verification

The published v0.9.20-beta includes Practice Pays Off. This unreleased work uses the 24 names and conditions in the [project plan](TROPHY-IDEAS.md). The tiers are 10 Bronze, 9 Silver, 4 Gold and 1 Platinum. No hidden entries were specified.

## Reading the results

- **Reader** means one of nine active development trophies monitors an English v1.2 game transition in `mtg_trophy_rules.h`. **Candidate** means the reader is present but disabled in the catalog. **Rule** means the condition is exercised in developer tests only. The 15 inactive trophies are unavailable in the player.
- **Event** indicates a memory-transition test. **Logic** indicates a domain test. Both passed at the stated level. Negative tests include incomplete sets and the wrong result. Duplicate and persistence columns cover receipt creation and rereading a disposable profile. They do not certify cloud backup.
- **Menu** means a native player displayed the test profile. **Local** means the rule and receipt store need no service. **Fixture** means a separate visual executable displayed a simulated award. **Scripted input** means ordinary game controls reached the original event in an isolated build. No game-state writes or award calls were injected for those two events. A dash means untested. Training has historical game-result evidence and a separate captured-state unlock test.
- The leftmost identifier is the stable receipt name. Names in the source column are C++ functions.

| ID | Name | Requirement | Source | State | Positive | Negative | Duplicate | Persistence | Standalone | RecompLauncher | Offline | Visual | Gameplay | Limitation |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| a-duelists-first-day | A Duelist's First Day | Finish a tutorial lesson. | TutorialObserver::poll | Reader | Event | Event | Pass | Pass | Menu | Menu | Local | Popup | Scripted input | A1 natural end and an early exit were observed in separate runs. |
| pick-a-color | Pick a Color | Choose a starter deck. | StarterObserver::sample | Reader | Event | Event | Pass | Pass | Menu | Menu | Local | Popup | Scripted input | White choice observed through original confirmation. Color variants have reader tests. |
| mana-on-the-table | Mana on the Table | Play your first land in a regular duel. | Duel::play | Rule | Logic | Logic | Pass | Pass | — | — | Local | — | — | Need a player land entering play, excluding previews and opponent plays. |
| the-spell-is-cast | The Spell Is Cast | Resolve your first nonland spell. | Duel::play | Rule | Logic | Logic | Pass | Pass | — | — | Local | — | — | Stack presence cannot distinguish resolution from a countered spell. |
| first-strike-of-the-journey | First Strike of the Journey | Deal combat damage to the opponent. | Duel::play | Rule | Logic | Logic | Pass | Pass | — | — | Local | — | — | Need combat source and damaged player. A life decrease alone is ambiguous. |
| practice-pays-off | Practice Pays Off | Win a Training duel. | rewards | Reader | Event | Event | Pass | Pass | Menu | Menu | Local | Fixture | Prior result | Yagoche only. Historical Training result and captured unlock test. |
| paper-and-plans | Paper and Plans | Save your first legal deck edit. | deck_saved | Rule | Logic | Logic | Pass | Pass | — | — | Local | — | — | Need a committed legal deck change. Rename and empty slots must be excluded. |
| room-in-the-binder | Room in the Binder | Obtain your first new card from a duel. | Observer::sample | Reader | Event | Event | Pass | Pass | Menu | Menu | Local | Fixture | — | Zero to positive among 354 counts. A loss can award a card. |
| outside-the-gates | Outside the Gates | Reach the first campaign town after Magic Heart. | town_arrival | Rule | Logic | Logic | Pass | Pass | — | — | Local | — | — | Need the actual destination transition. A command menu also appears on reload. |
| a-trial-answered | A Trial Answered | Win your first campaign duel. | rewards | Reader | Event | Event | Pass | Pass | Menu | Menu | Local | Fixture | — | Nine mapped opponent pairs. Other campaign opponents pending. |
| a-stone-awakens | A Stone Awakens | Earn your first Mana Stone through ordinary play. | Observer::sample | Reader | Event | Event | Pass | Pass | Menu | Menu | Local | Fixture | — | Six mapped new stone bits. In-game write timing still needs observation. |
| ready-for-rematch | Ready for Rematch | Win another Training duel against a different opponent, once replay is verified. | training_win | Rule | Logic | Logic | Pass | Pass | — | — | Local | — | — | No second repeatable Training opponent confirmed. |
| a-deck-of-your-own | A Deck of Your Own | Win a duel using a deck you edited. | Duel::finish | Rule | Logic | Logic | Pass | Pass | — | — | Local | — | — | Need saved edit provenance and the selected deck identity. |
| more-than-one-color | More Than One Color | Win a duel with a legal deck containing spells of two colors. | Duel::finish | Rule | Logic | Logic | Pass | Pass | — | — | Local | — | — | Need verified spell colors and deck legality, excluding land colors. |
| over-their-heads | Over Their Heads | Win a duel after dealing combat damage with a flying creature. | Duel::finish | Rule | Logic | Logic | Pass | Pass | — | — | Local | — | — | Need flying status at the time combat damage reaches the opponent. |
| the-right-reply | The Right Reply | Win a duel after one of your spells removes an opposing creature. | Duel::finish | Rule | Logic | Logic | Pass | Pass | — | — | Local | — | — | Need own resolved spell causally linked to opposing creature removal. |
| safe-passage | Safe Passage | Win a duel after blocking at least once. | Duel::finish | Rule | Logic | Logic | Pass | Pass | — | — | Local | — | — | Need a committed player block, excluding targeting and cancelled choices. |
| the-harkoon-trial | The Harkoon Trial | Win the Yeluk campaign fight against Harkoon. | rewards | Reader | Event | Event | Pass | Pass | Menu | Menu | Local | Fixture | — | Yeluk pair observed. A natural end-to-end winning unlock remains open. |
| color-scholar | Color Scholar | Finish the available tutorial lessons. | TutorialObserver::poll | Reader | Event | Event | Pass | Pass | Menu | — | Local | Locked, 1 of 5 | — | Five distinct natural endings required. A1 observed and all five slots tested through the reader. |
| stones-along-the-way | Stones Along the Way | Complete all verified Mana Stone progression milestones. | CampaignProgressObserver::sample | Reader | Event | Event | Pass | Pass | Menu | — | Local | Locked | — | Original menu enumerates 15 stone flags. Final acquisition and late reward timing still need a native play capture. |
| a-journeys-end | A Journey's End | Finish the main campaign. | CampaignProgressObserver::sample | Candidate | Event | Event | Pass | Pass | — | — | Local | — | — | Win dispatcher to original ending is mapped. Need an eligible Tower result capture through the transition. |
| three-ways-to-win | Three Ways to Win | Win Training with three different single-color decks. | training_win | Rule | Logic | Logic | Pass | Pass | — | — | Local | — | — | Need the deck actually used in each victory and its stable composition ID. The tested rule counts three distinct decks across restarts in one trophy profile. |
| held-the-line | Held the Line | Win a replayable duel after starting one of your turns at 5 life or less. | Duel::finish | Rule | Logic | Logic | Pass | Pass | — | — | Local | — | — | Need the player turn boundary and verified replayability. A mid-turn low is insufficient. |
| dreamcast-planeswalker | Dreamcast Planeswalker | Earn the other 23 base trophies. | commit_platinum | Candidate | Logic | Logic | Pass | Pass | — | — | Local | — | — | All 23 other receipts required. Wait for all to be attainable. |

## Developer checks

Use Python and a C++20 compiler on the development PC. No disc or VMU is needed for the two test executables.

    python scripts/Test-Trophies.py
    python scripts/Test-Trophies.py --compiler "path/to/x86_64-w64-mingw32-clang++.exe"

The runner uses a new temporary directory and refuses to use an existing directory as a test profile. To replay private 16 MiB RAM captures, append "--captures LIVE WIN NEXT LOSS DEMO" with five paths in that order. Use an eligible Training start, its settled reward with a new card, another Training start, its settled loss with a new card, and an attract-mode frame. Never commit captures.

The player samples guest vblanks. A matching active duel must precede the final QUEST reward. It rejects draw, resignation flags, stale results, player/opponent changes and the idle demo. Normal fast-forward remains eligible. The test groups vblanks into 1×, 2×, 3× and 4× batches. Regression playback is excluded. A bounded four-second guest-time window allows delayed reward updates. Timing beyond that window is unqualified.

## Catalog and release build

Edit [the catalog](../src/trophy_definitions.json) and run "python scripts/Generate-Trophies.py". The generator updates the compiled catalog and Windows header copies. Review the diff, run the tests, and keep unverified rows disabled. The menu counts only enabled rows. A new rule needs a mapped production source and positive, negative and replay evidence before it can be enabled.

Run the staging helper with an unmodified [v0.9.20-beta Corresponding Source ZIP](https://github.com/matrixblad77/mtg-dreamcast-recomp/releases/tag/v0.9.20-beta) and a new directory outside the checkout.

    python scripts/Stage-Trophy-Source.py "path/to/Corresponding-Source.zip" "path/to/new-source"

The helper checks the archive digest, overlays the reviewed files and updates the source inventory. Follow CORRESPONDING-SOURCE.md in that directory. This local build retains the base version number. Keep the new output separate from published packages. Neither test program nor any RAM capture belongs in the archive.

## Profiles and transfers

**Settings → General → Trophies** is On for profiles without a saved preference. Choose Off to open the confirmation. **Keep Enabled** receives focus first. Confirming **Disable Trophies** saves the setting immediately. Choose On to resume earning without a confirmation. The Trophies tab continues to show receipts while earning is disabled.

The observer discards evidence from an interrupted duel when it encounters the disabled setting. After re-enabling during a duel or its rewards, the player must leave that duel before the observer can track a new result. Previously completed writes and earned receipts are preserved. Regression tests cover disabled rewards, re-enabling during the same result, resuming in a new duel, and an intervening demo.

The original About Magic menu offers five video lessons. Lesson progress advances only after the original video status query reports natural completion while its selected lesson is playing. Finishing a lesson twice still counts as one. The starter reader requires an empty slot observed in the original chooser, followed by a committed 40-card deck in the same scene. Previewing the starter leaves it locked. The Gold stone reader requires an eligible campaign win and the original 15-flag inventory going from incomplete to complete during the result. Opening a save that already owns the full set leaves the trophy locked.

The local store keeps the original per-ID directories under "Local trophies/v1" beside settings.ini. Only a successful new directory creation queues a notice. A malformed file in place of a receipt is preserved and does not count. There is no second writable trophies.json requiring reconciliation. Settings, trophy receipts and VMU data are independent.

The standalone Builder can use its prepared portable recompdata folder or a separate local profile. Easy Setup supplies its own data directory. Both paths use the same settings-relative store. To retain awards on a manual transfer, close the game, back up both profiles and include the entire Local trophies directory, **including empty directories**. Copy only within one intended profile. A VMU-only copy does not carry receipts. The shipped launcher manifest lists the VMU only. Cloud transfer and conflict resolution remain unqualified. No external account or launcher service is needed for local awards.

The Three Ways to Win rule uses three distinct legal deck compositions, each with spells of one color. Two compositions may share a color. Repeat wins with the same deck and moving it to a different slot contribute at most one entry. The planned progress belongs to the trophy profile and can span VMU saves and game restarts. The rule passes isolated reload tests. Reading the actual Training deck from the game remains open.

## Evidence and open checks

The Windows 10 development build displayed seven of nine trophies as earned in portable RecompLauncher 0.95.0-beta.1 and on direct restart using the same test profile. The copied receipts came from the five-reward fixture and the tutorial and starter game-event runs. The client launched the game with its external catalog unavailable. The VMU and receipts matched before and after both launches. The older visual fixture showed the five reward badges in sequence. Scripted click, keyboard and SDL gamepad events opened the tab and changed its selection. Live catalog setup, optional cloud sync, physical controller handoff and adaptive prompts still need review.

The Training test replays captured game data. The campaign test combines historical save differences with simulated result transitions. Assisted outcomes remain ineligible as proof of ordinary gameplay. Check real reward timing before release. No campaign match or complete playthrough was required for the tests.

Separate scripted-input runs started the first original tutorial clip and chose the White starter through the game menus. Letting the clip end earned one lesson receipt and A Duelist's First Day. Returning early in a separate profile earned nothing. The starter confirmation earned Pick a Color. The fixture sent ordinary controls and used the same award implementation as the development player. The desktop builds use disposable profiles and keep the original game data and existing profiles separate from fixture runs.

Both 4,200-frame idle runs produced zero awards, guest traps and VMU writes. With Attract Demo Off the game stayed at the title. With it On the demo reached its own selector. In the On run the configured F8 key entered 2× speed and returned to 1× on release. This is a negative eligibility check. A real scoring duel during fast-forward and physical R3 input remain unverified.
