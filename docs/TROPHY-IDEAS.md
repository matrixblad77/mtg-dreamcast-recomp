# Trophy ideas

See the [development matrix](TROPHY-VERIFICATION.md) for current implementation and test coverage. The published beta has one trophy. The completion trophy uses the Platinum tier. No entries were marked hidden in the recovered plan.

The milestone covers **24 trophies** across normal progression, approachable challenges and completion. 24 of 24 have native event readers in development. Standalone and RecompLauncher use the same local trophy system. A locked-disc, imported-data test confirmed the Training victory for **Practice Pays Off**. Full verification is still in progress.

On January 1, 2027 the owner approved adapting Ready for Rematch. The original proposal required another Training win against a different opponent. Training always uses the same trainer and selects from multiple decks. The revised objective requires two distinct opposing main decks. Existing receipts and the trophy ID stay the same.

## What the examples suggest

- Xbox 360's *Magic 2014* had **30 base achievements** and eight more in DLC. “Skilled Tactician” rewards solving a challenge and “Spellbook Complete” rewards developing one deck. Xbox announced up to 30 achievements for the later Xbox Live Arcade policy. [Xbox list](https://www.trueachievements.com/game/Magic-2014-Duels-of-the-Planeswalkers/achievements) · [Xbox Wire policy](https://news.xbox.com/en-us/2012/03/12/xbox-live-arcade-gamerscore-policy-change/)
- PS3's *Magic 2014* has **22 listed trophies including expansion content**. PlayStation's trophy tiers give us Bronze, Silver and Gold for different milestones and a potential completion trophy. [PS3 list](https://www.playstationtrophies.org/game/magic-the-gathering-duels-of-the-planeswalkers-2014/trophies/) · [PlayStation trophy grades](https://www.playstation.com/en-us/support/games/how-to-earn-trophies-on-playstation--consoles/)
- *Slay the Spire* lists **46 achievements on Steam** and **46 trophies on PS4**. The PS4 set uses “Eternal One” for completion. “Minimalist” is a focused deck-building challenge. Our deck challenge can reward a regular edited deck, with an easier bar. [Steam listing](https://store.steampowered.com/app/646570/Slay_the_Spire/) · [PS4 list](https://www.playstationtrophies.org/game/slay-the-spire/trophies/)
- The existing Dreamcast RetroAchievements set has **100 base achievements**. Its named-opponent goals and entries like “Collection: Tornell Starter” are useful ideas. The draft uses a few story duels and ordinary new-card pickups, with the full collection left out of the requirements. [Dreamcast set](https://retroachievements.org/game/6564)

## Proposed names and unlocks

| Tier | Name | Draft condition |
|---|---|---|
| Bronze | A Duelist's First Day | Finish a tutorial lesson. |
| Bronze | Pick a Color | Choose a starter deck. |
| Bronze | Mana on the Table | Play your first land in a regular duel. |
| Bronze | The Spell Is Cast | Resolve your first nonland spell. |
| Bronze | First Strike of the Journey | Deal combat damage to the opponent. |
| Bronze | Practice Pays Off | Win a Training duel. |
| Bronze | Paper and Plans | Save your first legal deck edit. |
| Bronze | Room in the Binder | Obtain your first new card from a duel. |
| Bronze | Outside the Gates | Reach the first campaign town after Magic Heart. |
| Bronze | A Trial Answered | Win your first campaign duel. |
| Silver | A Stone Awakens | Earn your first Mana Stone through ordinary play. |
| Silver | Ready for Rematch | Win Training against two different opposing decks. |
| Silver | A Deck of Your Own | Win a duel using a deck you edited. |
| Silver | More Than One Color | Win a duel with a legal deck containing spells of two colors. |
| Silver | Over Their Heads | Win a duel after dealing combat damage with a flying creature. |
| Silver | The Right Reply | Win a duel after one of your spells removes an opposing creature. |
| Silver | Safe Passage | Win a duel after blocking at least once. |
| Silver | The Harkoon Trial | Win the Yeluk campaign fight against Harkoon. |
| Silver | Color Scholar | Finish the available tutorial lessons. |
| Gold | Stones Along the Way | Complete all verified Mana Stone progression milestones. |
| Gold | A Journey's End | Finish the main campaign. |
| Gold | Three Ways to Win | Win Training with three different single-color decks. |
| Gold | Held the Line | Win a replayable duel after starting one of your turns at 5 life or less. |
| Platinum | Dreamcast Planeswalker | Earn the other 23 base trophies. |

Use ordinary game progress for most unlocks. Challenges must be retryable. A missed scene, cut-off quest, inaccessible opponent, or one-time reward must have a reachable path before its trophy can go into the base set. Avoid rare drop grinds, online requirements and forced repeat playthroughs. Where the launcher has no completion tier, the completion event can still be represented as a normal achievement after both implementations are verified.

## Evidence to keep during campaign tests

In the normal campaign test record, note the opponent, whether the win was assisted, the result and rewards, and what changed after save and reload. Keep one-time story or Mana Stone trophies as proposals until the event is confirmed through eligible gameplay. Reuse verified game events for optional launcher achievements after checking the current RecompLauncher SDK and metadata format. Keep trophy eligibility and ordinary VMU saving independent.

The Murg replay against Vice observed unblocked combat damage and a successful block during normal play. The duel ended in defeat. Win-dependent trophy conditions and unlocks remain unverified. [Vice verification](STATUS.md#murg-vice-live-duel-resume)

## In-game trophy notification

When **Practice Pays Off** is earned, briefly show an original badge and trophy name in a screen corner that clears life totals, card text and menus. Play a short original chime at a comfortable level. Let the player mute the chime or hide popups independently. Use the same verified result for the optional launcher award, and check that using both systems only produces one notice.

## Offline cheats and trophies

The planned English v1.2 cheat menu will keep the normal save intact. Before you enable a cheat, the game preserves a checkpoint and uses a separate temporary copy for cheat play. Trophies pause during that play. **Return to normal play** reloads the checkpoint on the same slot and restores eligibility for future trophies. Already-earned trophies stay earned. Show which progress will be discarded before starting, and label cheat save states so loading one cannot replace normal progress.

Max Payne 3 resumes achievements when the player returns to normal single-player play. GTA V Story Mode pauses trophies for the cheat session and clears the restriction after a restart or reload. [Rockstar on Max Payne 3](https://support.rockstargames.com/articles/7tBWjfdCaiydiMyYVfgPwQ/information-about-cheats-in-max-payne-3-single-player) · [GTA V Story Mode cheat behavior](https://www.gtabase.com/grand-theft-auto-v/gta-5-cheats-pc-full-list-of-cheat-codes)


## Planned controller playthrough and trophy observation log

The owner plans to continue the campaign from the latest save using a controller and normal game rules. During that playthrough, record where the proposed trophy conditions occur. The purpose is to preserve gameplay evidence for later trophy implementation and reduce the need for another full campaign run. This is **observation only**; it does not implement or unlock the draft trophies.

Before the run, identify the exact game build and preserve an untouched backup of the current VMU/profile. Continue from the existing campaign checkpoint. Do not restart already completed areas, use cheats/save states, force wins or inject rewards to trigger a draft condition. Keep notes brief so the playthrough can continue naturally.

For each relevant event, record:

- **When and where:** date/time or game/frame reference, campaign area, town or opponent.
- **What happened:** exact action, card, duel result, reward or progression event.
- **Draft match:** the trophy name and proposed condition from the table above.
- **Eligibility context:** normal or assisted play; controller and build used.
- **Persistence:** whether the result/reward/unlock survived a save and reload, but only when that was actually checked.
- **Evidence:** screenshot, video timestamp, log or test report reference, stored privately where it contains game-derived material.

Use these observation labels:

| Label | Meaning |
|---|---|
| **Observed** | The gameplay condition occurred during the playthrough; the corresponding trophy is still only a proposal unless its implementation is separately verified. |
| **Already verified** | Existing evidence already proves the condition or game event; cite the existing test rather than repeating it. |
| **Not encountered** | The controller playthrough did not naturally reach this condition. |
| **Separate test needed** | The condition needs a focused replayable test after the campaign run. |

### Session event log

Add rows as events are observed. Do not pre-fill results or assume all 24 candidates will occur during one campaign playthrough.

| Date / time or frame | Area / opponent | Observed game event | Draft trophy match | Normal / assisted | Reward or save/reload result | Evidence reference | Observation |
|---|---|---|---|---|---|---|---|
| — | — | — | — | — | — | — | Not yet run |

### Candidate conditions that may need separate tests

A campaign completion run will not necessarily cover every proposal. In particular, three different single-color Training wins, a second opposing Training deck, a low-life victory and some specific deck/card challenges may require separate targeted tests. Mark these **Separate test needed** if they are not naturally encountered. Do not replay the campaign or force conditions solely to complete this table.

The first offline trophy, **Practice Pays Off**, is already implemented and has its own verified Training-win test. Do not count other observed events as implemented trophies. After the playthrough, use the evidence to revise the 24-trophy draft and design the smallest possible targeted tests before implementation.
