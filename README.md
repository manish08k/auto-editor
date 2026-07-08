# Highh Studio

A deterministic, AI-free non-linear video editor scaffold in C++/Qt6,
built from the project specification in `docs/SPEC_SOURCE.md`.

- **Build it**: see `docs/BUILD.md`
- **How it's organized**: see `docs/ARCHITECTURE.md`
- **What's real vs. stubbed**: see the "What's implemented vs. stubbed"
  section of `docs/BUILD.md` — read this before assuming any given feature
  works end-to-end.

This is a starting skeleton, not a finished editor: the module boundaries,
build system, and several core paths (media import, timeline editing, rule
DSL parsing + execution, scene/silence/beat detection, basic playback,
project save/load) are real and testable. Full frame-accurate rendering
with effects/transitions baked in, motion/brightness analysis, and the
polished UI are the natural next slices — each follows a pattern already
established in the code (see "Extension points" in ARCHITECTURE.md).
