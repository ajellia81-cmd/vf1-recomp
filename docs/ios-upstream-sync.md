# VF1 offline iOS sync, 2026-12-14

Base: the previously shipped iOS branch `eafbbef`; inspected original main
`d88cd44` (original fork point `ae7d6f6`). This branch contains no online,
room, watching, update-check or networking UI/client code.

Added or reconciled for the iOS port:
- Upstream offline menu translations for 13 languages and an immediate Game >
  Menu language selector; Korean translations and glyphs for iOS-only rows,
  help, and native touch buttons. Choice is separate from the ROM language.
- Upstream Model 1 free-camera transform and clipping, with desktop or
  iPhone pad/touch input, and offline-only Display navigation.
- Native-picture frame limit while interpolation is off, safe 60 Hz default
  when the display rate is unknown, wider aspect safety cap and 1x runtime
  CPU fallback without persisting the temporary fallback quality.
- Pad reopen/retry without resetting the still-connected controller, resume
  pacing and stale-audio reset, local-only startup log toggle, software RmlUi
  rendering corrections, and offline random-select portrait fixes.

Already present in the preceding iOS build: TGP GPIO reset, default local
versus rounds, CRT/gamma, fight HUD, arcade shadows, both Dural palettes and
their newer shading rules, V-Sync measured presentation, and second bindings.
Desktop-only windowing, platform backends, external services, network-state
serialization and ROM game text translation were not imported.

No physical iPhone or game ROM is needed for the locale contract test;
layout, live controller response and actual game timing still need device
testing. The standard iOS tests and device compile should be checked per SHA.
