# AutoPebble-Pebble-app

## Project dashboard

Reviewed 2026-12-17 (communication candidate CI passed; no new hardware tests).

| Work | Status / next step |
| --- | --- |
| Pebble Time 2 / Emery port | Hardware-validated production source on [pebble-time-2](https://github.com/pacobyte/AutoPebble-Pebble-app/tree/pebble-time-2). Read the [concise port handoff](https://github.com/pacobyte/AutoPebble-Pebble-app/blob/pebble-time-2/docs/pebble-time-2-port.md); load the [renderer/CI reference](https://github.com/pacobyte/AutoPebble-Pebble-app/blob/pebble-time-2/docs/pt2-technical-reference.md) only for relevant implementation work. No repeat physical testing required absent a relevant code change or new issue. |
| Production PBW | Post-promotion CI run [#83](https://github.com/pacobyte/AutoPebble-Pebble-app/actions/runs/33205542980) passed; the recorded artifact is no longer listed for download. No GitHub release exists here. Rebuild from the documented validated source if recovery is needed; verify build provenance and licensing before distribution. |
| Communication hardening | Isolated [candidate](https://github.com/pacobyte/AutoPebble-Pebble-app/tree/pt2-communication-hardening); [CI #101](https://github.com/pacobyte/AutoPebble-Pebble-app/actions/runs/50081305308) passed compilation, expanded synthetic lifecycle/Back ACK tests and existing emulator gates. Live transport/device acceptance and permitted PBW distribution pending; no promotion. See port handoff. |
| Typography | [Issue #8](https://github.com/pacobyte/AutoPebble-Pebble-app/issues/8): standalone [Font Lab](https://github.com/pacobyte/AutoPebble-Pebble-app/tree/pt2-font-lab/experiments/pt2-font-lab) tested on PT2; Source Sans 3 preferred, integration deferred. Keep Raster Gothic and existing Tasker font choices. Anti-aliased rendering research remains open. |
| Future enhancements | [Open issues](https://github.com/pacobyte/AutoPebble-Pebble-app/issues): touchscreen, optional sound, ActionBar icons and polish. Not blockers for the validated port. |

The inherited default branch remains unchanged as an executable baseline; this README points to the maintained PT2 branch without requiring branch navigation. Historical prototype and hardware-fix branches are not current production sources. [AGENTS.md](AGENTS.md) governs future work.

The watch app interoperates with the Android AutoPebble companion and Tasker. Tasker-side automations are maintained independently; preserve the existing UUID, AppMessage protocol and caller-selected font behavior. No private automation details belong here.

Public distribution remains undecided: source/icon licensing was unresolved in the initial audit. Do not publish a replacement PBW or stable release without resolving that question. The currently installed app version is not inferred from CI records.

## Inherited upstream README (historical context)

# AutoPebble-Pebble-app

This is an archive of the the AutoPebble Pebbble app's code that joaomgcd is no longer mantaining. Original https://apps.rebble.io/en_US/application/52d1e5957c0c7321a8000008?section=watchapps&dev_settings=true

Additional Features/Improvements by Mediocre-Put2826:

  * Pebble round support
  * color support whilst preserving black and white support
  * Russian text support

PBW downloads https://github.com/clach04/AutoPebble-Pebble-app/releases/tag/tweaks

Requires companion app for Android as well as Tasker

  * https://joaoapps.com/autopebble/
      * https://play.google.com/store/apps/details?id=com.joaomgcd.autopebble
  * https://play.google.com/store/apps/details?id=net.dinglisch.android.taskerm

For more details see:

  * https://www.reddit.com/r/pebble/comments/sxtrwd/autopebble_version_with_fixes_for_pebble_time/
  * https://apps.rebble.io/en_US/application/52d1e5957c0c7321a8000008?query=autopebble&section=watchapps
  * https://joaoapps.com/autopebble/

## Pebble Time 2 / Emery port

Active PT2 work is on the `pebble-time-2` branch. The port adds native `emery` / 200×228 support while preserving the existing AutoPebble UUID, AppMessage protocol, Android companion behavior, and Tasker-facing semantics. The PT2 Quick Screen now uses a native Pebble `ActionBarLayer`; Emery interaction/lifecycle hardening and a Chalk non-ActionBar regression both pass in CI.

See **[docs/pebble-time-2-port.md](docs/pebble-time-2-port.md)** for current status, design decisions, emulator/CI testing, curated screenshots, and remaining physical-watch/release work.

## Resources

  * https://www.reddit.com/r/pebble/comments/2uv35t/app_autopebble_im_blond_so_stupid_please_help_me/
  * https://github.com/clach04/AutoPebble-Pebble-app/wiki
 
