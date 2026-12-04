# Development status

![Windows Alpha progress dashboard](assets/progress.svg)

## How progress is counted

Each percentage is the number of verified passing items divided by the number of required items in that checklist, rounded to the nearest whole percent. There is no aggregate completion score. Areas without a defined checklist or comparable coverage are marked **Not yet measured**. The [status data](progress.json) holds the checklist IDs and passing items.

| Checklist | Verified |
|---|---|
| Core Alpha smoke | **3/3 (100%)**. Title menu, new VMU save, and fresh-process reload. |
| Historical loading freeze | **3/3 (100%)**. Deck Building reached Edit, Training passed the coin toss and opened Card Text, and the no-input demo played a land. |
| Native external modules | **0/7 (0%)**. Seven known `MODULE/*.BIN` files. A pass requires native dispatch for the module and a verified loading/execution test without the fallback masking missing code. The Alpha uses the interpreter for disc-loaded code. |

The freeze percentage applies to the three historical routes on the English v1.2 source Alpha. Save reload is tracked separately. Campaign completion, per-card behavior and broad hardware compatibility are still open.

## Milestones and to-do

| Status | Milestone |
|---|---|
| Verified on one Windows PC | Source Alpha boots, title menu responds, a new VMU persists across launches, and the three historical freezes pass regression checks. |
| Verified on one Windows PC | Windows setup preview 2 built the Alpha from a fresh folder using the wizard’s build script. The project owner separately reported successful limited Training play. |
| In progress | Mapped the runtime disc interfaces and tested a read-only prototype to verify track layout and file integrity. Next compare imported reads against the disc-backed runtime. |
| Upcoming | Add one-time import, then verify offline launch and rebuild with the source GDI unavailable. Keep the current image-backed launch available during testing. |
| Upcoming | Identify and verify native overlay dispatch. The current interpreter keeps sampled modes playable. |
| Planned | Ship a prebuilt portable Windows ZIP and evaluate an installer with the same data import. |
| Planned | Validate controls, remapping and settings persistence, then true 16:9. Assess upscaling, fast-forward and save states individually. |
| Planned | Verify duel outcomes as achievement events for optional RecompAchievements. Evaluate optional RecompLauncher Easy Setup separately. |
| Later | Human-reviewed translation polish, an existing-card deck format, and additional mod tools after the game formats are understood. |

See the [changelog](../CHANGELOG.md) for completed work and the [Windows setup guide](WINDOWS-SETUP.md) for the current Alpha.
