# Fin-gui

iOS-first Geometry Dash mod menu for Geode.

- Geometry Dash target: 2.209
- Geode SDK: 6.1.0
- Platform: iOS arm64
- UI: Dear ImGui via gd-imgui-cocos
- Mod ID: `jrtv.fin-gui`

## Build

Push to `main` or run **Build Fin-gui (iOS)** from GitHub Actions. The workflow uses the Geode build action and uploads the generated `.geode` artifact.

## Foundation build contents

- Dear ImGui panel with touch-oriented tabs
- Gothic gold theme and selectable accent presets
- Custom accent color picker
- Saved preferences
- Live FPS and tap-per-second counters
- Main-menu entry button

## Next implementation stages

TPS scheduling, Click Between Frames, No Clip, Auto Collect Coins, Instant Complete, best-run/progress overlays, icon effects, a gradient editor, and the remaining gameplay/QoL modules.

Gameplay controls currently shown as staged switches are UI placeholders until their corresponding iOS hooks are implemented and validated. They are not active cheats in this foundation build.
