# Offline iOS upstream sync checkpoint — 2026-12-13 (KST)

This is a checkpoint, not a completed upstream merge. Only the personal
`ios-port` branches are changed. Online play, rooms, watching, update checks
that call external services, and their dependencies/UI stay out of all three.
VF2 stays Model 2 only (no Kids); VF3 stays Revision D only (no Team Battle).
Preserve the iOS touch/Guide/rumble, lifecycle, display, and interpreter paths.
No IPA packaging, game data, or device gameplay tests were performed here.

| Game | Upstream inspected | Checkpoint | Applied in the offline iOS port |
| --- | --- | --- | --- |
| VF1 | `d88cd44` | `8db9897` | TGP GPIO reset; CRT colour/gamma; fight HUD; arcade shadows; Dural palette; local versus-round default; display pacing, V-Sync and smooth-motion picture limits; second bindings. |
| VF2 | `09b609e` | `ffbbd00` | SCSP tempo; CRT colour/gamma; fight HUD; local versus stage choice; fight switches and Jacky's bird; arcade debug mode; display pacing, V-Sync and interpolation limits; second bindings. |
| VF3 | `dbfefaa` | `a9675f4` | Wolf dust/floor; local stage select; attract marker; SCSP reverb; beach texture and spotlight fixes; backdrop height/map extension and transition masking; HUD/gamma; arcade debug mode; display pacing, V-Sync and smooth-motion picture limits; second bindings. |

Open integration: common menu localization (including Korean), free camera,
exact upstream picture-limit parity (VF2's interpolation limit does not cap the
original game frames), VF2 random/seeded fighters and their offline rendering,
and VF3 widescreen select fills and Revision D Dural options. Reconcile the
remaining upstream renderer and game changes against the iOS paths; do not
assume this short list is the complete remaining delta. Desktop-only window
management, external services and non-iOS build targets must not be exposed in
the iOS UI. Where an upstream commit mixes features, reconcile the offline
parts without importing online, Kids or Team Battle code.

Compile-only results should be taken from the linked SHA's GitHub Actions, not a
prior SHA. Even a successful build does not certify gameplay, iPhone frame rate
or haptics; those require on-device testing with the player's own data.
