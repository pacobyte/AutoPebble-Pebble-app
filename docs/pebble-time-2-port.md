# Pebble Time 2 / Emery port — Current handoff

**Reviewed 2026-12-15; documentation only.** Hardware-validated production source on `pebble-time-2`; inherited default branch remains separate. No additional physical testing absent relevant code changes or new hardware issues. Exact installed PBW unconfirmed.

## Active communication hardening — Dec 17

- Isolated [candidate branch](https://github.com/pacobyte/AutoPebble-Pebble-app/tree/pt2-communication-hardening), tested commit `4d9446aa28da879c51b07c1d9da8a9cb49436d92`: [CI #101](https://github.com/pacobyte/AutoPebble-Pebble-app/actions/runs/50081305308) passed production compilation, existing Emery/Chalk gates and synthetic multipart receive interruption, orphan rejection, subsequent receive, delayed Back ACK (both parent-refresh orderings and already-closed origin), and injected failure handling. Final review corrected the late-ACK origin-removal edge case found after CI #100. Earlier CI failures were SDK/CLI mismatch and compilation errors, corrected on the candidate branch only.
- Inherited lifecycle and AppMessage weaknesses addressed; actual field timeout cause remains unconfirmed. Synthetic tests do not exercise live phone/Bluetooth transport. No device validation or promotion; candidate PBW upload intentionally skipped pending licensing/distribution decision. Next: arrange a personal-use local test build and verified rollback, then consolidated hardware acceptance. Keep existing Tasker behavior and validated executable baseline.

## Validated baseline and recovery

- Hardware candidate: [CI run #80](https://github.com/pacobyte/AutoPebble-Pebble-app/actions/runs/33033381156), commit `1d3d13fcee71f5e1d4d207384ffd47fa7b7a9648`. PT2 install/launch, List navigation/rendering, Quick geometry, Up single / Select long / Down double-click (each exactly once, no unintended actions), Text rendering/scroll, watch-to-Tasker routing all passed. Sleep tracking handoff/no overlay separately accepted.
- Promoted via PR #3, commit `08b3df57b3a13c309008d2f5ac8a4933968ec64c`; [production CI #83](https://github.com/pacobyte/AutoPebble-Pebble-app/actions/runs/33205542980) passed all builds and emulator gates. PBW SHA-256 `263bc45b5fb0188b342f590831b52c00d6590d0e25f6715de362e1f4871141e8`. Compared with run #80: platform binaries differed only in embedded build timestamp; resources and sizes unchanged.
- Run #83 artifact no longer listed as of Dec 3; no release then available. Rebuild exact validated source if needed, verify provenance; matching source does not guarantee byte-identical binary. Rollback: community-modded Classic Pebble menu color v1.11 PBW, SHA-256 `4b102bd3d0924b8c045888f9141a65bd16faddf9377d921f2931377fb180e0cd`.

## Compatibility and engineering constraints

Preserve UUID `1b2d45a5-c00a-4f89-b567-4cf4d2d78b2f`, companion compatibility, AppMessage protocol, Tasker semantics and caller-supplied font/row/title settings. Targets emery (200×228), aplite, basalt, chalk. Native ActionBar on wide rectangular watches only; Chalk must remain isolated. Keep hardware-proven vertical glyph headroom, native button subscriptions, legacy behavior and CI-only demo separation. Emulator double-click injection failed with both providers; physical multi-click passed. Retest physically only when relevant.

[Renderer and CI technical reference](pt2-technical-reference.md) — read relevant sections when changing implementation.

## Remaining decisions

- [Typography #8](https://github.com/pacobyte/AutoPebble-Pebble-app/issues/8): Source Sans 3 preferred; keep Raster Gothic and existing mappings. Integration deferred because fixed Android picker; no repeat font audition. Anti-aliasing independent.
- Optional future work: touchscreen #4, sound #5, ActionBar icons #6/#7. Not port blockers. Tasker-side Control Hub is separate.
- Preserve upstream attribution: João Dias → clach04 community fork / Mediocre-Put2826. No explicit software license found in initial audit; resolve source/icon/font licensing before redistribution. Decide public/private distribution and PR #1/default branch strategy only with approval. Do not publish a new PBW as part of docs work.

[Original full handoff](https://github.com/pacobyte/AutoPebble-Pebble-app/blob/6ef18e6ff044dcb8a878a82e421eff4965d89d84/docs/pebble-time-2-port.md) contains complete development/test history and exact evidence; historical only. Update this handoff and default-branch dashboard after meaningful changes.
