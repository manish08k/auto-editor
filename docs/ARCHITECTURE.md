# Architecture

Mirrors the module list from the project spec. Each top-level folder builds
to its own static library (`hs_<module>`), linked together by `app/`.

```
hs_utils        <- Logger, Result<T>           (no deps)
hs_media        <- MediaClip, MediaProbe, MediaImporter   (FFmpeg)
hs_timeline     <- Track, Clip, Timeline, Keyframe, CommandStack   (hs_media)
hs_playback     <- FrameDecoder, PlaybackEngine   (FFmpeg, hs_timeline)
hs_effects      <- IEffect + Blur/ColorCorrection/Vignette + Registry   (OpenCV)
hs_transitions  <- ITransition + Fade/Dissolve   (OpenCV)
hs_automation   <- RuleParser, RuleEngine, Scene/Silence/BeatDetector   (OpenCV, FFmpeg, hs_timeline)
hs_renderer     <- RenderEngine, RenderQueue   (FFmpeg, hs_effects, hs_transitions, hs_playback)
hs_exporters    <- ExportProfile presets   (hs_renderer)
hs_plugins      <- IPlugin ABI + PluginManager (dlopen)   (hs_effects)
hs_engine       <- ProjectManager (JSON+SQLite), SettingsManager   (hs_timeline)
app             <- AppController (Qt/QML façade) + main.cpp + QML UI
```

Dependency direction always flows toward `hs_utils`/`hs_media`/`hs_timeline` —
nothing in those three knows about Qt, effects, or rendering, which keeps
the core engine testable headlessly (see `tests/`) without spinning up a GUI.

## Automatic-editing pipeline (spec → code)

```
Import Video        -> MediaImporter, MediaProbe
Frame Extraction     -> FrameDecoder (on demand, not a separate pass)
Audio Extraction      -> handled inline by SilenceDetector/BeatDetector via libavcodec
Scene Detection        -> SceneDetector (HSV histogram Bhattacharyya distance)
Motion Detection         -> NOT YET IMPLEMENTED (optical flow, OpenCV cv::calcOpticalFlow*)
Silence Detection          -> SilenceDetector (PCM amplitude threshold)
Beat Detection               -> BeatDetector (energy novelty over decoded PCM)
Brightness Analysis            -> NOT YET IMPLEMENTED (per-frame histogram, same shape as SceneDetector)
Rule Engine                      -> RuleParser + RuleEngine
Timeline Generator                 -> RuleEngine::apply() mutates Track directly
Transition Generator                 -> ITransition implementations (Fade/Dissolve)
Rendering                              -> RenderEngine
Final Video                              -> output file
```

## Extension points

- **New effect**: implement `IEffect`, register in `EffectRegistry::EffectRegistry()`.
- **New transition**: implement `ITransition`, hand an instance to whatever
  inserts it at a cut point (today: `RuleEngine::apply`'s `AddTransition` case).
- **New rule condition/action**: add an enum value to `RuleTypes.h`, a parse
  branch in `RuleParser.cpp`, and a `case` in `RuleEngine::apply`.
- **New analyzer** (motion, brightness): follow `SceneDetector`'s shape —
  takes a file path, returns a vector of timestamped results, gets called
  from `AppController::applyAutomationRules` and stored on `AnalysisContext`.
- **Plugin**: implement `IPlugin`, export `hs_createPlugin`/`hs_destroyPlugin`,
  build as a shared library, drop into the plugins directory configured at
  runtime — `PluginManager::loadAllFromDirectory` picks it up.
