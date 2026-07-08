# Building Highh Studio

This scaffold requires a real desktop toolchain — it will **not** build inside
a restricted/no-network sandbox. Set it up locally as follows.

## 1. Prerequisites

| Tool | Version | Notes |
|---|---|---|
| CMake | ≥ 3.21 | build system |
| A C++20 compiler | GCC 12+, Clang 15+, or MSVC 2022 | |
| vcpkg | latest | dependency manager |
| Qt 6 | ≥ 6.5 | Core, Quick, QuickControls2, Multimedia, Widgets |

## 2. Install dependencies via vcpkg

```bash
git clone https://github.com/microsoft/vcpkg.git
./vcpkg/bootstrap-vcpkg.sh   # or .bat on Windows

./vcpkg/vcpkg install ffmpeg opencv4 nlohmann-json spdlog sqlite3 gtest
```

Qt 6 is usually easier to install via the official Qt online installer
(https://www.qt.io/download-qt-installer) or your OS package manager
(`apt install qt6-base-dev qt6-declarative-dev`, `brew install qt6`) rather
than vcpkg, since it needs the QML tooling.

## 3. Configure and build

```bash
cd highh-studio
cmake -B build -S . \
  -DCMAKE_TOOLCHAIN_FILE=<path-to-vcpkg>/scripts/buildsystems/vcpkg.cmake \
  -DCMAKE_PREFIX_PATH=<path-to-Qt6>/lib/cmake

cmake --build build --config Release -j
```

## 4. Run tests

```bash
ctest --test-dir build --output-on-failure
```

## 5. Run the app

```bash
./build/app/HighhStudio
```

## What's implemented vs. stubbed

**Implemented and functional** (given the toolchain above):
- Media probing via libavformat (`media/MediaProbe`)
- Timeline data model: tracks, clips, split/ripple-delete/undo-redo (`timeline/`)
- Keyframe interpolation (`timeline/Keyframe.h`)
- Rule DSL parser matching the spec's grammar (`automation/RuleParser`)
- Scene-change detection via HSV histogram comparison (`automation/SceneDetector`)
- Silence detection via decoded PCM amplitude (`automation/SilenceDetector`)
- Beat detection via energy-novelty over decoded audio (`automation/BeatDetector`)
- Frame decode + basic compositing for preview (`playback/`)
- Effects: Blur, Color Correction (brightness/contrast/saturation/exposure/gamma), Vignette
- Transitions: Fade, Dissolve
- Project save/load to JSON + SQLite asset cache (`engine/ProjectManager`)
- Plugin loader (dlopen/LoadLibrary based) (`plugins/`)
- Export presets for YouTube/Instagram/TikTok/LinkedIn (`exporters/`)
- GoogleTest unit tests for timeline ops, rule parsing, keyframes

**Structurally complete but with a marked TODO** (correct FFmpeg encode
sequence is in place; the per-frame compositor call is not, since it needs
a `Compositor` class shared between `PlaybackEngine` and `RenderEngine`
rather than duplicating logic in both — see `renderer/RenderEngine.cpp`):
- Final render-to-file frame compositing (effects/transitions applied per frame)

**UI shell only** (QML files exist and bind to `AppController`, but need a
real `FileDialog` wired up and list models for the media bin / timeline
clips instead of the placeholder `ListView`/`Repeater` models):
- `app/qml/*.qml`

**Not yet started** (explicitly out of scope for this first scaffold —
natural next modules to add, each following the same `IEffect`/`ITransition`
pattern already established):
- Motion detection (optical flow) / brightness analyzer feeding the Rule
  Engine's `motion`/`brightness` conditions
- Auto-stabilization, auto-crop, auto speed-ramp execution
- Remaining effects (Sharpen, Glow, Noise, Motion Blur, Border, Shadow, Curves, LUT)
- GPU/Vulkan rendering path
- Proxy editing workflow
