# Original Project Specification

Source: "Project Specification: Highh Studio – Professional Automatic Video Editor (No AI)"
provided by the user as the blueprint for this scaffold. Reproduced here in
full for reference since the codebase's module names, folder layout, feature
list, and rule DSL grammar are all derived directly from it.

Key points this scaffold implements from the spec:

- Tech stack: C++ core, Qt6/QML UI, FFmpeg for video/audio, OpenCV for CV,
  SQLite for storage, nlohmann/json for serialization, CMake + vcpkg,
  GoogleTest, spdlog.
- Modular architecture: UI / Timeline / Playback / Video Processing /
  Audio Processing / Rendering / Rule / Effect / Transition / Project
  Manager / Export / Plugin System / Settings Manager — each an independent
  module communicating through interfaces (mirrored 1:1 as `hs_*` static
  libraries; see docs/ARCHITECTURE.md).
- No AI/ML anywhere — all analysis (scene, motion, silence, beat,
  brightness) uses deterministic DSP/CV algorithms (histogram diff, optical
  flow, amplitude thresholds, FFT/energy novelty).
- Custom rule DSL (`WHEN <condition> <ACTION>`) for automatic editing,
  savable/importable/shareable — implemented in `automation/RuleParser.cpp`.
- Automatic-editing pipeline: Import -> Frame/Audio Extraction -> Scene/
  Motion/Silence/Beat/Brightness Detection -> Rule Engine -> Timeline
  Generator -> Transition Generator -> Rendering -> Final Video.

The full original specification text (folder structure, complete feature
lists for Timeline/Preview/Video Editing/Audio Editing/Effects/Color
Correction/Text/Shapes/Keyframes/Export Formats/Future Roadmap, etc.) was
provided directly in the conversation that produced this repository and is
not duplicated verbatim here to keep this file short — refer back to that
original message for the exhaustive feature checklist.
