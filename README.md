# Spotify Taskbar Visualizer (Windhawk Mod)

A native Windows 11 Windhawk mod that embeds a real-time per-process Spotify audio visualizer directly into your taskbar, right next to your window icons on one chosen monitor.

Ported from a custom Rainmeter `SpotifyVisualizer` (`ProcessAudio` + `SongColors`) into native C++/WinRT XAML inside `explorer.exe`.

## Features

- **Per-process WASAPI Loopback**: Captures audio directly from `Spotify.exe` (or any process name you configure; leave blank for system audio).
- **Real-Time Audio DSP**: 1024-point Hann-windowed FFT, 3-band crossover (`<260 Hz`, `260–2800 Hz`, `>2800 Hz`), rhythm-game-ready bass-onset BPM tracker (`65–220 BPM` range, instant snap on mid-song BPM switches, and breakdown resets) with dual phase-locked beat oscillators, volume normalization, and zero-CPU idle sleep.
- **Dual-Layer Visualizer Styles**:
  - **3-Band Tri-Lines** (default primary layer)
  - **Vencord Floating Bars** (default Mix layer)
  - **Spectrum Bars** (with optional vertical mirroring)
  - **Single Wave Line**
- **Live Album Art Color Sync**: Extracts the 3 dominant colors from Spotify's current track thumbnail via Windows Media Control (`GSMTC`) and applies them to the Mix layer in-process.
- **Idle Spotify Logo Morph**: After 30 seconds of silence (configurable), smoothly morphs the visualizer into a monochrome vector Spotify logo in the center, glides it to the left of the pill, and reveals `"Waiting for song..."`. Reverses smoothly the moment playback resumes.
- **Single-Monitor Placement**: Choose `Primary monitor only`, `First secondary monitor only`, or a specific 1-based monitor index.
- **Mod Compatibility**:
  - **Windows 11 Taskbar Styler**: Automatically samples your live taskbar theme (`AcrylicBrush`, `CornerRadius`, border, and pill height, including themes like `Squircle`) so the visualizer blends seamlessly into your taskbar.
  - **Start button always on the left**: Tracks both your centered `Taskbar.TaskListButton` icons and left-pinned system buttons so the visualizer sits right next to your window icons (right, left, or next to the left-pinned Start button) without overlapping.

## Installation

1. Install [Windhawk](https://windhawk.net/).
2. Open Windhawk and click **Create a new mod** in the bottom-right corner.
3. Replace the default editor contents with [`spotify-taskbar-visualizer.wh.cpp`](spotify-taskbar-visualizer.wh.cpp).
4. Click **Compile Mod**, then **Exit Editing Mode**.
5. Open the mod's **Settings** tab to choose your target monitor, side (`Right` / `Left` of window icons, or `Next to left-pinned Start button`), colors, styles, and idle delay.

## Requirements

- Windows 11 (tested on Build 26300)
- Windhawk 1.7+
