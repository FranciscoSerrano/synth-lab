# synth-lab

Code for learning to build synth plugins the way Fors.fm does. The prose, diagrams and the
"Environment & workflow" guide live in the Obsidian vault (`Music/Development`).
macOS on Apple Silicon only. Private, educational use.

## The three-level loop

| Level | Where | Tool | Used for |
|---|---|---|---|
| 1. Sketch | `gen/` | gen~ / GenExpr in Max for Live | Live tinkering |
| 2. Study | `study/` | C++ program that renders a WAV, then `afplay` | Concept examples |
| 3. Ship | `plugins/` | JUCE (pamplejuce-style) Standalone + AU | Tutorial plugins |

An idea starts as a gen~ patch, is hand-ported into a small C++ engine that a study program renders,
and that engine then goes into a JUCE plugin.

## First time

```sh
git submodule update --init --recursive   # JUCE 9.0.1+, pamplejuce cmake-includes, melatonin_inspector
cmake --preset dev                        # Ninja, Debug, ./build, compile_commands.json
```

## Everyday commands

```sh
cmake --build --preset dev --target play_hello_sine        # build, render build/renders/hello_sine.wav, play it
cmake --build --preset dev --target play_hello_render      # the Hello engine, rendered without JUCE
cmake --build --preset dev --target StudyHello_Standalone  # build the standalone app
open "build/plugins/hello/StudyHello_artefacts/Debug/Standalone/Study Hello.app"
cmake --build --preset dev --target StudyHello_AU          # build + copy to ~/Library/Audio/Plug-Ins/Components
cmake --build --preset dev && ctest --preset dev           # all Catch2 tests
```

In Zed, the same commands are under `task: spawn` (`.zed/tasks.json`), and the debugger launch
configs (CodeLLDB) are in `.zed/debug.json`.

## Layout

```
CMakeLists.txt          one build for everything (study + plugins), C++23
CMakePresets.json       dev (Debug, ./build) and release (./build-release)
cmake/SynthLabPlugin.cmake   synthlab_add_plugin(): "Study <Name>" by Sisko, Standalone + AU
external/               git submodules, pinned to pamplejuce ca3cae0: JUCE, cmake-includes, melatonin_inspector
study/
  common/wav_writer.h   32-bit float WAV writer
  common/study.h        A/B variant paths, joining clips, dB helper
  hello_sine/           the smallest study program
  NN_<slug>/            one folder per concept note (01_sampling, 04_smoothing, ...)
  CMakeLists.txt        study_program(<name> sources...) -> <name> and play_<name>
tools/clip              render -> 16-bit clip in the vault's Concepts/_audio/
plugins/
  hello/                template plugin: copy it to start a tutorial
    engine/             params.h + Engine: plain C++, no JUCE (hello_engine)
    source/             the JUCE wrapper: APVTS built from params.h, generic editor
    render/main.cpp     study program driving the engine (play_hello_render)
    tests/              Catch2: engine tests + plugin tests
gen/                    Max for Live devices and .genexpr files
```

The engine is kept free of JUCE on purpose: JUCE only wraps it (plugin formats, parameters,
UI). `juce_dsp` is not linked; we write the DSP ourselves.

## Adding things

- **Study program:** make `study/<name>/main.cpp` that takes the output path as `argv[1]`, then add
  `study_program(<name> <name>/main.cpp)` to `study/CMakeLists.txt`.
- **Plugin:** copy `plugins/hello` to `plugins/<name>`, change `NAME` and `CODE` (4 characters, at least one
  uppercase, unique) in its `CMakeLists.txt`, add `SYNTH` for an instrument, and add `add_subdirectory(<name>)`
  to `plugins/CMakeLists.txt`. Rename the `hello` namespace in `engine/`. Each tutorial chapter ends at a git
  tag `<name>-NN`.

## Uninstalling a plugin

```sh
rm -rf ~/Library/Audio/Plug-Ins/Components/"Study <Name>.component"
killall -9 AudioComponentRegistrar   # make macOS forget the cached AU
```

Then rescan the plug-ins in Live.
