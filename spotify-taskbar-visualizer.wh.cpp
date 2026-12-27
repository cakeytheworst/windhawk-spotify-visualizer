// ==WindhawkMod==
// @id              spotify-taskbar-visualizer
// @name            Spotify Taskbar Visualizer
// @description     Ports the custom Rainmeter SpotifyVisualizer (per-process WASAPI loopback, BPM-synced 3-band Tri-Lines, Vencord floating bars, spectrum bars, and album-art colors) into the Windows 11 taskbar next to the window icons on a single monitor.
// @version         1.1.2
// @author          cakeytheworst
// @github          https://github.com/cakeytheworst
// @include         explorer.exe
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -luuid -luser32 -lwindowsapp -lwindowscodecs -lksuser
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Spotify Taskbar Visualizer

A native Windhawk port of the custom Rainmeter **SpotifyVisualizer** (`ProcessAudio` + `SongColors`), embedded directly into the Windows 11 taskbar right next to your window icons on one chosen monitor.

## Features
- **Per-process WASAPI Loopback**: Captures audio directly from `Spotify.exe` (or any process name you set; leave blank for system audio).
- **Exact Rainmeter DSP Engine**: 1024-point Hann FFT, 3-band crossover (`<260 Hz`, `260-2800 Hz`, `>2800 Hz`), real-time bass-onset BPM tracker with dual phase-locked oscillators, volume normalization, and zero-CPU idle sleep.
- **Dual-Layer Visualizer Styles**:
  - Primary layer (default: **3-Band Tri-Lines**)
  - Mix layer (default: **Vencord Floating Bars**)
  - Also supports **Spectrum Bars** and **Single Wave Line**.
- **Album Art Color Sync**: Automatically extracts the 3 dominant colors from Spotify's current track cover via Windows Media Control (`GSMTC`) and applies them to the Mix layer.
- **Single-Monitor Placement Next to Window Icons**: Tracks the live bounds of your taskbar window icons (`Taskbar.TaskListButton`) on one monitor and sits cleanly to their right or left without stealing clicks.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- Placement:
  - monitorMode: "primary"
    $name: Target monitor
    $options:
    - "primary": "Primary monitor only"
    - "secondary": "First secondary monitor only"
    - "number": "Specific monitor number (below)"
  - monitorNumber: 1
    $name: Monitor number (when using Specific monitor number)
    $description: 1-based monitor index (1, 2, 3...).
  - side: "right"
    $name: Position relative to window icons
    $options:
    - "right": "Right of window icons"
    - "left": "Left of window icons"
    - "after_start": "Next to left-pinned Start button"
  - gapFromIcons: 4
    $name: Gap from window icons (px)
  - offsetX: 0
    $name: Extra horizontal offset (px)
  - offsetY: 0
    $name: Vertical offset (px)
  - hideWhenSilent: false
    $name: Hide visualizer when silent
  - idleLogoSeconds: 30
    $name: Idle Spotify logo delay (seconds, 0 = disabled)
    $description: After this many seconds of silence, morphs into a monochrome Spotify logo and shows "Waiting for song...".
  - idleText: "Waiting for song..."
    $name: Idle status text
  $name: Placement & Monitor

- Appearance:
  - visualizerStyle: "tri_lines"
    $name: Primary visualizer style
    $options:
    - "spectrum": "Spectrum Bars"
    - "vencord_bars": "Vencord Floating Bars"
    - "wave_line": "Single Wave Line"
    - "tri_lines": "3-Band Tri-Lines"
  - visualizerStyle2: "vencord_bars"
    $name: Mix (secondary) layer style
    $options:
    - "none": "None"
    - "spectrum": "Spectrum Bars"
    - "vencord_bars": "Vencord Floating Bars"
    - "wave_line": "Single Wave Line"
    - "tri_lines": "3-Band Tri-Lines"
  - barCount: 38
    $name: Bar / point count (6-64)
  - barWidth: 3
    $name: Bar width (px)
  - barGap: 1
    $name: Gap between bars (px)
  - vizHeight: 32
    $name: Visualizer height (px)
  - mirrorY: true
    $name: Mirror spectrum bars vertically
  - vcMinScale: 10
    $name: Vencord bars min height (%)
  - vcMaxScale: 70
    $name: Vencord bars max height (%)
  - followTaskbarStyler: true
    $name: Follow Windows 11 Taskbar Styler theme
    $description: Automatically copies the live background (e.g. Squircle Acrylic), corner radius, border, and height from your Taskbar Styler theme.
  - showPillBackground: false
    $name: Manual dark pill background (when not following Taskbar Styler)
  - pillAlpha: 185
    $name: Pill background opacity (0-255)
  - pillRadius: 8
    $name: Pill corner radius (px)
  $name: Appearance

- Colors:
  - barColor: "255,255,255"
    $name: Primary color (R,G,B)
  - barAlpha: 255
    $name: Primary opacity (0-255)
  - triLowColor: "255,255,255"
    $name: Tri-Lines Low color (R,G,B)
  - triMidColor: "255,255,255"
    $name: Tri-Lines Mid color (R,G,B)
  - triHighColor: "255,255,255"
    $name: Tri-Lines High color (R,G,B)
  - mixFollowCover: true
    $name: Mix layer follows Spotify cover art colors
  - mixColor: "53,62,162"
    $name: Mix fallback color (R,G,B)
  - mixAlpha: 165
    $name: Mix opacity (0-255)
  $name: Colors

- Audio:
  - processName: "Spotify.exe"
    $name: Target process name (blank = system audio)
  - centerFocus: true
    $name: Center focus (bass in center)
  - spectrumScroll: false
    $name: Spectrum scroll
  - bpmSync: true
    $name: BPM beat sync
  - bpmMultiplier: "1.75"
    $name: Primary BPM multiplier
  - mixBpmMultiplier: "1.5"
    $name: Mix BPM multiplier
  - sensitivity: 28
    $name: Sensitivity (dB floor)
  - fftAttack: 20
    $name: FFT attack (ms)
  - fftDecay: 190
    $name: FFT decay (ms)
  - autoGain: true
    $name: Auto gain
  - normalizeVolume: true
    $name: Normalize quiet volume
  - gain: "1.0"
    $name: Gain multiplier
  - fps: 60
    $name: Target refresh rate (FPS, 20-120)
  $name: Audio & DSP
*/
// ==/WindhawkModSettings==

#undef GetCurrentTime

#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.Storage.Streams.h>

#include <windows.h>
#include <audioclient.h>
#include <mmdeviceapi.h>
#include <tlhelp32.h>
#include <wincodec.h>
#include <objbase.h>
#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <complex>
#include <cstdint>
#include <cstring>
#include <cwctype>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_set>
#include <vector>

using namespace winrt::Windows::UI;
using namespace winrt::Windows::UI::Xaml;
using namespace winrt::Windows::UI::Xaml::Controls;
using namespace winrt::Windows::UI::Xaml::Media;
using namespace winrt::Windows::Media::Control;
using namespace winrt::Windows::Storage::Streams;

using XamlRect = winrt::Windows::UI::Xaml::Shapes::Rectangle;
using XamlEllipse = winrt::Windows::UI::Xaml::Shapes::Ellipse;
using XamlPath = winrt::Windows::UI::Xaml::Shapes::Path;
using XamlPolyline = winrt::Windows::UI::Xaml::Shapes::Polyline;
using WinrtPoint = winrt::Windows::Foundation::Point;
using WinrtIInspectable = winrt::Windows::Foundation::IInspectable;

// -----------------------------------------------------------------------------
// Process Loopback WASAPI definitions (MinGW / Clang-safe)
// -----------------------------------------------------------------------------
#ifndef VIRTUAL_AUDIO_DEVICE_PROCESS_LOOPBACK
#define VIRTUAL_AUDIO_DEVICE_PROCESS_LOOPBACK L"VAD\\Process_Loopback"
#endif

typedef enum {
    STV_PROCESS_LOOPBACK_MODE_INCLUDE_TARGET_PROCESS_TREE = 0,
    STV_PROCESS_LOOPBACK_MODE_EXCLUDE_TARGET_PROCESS_TREE = 1
} STV_PROCESS_LOOPBACK_MODE;

typedef struct {
    DWORD TargetProcessId;
    STV_PROCESS_LOOPBACK_MODE ProcessLoopbackMode;
} STV_AUDIOCLIENT_PROCESS_LOOPBACK_PARAMS;

typedef enum {
    STV_AUDIOCLIENT_ACTIVATION_TYPE_DEFAULT = 0,
    STV_AUDIOCLIENT_ACTIVATION_TYPE_PROCESS_LOOPBACK = 1
} STV_AUDIOCLIENT_ACTIVATION_TYPE;

typedef struct {
    STV_AUDIOCLIENT_ACTIVATION_TYPE ActivationType;
    union {
        STV_AUDIOCLIENT_PROCESS_LOOPBACK_PARAMS ProcessLoopbackParams;
    };
} STV_AUDIOCLIENT_ACTIVATION_PARAMS;

using FnActivateAudioInterfaceAsync = HRESULT(WINAPI*)(
    LPCWSTR deviceInterfacePath,
    REFIID riid,
    PROPVARIANT* activationParams,
    IActivateAudioInterfaceCompletionHandler* completionHandler,
    IActivateAudioInterfaceAsyncOperation** activationOperation);

// -----------------------------------------------------------------------------
// Settings
// -----------------------------------------------------------------------------
enum class VizStyle : int {
    None = -1,
    Spectrum = 0,
    VencordBars = 1,
    WaveLine = 2,
    TriLines = 3
};

struct RgbColor {
    uint8_t r = 255;
    uint8_t g = 255;
    uint8_t b = 255;
};

struct ModSettings {
    // Placement
    std::wstring monitorMode = L"primary";
    int monitorNumber = 1;
    std::wstring side = L"right";
    int gapFromIcons = 4;
    int offsetX = 0;
    int offsetY = 0;
    bool hideWhenSilent = false;
    int idleLogoSeconds = 30;
    std::wstring idleText = L"Waiting for song...";

    // Appearance
    VizStyle style1 = VizStyle::TriLines;
    VizStyle style2 = VizStyle::VencordBars;
    int barCount = 38;
    int barWidth = 3;
    int barGap = 1;
    int vizHeight = 32;
    bool mirrorY = true;
    int vcMinScale = 10;
    int vcMaxScale = 70;
    bool followTaskbarStyler = true;
    bool showPillBackground = false;
    int pillAlpha = 185;
    int pillRadius = 8;

    // Colors
    RgbColor barColor{255, 255, 255};
    uint8_t barAlpha = 255;
    RgbColor triLowColor{255, 255, 255};
    RgbColor triMidColor{255, 255, 255};
    RgbColor triHighColor{255, 255, 255};
    bool mixFollowCover = true;
    RgbColor mixColor{53, 62, 162};
    uint8_t mixAlpha = 165;

    // Audio
    std::wstring processName = L"Spotify.exe";
    bool centerFocus = true;
    bool spectrumScroll = false;
    bool bpmSync = true;
    float bpmMultiplier = 1.75f;
    float mixBpmMultiplier = 1.5f;
    float sensitivity = 28.0f;
    float fftAttack = 20.0f;
    float fftDecay = 190.0f;
    bool autoGain = true;
    bool normalizeVolume = true;
    float gain = 1.0f;
    int fps = 60;
};

static ModSettings g_settings;

static RgbColor ParseRgbString(PCWSTR s, RgbColor fallback) {
    if (!s || !*s) return fallback;
    int r = fallback.r, g = fallback.g, b = fallback.b;
    if (swscanf_s(s, L"%d,%d,%d", &r, &g, &b) == 3 ||
        swscanf_s(s, L"%d %d %d", &r, &g, &b) == 3) {
        return {
            static_cast<uint8_t>(std::clamp(r, 0, 255)),
            static_cast<uint8_t>(std::clamp(g, 0, 255)),
            static_cast<uint8_t>(std::clamp(b, 0, 255))
        };
    }
    return fallback;
}

static float ParseFloatString(PCWSTR s, float fallback) {
    if (!s || !*s) return fallback;
    wchar_t* end = nullptr;
    float v = wcstof(s, &end);
    if (end == s || !std::isfinite(v)) return fallback;
    return v;
}

static VizStyle ParseVizStyle(PCWSTR s, VizStyle fallback) {
    if (!s) return fallback;
    if (_wcsicmp(s, L"none") == 0) return VizStyle::None;
    if (_wcsicmp(s, L"spectrum") == 0) return VizStyle::Spectrum;
    if (_wcsicmp(s, L"vencord_bars") == 0) return VizStyle::VencordBars;
    if (_wcsicmp(s, L"wave_line") == 0) return VizStyle::WaveLine;
    if (_wcsicmp(s, L"tri_lines") == 0) return VizStyle::TriLines;
    return fallback;
}

static std::wstring GetStringSetting(PCWSTR name, PCWSTR fallback) {
    PCWSTR raw = Wh_GetStringSetting(name);
    std::wstring res = (raw && *raw) ? raw : fallback;
    Wh_FreeStringSetting(raw);
    return res;
}

static void LoadSettings() {
    ModSettings s;
    s.monitorMode = GetStringSetting(L"Placement.monitorMode", L"primary");
    s.monitorNumber = std::max(1, Wh_GetIntSetting(L"Placement.monitorNumber"));
    s.side = GetStringSetting(L"Placement.side", L"right");
    s.gapFromIcons = std::clamp(Wh_GetIntSetting(L"Placement.gapFromIcons"), -40, 200);
    s.offsetX = std::clamp(Wh_GetIntSetting(L"Placement.offsetX"), -500, 500);
    s.offsetY = std::clamp(Wh_GetIntSetting(L"Placement.offsetY"), -40, 40);
    s.hideWhenSilent = Wh_GetIntSetting(L"Placement.hideWhenSilent") != 0;
    s.idleLogoSeconds = std::clamp(Wh_GetIntSetting(L"Placement.idleLogoSeconds"), 0, 600);
    s.idleText = GetStringSetting(L"Placement.idleText", L"Waiting for song...");

    {
        PCWSTR v1 = Wh_GetStringSetting(L"Appearance.visualizerStyle");
        s.style1 = ParseVizStyle(v1, VizStyle::TriLines);
        Wh_FreeStringSetting(v1);
        if (s.style1 == VizStyle::None) s.style1 = VizStyle::TriLines;

        PCWSTR v2 = Wh_GetStringSetting(L"Appearance.visualizerStyle2");
        s.style2 = ParseVizStyle(v2, VizStyle::VencordBars);
        Wh_FreeStringSetting(v2);
        if (s.style2 == s.style1) s.style2 = VizStyle::None;
    }

    s.barCount = std::clamp(Wh_GetIntSetting(L"Appearance.barCount"), 6, 64);
    s.barWidth = std::clamp(Wh_GetIntSetting(L"Appearance.barWidth"), 1, 16);
    s.barGap = std::clamp(Wh_GetIntSetting(L"Appearance.barGap"), 0, 12);
    s.vizHeight = std::clamp(Wh_GetIntSetting(L"Appearance.vizHeight"), 12, 48);
    s.mirrorY = Wh_GetIntSetting(L"Appearance.mirrorY") != 0;
    s.vcMinScale = std::clamp(Wh_GetIntSetting(L"Appearance.vcMinScale"), 2, 90);
    s.vcMaxScale = std::clamp(Wh_GetIntSetting(L"Appearance.vcMaxScale"), s.vcMinScale, 100);
    s.followTaskbarStyler = Wh_GetIntSetting(L"Appearance.followTaskbarStyler") != 0;
    s.showPillBackground = Wh_GetIntSetting(L"Appearance.showPillBackground") != 0;
    s.pillAlpha = std::clamp(Wh_GetIntSetting(L"Appearance.pillAlpha"), 0, 255);
    s.pillRadius = std::clamp(Wh_GetIntSetting(L"Appearance.pillRadius"), 0, 24);

    {
        PCWSTR p = nullptr;
        p = Wh_GetStringSetting(L"Colors.barColor");
        s.barColor = ParseRgbString(p, {255, 255, 255});
        Wh_FreeStringSetting(p);

        s.barAlpha = static_cast<uint8_t>(std::clamp(Wh_GetIntSetting(L"Colors.barAlpha"), 0, 255));

        p = Wh_GetStringSetting(L"Colors.triLowColor");
        s.triLowColor = ParseRgbString(p, {255, 255, 255});
        Wh_FreeStringSetting(p);

        p = Wh_GetStringSetting(L"Colors.triMidColor");
        s.triMidColor = ParseRgbString(p, {255, 255, 255});
        Wh_FreeStringSetting(p);

        p = Wh_GetStringSetting(L"Colors.triHighColor");
        s.triHighColor = ParseRgbString(p, {255, 255, 255});
        Wh_FreeStringSetting(p);

        s.mixFollowCover = Wh_GetIntSetting(L"Colors.mixFollowCover") != 0;

        p = Wh_GetStringSetting(L"Colors.mixColor");
        s.mixColor = ParseRgbString(p, {53, 62, 162});
        Wh_FreeStringSetting(p);

        s.mixAlpha = static_cast<uint8_t>(std::clamp(Wh_GetIntSetting(L"Colors.mixAlpha"), 0, 255));
    }

    {
        PCWSTR p = Wh_GetStringSetting(L"Audio.processName");
        s.processName = p ? p : L"";
        Wh_FreeStringSetting(p);

        s.centerFocus = Wh_GetIntSetting(L"Audio.centerFocus") != 0;
        s.spectrumScroll = Wh_GetIntSetting(L"Audio.spectrumScroll") != 0;
        s.bpmSync = Wh_GetIntSetting(L"Audio.bpmSync") != 0;

        p = Wh_GetStringSetting(L"Audio.bpmMultiplier");
        s.bpmMultiplier = std::clamp(ParseFloatString(p, 1.75f), 0.25f, 4.0f);
        Wh_FreeStringSetting(p);

        p = Wh_GetStringSetting(L"Audio.mixBpmMultiplier");
        s.mixBpmMultiplier = std::clamp(ParseFloatString(p, 1.5f), 0.25f, 4.0f);
        Wh_FreeStringSetting(p);

        s.sensitivity = static_cast<float>(std::clamp(Wh_GetIntSetting(L"Audio.sensitivity"), 10, 90));
        s.fftAttack = static_cast<float>(std::clamp(Wh_GetIntSetting(L"Audio.fftAttack"), 1, 500));
        s.fftDecay = static_cast<float>(std::clamp(Wh_GetIntSetting(L"Audio.fftDecay"), 5, 1000));
        s.autoGain = Wh_GetIntSetting(L"Audio.autoGain") != 0;
        s.normalizeVolume = Wh_GetIntSetting(L"Audio.normalizeVolume") != 0;

        p = Wh_GetStringSetting(L"Audio.gain");
        s.gain = std::clamp(ParseFloatString(p, 1.0f), 0.1f, 10.0f);
        Wh_FreeStringSetting(p);

        s.fps = std::clamp(Wh_GetIntSetting(L"Audio.fps"), 20, 120);
    }

    g_settings = std::move(s);
}

// -----------------------------------------------------------------------------
// Audio Capture + DSP Engine (ported directly from ProcessAudio.cpp)
// -----------------------------------------------------------------------------
class ActivationHandler final : public IActivateAudioInterfaceCompletionHandler, public IAgileObject {
    std::atomic<ULONG> refCount_{1};
public:
    HANDLE eventHandle = nullptr;
    HRESULT activateHr = E_FAIL;
    IAudioClient* audioClient = nullptr;

    ActivationHandler() {
        eventHandle = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    }

    ~ActivationHandler() {
        if (audioClient) audioClient->Release();
        if (eventHandle) CloseHandle(eventHandle);
    }

    ULONG STDMETHODCALLTYPE AddRef() override { return ++refCount_; }
    ULONG STDMETHODCALLTYPE Release() override {
        ULONG r = --refCount_;
        if (r == 0) delete this;
        return r;
    }

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv) return E_POINTER;
        if (riid == IID_IUnknown ||
            riid == __uuidof(IActivateAudioInterfaceCompletionHandler) ||
            riid == __uuidof(IAgileObject)) {
            *ppv = static_cast<IActivateAudioInterfaceCompletionHandler*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }

    HRESULT STDMETHODCALLTYPE ActivateCompleted(IActivateAudioInterfaceAsyncOperation* op) override {
        IUnknown* unk = nullptr;
        HRESULT hrResult = E_FAIL;
        if (SUCCEEDED(op->GetActivateResult(&hrResult, &unk)) && SUCCEEDED(hrResult) && unk) {
            activateHr = unk->QueryInterface(__uuidof(IAudioClient), reinterpret_cast<void**>(&audioClient));
            unk->Release();
        } else {
            activateHr = FAILED(hrResult) ? hrResult : E_FAIL;
        }
        SetEvent(eventHandle);
        return S_OK;
    }
};

static DWORD FindRootProcessPid(const std::wstring& exeName) {
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return 0;

    struct ProcInfo { DWORD pid; DWORD ppid; };
    std::vector<ProcInfo> procs;
    std::unordered_set<DWORD> pids;

    PROCESSENTRY32W pe{};
    pe.dwSize = sizeof(pe);
    if (Process32FirstW(snap, &pe)) {
        do {
            if (_wcsicmp(pe.szExeFile, exeName.c_str()) == 0) {
                procs.push_back({pe.th32ProcessID, pe.th32ParentProcessID});
                pids.insert(pe.th32ProcessID);
            }
        } while (Process32NextW(snap, &pe));
    }
    CloseHandle(snap);

    if (procs.empty()) return 0;
    for (const auto& p : procs) {
        if (pids.find(p.ppid) == pids.end()) return p.pid;
    }
    return procs[0].pid;
}

static bool IsProcessAlive(DWORD pid) {
    HANDLE h = OpenProcess(SYNCHRONIZE, FALSE, pid);
    if (!h) return false;
    DWORD res = WaitForSingleObject(h, 0);
    CloseHandle(h);
    return res == WAIT_TIMEOUT;
}

struct FftPlan {
    size_t n = 0;
    std::vector<size_t> bitRev;
    std::vector<std::complex<float>> twiddles;

    void init(size_t size) {
        n = size;
        bitRev.resize(n);
        for (size_t i = 0, j = 0; i < n; ++i) {
            bitRev[i] = j;
            size_t bit = n >> 1;
            for (; j & bit; bit >>= 1) j ^= bit;
            j ^= bit;
        }
        constexpr float PI = 3.14159265358979323846f;
        twiddles.resize(n / 2);
        for (size_t k = 0; k < n / 2; ++k) {
            float ang = -2.0f * PI * static_cast<float>(k) / static_cast<float>(n);
            twiddles[k] = std::complex<float>(std::cos(ang), std::sin(ang));
        }
    }

    void execute(std::vector<std::complex<float>>& a) const {
        for (size_t i = 0; i < n; ++i) {
            size_t j = bitRev[i];
            if (i < j) std::swap(a[i], a[j]);
        }
        for (size_t len = 2; len <= n; len <<= 1) {
            size_t half = len >> 1;
            size_t step = n / len;
            for (size_t i = 0; i < n; i += len) {
                for (size_t j = 0; j < half; ++j) {
                    std::complex<float> u = a[i + j];
                    std::complex<float> v = a[i + j + half] * twiddles[j * step];
                    a[i + j] = u + v;
                    a[i + j + half] = u - v;
                }
            }
        }
    }
};

struct CaptureConfig {
    std::wstring processName = L"Spotify.exe";
    int bands = 38;
    int fftSize = 1024;
    float freqMin = 40.0f;
    float freqMax = 16000.0f;
    float sensitivity = 28.0f;
    float attackMs = 20.0f;
    float decayMs = 190.0f;
    float gain = 1.0f;
    bool autoGain = true;
    bool normalizeVolume = true;
    float updateIntervalMs = 16.0f;
    bool centerFocus = true;
    bool spectrumScroll = false;
    bool bpmSync = true;
    float bpmMultiplier = 1.75f;
    float mixBpmMultiplier = 1.5f;
    bool needTriWave = true;
    bool needMixWave = true;
};

struct AudioSnapshot {
    std::vector<float> bands;
    std::vector<float> waveform;
    std::vector<float> waveLow;
    std::vector<float> waveMid;
    std::vector<float> waveHigh;
    std::vector<float> mixWaveform;
    std::vector<float> mixWaveLow;
    std::vector<float> mixWaveMid;
    std::vector<float> mixWaveHigh;
    bool active = false;
};

class CaptureSession {
public:
    explicit CaptureSession(const CaptureConfig& cfg) : cfg_(cfg) {
        stopEvent_ = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        bands_.assign(cfg_.bands, 0.0f);
        waveform_.assign(cfg_.bands, 0.0f);
        waveLow_.assign(cfg_.bands, 0.0f);
        waveMid_.assign(cfg_.bands, 0.0f);
        waveHigh_.assign(cfg_.bands, 0.0f);
        mixWaveform_.assign(cfg_.bands, 0.0f);
        mixWaveLow_.assign(cfg_.bands, 0.0f);
        mixWaveMid_.assign(cfg_.bands, 0.0f);
        mixWaveHigh_.assign(cfg_.bands, 0.0f);
        worker_ = std::thread(&CaptureSession::threadMain, this);
    }

    ~CaptureSession() {
        stop();
        if (stopEvent_) {
            CloseHandle(stopEvent_);
            stopEvent_ = nullptr;
        }
    }

    void stop() {
        if (!stopFlag_.exchange(true)) {
            if (stopEvent_) SetEvent(stopEvent_);
        }
        if (worker_.joinable()) {
            worker_.join();
        }
    }

    void getSnapshot(AudioSnapshot& out) const {
        std::lock_guard<std::mutex> lk(dataMtx_);
        out.bands = bands_;
        out.waveform = waveform_;
        out.waveLow = waveLow_;
        out.waveMid = waveMid_;
        out.waveHigh = waveHigh_;
        out.mixWaveform = mixWaveform_;
        out.mixWaveLow = mixWaveLow_;
        out.mixWaveMid = mixWaveMid_;
        out.mixWaveHigh = mixWaveHigh_;
        out.active = hasAudio_.load(std::memory_order_relaxed);
    }

private:
    CaptureConfig cfg_;
    std::atomic<bool> stopFlag_{false};
    std::atomic<bool> hasAudio_{false};
    HANDLE stopEvent_ = nullptr;
    std::thread worker_;

    mutable std::mutex dataMtx_;
    std::vector<float> bands_;
    std::vector<float> waveform_;
    std::vector<float> waveLow_;
    std::vector<float> waveMid_;
    std::vector<float> waveHigh_;
    std::vector<float> mixWaveform_;
    std::vector<float> mixWaveLow_;
    std::vector<float> mixWaveMid_;
    std::vector<float> mixWaveHigh_;

    void clearOutputs() {
        std::lock_guard<std::mutex> lk(dataMtx_);
        std::fill(bands_.begin(), bands_.end(), 0.0f);
        std::fill(waveform_.begin(), waveform_.end(), 0.0f);
        std::fill(waveLow_.begin(), waveLow_.end(), 0.0f);
        std::fill(waveMid_.begin(), waveMid_.end(), 0.0f);
        std::fill(waveHigh_.begin(), waveHigh_.end(), 0.0f);
        std::fill(mixWaveform_.begin(), mixWaveform_.end(), 0.0f);
        std::fill(mixWaveLow_.begin(), mixWaveLow_.end(), 0.0f);
        std::fill(mixWaveMid_.begin(), mixWaveMid_.end(), 0.0f);
        std::fill(mixWaveHigh_.begin(), mixWaveHigh_.end(), 0.0f);
        hasAudio_.store(false, std::memory_order_relaxed);
    }

    void threadMain() {
        try {
            HRESULT hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
            bool comInited = SUCCEEDED(hr);

            HMODULE hMmdev = LoadLibraryW(L"mmdevapi.dll");
            auto pActivate = hMmdev
                ? reinterpret_cast<FnActivateAudioInterfaceAsync>(
                    GetProcAddress(hMmdev, "ActivateAudioInterfaceAsync"))
                : nullptr;

            while (!stopFlag_.load(std::memory_order_relaxed)) {
                try {
                    if (!cfg_.processName.empty()) {
                        DWORD pid = FindRootProcessPid(cfg_.processName);
                        if (pid == 0 || !pActivate) {
                            clearOutputs();
                            WaitForSingleObject(stopEvent_, 1000);
                            continue;
                        }
                        runProcessLoopback(pid, pActivate);
                    } else {
                        runSystemLoopback();
                    }
                } catch (...) {}

                clearOutputs();
                if (!stopFlag_.load(std::memory_order_relaxed)) {
                    WaitForSingleObject(stopEvent_, 800);
                }
            }

            if (hMmdev) FreeLibrary(hMmdev);
            if (comInited) CoUninitialize();
        } catch (...) {}
    }

    void runProcessLoopback(DWORD pid, FnActivateAudioInterfaceAsync pActivate) {
        STV_AUDIOCLIENT_ACTIVATION_PARAMS params{};
        params.ActivationType = STV_AUDIOCLIENT_ACTIVATION_TYPE_PROCESS_LOOPBACK;
        params.ProcessLoopbackParams.ProcessLoopbackMode = STV_PROCESS_LOOPBACK_MODE_INCLUDE_TARGET_PROCESS_TREE;
        params.ProcessLoopbackParams.TargetProcessId = pid;

        PROPVARIANT activateParams{};
        activateParams.vt = VT_BLOB;
        activateParams.blob.cbSize = sizeof(params);
        activateParams.blob.pBlobData = reinterpret_cast<BYTE*>(&params);

        auto* handler = new ActivationHandler();
        IActivateAudioInterfaceAsyncOperation* asyncOp = nullptr;

        HRESULT hr = pActivate(
            VIRTUAL_AUDIO_DEVICE_PROCESS_LOOPBACK,
            __uuidof(IAudioClient),
            &activateParams,
            handler,
            &asyncOp);

        if (FAILED(hr)) {
            handler->Release();
            return;
        }

        HANDLE waitHandles[2] = {stopEvent_, handler->eventHandle};
        DWORD waitActivate = WaitForMultipleObjects(2, waitHandles, FALSE, 5000);
        if (asyncOp) asyncOp->Release();

        if (waitActivate != WAIT_OBJECT_0 + 1 || FAILED(handler->activateHr) || !handler->audioClient) {
            handler->Release();
            return;
        }

        IAudioClient* client = handler->audioClient;
        client->AddRef();
        handler->Release();

        WAVEFORMATEX wfx{};
        wfx.wFormatTag = WAVE_FORMAT_IEEE_FLOAT;
        wfx.nChannels = 2;
        wfx.nSamplesPerSec = 48000;
        wfx.wBitsPerSample = 32;
        wfx.nBlockAlign = 8;
        wfx.nAvgBytesPerSec = 48000 * 8;

        runCaptureLoop(client, &wfx, pid);
        client->Release();
    }

    void runSystemLoopback() {
        IMMDeviceEnumerator* enumerator = nullptr;
        HRESULT hr = CoCreateInstance(
            __uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
            __uuidof(IMMDeviceEnumerator), reinterpret_cast<void**>(&enumerator));
        if (FAILED(hr) || !enumerator) return;

        IMMDevice* device = nullptr;
        hr = enumerator->GetDefaultAudioEndpoint(eRender, eConsole, &device);
        enumerator->Release();
        if (FAILED(hr) || !device) return;

        IAudioClient* client = nullptr;
        hr = device->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr, reinterpret_cast<void**>(&client));
        device->Release();
        if (FAILED(hr) || !client) return;

        WAVEFORMATEX* mixFmt = nullptr;
        hr = client->GetMixFormat(&mixFmt);
        if (SUCCEEDED(hr) && mixFmt) {
            runCaptureLoop(client, mixFmt, 0);
            CoTaskMemFree(mixFmt);
        }
        client->Release();
    }

    void runCaptureLoop(IAudioClient* client, const WAVEFORMATEX* wfx, DWORD targetPid) {
        HANDLE sampleReadyEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        HRESULT hr = client->Initialize(
            AUDCLNT_SHAREMODE_SHARED,
            AUDCLNT_STREAMFLAGS_LOOPBACK | AUDCLNT_STREAMFLAGS_EVENTCALLBACK,
            200000,
            0,
            wfx,
            nullptr);

        if (FAILED(hr)) {
            CloseHandle(sampleReadyEvent);
            return;
        }

        hr = client->SetEventHandle(sampleReadyEvent);
        if (FAILED(hr)) {
            CloseHandle(sampleReadyEvent);
            return;
        }

        IAudioCaptureClient* capture = nullptr;
        hr = client->GetService(__uuidof(IAudioCaptureClient), reinterpret_cast<void**>(&capture));
        if (FAILED(hr) || !capture) {
            CloseHandle(sampleReadyEvent);
            return;
        }

        hr = client->Start();
        if (FAILED(hr)) {
            capture->Release();
            CloseHandle(sampleReadyEvent);
            return;
        }

        const int sampleRate = static_cast<int>(wfx->nSamplesPerSec ? wfx->nSamplesPerSec : 48000);
        const int channels = std::max<int>(1, wfx->nChannels);
        const bool isFloat = (wfx->wFormatTag == WAVE_FORMAT_IEEE_FLOAT) ||
                             (wfx->wFormatTag == WAVE_FORMAT_EXTENSIBLE && wfx->wBitsPerSample == 32);

        const size_t fftSize = static_cast<size_t>(cfg_.fftSize);
        const int numBands = cfg_.bands;
        constexpr float PI = 3.14159265358979323846f;

        std::vector<float> hann(fftSize);
        for (size_t i = 0; i < fftSize; ++i) {
            hann[i] = 0.5f * (1.0f - std::cos(2.0f * PI * static_cast<float>(i) / static_cast<float>(fftSize - 1)));
        }

        const int uniqueBands = cfg_.centerFocus ? ((numBands + 1) / 2) : numBands;
        std::vector<float> bandBinStart(uniqueBands);
        std::vector<float> bandBinEnd(uniqueBands);
        const float minF = std::max(20.0f, cfg_.freqMin);
        const float maxF = std::min(static_cast<float>(sampleRate) * 0.48f, std::max(minF + 20.0f, cfg_.freqMax));
        const float logRatio = std::log(maxF / minF);
        const float binHz = static_cast<float>(sampleRate) / static_cast<float>(fftSize);

        for (int b = 0; b < uniqueBands; ++b) {
            float f0 = minF * std::exp(logRatio * static_cast<float>(b) / static_cast<float>(uniqueBands));
            float f1 = minF * std::exp(logRatio * static_cast<float>(b + 1) / static_cast<float>(uniqueBands));
            bandBinStart[b] = f0 / binHz;
            bandBinEnd[b] = f1 / binHz;
        }

        std::vector<float> ring(fftSize, 0.0f);
        std::vector<float> ringLow(fftSize, 0.0f);
        std::vector<float> ringMid(fftSize, 0.0f);
        std::vector<float> ringHigh(fftSize, 0.0f);
        size_t writePos = 0;

        const float lpLowAlpha = 1.0f - std::exp(-2.0f * PI * 260.0f / static_cast<float>(sampleRate));
        const float lpMidAlpha = 1.0f - std::exp(-2.0f * PI * 2800.0f / static_cast<float>(sampleRate));
        float lpLowState = 0.0f;
        float lpMidState = 0.0f;

        std::vector<std::complex<float>> fftBuf(fftSize);
        FftPlan fftPlan;
        fftPlan.init(fftSize);
        std::vector<float> magBuf(fftSize / 2 + 1, 0.0f);
        std::vector<float> rawUnique(uniqueBands, 0.0f);
        std::vector<float> tmpWaveBars(numBands, 0.0f);
        std::vector<float> sortedIbi;
        sortedIbi.reserve(12);

        std::vector<float> smoothBands(numBands, 0.0f);
        std::vector<float> smoothWave(numBands, 0.0f);
        std::vector<float> smoothWaveLow(numBands, 0.0f);
        std::vector<float> smoothWaveMid(numBands, 0.0f);
        std::vector<float> smoothWaveHigh(numBands, 0.0f);
        std::vector<float> smoothMixWave(numBands, 0.0f);
        std::vector<float> smoothMixLow(numBands, 0.0f);
        std::vector<float> smoothMixMid(numBands, 0.0f);
        std::vector<float> smoothMixHigh(numBands, 0.0f);

        bool allZeroPublished = true;
        float agcPeak = 0.08f;
        float agcRms = 0.05f;
        float waveRunningPeak = 0.01f;
        float lowRunningPeak = 0.01f;
        float midRunningPeak = 0.01f;
        float highRunningPeak = 0.01f;

        float prevBassEnergy = 0.0f;
        std::vector<float> fluxHistory(64, 0.0f);
        size_t fluxIdx = 0;
        std::vector<float> ibiHistory;
        ibiHistory.reserve(12);
        float pendingShiftBpm = 0.0f;
        int pendingShiftCount = 0;
        auto lastBeatTime = std::chrono::steady_clock::now() - std::chrono::milliseconds(500);
        float estimatedBpm = 120.0f;
        float beatPhase = 0.0f;
        float beatPulse = 0.0f;
        float vibClock = 0.0f;
        float mixBeatPhase = 0.0f;
        float mixBeatPulse = 0.0f;
        float mixVibClock = 0.0f;
        float scrollOffset = 0.0f;

        auto lastCompute = std::chrono::steady_clock::now();
        auto lastPidCheck = lastCompute;
        auto lastNonSilent = lastCompute - std::chrono::seconds(2);

        HANDLE loopHandles[2] = {stopEvent_, sampleReadyEvent};
        DWORD waitMs = (cfg_.updateIntervalMs < 10.0f) ? 8 : 16;

        while (!stopFlag_.load(std::memory_order_relaxed)) {
            DWORD waitRes = WaitForMultipleObjects(2, loopHandles, FALSE, waitMs);
            if (waitRes == WAIT_OBJECT_0) break;

            auto now = std::chrono::steady_clock::now();
            if (targetPid != 0 &&
                std::chrono::duration_cast<std::chrono::milliseconds>(now - lastPidCheck).count() >= 1500) {
                lastPidCheck = now;
                if (!IsProcessAlive(targetPid)) break;
            }

            if (waitRes == WAIT_OBJECT_0 + 1) {
                UINT32 packetFrames = 0;
                while (SUCCEEDED(capture->GetNextPacketSize(&packetFrames)) && packetFrames > 0) {
                    BYTE* data = nullptr;
                    UINT32 numFrames = 0;
                    DWORD flags = 0;
                    hr = capture->GetBuffer(&data, &numFrames, &flags, nullptr, nullptr);
                    if (FAILED(hr)) break;

                    bool silent = (flags & AUDCLNT_BUFFERFLAGS_SILENT) != 0 || data == nullptr;
                    if (silent) {
                        for (UINT32 f = 0; f < numFrames; ++f) {
                            ring[writePos] = 0.0f;
                            if (cfg_.needTriWave) {
                                lpLowState *= 0.99f;
                                lpMidState *= 0.99f;
                                ringLow[writePos] = 0.0f;
                                ringMid[writePos] = 0.0f;
                                ringHigh[writePos] = 0.0f;
                            }
                            writePos = (writePos + 1) % fftSize;
                        }
                    } else {
                        for (UINT32 f = 0; f < numFrames; ++f) {
                            float mono = 0.0f;
                            if (isFloat) {
                                const float* fd = reinterpret_cast<const float*>(data);
                                for (int c = 0; c < channels; ++c) mono += fd[f * channels + c];
                                mono /= static_cast<float>(channels);
                            } else if (wfx->wBitsPerSample == 16) {
                                const int16_t* sd = reinterpret_cast<const int16_t*>(data);
                                for (int c = 0; c < channels; ++c) mono += sd[f * channels + c] / 32768.0f;
                                mono /= static_cast<float>(channels);
                            }
                            if (std::fabs(mono) > 0.00003f) lastNonSilent = now;
                            ring[writePos] = mono;
                            if (cfg_.needTriWave) {
                                lpLowState += lpLowAlpha * (mono - lpLowState);
                                lpMidState += lpMidAlpha * (mono - lpMidState);
                                ringLow[writePos] = lpLowState;
                                ringMid[writePos] = lpMidState - lpLowState;
                                ringHigh[writePos] = mono - lpMidState;
                            }
                            writePos = (writePos + 1) % fftSize;
                        }
                    }
                    capture->ReleaseBuffer(numFrames);
                }
            }

            float dtMs = std::chrono::duration<float, std::milli>(now - lastCompute).count();
            if (dtMs >= cfg_.updateIntervalMs) {
                lastCompute = now;
                float dtClamped = std::min(dtMs, 100.0f);
                float attackAlpha = (cfg_.attackMs <= 1.0f) ? 1.0f : (1.0f - std::exp(-dtClamped / cfg_.attackMs));
                float decayAlpha = (cfg_.decayMs <= 1.0f) ? 1.0f : (1.0f - std::exp(-dtClamped / cfg_.decayMs));

                bool isSilentNow = std::chrono::duration_cast<std::chrono::milliseconds>(now - lastNonSilent).count() > 350;
                if (isSilentNow && allZeroPublished) {
                    hasAudio_.store(false, std::memory_order_relaxed);
                    continue;
                }

                if (!isSilentNow) {
                    allZeroPublished = false;
                    hasAudio_.store(true, std::memory_order_relaxed);

                    double sumSq = 0.0;
                    float framePeak = 0.0f;
                    for (size_t i = 0; i < fftSize; ++i) {
                        float s = ring[(writePos + i) % fftSize];
                        float a = std::fabs(s);
                        if (a > framePeak) framePeak = a;
                        sumSq += static_cast<double>(s) * static_cast<double>(s);
                        fftBuf[i] = std::complex<float>(s * hann[i], 0.0f);
                    }
                    float frameRms = static_cast<float>(std::sqrt(sumSq / static_cast<double>(fftSize)));

                    float dtSec = dtClamped * 0.001f;
                    float normFactor = cfg_.gain;
                    if (cfg_.normalizeVolume) {
                        float attackRate = 1.0f - std::exp(-dtSec * 14.0f);
                        float releaseRate = 1.0f - std::exp(-dtSec * 2.2f);
                        agcPeak += (framePeak - agcPeak) * (framePeak > agcPeak ? attackRate : releaseRate);
                        if (agcPeak < 0.0012f) agcPeak = 0.0012f;
                        agcRms += (frameRms - agcRms) * (frameRms > agcRms ? attackRate : releaseRate);
                        if (agcRms < 0.0005f) agcRms = 0.0005f;
                        float targetGain = std::min(0.95f / std::max(0.0012f, agcPeak), 0.24f / std::max(0.0005f, agcRms));
                        normFactor = cfg_.gain * std::clamp(targetGain, 0.5f, 320.0f);
                    } else if (cfg_.autoGain) {
                        if (framePeak > agcPeak) {
                            agcPeak = agcPeak * 0.70f + framePeak * 0.30f;
                        } else {
                            agcPeak = std::max(0.04f, agcPeak * 0.992f);
                        }
                        normFactor = cfg_.gain / std::max(0.02f, agcPeak);
                    }

                    fftPlan.execute(fftBuf);

                    const float invScale = (2.0f / static_cast<float>(fftSize)) * 2.0f * normFactor;
                    const size_t half = fftSize / 2;
                    for (size_t k = 0; k <= half; ++k) {
                        magBuf[k] = std::abs(fftBuf[k]) * invScale;
                    }

                    // Bass onset & BPM tracker (40..180 Hz)
                    size_t bassLo = std::max<size_t>(1, static_cast<size_t>(std::floor(40.0f / binHz)));
                    size_t bassHi = std::min(half, static_cast<size_t>(std::ceil(180.0f / binHz)));
                    float bassEnergy = 0.0f;
                    for (size_t k = bassLo; k <= bassHi; ++k) bassEnergy += magBuf[k] * magBuf[k];
                    bassEnergy = std::sqrt(bassEnergy / static_cast<float>(std::max<size_t>(1, bassHi - bassLo + 1)));

                    float flux = std::max(0.0f, bassEnergy - prevBassEnergy);
                    prevBassEnergy = prevBassEnergy * 0.65f + bassEnergy * 0.35f;

                    fluxHistory[fluxIdx] = flux;
                    fluxIdx = (fluxIdx + 1) % fluxHistory.size();

                    float fluxMean = 0.0f;
                    for (float v : fluxHistory) fluxMean += v;
                    fluxMean /= static_cast<float>(fluxHistory.size());

                    float fluxVar = 0.0f;
                    for (float v : fluxHistory) {
                        float d = v - fluxMean;
                        fluxVar += d * d;
                    }
                    float fluxStd = std::sqrt(fluxVar / static_cast<float>(fluxHistory.size()));
                    float onsetThresh = fluxMean + 1.35f * fluxStd + 0.012f;

                    float beatsPerSec = (estimatedBpm * cfg_.bpmMultiplier) / 60.0f;
                    float mixBeatsPerSec = (estimatedBpm * cfg_.mixBpmMultiplier) / 60.0f;
                    beatPhase += dtSec * beatsPerSec;
                    if (beatPhase >= 1.0f) beatPhase -= std::floor(beatPhase);
                    if (cfg_.needMixWave) {
                        mixBeatPhase += dtSec * mixBeatsPerSec;
                        if (mixBeatPhase >= 1.0f) mixBeatPhase -= std::floor(mixBeatPhase);
                    }

                    float msSinceLastBeat = std::chrono::duration<float, std::milli>(now - lastBeatTime).count();
                    if (msSinceLastBeat > 1800.0f && !ibiHistory.empty()) {
                        // Breakdown / stop: clear old tempo history so the next drop locks immediately
                        ibiHistory.clear();
                        pendingShiftCount = 0;
                        pendingShiftBpm = 0.0f;
                    }
                    if (flux > onsetThresh && msSinceLastBeat >= 220.0f) {
                        if (msSinceLastBeat <= 1200.0f) {
                            float instBpm = 60000.0f / msSinceLastBeat;
                            while (instBpm < 65.0f) instBpm *= 2.0f;
                            while (instBpm > 220.0f) instBpm *= 0.5f;

                            bool bigShift = !ibiHistory.empty() &&
                                (std::fabs(instBpm - estimatedBpm) / std::max(1.0f, estimatedBpm) > 0.12f);

                            if (bigShift) {
                                if (pendingShiftCount > 0 &&
                                    std::fabs(instBpm - pendingShiftBpm) / std::max(1.0f, pendingShiftBpm) <= 0.10f) {
                                    pendingShiftBpm = 0.5f * (pendingShiftBpm + instBpm);
                                    pendingShiftCount++;
                                    if (pendingShiftCount >= 2) {
                                        // Confirmed mid-song BPM switch: snap immediately
                                        estimatedBpm = pendingShiftBpm;
                                        ibiHistory.assign(2, estimatedBpm);
                                        pendingShiftCount = 0;
                                        pendingShiftBpm = 0.0f;
                                    }
                                } else {
                                    pendingShiftBpm = instBpm;
                                    pendingShiftCount = 1;
                                }
                            } else {
                                pendingShiftCount = 0;
                                pendingShiftBpm = 0.0f;
                                if (ibiHistory.size() >= 6) ibiHistory.erase(ibiHistory.begin());
                                ibiHistory.push_back(instBpm);
                                if (ibiHistory.size() == 2) {
                                    estimatedBpm = 0.5f * (ibiHistory[0] + ibiHistory[1]);
                                } else if (ibiHistory.size() >= 3) {
                                    sortedIbi = ibiHistory;
                                    std::sort(sortedIbi.begin(), sortedIbi.end());
                                    float medianBpm = sortedIbi[sortedIbi.size() / 2];
                                    estimatedBpm = estimatedBpm * 0.65f + medianBpm * 0.35f;
                                }
                            }
                        }
                        lastBeatTime = now;
                        beatPhase = 0.0f;
                        mixBeatPhase = 0.0f;
                    }

                    beatPulse = std::exp(-beatPhase * 4.2f);
                    vibClock += dtSec * beatsPerSec * 2.0f * PI;
                    if (vibClock > 2000.0f * PI) vibClock -= 2000.0f * PI;

                    if (cfg_.needMixWave) {
                        mixBeatPulse = std::exp(-mixBeatPhase * 4.2f);
                        mixVibClock += dtSec * mixBeatsPerSec * 2.0f * PI;
                        if (mixVibClock > 2000.0f * PI) mixVibClock -= 2000.0f * PI;
                    }

                    size_t waveWindow = std::min<size_t>(fftSize, 576);
                    size_t waveStart = (writePos + fftSize - waveWindow) % fftSize;
                    size_t bucket = std::max<size_t>(1, waveWindow / static_cast<size_t>(numBands));
                    float waveSmooth = 1.0f - std::exp(-dtSec * 38.0f);
                    const float centerBar = 0.5f * static_cast<float>(numBands - 1);

                    auto processWaveRing = [&](const std::vector<float>& srcRing, float& runPeak,
                                               std::vector<float>& outSmooth, std::vector<float>& outMixSmooth,
                                               float ripplePhaseOffset, float rippleScale) {
                        float fMax = 0.0f;
                        for (int b = 0; b < numBands; ++b) {
                            float best = 0.0f;
                            float bestAbs = 0.0f;
                            size_t baseIdx = waveStart + static_cast<size_t>(b) * bucket;
                            for (size_t k = 0; k < bucket; ++k) {
                                float v = srcRing[(baseIdx + k) % fftSize];
                                float a = std::fabs(v);
                                if (a > bestAbs) {
                                    bestAbs = a;
                                    best = v;
                                }
                            }
                            tmpWaveBars[b] = best;
                            if (bestAbs > fMax) fMax = bestAbs;
                        }
                        float invPeak = cfg_.gain;
                        if (cfg_.normalizeVolume) {
                            float wAttack = 1.0f - std::exp(-dtSec * 14.0f);
                            float wRelease = 1.0f - std::exp(-dtSec * 2.5f);
                            runPeak += (fMax - runPeak) * (fMax > runPeak ? wAttack : wRelease);
                            if (runPeak < 0.0006f) runPeak = 0.0006f;
                            invPeak = std::clamp(cfg_.gain / std::max(0.0006f, runPeak), 0.5f, 400.0f);
                        } else if (cfg_.autoGain) {
                            if (fMax > runPeak) runPeak = runPeak * 0.65f + fMax * 0.35f;
                            else runPeak = std::max(0.006f, runPeak * 0.98f);
                            invPeak = cfg_.gain / std::max(0.006f, runPeak);
                        } else {
                            runPeak = 1.0f;
                        }
                        for (int b = 0; b < numBands; ++b) {
                            float raw = tmpWaveBars[b] * invPeak;
                            float mag = std::pow(std::min(1.0f, std::fabs(raw) * 0.95f), 0.88f);
                            float baseTarget = (raw < 0.0f) ? -mag : mag;

                            float target1 = baseTarget;
                            float target2 = baseTarget;
                            if (cfg_.bpmSync) {
                                float distNorm = std::fabs(static_cast<float>(b) - centerBar) / std::max(1.0f, centerBar);
                                float centerWeight = cfg_.centerFocus ? (1.0f - 0.45f * distNorm) : 1.0f;

                                float bpmEnv1 = 0.42f + 0.78f * beatPulse;
                                float ripple1 = std::sin(vibClock * 2.0f + static_cast<float>(b) * 0.55f + ripplePhaseOffset) * beatPulse * rippleScale * centerWeight;
                                target1 = std::clamp(baseTarget * bpmEnv1 * centerWeight + ripple1, -1.0f, 1.0f);

                                if (cfg_.needMixWave) {
                                    float bpmEnv2 = 0.42f + 0.78f * mixBeatPulse;
                                    float ripple2 = std::sin(mixVibClock * 2.0f + static_cast<float>(b) * 0.55f + ripplePhaseOffset) * mixBeatPulse * rippleScale * centerWeight;
                                    target2 = std::clamp(baseTarget * bpmEnv2 * centerWeight + ripple2, -1.0f, 1.0f);
                                }
                            }
                            outSmooth[b] += (target1 - outSmooth[b]) * waveSmooth;
                            if (cfg_.needMixWave) {
                                outMixSmooth[b] += (target2 - outMixSmooth[b]) * waveSmooth;
                            }
                        }
                    };

                    processWaveRing(ring, waveRunningPeak, smoothWave, smoothMixWave, 0.0f, 0.28f);
                    if (cfg_.needTriWave) {
                        processWaveRing(ringLow, lowRunningPeak, smoothWaveLow, smoothMixLow, 0.0f, 0.24f);
                        processWaveRing(ringMid, midRunningPeak, smoothWaveMid, smoothMixMid, 1.2f, 0.22f);
                        processWaveRing(ringHigh, highRunningPeak, smoothWaveHigh, smoothMixHigh, 2.4f, 0.18f);
                    }

                    const float sensDb = std::max(10.0f, cfg_.sensitivity);
                    for (int b = 0; b < uniqueBands; ++b) {
                        float b0 = bandBinStart[b];
                        float b1 = bandBinEnd[b];
                        size_t i0 = std::min(half, static_cast<size_t>(std::floor(b0)));
                        size_t i1 = std::min(half, static_cast<size_t>(std::ceil(b1)));
                        float bandMag = 0.0f;
                        if (i1 <= i0) {
                            size_t lo = std::min(half, static_cast<size_t>(std::floor(b0)));
                            size_t hi = std::min(half, lo + 1);
                            float frac = b0 - static_cast<float>(lo);
                            bandMag = magBuf[lo] * (1.0f - frac) + magBuf[hi] * frac;
                        } else {
                            for (size_t k = i0; k <= i1; ++k) {
                                if (magBuf[k] > bandMag) bandMag = magBuf[k];
                            }
                        }
                        float tilt = 1.0f + 0.55f * (static_cast<float>(b) / std::max(1, uniqueBands - 1));
                        float db = 20.0f * std::log10(bandMag * tilt + 1e-7f);
                        rawUnique[b] = std::clamp((db + sensDb) / sensDb, 0.0f, 1.0f);
                    }

                    if (cfg_.spectrumScroll) {
                        scrollOffset += dtSec * 6.0f;
                        if (scrollOffset >= static_cast<float>(uniqueBands)) {
                            scrollOffset = std::fmod(scrollOffset, static_cast<float>(uniqueBands));
                        }
                    }

                    const float centerIdx = 0.5f * static_cast<float>(numBands - 1);
                    for (int i = 0; i < numBands; ++i) {
                        float basePos = cfg_.centerFocus
                            ? std::floor(std::fabs(static_cast<float>(i) - centerIdx))
                            : static_cast<float>(i);
                        float norm = 0.0f;
                        if (cfg_.spectrumScroll && uniqueBands > 1) {
                            float uLen = static_cast<float>(uniqueBands);
                            float pos = std::fmod(basePos - scrollOffset, uLen);
                            if (pos < 0.0f) pos += uLen;
                            int idx0 = static_cast<int>(std::floor(pos)) % uniqueBands;
                            int idx1 = (idx0 + 1) % uniqueBands;
                            float frac = pos - std::floor(pos);
                            norm = rawUnique[idx0] * (1.0f - frac) + rawUnique[idx1] * frac;
                        } else {
                            int src = std::clamp(static_cast<int>(basePos), 0, uniqueBands - 1);
                            norm = rawUnique[src];
                        }
                        float alpha = norm > smoothBands[i] ? attackAlpha : decayAlpha;
                        smoothBands[i] += (norm - smoothBands[i]) * alpha;
                    }
                } else {
                    float waveDecay = 1.0f - std::exp(-(dtClamped * 0.001f) * 12.0f);
                    bool anyNonZero = false;
                    for (int b = 0; b < numBands; ++b) {
                        smoothBands[b] *= (1.0f - decayAlpha);
                        if (smoothBands[b] < 0.001f) smoothBands[b] = 0.0f; else anyNonZero = true;
                        smoothWave[b] *= (1.0f - waveDecay);
                        if (std::fabs(smoothWave[b]) < 0.002f) smoothWave[b] = 0.0f; else anyNonZero = true;
                        if (cfg_.needTriWave) {
                            smoothWaveLow[b] *= (1.0f - waveDecay);
                            smoothWaveMid[b] *= (1.0f - waveDecay);
                            smoothWaveHigh[b] *= (1.0f - waveDecay);
                            if (std::fabs(smoothWaveLow[b]) < 0.002f) smoothWaveLow[b] = 0.0f; else anyNonZero = true;
                            if (std::fabs(smoothWaveMid[b]) < 0.002f) smoothWaveMid[b] = 0.0f; else anyNonZero = true;
                            if (std::fabs(smoothWaveHigh[b]) < 0.002f) smoothWaveHigh[b] = 0.0f; else anyNonZero = true;
                        }
                        if (cfg_.needMixWave) {
                            smoothMixWave[b] *= (1.0f - waveDecay);
                            if (std::fabs(smoothMixWave[b]) < 0.002f) smoothMixWave[b] = 0.0f; else anyNonZero = true;
                            if (cfg_.needTriWave) {
                                smoothMixLow[b] *= (1.0f - waveDecay);
                                smoothMixMid[b] *= (1.0f - waveDecay);
                                smoothMixHigh[b] *= (1.0f - waveDecay);
                                if (std::fabs(smoothMixLow[b]) < 0.002f) smoothMixLow[b] = 0.0f; else anyNonZero = true;
                                if (std::fabs(smoothMixMid[b]) < 0.002f) smoothMixMid[b] = 0.0f; else anyNonZero = true;
                                if (std::fabs(smoothMixHigh[b]) < 0.002f) smoothMixHigh[b] = 0.0f; else anyNonZero = true;
                            }
                        }
                    }
                    beatPulse *= (1.0f - waveDecay);
                    mixBeatPulse *= (1.0f - waveDecay);
                    allZeroPublished = !anyNonZero;
                    hasAudio_.store(anyNonZero, std::memory_order_relaxed);
                }

                {
                    const size_t nBytes = static_cast<size_t>(numBands) * sizeof(float);
                    std::lock_guard<std::mutex> lk(dataMtx_);
                    std::memcpy(bands_.data(), smoothBands.data(), nBytes);
                    std::memcpy(waveform_.data(), smoothWave.data(), nBytes);
                    if (cfg_.needTriWave) {
                        std::memcpy(waveLow_.data(), smoothWaveLow.data(), nBytes);
                        std::memcpy(waveMid_.data(), smoothWaveMid.data(), nBytes);
                        std::memcpy(waveHigh_.data(), smoothWaveHigh.data(), nBytes);
                    }
                    if (cfg_.needMixWave) {
                        std::memcpy(mixWaveform_.data(), smoothMixWave.data(), nBytes);
                        if (cfg_.needTriWave) {
                            std::memcpy(mixWaveLow_.data(), smoothMixLow.data(), nBytes);
                            std::memcpy(mixWaveMid_.data(), smoothMixMid.data(), nBytes);
                            std::memcpy(mixWaveHigh_.data(), smoothMixHigh.data(), nBytes);
                        }
                    }
                }
            }
        }

        client->Stop();
        capture->Release();
        CloseHandle(sampleReadyEvent);
    }
};

// -----------------------------------------------------------------------------
// Album Cover Palette Extractor (ported from SongColors.cs using WinRT + WIC)
// -----------------------------------------------------------------------------
static std::mutex g_coverColorMtx;
static RgbColor g_coverColors[3] = {{53, 62, 162}, {230, 221, 198}, {97, 115, 114}};
static std::atomic<bool> g_coverColorsDirty{false};
static std::atomic<bool> g_coverStop{false};
static HANDLE g_coverStopEvent = nullptr;
static std::thread g_coverThread;

static void RgbToHsl(uint8_t r, uint8_t g, uint8_t b, float& h, float& s, float& l) {
    float rf = r / 255.0f, gf = g / 255.0f, bf = b / 255.0f;
    float mx = std::max({rf, gf, bf});
    float mn = std::min({rf, gf, bf});
    float d = mx - mn;
    l = (mx + mn) * 0.5f;
    if (d < 1e-5f) {
        h = 0.0f;
        s = 0.0f;
        return;
    }
    s = (l > 0.5f) ? d / (2.0f - mx - mn) : d / (mx + mn);
    if (mx == rf) h = std::fmod((gf - bf) / d + (gf < bf ? 6.0f : 0.0f), 6.0f);
    else if (mx == gf) h = (bf - rf) / d + 2.0f;
    else h = (rf - gf) / d + 4.0f;
    h *= 60.0f;
}

static RgbColor HslToRgb(float h, float s, float l) {
    h = std::fmod(std::fmod(h, 360.0f) + 360.0f, 360.0f);
    s = std::clamp(s, 0.0f, 1.0f);
    l = std::clamp(l, 0.0f, 1.0f);
    float c = (1.0f - std::fabs(2.0f * l - 1.0f)) * s;
    float x = c * (1.0f - std::fabs(std::fmod(h / 60.0f, 2.0f) - 1.0f));
    float m = l - c * 0.5f;
    float rf = 0, gf = 0, bf = 0;
    if (h < 60) { rf = c; gf = x; }
    else if (h < 120) { rf = x; gf = c; }
    else if (h < 180) { gf = c; bf = x; }
    else if (h < 240) { gf = x; bf = c; }
    else if (h < 300) { rf = x; bf = c; }
    else { rf = c; bf = x; }
    return {
        static_cast<uint8_t>(std::clamp(static_cast<int>(std::lround((rf + m) * 255.0f)), 0, 255)),
        static_cast<uint8_t>(std::clamp(static_cast<int>(std::lround((gf + m) * 255.0f)), 0, 255)),
        static_cast<uint8_t>(std::clamp(static_cast<int>(std::lround((bf + m) * 255.0f)), 0, 255))
    };
}

static RgbColor EnsureReadable(RgbColor c) {
    float h, s, l;
    RgbToHsl(c.r, c.g, c.b, h, s, l);
    if (l < 0.35f) l = 0.42f;
    if (l > 0.85f) l = 0.80f;
    if (s > 0.15f && s < 0.45f) s = std::min(0.65f, s * 1.35f);
    return HslToRgb(h, s, l);
}

static bool ExtractPaletteFromImageBytes(const std::vector<BYTE>& bytes, RgbColor out[3]) {
    if (bytes.empty()) return false;

    IWICImagingFactory* factory = nullptr;
    HRESULT hr = CoCreateInstance(
        CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
        IID_PPV_ARGS(&factory));
    if (FAILED(hr) || !factory) return false;

    IWICStream* wicStream = nullptr;
    hr = factory->CreateStream(&wicStream);
    if (FAILED(hr) || !wicStream) { factory->Release(); return false; }

    hr = wicStream->InitializeFromMemory(const_cast<BYTE*>(bytes.data()), static_cast<DWORD>(bytes.size()));
    if (FAILED(hr)) { wicStream->Release(); factory->Release(); return false; }

    IWICBitmapDecoder* decoder = nullptr;
    hr = factory->CreateDecoderFromStream(wicStream, nullptr, WICDecodeMetadataCacheOnDemand, &decoder);
    if (FAILED(hr) || !decoder) { wicStream->Release(); factory->Release(); return false; }

    IWICBitmapFrameDecode* frame = nullptr;
    hr = decoder->GetFrame(0, &frame);
    if (FAILED(hr) || !frame) { decoder->Release(); wicStream->Release(); factory->Release(); return false; }

    IWICBitmapScaler* scaler = nullptr;
    hr = factory->CreateBitmapScaler(&scaler);
    if (FAILED(hr) || !scaler) { frame->Release(); decoder->Release(); wicStream->Release(); factory->Release(); return false; }

    constexpr UINT W = 40, H = 40;
    hr = scaler->Initialize(frame, W, H, WICBitmapInterpolationModeFant);
    IWICFormatConverter* conv = nullptr;
    if (SUCCEEDED(hr)) hr = factory->CreateFormatConverter(&conv);
    if (SUCCEEDED(hr) && conv) {
        hr = conv->Initialize(scaler, GUID_WICPixelFormat32bppBGRA, WICBitmapDitherTypeNone, nullptr, 0.0, WICBitmapPaletteTypeCustom);
    }

    std::vector<BYTE> px(W * H * 4);
    bool ok = false;
    if (SUCCEEDED(hr) && conv) {
        hr = conv->CopyPixels(nullptr, W * 4, static_cast<UINT>(px.size()), px.data());
        ok = SUCCEEDED(hr);
    }

    if (conv) conv->Release();
    scaler->Release();
    frame->Release();
    decoder->Release();
    wicStream->Release();
    factory->Release();
    if (!ok) return false;

    struct Bucket {
        double weight = 0.0;
        double rSum = 0.0, gSum = 0.0, bSum = 0.0;
        int count = 0;
        RgbColor avg() const {
            if (count == 0 || weight <= 0.0) return {255, 255, 255};
            return EnsureReadable({
                static_cast<uint8_t>(std::clamp(static_cast<int>(std::lround(rSum / weight)), 0, 255)),
                static_cast<uint8_t>(std::clamp(static_cast<int>(std::lround(gSum / weight)), 0, 255)),
                static_cast<uint8_t>(std::clamp(static_cast<int>(std::lround(bSum / weight)), 0, 255))
            });
        }
    };

    constexpr int HUE_BINS = 24;
    Bucket bins[HUE_BINS];
    double totalR = 0, totalG = 0, totalB = 0;
    int totalN = 0;

    for (UINT i = 0; i < W * H; ++i) {
        uint8_t b = px[i * 4 + 0];
        uint8_t g = px[i * 4 + 1];
        uint8_t r = px[i * 4 + 2];
        totalR += r; totalG += g; totalB += b; totalN++;

        float h, s, l;
        RgbToHsl(r, g, b, h, s, l);
        if (l < 0.10f || l > 0.92f) continue;

        double w;
        if (s < 0.16f) {
            w = 0.04;
        } else {
            double satWeight = std::pow(static_cast<double>(s), 2.2) * 6.0;
            double lumWeight = std::max(0.15, 1.0 - std::fabs(static_cast<double>(l) - 0.52) * 1.4);
            w = satWeight * lumWeight;
        }
        int bin = static_cast<int>(std::floor(h / (360.0f / HUE_BINS))) % HUE_BINS;
        bins[bin].weight += w;
        bins[bin].rSum += r * w;
        bins[bin].gSum += g * w;
        bins[bin].bSum += b * w;
        bins[bin].count++;
    }

    int order[HUE_BINS];
    for (int i = 0; i < HUE_BINS; ++i) order[i] = i;
    std::sort(order, order + HUE_BINS, [&](int a, int b) {
        return bins[a].weight > bins[b].weight;
    });

    std::vector<int> picked;
    for (int idx : order) {
        if (bins[idx].weight <= 0.05) break;
        bool distinct = true;
        for (int prev : picked) {
            int dist = std::abs(idx - prev);
            dist = std::min(dist, HUE_BINS - dist);
            if (dist < 2) { distinct = false; break; }
        }
        if (distinct) {
            picked.push_back(idx);
            if (picked.size() == 3) break;
        }
    }

    if (picked.empty()) {
        RgbColor avg = totalN > 0 ? EnsureReadable({
            static_cast<uint8_t>(std::clamp(static_cast<int>(std::lround(totalR / totalN)), 0, 255)),
            static_cast<uint8_t>(std::clamp(static_cast<int>(std::lround(totalG / totalN)), 0, 255)),
            static_cast<uint8_t>(std::clamp(static_cast<int>(std::lround(totalB / totalN)), 0, 255))
        }) : RgbColor{220, 220, 220};
        out[0] = avg;
        out[1] = avg;
        out[2] = avg;
        return true;
    }

    out[0] = bins[picked[0]].avg();
    if (picked.size() >= 2) {
        out[1] = bins[picked[1]].avg();
    } else {
        float h, s, l;
        RgbToHsl(out[0].r, out[0].g, out[0].b, h, s, l);
        out[1] = HslToRgb(std::fmod(h + 30.0f, 360.0f), std::min(1.0f, s * 0.9f), std::min(0.85f, l + 0.12f));
    }
    if (picked.size() >= 3) {
        out[2] = bins[picked[2]].avg();
    } else {
        float h, s, l;
        RgbToHsl(out[0].r, out[0].g, out[0].b, h, s, l);
        out[2] = HslToRgb(std::fmod(h + 330.0f, 360.0f), std::min(1.0f, s * 0.85f), std::min(0.85f, l + 0.18f));
    }
    return true;
}

static void CoverColorThreadMain() {
    bool apartmentInited = false;
    try {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
        apartmentInited = true;
    } catch (...) {
        return;
    }

    try {
        std::wstring lastKey;

        while (!g_coverStop.load(std::memory_order_relaxed)) {
            if (g_settings.mixFollowCover) {
                try {
                    auto mgr = GlobalSystemMediaTransportControlsSessionManager::RequestAsync().get();
                    if (mgr) {
                        GlobalSystemMediaTransportControlsSession session{nullptr};
                        auto sessions = mgr.GetSessions();
                        for (uint32_t i = 0; i < sessions.Size(); ++i) {
                            auto s = sessions.GetAt(i);
                            std::wstring id = s.SourceAppUserModelId().c_str();
                            std::wstring low = id;
                            for (auto& ch : low) ch = static_cast<wchar_t>(std::towlower(ch));
                            if (low.find(L"spotify") != std::wstring::npos) {
                                session = s;
                                break;
                            }
                        }
                        if (!session) session = mgr.GetCurrentSession();
                        if (session) {
                            auto props = session.TryGetMediaPropertiesAsync().get();
                            if (props) {
                                std::wstring key = std::wstring(props.Artist().c_str()) + L"||" +
                                                   std::wstring(props.Title().c_str()) + L"||" +
                                                   std::wstring(props.AlbumTitle().c_str());
                                if (!key.empty() && key != lastKey && props.Thumbnail()) {
                                    auto stream = props.Thumbnail().OpenReadAsync().get();
                                    if (stream && stream.Size() > 0 && stream.Size() < 10 * 1024 * 1024) {
                                        uint32_t len = static_cast<uint32_t>(stream.Size());
                                        DataReader reader(stream);
                                        reader.LoadAsync(len).get();
                                        std::vector<BYTE> bytes(len);
                                        reader.ReadBytes(bytes);
                                        reader.Close();

                                        RgbColor pal[3];
                                        if (ExtractPaletteFromImageBytes(bytes, pal)) {
                                            std::lock_guard<std::mutex> lk(g_coverColorMtx);
                                            g_coverColors[0] = pal[0];
                                            g_coverColors[1] = pal[1];
                                            g_coverColors[2] = pal[2];
                                            g_coverColorsDirty.store(true, std::memory_order_release);
                                            lastKey = key;
                                        }
                                    }
                                }
                            }
                        }
                    }
                } catch (...) {}
            }

            WaitForSingleObject(g_coverStopEvent, 2500);
        }
    } catch (...) {}

    if (apartmentInited) {
        try { winrt::uninit_apartment(); } catch (...) {}
    }
}

// -----------------------------------------------------------------------------
// Taskbar XAML Hook & Window-Thread Helpers
// -----------------------------------------------------------------------------
using CTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void*, void*);
using CSecondaryTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void*, void*);
using TaskbarHost_FrameHeight_t = int(WINAPI*)(void*);
using Std_Ref_Decref_t = void(WINAPI*)(void*);
using TrayUI_StartTaskbar_t = void(WINAPI*)(void*);

static CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original = nullptr;
static CSecondaryTaskBand_GetTaskbarHost_t CSecondaryTaskBand_GetTaskbarHost_Original = nullptr;
static TaskbarHost_FrameHeight_t TaskbarHost_FrameHeight_Original = nullptr;
static Std_Ref_Decref_t Std_Ref_Decref_Original = nullptr;
static TrayUI_StartTaskbar_t TrayUI_StartTaskbar_Original = nullptr;
static void* CTaskBand_ITaskListWndSite_vftable = nullptr;
static void* CSecondaryTaskBand_ITaskListWndSite_vftable = nullptr;

using WindowThreadProc = void(*)(void*);

static bool RunFromWindowThread(HWND hWnd, WindowThreadProc proc, void* param) {
    static const UINT kMsg = RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);
    struct Payload { WindowThreadProc proc; void* param; };
    DWORD tid = GetWindowThreadProcessId(hWnd, nullptr);
    if (!tid) return false;
    if (tid == GetCurrentThreadId()) {
        try { proc(param); } catch (...) {}
        return true;
    }
    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC,
        [](int code, WPARAM w, LPARAM l) CALLBACK -> LRESULT {
            if (code == HC_ACTION) {
                auto* cwp = reinterpret_cast<const CWPSTRUCT*>(l);
                static const UINT kM = RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);
                if (cwp->message == kM) {
                    auto* p = reinterpret_cast<Payload*>(cwp->lParam);
                    try { p->proc(p->param); } catch (...) {}
                }
            }
            return CallNextHookEx(nullptr, code, w, l);
        }, nullptr, tid);
    if (!hook) return false;
    Payload pay{proc, param};
    SendMessageW(hWnd, kMsg, 0, reinterpret_cast<LPARAM>(&pay));
    UnhookWindowsHookEx(hook);
    return true;
}

static bool IsReadableMemoryRange(const void* address, size_t size) {
    if (!address || size == 0) return false;
    MEMORY_BASIC_INFORMATION mbi{};
    if (!VirtualQuery(address, &mbi, sizeof(mbi)) ||
        mbi.State != MEM_COMMIT ||
        (mbi.Protect & (PAGE_GUARD | PAGE_NOACCESS))) {
        return false;
    }
    uintptr_t start = reinterpret_cast<uintptr_t>(address);
    uintptr_t regStart = reinterpret_cast<uintptr_t>(mbi.BaseAddress);
    uintptr_t regEnd = regStart + mbi.RegionSize;
    return start >= regStart && start <= regEnd && size <= regEnd - start;
}

static HMONITOR GetMonitorByNumber(int monitorNumber) {
    HMONITOR result = nullptr;
    int current = 0;
    struct Ctx { int target; HMONITOR* result; int* current; };
    Ctx ctx{monitorNumber - 1, &result, &current};
    EnumDisplayMonitors(nullptr, nullptr,
        [](HMONITOR hMon, HDC, LPRECT, LPARAM lp) CALLBACK -> BOOL {
            auto* c = reinterpret_cast<Ctx*>(lp);
            if (*c->current == c->target) { *c->result = hMon; return FALSE; }
            (*c->current)++;
            return TRUE;
        }, reinterpret_cast<LPARAM>(&ctx));
    return result;
}

static HWND FindTaskbarWndForMonitor(HMONITOR targetMonitor) {
    struct Ctx { HMONITOR target; HWND result; };
    Ctx ctx{targetMonitor, nullptr};
    EnumWindows([](HWND hWnd, LPARAM lp) CALLBACK -> BOOL {
        auto* c = reinterpret_cast<Ctx*>(lp);
        DWORD pid = 0;
        wchar_t cls[64] = {};
        if (GetWindowThreadProcessId(hWnd, &pid) && pid == GetCurrentProcessId() &&
            GetClassNameW(hWnd, cls, ARRAYSIZE(cls)) &&
            (_wcsicmp(cls, L"Shell_TrayWnd") == 0 || _wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0)) {
            HMONITOR hMon = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
            if (hMon == c->target) {
                c->result = hWnd;
                return FALSE;
            }
        }
        return TRUE;
    }, reinterpret_cast<LPARAM>(&ctx));
    return ctx.result;
}

static HWND FindTargetTaskbarWnd() {
    if (g_settings.monitorMode == L"number") {
        if (HMONITOR mon = GetMonitorByNumber(g_settings.monitorNumber)) {
            if (HWND hWnd = FindTaskbarWndForMonitor(mon)) return hWnd;
        }
    } else if (g_settings.monitorMode == L"secondary") {
        HWND sec = nullptr;
        EnumWindows([](HWND hWnd, LPARAM lp) CALLBACK -> BOOL {
            DWORD pid = 0;
            wchar_t cls[64] = {};
            if (GetWindowThreadProcessId(hWnd, &pid) && pid == GetCurrentProcessId() &&
                GetClassNameW(hWnd, cls, ARRAYSIZE(cls)) &&
                _wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0) {
                *reinterpret_cast<HWND*>(lp) = hWnd;
                return FALSE;
            }
            return TRUE;
        }, reinterpret_cast<LPARAM>(&sec));
        if (sec) return sec;
    }

    // Default / fallback: primary taskbar
    HWND primary = nullptr;
    EnumWindows([](HWND hWnd, LPARAM lp) CALLBACK -> BOOL {
        DWORD pid = 0;
        wchar_t cls[64] = {};
        if (GetWindowThreadProcessId(hWnd, &pid) && pid == GetCurrentProcessId() &&
            GetClassNameW(hWnd, cls, ARRAYSIZE(cls)) &&
            _wcsicmp(cls, L"Shell_TrayWnd") == 0) {
            *reinterpret_cast<HWND*>(lp) = hWnd;
            return FALSE;
        }
        return TRUE;
    }, reinterpret_cast<LPARAM>(&primary));
    return primary;
}

static XamlRoot GetTaskbarXamlRoot(HWND hTaskbarWnd) {
    wchar_t clsBuf[64] = {};
    GetClassNameW(hTaskbarWnd, clsBuf, ARRAYSIZE(clsBuf));
    bool isSecondary = _wcsicmp(clsBuf, L"Shell_SecondaryTrayWnd") == 0;
    HWND hTaskSwWnd = isSecondary
        ? FindWindowExW(hTaskbarWnd, nullptr, L"WorkerW", nullptr)
        : reinterpret_cast<HWND>(GetPropW(hTaskbarWnd, L"TaskbandHWND"));
    if (!hTaskSwWnd) return nullptr;

    void* taskBand = reinterpret_cast<void*>(GetWindowLongPtrW(hTaskSwWnd, 0));
    if (!taskBand) return nullptr;

    void* expectedVftable = isSecondary
        ? CSecondaryTaskBand_ITaskListWndSite_vftable
        : CTaskBand_ITaskListWndSite_vftable;
    auto getTaskbarHost = isSecondary
        ? CSecondaryTaskBand_GetTaskbarHost_Original
        : CTaskBand_GetTaskbarHost_Original;
    if (!expectedVftable || !getTaskbarHost) return nullptr;

    void* taskBandSite = taskBand;
    constexpr int kMaxSlots = 20;
    for (int i = 0;; ++i) {
        if (!IsReadableMemoryRange(taskBandSite, sizeof(void*))) return nullptr;
        if (*reinterpret_cast<void**>(taskBandSite) == expectedVftable) break;
        if (i == kMaxSlots) return nullptr;
        taskBandSite = reinterpret_cast<void**>(taskBandSite) + 1;
    }

    void* taskbarHostSharedPtr[2]{};
    getTaskbarHost(taskBandSite, taskbarHostSharedPtr);
    if (!taskbarHostSharedPtr[0]) {
        if (taskbarHostSharedPtr[1] && Std_Ref_Decref_Original)
            Std_Ref_Decref_Original(taskbarHostSharedPtr[1]);
        return nullptr;
    }

    size_t offset = 0;
    bool recognized = false;
#if defined(_M_X64) || defined(__x86_64__)
    const BYTE* b = reinterpret_cast<const BYTE*>(TaskbarHost_FrameHeight_Original);
    if (IsReadableMemoryRange(b, 8) &&
        b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC && b[4] == 0x48 &&
        b[5] == 0x83 && b[6] == 0xC1 && b[7] <= 0x7F) {
        offset = b[7];
        recognized = true;
    }
#elif defined(_M_ARM64) || defined(__aarch64__)
    const DWORD* p = reinterpret_cast<const DWORD*>(TaskbarHost_FrameHeight_Original);
    if (IsReadableMemoryRange(p, sizeof(DWORD) * 4) &&
        p[0] == 0xD503237F && (p[1] & 0xFFC07FFF) == 0xA9807BFD &&
        p[2] == 0x910003FD && (p[3] & 0xFFF00FE0) == 0xF8400C00) {
        offset = (p[3] >> 12) & 0xFF;
        recognized = true;
    }
#endif

    if (!recognized || !IsReadableMemoryRange(static_cast<BYTE*>(taskbarHostSharedPtr[0]) + offset, sizeof(::IUnknown*))) {
        if (taskbarHostSharedPtr[1] && Std_Ref_Decref_Original)
            Std_Ref_Decref_Original(taskbarHostSharedPtr[1]);
        return nullptr;
    }

    auto* taskbarElementUnk = *reinterpret_cast<::IUnknown**>(static_cast<BYTE*>(taskbarHostSharedPtr[0]) + offset);
    FrameworkElement taskbarElement{nullptr};
    HRESULT hr = taskbarElementUnk
        ? taskbarElementUnk->QueryInterface(winrt::guid_of<FrameworkElement>(), winrt::put_abi(taskbarElement))
        : E_FAIL;

    auto result = taskbarElement ? taskbarElement.XamlRoot() : nullptr;
    if (taskbarHostSharedPtr[1] && Std_Ref_Decref_Original)
        Std_Ref_Decref_Original(taskbarHostSharedPtr[1]);
    return SUCCEEDED(hr) ? result : nullptr;
}

static FrameworkElement FindChildByName(DependencyObject const& parent, std::wstring_view name, int depth = 16) {
    if (!parent || depth <= 0) return nullptr;
    int count = VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; ++i) {
        auto child = VisualTreeHelper::GetChild(parent, i);
        if (auto fe = child.try_as<FrameworkElement>()) {
            if (fe.Name() == name) return fe;
        }
        if (auto found = FindChildByName(child, name, depth - 1)) return found;
    }
    return nullptr;
}

static Grid FindTaskbarRootGrid(FrameworkElement const& root) {
    int count = VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; ++i) {
        auto c = VisualTreeHelper::GetChild(root, i).try_as<FrameworkElement>();
        if (c && winrt::get_class_name(c) == L"Taskbar.TaskbarFrame") {
            auto rg = FindChildByName(c, L"RootGrid", 6);
            return rg ? rg.try_as<Grid>() : nullptr;
        }
    }
    return nullptr;
}

// -----------------------------------------------------------------------------
// Visualizer XAML UI State (UI Thread Only)
// -----------------------------------------------------------------------------
static constexpr wchar_t kContainerName[] = L"SpotifyTaskbarVisualizerRoot";

static std::atomic<bool> g_unloading{false};
static std::atomic<bool> g_afterInitDone{false};
static HWND g_taskbarWnd = nullptr;
static std::unique_ptr<CaptureSession> g_capture;

static Grid g_rootGrid{nullptr};
static Border g_vizContainer{nullptr};
static Grid g_contentHost{nullptr};
static Canvas g_vizCanvas{nullptr};
static ScaleTransform g_vizScale{nullptr};
static Viewbox g_spotifyLogo{nullptr};
static CompositeTransform g_logoTransform{nullptr};
static TextBlock g_waitingText{nullptr};
static TranslateTransform g_textTransform{nullptr};
static DispatcherTimer g_timer{nullptr};
static winrt::event_token g_layoutToken{};
static bool g_hasLayoutToken = false;

// Space-reservation state so the visualizer never overlaps left-aligned or crowded labeled icons
static FrameworkElement g_pushedLeftElem{nullptr};
static Thickness g_pushedLeftOrigMargin{0, 0, 0, 0};
static bool g_hasPushedLeft = false;
static FrameworkElement g_pushedRepeater{nullptr};
static Thickness g_pushedRepeaterOrigMargin{0, 0, 0, 0};
static bool g_hasPushedRepeater = false;

static double g_totalWidth = 151.0;
static double g_vizWidth = 151.0;
static double g_vizHeight = 32.0;
static double g_padX = 0.0;
static double g_padY = 0.0;
static double g_logoSize = 18.0;
static int g_frameTickCounter = 0;
static int g_styleSyncCounter = 0;
static bool g_stylerSyncedOnce = false;

// Idle morph animation state (0.0 = live visualizer, 1.0 = Spotify logo left + "Waiting for song...")
static std::chrono::steady_clock::time_point g_silentSince;
static std::chrono::steady_clock::time_point g_lastTickTime;
static double g_idleAnimT = 0.0;
static double g_lastAppliedIdleT = -1.0;
static bool g_wasSilent = false;

// Visual layers
static std::vector<XamlRect> g_specRects;
static SolidColorBrush g_specBrush{nullptr};
static bool g_specIsMix = false;

static std::vector<XamlRect> g_vcRects;
static SolidColorBrush g_vcBrush{nullptr};
static bool g_vcIsMix = false;

static XamlPolyline g_singleLine{nullptr};
static SolidColorBrush g_singleLineBrush{nullptr};
static bool g_singleLineIsMix = false;

static XamlPolyline g_triLow{nullptr}, g_triMid{nullptr}, g_triHigh{nullptr};
static SolidColorBrush g_triLowBrush{nullptr}, g_triMidBrush{nullptr}, g_triHighBrush{nullptr};

static XamlPolyline g_mixTriLow{nullptr}, g_mixTriMid{nullptr}, g_mixTriHigh{nullptr};
static SolidColorBrush g_mixTriLowBrush{nullptr}, g_mixTriMidBrush{nullptr}, g_mixTriHighBrush{nullptr};

static AudioSnapshot g_snap;

static Color MakeColor(uint8_t a, RgbColor c) {
    return ColorHelper::FromArgb(a, c.r, c.g, c.b);
}

static void RefreshMixBrushesFromPalette() {
    try {
        RgbColor c0 = g_settings.mixColor;
        RgbColor c1 = g_settings.mixColor;
        RgbColor c2 = g_settings.mixColor;
        if (g_settings.mixFollowCover) {
            std::lock_guard<std::mutex> lk(g_coverColorMtx);
            c0 = g_coverColors[0];
            c1 = g_coverColors[1];
            c2 = g_coverColors[2];
        }

        uint8_t a = g_settings.mixAlpha;
        uint8_t aMid = static_cast<uint8_t>(std::lround(a * 0.65));
        uint8_t aHigh = static_cast<uint8_t>(std::lround(a * 0.35));

        if (g_specIsMix && g_specBrush) g_specBrush.Color(MakeColor(a, c0));
        if (g_vcIsMix && g_vcBrush) g_vcBrush.Color(MakeColor(a, c0));
        if (g_singleLineIsMix && g_singleLineBrush) g_singleLineBrush.Color(MakeColor(a, c0));

        if (g_mixTriLowBrush) g_mixTriLowBrush.Color(MakeColor(a, c0));
        if (g_mixTriMidBrush) g_mixTriMidBrush.Color(MakeColor(aMid, c1));
        if (g_mixTriHighBrush) g_mixTriHighBrush.Color(MakeColor(aHigh, c2));
    } catch (...) {}
}

static Brush CloneTaskbarBrush(Brush const& src) {
    if (!src) return nullptr;
    if (auto ac = src.try_as<AcrylicBrush>()) {
        AcrylicBrush copy;
        copy.BackgroundSource(ac.BackgroundSource());
        copy.TintColor(ac.TintColor());
        copy.TintOpacity(ac.TintOpacity());
        copy.FallbackColor(ac.FallbackColor());
        return copy;
    }
    if (auto sc = src.try_as<SolidColorBrush>()) {
        return SolidColorBrush(sc.Color());
    }
    return src;
}

static bool SyncStyleFromTaskbarStyler() {
    if (!g_settings.followTaskbarStyler || !g_rootGrid || !g_vizContainer) return false;
    try {
        Brush sampledBg{nullptr};
        Brush sampledBorderBrush{nullptr};
        Thickness sampledBorderThick{0, 0, 0, 0};
        CornerRadius sampledRadius{5, 5, 5, 5};
        double sampledHeight = 0.0;
        bool found = false;

        // 1. Prefer a live Taskbar.TaskListButton's Border#BackgroundElement (works on primary & secondary monitors)
        if (auto repeater = FindChildByName(g_rootGrid, L"TaskbarFrameRepeater", 8)) {
            int n = VisualTreeHelper::GetChildrenCount(repeater);
            for (int i = 0; i < n && !found; ++i) {
                auto child = VisualTreeHelper::GetChild(repeater, i).try_as<FrameworkElement>();
                if (!child || winrt::get_class_name(child) != L"Taskbar.TaskListButton") continue;
                if (child.Visibility() != Visibility::Visible || child.ActualWidth() <= 1.0) continue;
                if (auto bgElem = FindChildByName(child, L"BackgroundElement", 8)) {
                    if (auto bdr = bgElem.try_as<Border>()) {
                        auto bg = bdr.Background();
                        if (bg) {
                            sampledBg = bg;
                            sampledBorderBrush = bdr.BorderBrush();
                            sampledBorderThick = bdr.BorderThickness();
                            sampledRadius = bdr.CornerRadius();
                            if (bdr.ActualHeight() >= 20.0 && bdr.ActualHeight() <= 56.0) {
                                sampledHeight = bdr.ActualHeight();
                            }
                            found = true;
                        }
                    }
                }
            }
        }

        // 2. Also check SystemTrayFrameGrid (often carries the theme's canonical Acrylic/CornerRadius, e.g. Squircle)
        if (auto xr = g_rootGrid.XamlRoot()) {
            if (auto rootContent = xr.Content().try_as<FrameworkElement>()) {
                if (auto tray = FindChildByName(rootContent, L"SystemTrayFrameGrid", 12)) {
                    if (auto trayPanel = tray.try_as<Panel>()) {
                        auto bg = trayPanel.Background();
                        if (bg) {
                            if (!found || bg.try_as<AcrylicBrush>()) {
                                sampledBg = bg;
                                if (auto trayGrid = tray.try_as<Grid>()) {
                                    sampledRadius = trayGrid.CornerRadius();
                                    sampledBorderBrush = trayGrid.BorderBrush();
                                    sampledBorderThick = trayGrid.BorderThickness();
                                }
                                if (sampledHeight < 20.0 && tray.ActualHeight() >= 20.0 && tray.ActualHeight() <= 56.0) {
                                    sampledHeight = tray.ActualHeight();
                                }
                                found = true;
                            }
                        }
                    }
                }
            }
        }

        if (!found) return false;

        if (auto cloned = CloneTaskbarBrush(sampledBg)) {
            g_vizContainer.Background(cloned);
        }
        g_vizContainer.CornerRadius(sampledRadius);
        g_vizContainer.BorderThickness(sampledBorderThick);
        if (sampledBorderBrush) {
            g_vizContainer.BorderBrush(sampledBorderBrush);
        }

        double targetH = (sampledHeight >= 20.0) ? sampledHeight : (g_vizHeight + 6.0);
        g_padX = 6.0;
        g_padY = std::max(0.0, (targetH - g_vizHeight) * 0.5);
        g_totalWidth = g_vizWidth + g_padX * 2.0;

        g_vizContainer.Width(g_totalWidth);
        g_vizContainer.Height(targetH);
        g_vizContainer.Padding({g_padX, g_padY, g_padX, g_padY});
        g_stylerSyncedOnce = true;
        return true;
    } catch (...) {
        return false;
    }
}

static void RestoreLeftPush() {
    if (g_hasPushedLeft && g_pushedLeftElem) {
        try { g_pushedLeftElem.Margin(g_pushedLeftOrigMargin); } catch (...) {}
    }
    g_pushedLeftElem = nullptr;
    g_hasPushedLeft = false;
}

static void RestoreRepeaterPush() {
    if (g_hasPushedRepeater && g_pushedRepeater) {
        try { g_pushedRepeater.Margin(g_pushedRepeaterOrigMargin); } catch (...) {}
    }
    g_pushedRepeater = nullptr;
    g_hasPushedRepeater = false;
}

static void CollectTaskbarRepeaterBounds(DependencyObject const& repeater, UIElement const& relativeTo,
                                         double& minIconX, double& maxIconX,
                                         double& pinnedLeftMaxX,
                                         FrameworkElement& leftmostTaskBtn) {
    if (!repeater) return;

    struct ItemRect {
        double left;
        double right;
        bool isTaskButton;
    };
    std::vector<ItemRect> items;

    int n = VisualTreeHelper::GetChildrenCount(repeater);
    for (int i = 0; i < n; ++i) {
        auto child = VisualTreeHelper::GetChild(repeater, i).try_as<FrameworkElement>();
        if (!child) continue;
        try {
            if (child.Visibility() != Visibility::Visible || child.ActualWidth() <= 1.0) continue;
            auto cls = winrt::get_class_name(child);
            auto pt = child.TransformToVisual(relativeTo).TransformPoint({0, 0});
            double left = pt.X;
            double right = pt.X + child.ActualWidth();
            if (right <= 1.0) continue;

            bool isTaskBtn = (cls == L"Taskbar.TaskListButton");
            items.push_back({left, right, isTaskBtn});
            if (isTaskBtn) {
                if (left < minIconX) {
                    minIconX = left;
                    leftmostTaskBtn = child;
                }
                if (right > maxIconX) maxIconX = right;
            }
        } catch (...) {}
    }

    // Detect Start button (and any other system buttons) pinned to the left by "Start button always on the left"
    for (const auto& it : items) {
        if (it.isTaskButton) continue;
        if (minIconX < 1e8 && it.right <= minIconX + 2.0) {
            if (it.right > pinnedLeftMaxX) pinnedLeftMaxX = it.right;
        } else if (minIconX >= 1e8 && it.left < 160.0) {
            if (it.right > pinnedLeftMaxX) pinnedLeftMaxX = it.right;
        }
    }
}

static void UpdateVisualizerPosition() {
    if (!g_rootGrid || !g_vizContainer || g_unloading) return;
    try {
        if (g_vizContainer.Visibility() != Visibility::Visible) {
            RestoreLeftPush();
            RestoreRepeaterPush();
            return;
        }

        auto repeater = FindChildByName(g_rootGrid, L"TaskbarFrameRepeater", 8);
        if (!repeater) return;

        double minX = 1e9;
        double maxX = -1e9;
        double pinnedLeftMaxX = 0.0;
        FrameworkElement leftmostTaskBtn{nullptr};
        CollectTaskbarRepeaterBounds(repeater, g_rootGrid, minX, maxX, pinnedLeftMaxX, leftmostTaskBtn);

        if (maxX <= 0.0 || minX >= 1e8) {
            auto pt = repeater.TransformToVisual(g_rootGrid).TransformPoint({0, 0});
            minX = pt.X;
            maxX = pt.X + repeater.ActualWidth();
        }

        double gap = static_cast<double>(g_settings.gapFromIcons);
        double leftSafe = (pinnedLeftMaxX > 0.0) ? (pinnedLeftMaxX + std::max(4.0, gap)) : 4.0;

        // Compute right safe boundary before SystemTrayFrameGrid / clock
        double rightSafe = g_rootGrid.ActualWidth() - 4.0;
        if (auto xr = g_rootGrid.XamlRoot()) {
            if (auto rootContent = xr.Content().try_as<FrameworkElement>()) {
                if (auto tray = FindChildByName(rootContent, L"SystemTrayFrameGrid", 12)) {
                    try {
                        if (tray.Visibility() == Visibility::Visible && tray.ActualWidth() > 1.0) {
                            auto tp = tray.TransformToVisual(g_rootGrid).TransformPoint({0, 0});
                            if (tp.X > 0.0) rightSafe = std::min(rightSafe, tp.X - 6.0);
                        }
                    } catch (...) {}
                }
            }
        }

        auto applyLeftPush = [&](double neededExtraLeft) {
            if (neededExtraLeft <= 0.5 || !leftmostTaskBtn) {
                RestoreLeftPush();
                return;
            }
            if (!g_hasPushedLeft || g_pushedLeftElem != leftmostTaskBtn) {
                RestoreLeftPush();
                g_pushedLeftElem = leftmostTaskBtn;
                g_pushedLeftOrigMargin = leftmostTaskBtn.Margin();
                g_hasPushedLeft = true;
            }
            auto curM = leftmostTaskBtn.Margin();
            double desiredLeft = g_pushedLeftOrigMargin.Left + neededExtraLeft;
            if (std::abs(curM.Left - desiredLeft) > 0.5) {
                Thickness m = g_pushedLeftOrigMargin;
                m.Left = desiredLeft;
                leftmostTaskBtn.Margin(m);
            }
        };

        double curExtraLeft = 0.0;
        if (g_hasPushedLeft && g_pushedLeftElem && leftmostTaskBtn && g_pushedLeftElem == leftmostTaskBtn) {
            curExtraLeft = std::max(0.0, leftmostTaskBtn.Margin().Left - g_pushedLeftOrigMargin.Left);
        }
        double naturalMinX = minX - curExtraLeft;

        double targetX = 0.0;
        if (g_settings.side == L"after_start") {
            RestoreRepeaterPush();
            targetX = leftSafe + static_cast<double>(g_settings.offsetX);
            double requiredIconX = targetX + g_totalWidth + std::max(4.0, gap);
            double neededExtra = std::max(0.0, requiredIconX - naturalMinX);
            applyLeftPush(neededExtra);
        } else if (g_settings.side == L"left") {
            RestoreRepeaterPush();
            double desiredX = naturalMinX - g_totalWidth - gap + static_cast<double>(g_settings.offsetX);
            if (desiredX < leftSafe) {
                double neededExtra = leftSafe - desiredX;
                applyLeftPush(neededExtra);
                targetX = leftSafe;
            } else {
                applyLeftPush(0.0);
                targetX = desiredX;
            }
        } else {
            RestoreLeftPush();
            double desiredX = maxX + gap + static_cast<double>(g_settings.offsetX);
            bool crowded = (desiredX + g_totalWidth > rightSafe);
            if (crowded) {
                if (!g_hasPushedRepeater || g_pushedRepeater != repeater) {
                    RestoreRepeaterPush();
                    g_pushedRepeater = repeater;
                    g_pushedRepeaterOrigMargin = repeater.Margin();
                    g_hasPushedRepeater = true;
                }
                double reserveRight = g_totalWidth + std::max(4.0, gap) + 4.0;
                auto curM = repeater.Margin();
                double desiredRight = g_pushedRepeaterOrigMargin.Right + reserveRight;
                if (std::abs(curM.Right - desiredRight) > 0.5) {
                    Thickness m = g_pushedRepeaterOrigMargin;
                    m.Right = desiredRight;
                    repeater.Margin(m);
                }
                targetX = std::max(leftSafe, rightSafe - g_totalWidth);
            } else {
                if (g_hasPushedRepeater && (desiredX + g_totalWidth < rightSafe - 28.0)) {
                    RestoreRepeaterPush();
                }
                targetX = desiredX;
            }
        }

        auto cur = g_vizContainer.Margin();
        double targetY = static_cast<double>(g_settings.offsetY);
        if (std::abs(cur.Left - targetX) > 0.5 || std::abs(cur.Top - targetY) > 0.5) {
            g_vizContainer.Margin({targetX, targetY, 0.0, 0.0});
        }
    } catch (...) {}
}

static XamlPolyline CreateLineElement(double strokeW, SolidColorBrush const& brush, int count, double midY, double stepX, double halfBar) {
    XamlPolyline pl;
    pl.Stroke(brush);
    pl.StrokeThickness(strokeW);
    pl.StrokeLineJoin(PenLineJoin::Round);
    pl.StrokeStartLineCap(PenLineCap::Round);
    pl.StrokeEndLineCap(PenLineCap::Round);
    pl.IsHitTestVisible(false);

    PointCollection pts;
    for (int i = 0; i < count; ++i) {
        float x = static_cast<float>(halfBar + stepX * i);
        pts.Append(WinrtPoint{x, static_cast<float>(midY)});
    }
    pl.Points(pts);
    return pl;
}

static XamlPath CreateSpotifyArc(double x0, double y0, double cx, double cy, double x1, double y1,
                                   double thickness, SolidColorBrush const& strokeBrush) {
    PathFigure fig;
    fig.StartPoint(WinrtPoint{static_cast<float>(x0), static_cast<float>(y0)});
    fig.IsClosed(false);
    fig.IsFilled(false);

    QuadraticBezierSegment seg;
    seg.Point1(WinrtPoint{static_cast<float>(cx), static_cast<float>(cy)});
    seg.Point2(WinrtPoint{static_cast<float>(x1), static_cast<float>(y1)});
    fig.Segments().Append(seg);

    PathGeometry geom;
    geom.Figures().Append(fig);

    XamlPath p;
    p.Data(geom);
    p.Stroke(strokeBrush);
    p.StrokeThickness(thickness);
    p.StrokeStartLineCap(PenLineCap::Round);
    p.StrokeEndLineCap(PenLineCap::Round);
    p.IsHitTestVisible(false);
    return p;
}

static Viewbox CreateMonochromeSpotifyLogo(double size) {
    Canvas iconCanvas;
    iconCanvas.Width(24.0);
    iconCanvas.Height(24.0);
    iconCanvas.IsHitTestVisible(false);

    XamlEllipse circle;
    circle.Width(24.0);
    circle.Height(24.0);
    circle.Fill(SolidColorBrush(ColorHelper::FromArgb(240, 255, 255, 255)));
    circle.IsHitTestVisible(false);
    iconCanvas.Children().Append(circle);

    auto cutoutBrush = SolidColorBrush(ColorHelper::FromArgb(255, 24, 24, 28));
    iconCanvas.Children().Append(CreateSpotifyArc(5.4, 9.6, 12.2, 7.5, 18.8, 10.8, 2.3, cutoutBrush));
    iconCanvas.Children().Append(CreateSpotifyArc(6.6, 13.4, 12.1, 11.8, 17.5, 14.5, 1.9, cutoutBrush));
    iconCanvas.Children().Append(CreateSpotifyArc(7.8, 17.0, 12.0, 15.8, 16.2, 17.9, 1.55, cutoutBrush));

    Viewbox vb;
    vb.Width(size);
    vb.Height(size);
    vb.Stretch(Stretch::Uniform);
    vb.Child(iconCanvas);
    vb.IsHitTestVisible(false);
    return vb;
}

static double EaseOutCubic(double u) {
    u = std::clamp(u, 0.0, 1.0);
    double inv = 1.0 - u;
    return 1.0 - inv * inv * inv;
}

static double EaseInOutCubic(double u) {
    u = std::clamp(u, 0.0, 1.0);
    return (u < 0.5) ? (4.0 * u * u * u) : (1.0 - std::pow(-2.0 * u + 2.0, 3.0) * 0.5);
}

static void ApplyIdleMorphVisuals(double t) {
    if (!g_vizCanvas || !g_spotifyLogo || !g_waitingText) return;
    if (std::abs(t - g_lastAppliedIdleT) < 0.0005) return;
    try {
        g_lastAppliedIdleT = t;

        // Stage 1 [0.00 .. 0.42]: Visualizer collapses into center, Spotify logo morphs in at center
        double pMorph = std::clamp(t / 0.42, 0.0, 1.0);
        double eMorph = EaseOutCubic(pMorph);

        // Stage 2 [0.42 .. 0.76]: Spotify logo glides from center to left of the box
        double pSlide = std::clamp((t - 0.42) / 0.34, 0.0, 1.0);
        double eSlide = EaseInOutCubic(pSlide);

        // Stage 3 [0.68 .. 1.00]: "Waiting for song..." fades & slides into view
        double pText = std::clamp((t - 0.68) / 0.32, 0.0, 1.0);
        double eText = EaseOutCubic(pText);

        // Visualizer morph out/in
        double vizOpacity = 1.0 - eMorph;
        g_vizCanvas.Opacity(vizOpacity);
        g_vizCanvas.Visibility(vizOpacity > 0.005 ? Visibility::Visible : Visibility::Collapsed);
        if (g_vizScale) {
            g_vizScale.ScaleX(1.0 - 0.78 * eMorph);
            g_vizScale.ScaleY(1.0 - 0.25 * eMorph);
        }

        // Spotify logo morph in at center -> slide to left
        double centerOffsetX = 0.0;
        double leftOffsetX = -(g_vizWidth * 0.5) + (g_logoSize * 0.5) + 3.0;
        double logoX = centerOffsetX + (leftOffsetX - centerOffsetX) * eSlide;
        double logoScale = 0.38 + 0.62 * eMorph;
        double logoOpacity = eMorph;

        g_spotifyLogo.Opacity(logoOpacity);
        g_spotifyLogo.Visibility(logoOpacity > 0.005 ? Visibility::Visible : Visibility::Collapsed);
        if (g_logoTransform) {
            g_logoTransform.ScaleX(logoScale);
            g_logoTransform.ScaleY(logoScale);
            g_logoTransform.TranslateX(logoX);
        }

        // "Waiting for song..." text reveal
        g_waitingText.Opacity(0.88 * eText);
        g_waitingText.Visibility(eText > 0.005 ? Visibility::Visible : Visibility::Collapsed);
        if (g_textTransform) {
            g_textTransform.X(8.0 * (1.0 - eText));
        }
    } catch (...) {}
}

static void RemoveVisualizerFromUI() {
    RestoreLeftPush();
    RestoreRepeaterPush();
    if (g_timer) {
        try { g_timer.Stop(); } catch (...) {}
        g_timer = nullptr;
    }
    if (g_rootGrid && g_hasLayoutToken) {
        try { g_rootGrid.LayoutUpdated(g_layoutToken); } catch (...) {}
        g_hasLayoutToken = false;
    }
    if (g_rootGrid) {
        try {
            auto children = g_rootGrid.Children();
            for (int i = static_cast<int>(children.Size()) - 1; i >= 0; --i) {
                auto fe = children.GetAt(i).try_as<FrameworkElement>();
                if (fe && fe.Name() == kContainerName) {
                    children.RemoveAt(i);
                }
            }
        } catch (...) {}
    }

    g_vizContainer = nullptr;
    g_contentHost = nullptr;
    g_vizCanvas = nullptr;
    g_vizScale = nullptr;
    g_spotifyLogo = nullptr;
    g_logoTransform = nullptr;
    g_waitingText = nullptr;
    g_textTransform = nullptr;
    g_rootGrid = nullptr;
    g_idleAnimT = 0.0;
    g_lastAppliedIdleT = -1.0;
    g_wasSilent = false;
    g_specRects.clear();
    g_vcRects.clear();
    g_specBrush = nullptr;
    g_vcBrush = nullptr;
    g_singleLine = nullptr;
    g_singleLineBrush = nullptr;
    g_triLow = nullptr; g_triMid = nullptr; g_triHigh = nullptr;
    g_triLowBrush = nullptr; g_triMidBrush = nullptr; g_triHighBrush = nullptr;
    g_mixTriLow = nullptr; g_mixTriMid = nullptr; g_mixTriHigh = nullptr;
    g_mixTriLowBrush = nullptr; g_mixTriMidBrush = nullptr; g_mixTriHighBrush = nullptr;
}

static void OnVisualizerTick(WinrtIInspectable const&, WinrtIInspectable const&) {
    if (g_unloading || !g_capture || !g_vizContainer) return;

    try {
        auto now = std::chrono::steady_clock::now();
        double dtSec = std::chrono::duration<double>(now - g_lastTickTime).count();
        g_lastTickTime = now;
        dtSec = std::clamp(dtSec, 0.001, 0.1);

        if (++g_frameTickCounter >= 15) {
            g_frameTickCounter = 0;
            UpdateVisualizerPosition();
        }
        if (g_settings.followTaskbarStyler && (!g_stylerSyncedOnce || ++g_styleSyncCounter >= 180)) {
            g_styleSyncCounter = 0;
            if (SyncStyleFromTaskbarStyler()) {
                UpdateVisualizerPosition();
            }
        }

        if (g_coverColorsDirty.exchange(false, std::memory_order_acq_rel)) {
            RefreshMixBrushesFromPalette();
        }

        g_capture->getSnapshot(g_snap);

        if (g_settings.hideWhenSilent) {
            auto targetVis = g_snap.active ? Visibility::Visible : Visibility::Collapsed;
            if (g_vizContainer.Visibility() != targetVis) {
                g_vizContainer.Visibility(targetVis);
            }
            if (!g_snap.active) return;
        } else if (g_settings.idleLogoSeconds > 0) {
            if (g_snap.active) {
                g_wasSilent = false;
                if (g_idleAnimT > 0.0) {
                    // Reverse animation smoothly (~0.65s total) to reveal the visualizer
                    g_idleAnimT = std::max(0.0, g_idleAnimT - dtSec / 0.65);
                    ApplyIdleMorphVisuals(g_idleAnimT);
                }
            } else {
                if (!g_wasSilent) {
                    g_wasSilent = true;
                    g_silentSince = now;
                }
                double silentSec = std::chrono::duration<double>(now - g_silentSince).count();
                if (silentSec >= static_cast<double>(g_settings.idleLogoSeconds)) {
                    if (g_idleAnimT < 1.0) {
                        // Forward morph animation (~1.15s total): morph -> slide left -> show text
                        g_idleAnimT = std::min(1.0, g_idleAnimT + dtSec / 1.15);
                        ApplyIdleMorphVisuals(g_idleAnimT);
                    } else {
                        // Fully idle: skip visualizer geometry updates (0% CPU)
                        return;
                    }
                }
            }
        }

        // If visualizer is completely morphed out, no need to update bar/line geometry
        if (g_idleAnimT >= 0.42) return;

        const int n = g_settings.barCount;
        if (static_cast<int>(g_snap.bands.size()) != n) return;

        const double barH = g_vizHeight;
        const double midY = barH * 0.5;
        const double stepX = static_cast<double>(g_settings.barWidth + g_settings.barGap);
        const double halfBar = static_cast<double>(g_settings.barWidth) * 0.5;
        const double mirrorFactor = g_settings.mirrorY ? 0.5 : 1.0;
        const double vcMinH = barH * (g_settings.vcMinScale / 100.0);
        const double vcRangeH = barH * (std::max(0, g_settings.vcMaxScale - g_settings.vcMinScale) / 100.0);
        const double waveTravel = barH * 0.28;
        const double lineTravel = barH * 0.44;

        if (!g_specRects.empty() && static_cast<int>(g_specRects.size()) == n) {
            for (int i = 0; i < n; ++i) {
                double h = std::max(2.0, static_cast<double>(g_snap.bands[i]) * barH);
                double y = (barH - h) * mirrorFactor;
                g_specRects[i].Height(h);
                Canvas::SetTop(g_specRects[i], y);
            }
        }

        if (!g_vcRects.empty() && static_cast<int>(g_vcRects.size()) == n) {
            const auto& waveSrc = g_vcIsMix ? g_snap.mixWaveform : g_snap.waveform;
            if (static_cast<int>(waveSrc.size()) == n) {
                for (int i = 0; i < n; ++i) {
                    double h = vcMinH + static_cast<double>(g_snap.bands[i]) * vcRangeH;
                    double y = midY + static_cast<double>(waveSrc[i]) * waveTravel - h * 0.5;
                    y = std::clamp(y, 0.0, std::max(0.0, barH - h));
                    g_vcRects[i].Height(h);
                    Canvas::SetTop(g_vcRects[i], y);
                }
            }
        }

        auto updatePoly = [&](XamlPolyline const& pl, const std::vector<float>& vals) {
            if (!pl || static_cast<int>(vals.size()) != n) return;
            auto pts = pl.Points();
            if (!pts || static_cast<int>(pts.Size()) != n) return;
            for (int i = 0; i < n; ++i) {
                float x = static_cast<float>(halfBar + stepX * i);
                float y = static_cast<float>(std::clamp(midY + static_cast<double>(vals[i]) * lineTravel, 1.0, barH - 1.0));
                pts.SetAt(i, WinrtPoint{x, y});
            }
        };

        if (g_singleLine) {
            updatePoly(g_singleLine, g_singleLineIsMix ? g_snap.mixWaveform : g_snap.waveform);
        }
        if (g_triLow) {
            updatePoly(g_triHigh, g_snap.waveHigh);
            updatePoly(g_triMid, g_snap.waveMid);
            updatePoly(g_triLow, g_snap.waveLow);
        }
        if (g_mixTriLow) {
            updatePoly(g_mixTriHigh, g_snap.mixWaveHigh);
            updatePoly(g_mixTriMid, g_snap.mixWaveMid);
            updatePoly(g_mixTriLow, g_snap.mixWaveLow);
        }
    } catch (...) {
        // Never allow an uncaught WinRT exception to hit the noexcept ABI boundary
    }
}

static bool InjectVisualizerIntoTaskbar() {
    RemoveVisualizerFromUI();

    HWND hWnd = FindTargetTaskbarWnd();
    if (!hWnd) {
        Wh_Log(L"SpotifyTaskbarVisualizer: target taskbar window not found");
        return false;
    }
    g_taskbarWnd = hWnd;

    try {
        auto xamlRoot = GetTaskbarXamlRoot(hWnd);
        if (!xamlRoot) {
            Wh_Log(L"SpotifyTaskbarVisualizer: GetTaskbarXamlRoot returned null");
            return false;
        }
        auto root = xamlRoot.Content().try_as<FrameworkElement>();
        if (!root) return false;

        auto rootGrid = FindTaskbarRootGrid(root);
        if (!rootGrid) {
            Wh_Log(L"SpotifyTaskbarVisualizer: TaskbarFrame RootGrid not found");
            return false;
        }

        // Remove any stale instance
        {
            auto children = rootGrid.Children();
            for (int i = static_cast<int>(children.Size()) - 1; i >= 0; --i) {
                auto fe = children.GetAt(i).try_as<FrameworkElement>();
                if (fe && fe.Name() == kContainerName) children.RemoveAt(i);
            }
        }

        const int n = g_settings.barCount;
        const double barW = static_cast<double>(g_settings.barWidth);
        const double barGap = static_cast<double>(g_settings.barGap);
        const double stepX = barW + barGap;
        const double halfBar = barW * 0.5;

        g_vizWidth = stepX * n - barGap;
        g_vizHeight = static_cast<double>(g_settings.vizHeight);
        g_padX = (g_settings.followTaskbarStyler || g_settings.showPillBackground) ? 6.0 : 0.0;
        g_padY = g_settings.showPillBackground ? 4.0 : 3.0;
        g_totalWidth = g_vizWidth + g_padX * 2.0;
        g_stylerSyncedOnce = false;
        g_styleSyncCounter = 0;

        Border container;
        container.Name(kContainerName);
        container.Width(g_totalWidth);
        container.Height(g_vizHeight + g_padY * 2.0);
        container.HorizontalAlignment(HorizontalAlignment::Left);
        container.VerticalAlignment(VerticalAlignment::Center);
        container.IsHitTestVisible(false);

        if (!g_settings.followTaskbarStyler && g_settings.showPillBackground) {
            container.Background(SolidColorBrush(ColorHelper::FromArgb(
                static_cast<uint8_t>(g_settings.pillAlpha), 24, 24, 28)));
            container.CornerRadius(CornerRadiusHelper::FromUniformRadius(static_cast<double>(g_settings.pillRadius)));
            container.BorderThickness(ThicknessHelper::FromUniformLength(1.0));
            container.BorderBrush(SolidColorBrush(ColorHelper::FromArgb(36, 255, 255, 255)));
            container.Padding({g_padX, g_padY, g_padX, g_padY});
        }

        Grid contentHost;
        contentHost.Width(g_vizWidth);
        contentHost.Height(g_vizHeight);
        contentHost.IsHitTestVisible(false);

        Canvas canvas;
        canvas.Width(g_vizWidth);
        canvas.Height(g_vizHeight);
        canvas.IsHitTestVisible(false);
        canvas.RenderTransformOrigin(WinrtPoint{0.5f, 0.5f});
        ScaleTransform vizScale;
        vizScale.ScaleX(1.0);
        vizScale.ScaleY(1.0);
        canvas.RenderTransform(vizScale);
        contentHost.Children().Append(canvas);

        g_logoSize = std::clamp(g_vizHeight - 12.0, 14.0, 20.0);
        Viewbox spotifyLogo = CreateMonochromeSpotifyLogo(g_logoSize);
        spotifyLogo.HorizontalAlignment(HorizontalAlignment::Center);
        spotifyLogo.VerticalAlignment(VerticalAlignment::Center);
        spotifyLogo.RenderTransformOrigin(WinrtPoint{0.5f, 0.5f});
        spotifyLogo.Opacity(0.0);
        spotifyLogo.Visibility(Visibility::Collapsed);
        CompositeTransform logoTransform;
        logoTransform.ScaleX(0.38);
        logoTransform.ScaleY(0.38);
        logoTransform.TranslateX(0.0);
        spotifyLogo.RenderTransform(logoTransform);
        contentHost.Children().Append(spotifyLogo);

        TextBlock waitingText;
        waitingText.Text(g_settings.idleText);
        waitingText.FontFamily(FontFamily(L"Segoe UI Variable Text, Segoe UI"));
        waitingText.FontSize(11.5);
        waitingText.Foreground(SolidColorBrush(ColorHelper::FromArgb(255, 245, 245, 250)));
        waitingText.HorizontalAlignment(HorizontalAlignment::Left);
        waitingText.VerticalAlignment(VerticalAlignment::Center);
        waitingText.TextTrimming(TextTrimming::CharacterEllipsis);
        waitingText.TextWrapping(TextWrapping::NoWrap);
        double textLeft = 3.0 + g_logoSize + 7.0;
        waitingText.Margin({textLeft, 0.0, 2.0, 1.0});
        waitingText.MaxWidth(std::max(36.0, g_vizWidth - textLeft - 2.0));
        waitingText.Opacity(0.0);
        waitingText.Visibility(Visibility::Collapsed);
        waitingText.IsHitTestVisible(false);
        TranslateTransform textTransform;
        textTransform.X(8.0);
        waitingText.RenderTransform(textTransform);
        contentHost.Children().Append(waitingText);

        container.Child(contentHost);

        auto addStyleLayer = [&](VizStyle st, bool isMix) {
            if (st == VizStyle::None) return;

            RgbColor col = isMix ? g_settings.mixColor : g_settings.barColor;
            uint8_t alp = isMix ? g_settings.mixAlpha : g_settings.barAlpha;
            double midY = g_vizHeight * 0.5;

            if (st == VizStyle::Spectrum) {
                g_specIsMix = isMix;
                g_specBrush = SolidColorBrush(MakeColor(alp, col));
                g_specRects.reserve(n);
                for (int i = 0; i < n; ++i) {
                    XamlRect r;
                    r.Width(barW);
                    r.Height(2.0);
                    r.RadiusX(halfBar);
                    r.RadiusY(halfBar);
                    r.Fill(g_specBrush);
                    r.IsHitTestVisible(false);
                    Canvas::SetLeft(r, stepX * i);
                    Canvas::SetTop(r, (g_vizHeight - 2.0) * (g_settings.mirrorY ? 0.5 : 1.0));
                    canvas.Children().Append(r);
                    g_specRects.push_back(r);
                }
            } else if (st == VizStyle::VencordBars) {
                g_vcIsMix = isMix;
                g_vcBrush = SolidColorBrush(MakeColor(alp, col));
                g_vcRects.reserve(n);
                double initH = g_vizHeight * (g_settings.vcMinScale / 100.0);
                for (int i = 0; i < n; ++i) {
                    XamlRect r;
                    r.Width(barW);
                    r.Height(initH);
                    r.RadiusX(halfBar);
                    r.RadiusY(halfBar);
                    r.Fill(g_vcBrush);
                    r.IsHitTestVisible(false);
                    Canvas::SetLeft(r, stepX * i);
                    Canvas::SetTop(r, midY - initH * 0.5);
                    canvas.Children().Append(r);
                    g_vcRects.push_back(r);
                }
            } else if (st == VizStyle::WaveLine) {
                g_singleLineIsMix = isMix;
                g_singleLineBrush = SolidColorBrush(MakeColor(alp, col));
                g_singleLine = CreateLineElement(2.2, g_singleLineBrush, n, midY, stepX, halfBar);
                canvas.Children().Append(g_singleLine);
            } else if (st == VizStyle::TriLines) {
                uint8_t aMid = static_cast<uint8_t>(std::lround(alp * 0.65));
                uint8_t aHigh = static_cast<uint8_t>(std::lround(alp * 0.35));
                if (!isMix) {
                    g_triHighBrush = SolidColorBrush(MakeColor(aHigh, g_settings.triHighColor));
                    g_triMidBrush = SolidColorBrush(MakeColor(aMid, g_settings.triMidColor));
                    g_triLowBrush = SolidColorBrush(MakeColor(alp, g_settings.triLowColor));
                    g_triHigh = CreateLineElement(1.2, g_triHighBrush, n, midY, stepX, halfBar);
                    g_triMid = CreateLineElement(1.8, g_triMidBrush, n, midY, stepX, halfBar);
                    g_triLow = CreateLineElement(2.5, g_triLowBrush, n, midY, stepX, halfBar);
                    canvas.Children().Append(g_triHigh);
                    canvas.Children().Append(g_triMid);
                    canvas.Children().Append(g_triLow);
                } else {
                    g_mixTriHighBrush = SolidColorBrush(MakeColor(aHigh, col));
                    g_mixTriMidBrush = SolidColorBrush(MakeColor(aMid, col));
                    g_mixTriLowBrush = SolidColorBrush(MakeColor(alp, col));
                    g_mixTriHigh = CreateLineElement(1.2, g_mixTriHighBrush, n, midY, stepX, halfBar);
                    g_mixTriMid = CreateLineElement(1.8, g_mixTriMidBrush, n, midY, stepX, halfBar);
                    g_mixTriLow = CreateLineElement(2.5, g_mixTriLowBrush, n, midY, stepX, halfBar);
                    canvas.Children().Append(g_mixTriHigh);
                    canvas.Children().Append(g_mixTriMid);
                    canvas.Children().Append(g_mixTriLow);
                }
            }
        };

        // Draw Mix layer behind Primary layer so primary Tri-Lines sit cleanly on top
        addStyleLayer(g_settings.style2, true);
        addStyleLayer(g_settings.style1, false);
        RefreshMixBrushesFromPalette();

        Grid::SetColumn(container, 0);
        Canvas::SetZIndex(container, 500);
        rootGrid.Children().Append(container);

        g_rootGrid = rootGrid;
        g_vizContainer = container;
        g_contentHost = contentHost;
        g_vizCanvas = canvas;
        g_vizScale = vizScale;
        g_spotifyLogo = spotifyLogo;
        g_logoTransform = logoTransform;
        g_waitingText = waitingText;
        g_textTransform = textTransform;
        g_idleAnimT = 0.0;
        g_lastAppliedIdleT = 0.0;
        g_wasSilent = false;
        g_lastTickTime = std::chrono::steady_clock::now();
        g_silentSince = g_lastTickTime;

        if (g_settings.followTaskbarStyler) {
            SyncStyleFromTaskbarStyler();
        }

        g_layoutToken = rootGrid.LayoutUpdated([](WinrtIInspectable const&, WinrtIInspectable const&) {
            UpdateVisualizerPosition();
        });
        g_hasLayoutToken = true;

        UpdateVisualizerPosition();

        int intervalMs = std::max(8, 1000 / std::max(20, g_settings.fps));
        g_timer = DispatcherTimer();
        g_timer.Interval(std::chrono::milliseconds(intervalMs));
        g_timer.Tick(OnVisualizerTick);
        g_timer.Start();

        return true;
    } catch (...) {
        Wh_Log(L"SpotifyTaskbarVisualizer: exception during XAML injection");
        RemoveVisualizerFromUI();
        return false;
    }
}

static void StartAudioCapture() {
    g_capture.reset();
    CaptureConfig cfg;
    cfg.processName = g_settings.processName;
    cfg.bands = g_settings.barCount;
    cfg.fftSize = 1024;
    cfg.freqMin = 40.0f;
    cfg.freqMax = 16000.0f;
    cfg.sensitivity = g_settings.sensitivity;
    cfg.attackMs = g_settings.fftAttack;
    cfg.decayMs = g_settings.fftDecay;
    cfg.gain = g_settings.gain;
    cfg.autoGain = g_settings.autoGain;
    cfg.normalizeVolume = g_settings.normalizeVolume;
    cfg.updateIntervalMs = std::max(7.5f, 1000.0f / static_cast<float>(g_settings.fps));
    cfg.centerFocus = g_settings.centerFocus;
    cfg.spectrumScroll = g_settings.spectrumScroll;
    cfg.bpmSync = g_settings.bpmSync;
    cfg.bpmMultiplier = g_settings.bpmMultiplier;
    cfg.mixBpmMultiplier = g_settings.mixBpmMultiplier;
    cfg.needTriWave = (g_settings.style1 == VizStyle::TriLines || g_settings.style2 == VizStyle::TriLines);
    cfg.needMixWave = (g_settings.style2 != VizStyle::None);
    g_capture = std::make_unique<CaptureSession>(cfg);
}

static void WINAPI TrayUI_StartTaskbar_Hook(void* pThis) {
    TrayUI_StartTaskbar_Original(pThis);
    if (!g_unloading && g_afterInitDone.load(std::memory_order_acquire)) {
        try {
            if (HWND hWnd = FindTargetTaskbarWnd()) {
                RunFromWindowThread(hWnd, [](void*) {
                    if (!g_unloading) InjectVisualizerIntoTaskbar();
                }, nullptr);
            }
        } catch (...) {}
    }
}

static bool HookTaskbarDllSymbols() {
    HMODULE h = LoadLibraryExW(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!h) return false;

    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {{LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"}, &CTaskBand_ITaskListWndSite_vftable},
        {{LR"(const CSecondaryTaskBand::`vftable'{for `ITaskListWndSite'})"}, &CSecondaryTaskBand_ITaskListWndSite_vftable},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"}, &CTaskBand_GetTaskbarHost_Original},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTaskBand::GetTaskbarHost(void)const )"}, &CSecondaryTaskBand_GetTaskbarHost_Original},
        {{LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"}, &TaskbarHost_FrameHeight_Original},
        {{LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"}, &Std_Ref_Decref_Original},
        {{LR"(public: virtual void __cdecl TrayUI::StartTaskbar(void))"}, &TrayUI_StartTaskbar_Original, TrayUI_StartTaskbar_Hook},
    };
    return WindhawkUtils::HookSymbols(h, hooks, ARRAYSIZE(hooks));
}

// -----------------------------------------------------------------------------
// Windhawk Entrypoints
// -----------------------------------------------------------------------------
BOOL Wh_ModInit() {
    g_unloading = false;
    g_afterInitDone = false;
    g_taskbarWnd = nullptr;
    LoadSettings();
    if (!HookTaskbarDllSymbols()) {
        Wh_Log(L"SpotifyTaskbarVisualizer: HookTaskbarDllSymbols failed");
        return FALSE;
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    StartAudioCapture();

    g_coverStop = false;
    g_coverStopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_coverThread = std::thread(CoverColorThreadMain);
    g_afterInitDone.store(true, std::memory_order_release);

    if (HWND hWnd = FindTargetTaskbarWnd()) {
        RunFromWindowThread(hWnd, [](void*) {
            if (!g_unloading) InjectVisualizerIntoTaskbar();
        }, nullptr);
    }
}

void Wh_ModBeforeUninit() {
    g_unloading = true;
    g_afterInitDone.store(false, std::memory_order_release);
}

void Wh_ModUninit() {
    g_unloading = true;
    g_afterInitDone.store(false, std::memory_order_release);

    g_coverStop = true;
    if (g_coverStopEvent) SetEvent(g_coverStopEvent);
    if (g_coverThread.joinable()) g_coverThread.join();
    if (g_coverStopEvent) {
        CloseHandle(g_coverStopEvent);
        g_coverStopEvent = nullptr;
    }

    bool uiCleaned = false;
    if (g_taskbarWnd) {
        uiCleaned = RunFromWindowThread(g_taskbarWnd, [](void*) {
            RemoveVisualizerFromUI();
        }, nullptr);
    }
    if (!uiCleaned) {
        try { RemoveVisualizerFromUI(); } catch (...) {}
    }

    g_capture.reset();
}

void Wh_ModSettingsChanged() {
    HWND oldWnd = g_taskbarWnd;
    if (oldWnd) {
        RunFromWindowThread(oldWnd, [](void*) {
            RemoveVisualizerFromUI();
        }, nullptr);
    }

    LoadSettings();
    StartAudioCapture();

    if (HWND hWnd = FindTargetTaskbarWnd()) {
        RunFromWindowThread(hWnd, [](void*) {
            if (!g_unloading) InjectVisualizerIntoTaskbar();
        }, nullptr);
    }
}
