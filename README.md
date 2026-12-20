# Fin-gui

iOS-first Geometry Dash mod for Geode.

- Geometry Dash target: 2.2091
- Geode SDK: 6.1.0
- Platform: iOS arm64
- UI: Dear ImGui via gd-imgui-cocos
- Mod ID: `jrtv.fin-gui`
- Current version: 0.2.0

## Current working features

- Touch-friendly centered control panel with sidebar navigation
- Gradient header and Gothic-inspired dark theme
- Accent theme presets and custom accent color
- Saved FPS overlay preference
- Live FPS counter
- Main-menu F entry button

## In progress

Player collision/gameplay hooks, built-in Click Between Frames, TPS/input scheduling, practice utilities, icon effects, and live gameplay statistics are not yet implemented. Their sections intentionally do not expose fake switches. They will be added in tested batches.

## Build

Push to `main` or run **Build Fin-gui (iOS)** from GitHub Actions. The workflow uses the Geode build action and uploads the generated `.geode` artifact.
