# PT2 renderer and CI — technical reference

Read [current handoff](pebble-time-2-port.md) first. The following retained design notes describe the validated port, not a pending roadmap. Full source lineage, historical milestones, physical test output and hashes are in the [original handoff](https://github.com/pacobyte/AutoPebble-Pebble-app/blob/6ef18e6ff044dcb8a878a82e421eff4965d89d84/docs/pebble-time-2-port.md).

## Target platforms

- Primary new platform: `emery` / Pebble Time 2
- Native PT2 display: 200×228
- Legacy targets retained: `aplite`, `basalt`, `chalk`

`package.json` includes all four targets, and the current RePebble SDK compiles them successfully.

## Screen inventory

The active AutoPebble content UI consists of three screen types:

1. **List**
2. **Quick Screen**
3. **Text Screen**

There is also startup/tutorial UI. `SETTINGS` is a command type that changes persisted behavior rather than displaying another content screen. An old `INDIVIDUAL` screen type constant remains, but this fork has no active implementation/dispatch for it. `detailView.c` is commented-out legacy code and `listView.c` is not another active screen.

## Important fixes made during the port

### Compiler/correctness

The modern compiler exposed a real inherited out-of-bounds bug:

- List capacity is 30.
- `AutoPebbleList.cellSizes` was only 20 elements.
- Initialization wrote indices 20–29 past the end of the array.

The array now contains 30 entries.

A separate inherited Text Screen helper bug was fixed: the Text Screen replacement path previously allocated the wrong screen object type.

### List

PT2 defaults use:

- Gothic 18 for normal rows instead of Gothic 14
- 32 px default rows instead of 25 px

Explicit caller-provided fonts and cell sizes still win. Legacy-width watches retain legacy defaults. The default menu index now initializes both `section = 0` and `row = 0`.

### Quick Screen

The production PT2 Quick Screen now uses Pebble's native `ActionBarLayer` on wide rectangular watches.

Final PT2 behavior:

- full-height native right-edge ActionBar; its frame is not manually resized or shortened
- native ActionBar button press animation/highlighting
- Up / Select / Down app resources aligned to the three physical buttons
- action-label centers aligned to the native Emery ActionBar centers at approximately y = 54 / 114 / 174
- preferred action-label font: Gothic 28 Bold
- automatic fallback to Gothic 24 Bold only when 28 Bold will not fit the 58 px action region
- explicit caller-supplied `textFont` remains authoritative
- optional title/context uses Gothic 18 Bold by default and does not recreate the old colored title banner
- no-title layouts are supported
- labels wrap and clip inside the available content region

The ActionBar click provider preserves the existing AutoPebble single-click, long-click, and multi-click subscriptions. No AppMessage or Tasker protocol changes were made.

The native ActionBar path is intentionally limited to wide **rectangular** watches. Chalk is also 180 px wide, so width alone is not used as the discriminator. Chalk retains the existing adaptive round Quick Screen layout and does not instantiate the ActionBar.

The current Up/Select/Down bitmaps are app resources rather than firmware-provided icons. They are neutral positional/Pebble-style indicators; arbitrary AutoPebble action text cannot safely be mapped to semantic icons without additional information. A backward-compatible optional per-button icon parameter may be considered later, but only after the core port is fully proven on hardware. Do not infer icon semantics from action labels and do not extend the protocol merely for cosmetics during stabilization.

### Text Screen

The legacy fixed 144 px title width was removed.

The PT2 layout uses:

- full native width
- a fixed title
- body-only scrolling
- small horizontal body padding on the wider display
- pagination-aware text layout and page scrolling on PT2, preventing page boundaries from cutting through glyphs

Legacy rectangular platforms keep their previous scrolling behavior where practical.

## Emulator and CI strategy

The repository contains a GitHub Actions build workflow plus a CI-only emulator harness.

The normal production PBW is built first. The CI harness then creates a disposable emulator-only build that drives the real production screen renderer. Synthetic demo behavior is not included in the production PBW.

Earlier hardening covered the three content screens, including List input/selection, Text scrolling/paging, long labels, titles, no-title Quick layouts, and explicit legacy overrides.

The final ActionBar gate additionally verifies on Emery:

- the production Quick renderer actually creates the native ActionBar
- title and no-title rendering
- single-click dispatch through the ActionBar provider
- long-click dispatch through the ActionBar provider
- native held-button visual feedback
- stacking a second Quick Screen, selecting from it, popping it, and restoring the first screen/provider correctly

A separate Chalk emulator regression verifies that the production Quick renderer reports the native ActionBar inactive and captures a round Quick Screen reference screenshot.

GitHub Actions run #72 (`32742112334`) on production commit `9f5bd3b6d63d3dc6d2643513582cda7050bc1ac8` passed the production build, Emery ActionBar hardening diagnostics, and Chalk isolation regression.

After the first physical PT2 install exposed vertical glyph clipping in the Quick Screen title and action labels, hardware-fix branch `pt2-hardware-fixes` added deliberate vertical render headroom instead of sizing layers tightly to emulator-reported glyph bounds. The exact observed `Media Volume / +5% / Nothing Playing · --% / -5%` case is now reproduced in CI. The same hardware-aware title headroom was applied to the PT2 Text Screen after source review showed similarly tight Gothic 18 Bold title geometry.

GitHub Actions run #80 (`33033381156`) on commit `1d3d13fcee71f5e1d4d207384ffd47fa7b7a9648` passed the production build, existing Emery ActionBar gates, Chalk isolation regression, and new Emery screenshots for Quick, Text, and List. These emulator images are clean, but because the original clipping was hardware-only they reduce risk rather than proving the physical fix.

Synthetic xdotool double-click injection was investigated separately. The same double-click failure occurred with AutoPebble's inherited direct Window click provider and with the ActionBar provider, while single and long clicks passed. The ActionBar was therefore not the cause. Existing multi-click subscriptions remain unchanged; multi-click requires physical rather than emulator validation when relevant; the consolidated run #80 physical test subsequently passed.

A phone-less emulator initially made long tests nondeterministic because production AutoPebble responds to Bluetooth disconnects by closing its windows. The CI-only demo therefore avoids production phone/Bluetooth startup and uses a harmless keeper window to keep the app active. Production Bluetooth behavior was not changed.

Transient screenshots and logs from routine CI runs should remain GitHub Actions artifacts rather than being committed to Git.

## Curated visual references

Only durable reference images are kept in `docs/screenshots/`.

### Initial native Emery launch

![Initial native Emery launch](screenshots/emery-baseline.png)

### Current PT2 List

![Current PT2 List](screenshots/pt2-list.png)

### Current PT2 Quick Screen

![Current PT2 Quick Screen](screenshots/pt2-quick.png)

### Current PT2 Text Screen

![Current PT2 Text Screen](screenshots/pt2-text.png)



## Maintenance

Retain curated screenshots; keep transient CI logs/images in Actions artifacts. Never put private automation data or secrets in this public repository.
