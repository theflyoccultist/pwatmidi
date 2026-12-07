# PwatMIDI

## MIDI Synth with SDL3 Window Rendering

A musical sketchpad to record MIDI improvisations, without requiring to open a full DAW.

#### Features:

- MIDI input can either be the computer keyboard or and external keyboard.
- Record your MIDI track, and save if wanted.

#### Dependencies (will be handled by Meson during build)

- PipeWire
- SDL3
- SDL3_ttf

#### Building:

```bash
mkdir -p subprojects
meson setup builddir
meson wrap install sdl3_ttf
meson compile -C builddir
```
