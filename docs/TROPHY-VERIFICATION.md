# Native trophy verification

The published v0.9.20-beta includes Practice Pays Off. This unreleased work uses the 24 names and conditions in the [project plan](TROPHY-IDEAS.md). The tiers are 10 Bronze, 9 Silver, 4 Gold and 1 Platinum. No hidden entries were specified.

## Reading the results

- **Reader** means the development player monitors the English v1.2 game transition in `mtg_trophy_rules.h`. **Rule** means `mtg_trophy_objectives.h` evaluates supplied facts in developer tests only. Those 19 conditions are unavailable in the player. No controls for providing facts are compiled into the player.
- **Event** indicates a memory-transition test. **Logic** indicates a domain test. Both passed at the stated level. Negative tests include incomplete sets and the wrong result. Duplicate and persistence columns cover receipt creation and rereading a disposable profile. They do not certify cloud backup.
- **Menu** means a native player displayed the test profile. **Local** means the rule and receipt store need no service. **Fixture** means a separate visual executable displayed a simulated award. A dash means untested. No row has a new unassisted gameplay unlock. Training has historical game-result evidence and a separate captured-state unlock test.
- The leftmost identifier is the stable receipt name. Names in the source column are C++ functions.

| ID | Name | Requirement | Source | State | Positive | Negative | Duplicate | Persistence | Standalone | RecompLauncher | Offline | Visual | Gameplay | Limitation |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| a-duelists-first-day | A Duelist's First Day | Finish a tutorial lesson. | lesson | Rule | Logic | Logic | Pass | Pass | — | — | Local | — | — | Need natural completion distinct from early exit and stream prefetch. |
| pick-a-color | Pick a Color | Choose a starter deck. | starter | Rule | Logic | Logic | Pass | Pass | — | — | Local | — | — | Confirm and Info share UI. Need a committed starter identity. |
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
| color-scholar | Color Scholar | Finish the available tutorial lessons. | lesson | Rule | Logic | Logic | Pass | Pass | — | — | Local | — | — | Five distinct completions required. Same early-exit issue as the first lesson. |
| stones-along-the-way | Stones Along the Way | Complete all verified Mana Stone progression milestones. | campaign | Rule | Logic | Logic | Pass | Pass | — | — | Local | — | — | Need full required mask, including later areas. Six measured stones are insufficient. |
| a-journeys-end | A Journey's End | Finish the main campaign. | campaign | Rule | Logic | Logic | Pass | Pass | — | — | Local | — | — | Need the campaign ending flag and a negative for leaving or viewing credits. |
| three-ways-to-win | Three Ways to Win | Win Training with three different single-color decks. | training_win | Rule | Logic | Logic | Pass | Pass | — | — | Local | — | — | Need stable single-color deck identities across matches and edits. |
| held-the-line | Held the Line | Win a replayable duel after starting one of your turns at 5 life or less. | Duel::finish | Rule | Logic | Logic | Pass | Pass | — | — | Local | — | — | Need the player turn boundary and verified replayability. A mid-turn low is insufficient. |
| dreamcast-planeswalker | Dreamcast Planeswalker | Earn the other 23 base trophies. | evaluate | Rule | Logic | Logic | Pass | Pass | — | — | Local | — | — | All 23 other receipts required. Wait for all to be attainable. |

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

The local store keeps the original per-ID directories under "Local trophies/v1" beside settings.ini. Only a successful new directory creation queues a notice. A malformed file in place of a receipt is preserved and does not count. There is no second writable trophies.json requiring reconciliation. Settings, trophy receipts and VMU data are independent.

The standalone Builder can use its prepared portable recompdata folder or a separate local profile. Easy Setup supplies its own data directory. Both paths use the same settings-relative store. To retain awards on a manual transfer, close the game, back up both profiles and include the entire Local trophies directory, **including empty directories**. Copy only within one intended profile. A VMU-only copy does not carry receipts. The shipped launcher manifest lists the VMU only. Cloud transfer and conflict resolution remain unqualified. No external account or launcher service is needed for local awards.

## Evidence and open checks

The Windows 10 development build displayed five test receipts in the portable RecompLauncher 0.95.0-beta.1 client and on direct restart using the same profile. These tests used the native player launched from the client, with its external catalog service unavailable. They did not test installation from the live catalog. The separate visual fixture showed all five badges in sequence. A scripted click opened the tab and keyboard and SDL gamepad events changed the focused row. Physical controller handoff and adaptive prompts still need review.

The Training test replays captured game data. The campaign test combines historical save differences with simulated result transitions. Assisted outcomes remain ineligible as proof of ordinary gameplay. Check real reward timing before release. No campaign match or complete playthrough was required for the tests.

Both 4,200-frame idle runs produced zero awards, guest traps and VMU writes. With Attract Demo Off the game stayed at the title. With it On the demo reached its own selector. In the On run the configured F8 key entered 2× speed and returned to 1× on release. This is a negative eligibility check. A real scoring duel during fast-forward and physical R3 input remain unverified.
