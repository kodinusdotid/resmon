// ==WindhawkMod==
// @id              macdock
// @name            MacDock
// @description     Unified macOS-inspired desktop experience: menu bar, NetMonitor, system monitors, Control Center, Notification Center. Fully reversible.
// @version         0.5.2
// @author          Cak Adi
// @include         explorer.exe
// @compilerOptions -lgdi32 -luser32 -lshell32 -liphlpapi -ladvapi32 -lole32 -luuid -lversion -lpsapi -loleaut32 -lws2_32 -lcomctl32 -lcomdlg32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# MacDock 0.3

One mod, one process thread inside Explorer, one shared monitoring service.

* **Menu bar** (AppBar at the top edge): left = MacDock menu, active
  app icon + name (click: window actions), virtual-desktop switcher; centre =
  audio activity / Do Not Disturb status; right = CPU, RAM, GPU, **NetMonitor**,
  battery, Wi-Fi, Bluetooth, sound, notifications, Control Center, clock.
* **Single click** on any indicator opens its popover (click again, click
  outside or Esc closes it; only one popover at a time). Right-click an
  indicator for its context menu. Hover shows a tooltip.
* **NetMonitor** (integrated): speeds, history graph, adapter selector, IP,
  link speed, totals, session usage, reset, hardware-only filter, indicator
  format (icon / download / up+down / graph / full). One network service feeds
  the bar, the NetMonitor popover, System Monitor and Control Center.
* **Control Center**: Wi-Fi, Bluetooth, brightness, volume + devices, Focus
  (Do Not Disturb), media keys, power mode, session actions, quick tools.
* **Replace Windows Taskbar**: the taskbar is switched to auto-hide; the original
  state is saved first and restored on disable/unload/crash/next start.
* **MacDock Preferences** (menu bar -> MacDock menu) overrides the Windhawk
  settings at runtime (stored separately; "Reset preferences" returns to the
  Windhawk values).
* **Icons**: every UI icon is a Lucide icon (https://lucide.dev, ISC licence), drawn as
  anti-aliased vector strokes at the exact size - no icon font, no bitmaps.
* Companion script `macdock.ps1`: enable/disable/toggle/start/stop/restart/
  reload/status/doctor/restore-taskbar.

If you ran the standalone NetMonitor mod, disable it in Windhawk once MacDock's
NetMonitor works (MacDock cannot see or switch other mods).

## Windows limits (no fake data is shown)
Notification contents/unread counts, album art, track titles and progress
(WinRT APIs need a packaged app), CPU/GPU temperatures, battery health, Night
Light schedule editing and audio-device switching (no supported API), moving the real tray.
Night Light on/off is toggled from Control Center by writing the same per-user value Windows Settings writes.
These show a native fallback (opens the Windows feature) instead.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- enabled: true
  $name: Enable MacDock
- enableNetMonitor: true
  $name: Enable NetMonitor
- enableSystemMonitoring: true
  $name: Enable system monitoring (CPU/RAM/GPU/Storage/Battery)
- enableNotificationCenter: true
  $name: Enable Notification Center panel
- enableControlCenter: true
  $name: Enable Control Center
- enableMediaControls: true
  $name: Enable media controls / audio activity
- replaceTaskbar: true
  $name: Replace Windows Taskbar (auto-hide it; restored when off)
- profile: balanced
  $name: Performance profile
  $options:
  - power: Power Saving
  - balanced: Balanced
  - enhanced: Enhanced Visuals
- refreshIntervalMs: 0
  $name: Monitoring interval in ms (0 = from profile, otherwise 500-10000)
- theme: auto
  $name: Theme
  $options:
  - auto: Follow Windows
  - dark: Dark
  - light: Light
- iconPack: squircle
  $name: Icon pack
  $description: How application icons look (notification panel and other places that show app icons). Custom overrides go in %LOCALAPPDATA%\MacDock\icons as <app key>.png or .ico.
  $options:
  - native: Native Windows icons
  - squircle: Adaptive squircle tiles
  - custom: Custom (overrides only)
- barHeight: 28
  $name: Bar height (DIP)
- barOpacity: 30
  $name: Bar tint (%)
  $description: 0 = clear glass, 100 = solid. Lower values show more of the blurred wallpaper behind the bar. Text and icons always stay solid.
- barBlur: 16
  $name: Bar background blur (px)
  $description: Blur radius of the glass effect, like CSS blur() (0 = no blur, up to 48). The wallpaper behind the bar is captured when the bar starts, when the wallpaper or display changes, and every 10 minutes.
- autoHide: false
  $name: Auto-hide the bar (mouse to the top edge)
- use24h: true
  $name: 24-hour clock
- showWindowTitle: true
  $name: Show window title next to the app name
- showWorkspace: true
  $name: Show virtual desktop switcher
- netFormat: 2
  $name: NetMonitor indicator (0 icon, 1 download, 2 up+down, 3 graph, 4 full)
- enableHistory: true
  $name: Record persistent history (SQLite)
  $description: Minute/hour/day aggregates in %LOCALAPPDATA%\Windhawk\minimal-taskbar-resource-monitor\resource-history.sqlite3 (the same database as Resource Monitor 4.0.0, so old history is kept). Turning this off keeps the database.
- historyFlushInterval: 30
  $name: Database flush interval (seconds)
- liveBufferMinutes: 15
  $name: Live chart buffer (minutes)
- minuteRetentionDays: 30
  $name: Keep minute data (days)
- hourRetentionDays: 365
  $name: Keep hourly data (days)
- dailyRetentionDays: 1825
  $name: Keep daily data (days)
- dashboardRefresh: 1000
  $name: Dashboard live refresh (ms)
- icsUrl: ""
  $name: Calendar subscription URL (.ics or webcal://)
  $description: Legacy single-field list, still supported (each link becomes its own source). Prefer the Calendar 1-4 fields below. Paste one or more iCalendar links separated by commas (for example a Google Calendar "secret address in iCal format"). Events appear in the Notification Center calendar. Times with a time zone name are treated as local time.
- cal1Name: ""
  $name: Calendar 1 - name
- cal1Url: ""
  $name: Calendar 1 - URL (https://, http:// or webcal://)
  $description: Private links contain a secret token; MacDock never writes the full URL to logs or reports (only the host name).
- cal1Color: "#0A84FF"
  $name: Calendar 1 - colour (#RRGGBB)
- cal1Enabled: true
  $name: Calendar 1 - enabled
- cal2Name: ""
  $name: Calendar 2 - name
- cal2Url: ""
  $name: Calendar 2 - URL (https://, http:// or webcal://)
  $description: Private links contain a secret token; MacDock never writes the full URL to logs or reports (only the host name).
- cal2Color: "#30D158"
  $name: Calendar 2 - colour (#RRGGBB)
- cal2Enabled: true
  $name: Calendar 2 - enabled
- cal3Name: ""
  $name: Calendar 3 - name
- cal3Url: ""
  $name: Calendar 3 - URL (https://, http:// or webcal://)
  $description: Private links contain a secret token; MacDock never writes the full URL to logs or reports (only the host name).
- cal3Color: "#FF9F0A"
  $name: Calendar 3 - colour (#RRGGBB)
- cal3Enabled: true
  $name: Calendar 3 - enabled
- cal4Name: ""
  $name: Calendar 4 - name
- cal4Url: ""
  $name: Calendar 4 - URL (https://, http:// or webcal://)
  $description: Private links contain a secret token; MacDock never writes the full URL to logs or reports (only the host name).
- cal4Color: "#BF5AF2"
  $name: Calendar 4 - colour (#RRGGBB)
- cal4Enabled: true
  $name: Calendar 4 - enabled
- widgetOrder: cpu,ram,gpu,net,battery,wifi,bluetooth,sound,notif,control,clock
  $name: Right-side widgets in order (omit a name to hide it)
*/
// ==/WindhawkModSettings==

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <shellapi.h>
#include <iphlpapi.h>
#include <netioapi.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <audiopolicy.h>
#include <propsys.h>
#include <propidl.h>
#include <wlanapi.h>
#include <bluetoothapis.h>
#include <tlhelp32.h>
#include <psapi.h>
#include <pdh.h>
#include <winioctl.h>
#include <commctrl.h>
#include <commdlg.h>
#include <winhttp.h>
#include <setupapi.h>
#include <shobjidl.h>
#include <deque>
#include <memory>
#include <new>

#include <algorithm>
#include <climits>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cwchar>
#include <map>
#include <string>
#include <vector>

// ======================================================================
// Design tokens (single source of truth for every component)
// ======================================================================
namespace tok {
constexpr int kRadiusPopover = 12, kRadiusCard = 12, kRadiusPill = 99, kRadiusItem = 5;
constexpr int kPad = 14, kGap = 8, kRowH = 24;
constexpr int kHoverTipMs = 500;
constexpr int kGraphPts = 120;  // bounded history, ring buffers
}  // namespace tok

struct Theme {
    bool dark = true, hc = false;
    COLORREF bar, text, dim, hover, active, surface, card, cardHi, border, accent, accentText, good, bad, grid;
    COLORREF cCpu, cRam, cGpu, cUp, cDown, cDisk;
};

// ======================================================================
// Settings manager (Windhawk settings + runtime preference overrides)
// ======================================================================
struct Cfg {
    bool enabled = true, net = true, sys = true, notif = true, cc = true, media = true;
    bool replaceTaskbar = true, autoHide = false, use24h = true, showTitle = true, showWs = true;
    bool allMonitors = false, island = true, reduceMotion = false;
    int profile = 1, theme = 0, height = 28, refreshMs = 0, netFormat = 2, barOpacity = 30, barBlur = 16;
    int iconMode = 1;         // icon pack: 0 native, 1 adaptive squircle, 2 custom (overrides only)
    bool hwOnly = true;       // NetMonitor adapter filter (preference)
    int netAdapter = 0;       // 0 = automatic, otherwise index into adapter list (by stored name)
    std::wstring netAdapterName;
    std::vector<std::wstring> order;
};
static Cfg g_c;
static Theme g_t;

static std::wstring StrSetting(const wchar_t* n) {
    PCWSTR s = Wh_GetStringSetting(n);
    std::wstring r = s ? s : L"";
    if (s) Wh_FreeStringSetting(s);
    return r;
}
static constexpr int kNoPref = -9999;
static int PrefGet(const wchar_t* key, int fallback) {
    wchar_t k[64]; swprintf(k, 64, L"pref_%s", key);
    int v = Wh_GetIntValue(k, kNoPref);
    return v == kNoPref ? fallback : v;
}
static void PrefSet(const wchar_t* key, int v) {
    wchar_t k[64]; swprintf(k, 64, L"pref_%s", key);
    Wh_SetIntValue(k, v);
}
static void PrefClearAll() {
    static const wchar_t* keys[] = {L"island", L"reduceMotion", L"chgW", L"chgWarn", L"theme", L"iconMode", L"refresh", L"calMon", L"calWk", L"calSec", L"enabled", L"net", L"sys", L"notif", L"cc", L"media", L"replace", L"profile", L"netFormat", L"use24h", L"showTitle", L"showWs", L"hwOnly", L"cpu", L"ram", L"gpu", L"netw", L"battery", L"wifi", L"bluetooth", L"sound", L"disk", L"calOn0", L"calOn1", L"calOn2", L"calOn3", L"calOn4", L"calOn5", L"calOn6", L"calOn7"};
    for (const wchar_t* k : keys) PrefSet(k, kNoPref);
}
static bool WidgetVisibleDefault(const wchar_t* n) {
    for (const auto& s : g_c.order) if (s == n || (s == L"res" && (!wcscmp(n, L"cpu") || !wcscmp(n, L"ram"))) || (s == L"volume" && !wcscmp(n, L"sound"))) return true;
    return false;
}
static void LoadCfg() {
    Cfg c;
    c.enabled = PrefGet(L"enabled", Wh_GetIntSetting(L"enabled")) != 0;
    c.net = PrefGet(L"net", Wh_GetIntSetting(L"enableNetMonitor")) != 0;
    c.sys = PrefGet(L"sys", Wh_GetIntSetting(L"enableSystemMonitoring")) != 0;
    c.notif = PrefGet(L"notif", Wh_GetIntSetting(L"enableNotificationCenter")) != 0;
    c.cc = PrefGet(L"cc", Wh_GetIntSetting(L"enableControlCenter")) != 0;
    c.media = PrefGet(L"media", Wh_GetIntSetting(L"enableMediaControls")) != 0;
    c.replaceTaskbar = PrefGet(L"replace", Wh_GetIntSetting(L"replaceTaskbar")) != 0;
    const std::wstring p = StrSetting(L"profile");
    c.profile = PrefGet(L"profile", p == L"power" ? 0 : p == L"enhanced" ? 2 : 1);
    const std::wstring t = StrSetting(L"theme");
    c.theme = PrefGet(L"theme", t == L"dark" ? 1 : t == L"light" ? 2 : 0);
    { const std::wstring ip = StrSetting(L"iconPack"); c.iconMode = std::clamp(PrefGet(L"iconMode", ip == L"native" ? 0 : ip == L"custom" ? 2 : 1), 0, 2); }
    c.island = PrefGet(L"island", 1) != 0;
    c.reduceMotion = PrefGet(L"reduceMotion", 0) != 0;
    c.height = std::clamp(Wh_GetIntSetting(L"barHeight"), 22, 48);
    c.barOpacity = std::clamp(Wh_GetIntSetting(L"barOpacity"), 0, 100);
    c.barBlur = std::clamp(Wh_GetIntSetting(L"barBlur"), 0, 48);
    c.refreshMs = PrefGet(L"refresh", Wh_GetIntSetting(L"refreshIntervalMs"));
    c.autoHide = Wh_GetIntSetting(L"autoHide") != 0;
    c.use24h = PrefGet(L"use24h", Wh_GetIntSetting(L"use24h")) != 0;
    c.showTitle = PrefGet(L"showTitle", Wh_GetIntSetting(L"showWindowTitle")) != 0;
    c.showWs = PrefGet(L"showWs", Wh_GetIntSetting(L"showWorkspace")) != 0;
        c.netFormat = std::clamp(PrefGet(L"netFormat", Wh_GetIntSetting(L"netFormat")), 0, 4);
    c.hwOnly = PrefGet(L"hwOnly", 1) != 0;
    wchar_t nm[128] = {};
    Wh_GetStringValue(L"netAdapterName", nm, 128);
    c.netAdapterName = nm;
    std::wstring o = StrSetting(L"widgetOrder"), cur;
    for (wchar_t ch : o + L",") {
        if (ch == L',') { if (!cur.empty()) c.order.push_back(cur); cur.clear(); }
        else if (ch != L' ') cur += ch;
    }
    g_c = c;
    // per-widget visibility preferences (0 = hidden)
    static const wchar_t* names[] = {L"cpu", L"ram", L"gpu", L"net", L"battery", L"wifi", L"bluetooth", L"sound", L"disk"};
    for (const wchar_t* n : names) {
        const wchar_t* key = !wcscmp(n, L"net") ? L"netw" : n;
        const int v = PrefGet(key, WidgetVisibleDefault(n) ? 1 : 0);
        auto it = std::find(g_c.order.begin(), g_c.order.end(), n);
        if (v && it == g_c.order.end()) g_c.order.insert(g_c.order.begin() + std::min<size_t>(g_c.order.size(), 0), n);
        if (!v && it != g_c.order.end()) g_c.order.erase(it);
    }
}

// ======================================================================
// Theme manager
// ======================================================================
static bool RegDword(HKEY root, const wchar_t* sub, const wchar_t* name, DWORD& v) {
    DWORD sz = sizeof(v);
    return RegGetValueW(root, sub, name, RRF_RT_REG_DWORD, nullptr, &v, &sz) == ERROR_SUCCESS;
}
static void LoadTheme() {
    DWORD v = 0;
    bool light = false;
    if (g_c.theme == 0) light = RegDword(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize", L"SystemUsesLightTheme", v) && v;
    else light = g_c.theme == 2;
    DWORD ac = 0;
    COLORREF acc = RGB(10, 132, 255);
    if (RegDword(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\DWM", L"AccentColor", ac)) acc = RGB(ac & 255, (ac >> 8) & 255, (ac >> 16) & 255);
    Theme t;
    t.dark = !light; t.accent = acc; t.accentText = RGB(255, 255, 255);
    if (light) {
        t.bar = RGB(238, 238, 241); t.text = RGB(22, 22, 24); t.dim = RGB(104, 104, 110);
        t.hover = RGB(218, 218, 224); t.active = RGB(200, 200, 210);
        t.surface = RGB(246, 246, 249); t.card = RGB(255, 255, 255); t.cardHi = RGB(232, 232, 238);
        t.border = RGB(212, 212, 218); t.good = RGB(30, 150, 70); t.bad = RGB(205, 45, 45); t.grid = RGB(228, 228, 234);
        t.cCpu = RGB(0, 105, 210); t.cRam = RGB(130, 70, 230); t.cGpu = RGB(220, 120, 0);
        t.cUp = RGB(205, 45, 45); t.cDown = RGB(30, 150, 70); t.cDisk = RGB(0, 150, 160);
    } else {
        t.bar = RGB(28, 28, 31); t.text = RGB(245, 245, 247); t.dim = RGB(150, 150, 160);
        t.hover = RGB(56, 56, 62); t.active = RGB(76, 76, 86);
        t.surface = RGB(40, 40, 44); t.card = RGB(54, 54, 60); t.cardHi = RGB(70, 70, 78);
        t.border = RGB(72, 72, 80); t.good = RGB(80, 220, 130); t.bad = RGB(255, 105, 105); t.grid = RGB(66, 66, 74);
        t.cCpu = RGB(100, 170, 255); t.cRam = RGB(195, 140, 255); t.cGpu = RGB(255, 175, 70);
        t.cUp = RGB(255, 110, 110); t.cDown = RGB(90, 225, 140); t.cDisk = RGB(70, 210, 220);
    }
    HIGHCONTRASTW hc = {sizeof(hc)};
    if (SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(hc), &hc, 0) && (hc.dwFlags & HCF_HIGHCONTRASTON)) {
        t.hc = true;
        t.bar = t.surface = t.card = GetSysColor(COLOR_WINDOW); t.cardHi = t.hover = GetSysColor(COLOR_HIGHLIGHT);
        t.text = t.dim = t.border = t.grid = GetSysColor(COLOR_WINDOWTEXT); t.active = GetSysColor(COLOR_HOTLIGHT);
        t.accent = GetSysColor(COLOR_HOTLIGHT); t.good = t.bad = t.text;
        t.cCpu = t.cRam = t.cGpu = t.cUp = t.cDown = t.cDisk = t.text;
    }
    g_t = t;
}

// ======================================================================
// Shared state
// ======================================================================
static HINSTANCE g_inst;
static HANDLE g_thread, g_ready, g_mutex;
static volatile LONG g_stopping;
static UINT g_cbMsg, g_taskbarCreated;
static HFONT g_f, g_fb, g_fs, g_fbig, g_ficon, g_ficonL, g_fmono, g_fmonoB, g_fmonoBig;
static int g_dpiMain = 96;
static int S(int v, int dpi = 0) { return MulDiv(v, dpi ? dpi : g_dpiMain, 96); }

static constexpr UINT WM_MD_ENABLE = WM_APP + 10, WM_MD_DISABLE = WM_APP + 11, WM_MD_RELOAD = WM_APP + 12,
                      WM_MD_TOGGLE = WM_APP + 13, WM_MD_FG = WM_APP + 14;
static constexpr UINT_PTR T_SAMPLE = 1, T_AUTOHIDE = 2, T_TIP = 3, T_FADE = 4, T_SLIDER = 5, T_WIFI = 6, T_BD = 7;
static const wchar_t* BAR_CLASS = L"WindhawkMacDockBar";
static const wchar_t* MIX_CLASS = L"WindhawkMacDockMixer";
static const wchar_t* POP_CLASS = L"WindhawkMacDockPopover";
static const wchar_t* TIP_CLASS = L"WindhawkMacDockTip";

template <class F>
static bool SetAttr(HWND h, DWORD a, F v) {  // DWM attribute with a compatibility guard
    static auto fn = reinterpret_cast<HRESULT(WINAPI*)(HWND, DWORD, LPCVOID, DWORD)>(
        [] { HMODULE m = LoadLibraryExW(L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32); return m ? GetProcAddress(m, "DwmSetWindowAttribute") : nullptr; }());
    return fn && SUCCEEDED(fn(h, a, &v, sizeof(v)));
}

// ======================================================================
// Ring buffers (bounded history)
// ======================================================================
struct Ring {
    float v[tok::kGraphPts] = {};
    int head = 0, n = 0;
    void Push(float x) { v[head] = x; head = (head + 1) % tok::kGraphPts; if (n < tok::kGraphPts) ++n; }
    float At(int i) const { return v[(head - n + i + tok::kGraphPts * 2) % tok::kGraphPts]; }  // 0 = oldest
};

// ======================================================================
// Monitoring service (ONE sampler for bar, popovers, control centre)
// ======================================================================
struct Adapter {
    NET_LUID luid{};
    std::wstring name, desc, ip, type;
    ULONG64 linkBps = 0, rx = 0, tx = 0;
    bool hw = false, up = false, hasGw = false, wifi = false;
    ULONG64 prevRx = 0, prevTx = 0;
    bool havePrev = false;
};
struct WNet { std::wstring ssid; int q; bool secure, connected, profile; };
struct BtDev { std::wstring name; bool connected; ULONGLONG addr = 0; };
struct ProcInfo { std::wstring name; double cpu; DWORD pid; };
struct DriveInfo { wchar_t root[4]; double total, free; };

struct Stats {
    // CPU
    double cpu = 0, freqMHz = 0;
    std::vector<double> core;
    // memory
    double ramPct = 0, ramUsed = 0, ramTotal = 0, commitUsed = 0, commitLimit = 0, pageUsed = 0, pageTotal = 0;
    // GPU
    bool gpuOk = false; double gpu = 0, gpuDed = 0, gpuShared = 0;
    // disk
    double dRead = -1, dWrite = -1, dBusy = -1;
    // network (NetMonitor service)
    double down = 0, up = 0;
    ULONG64 totRx = 0, totTx = 0, sessRx = 0, sessTx = 0;
    std::vector<Adapter> adapters;
    int activeAdapter = -1;
    bool online = false;
    // power
    int batt = -1; bool ac = true, charging = false, saver = false; int battMinutes = -1;
    wchar_t powerMode[32] = L"";
    // audio
    float vol = -1; bool mute = false;
    wchar_t outDev[96] = L"", inDev[96] = L"";
    bool audioActive = false; wchar_t audioApp[64] = L"";
    // wifi / bluetooth
    wchar_t mediaTitle[128] = L"", mediaArtist[96] = L"", mediaApp[64] = L""; bool mediaOk = false, mediaPlaying = false; int mediaFlags = 7, mediaPos = 0, mediaDur = 0, mediaCount = 1; HBITMAP mediaCover = nullptr; wchar_t mediaCoverPath[MAX_PATH] = L"";
    int btRadio = -1; double peakDown = 0, peakUp = 0;
    bool cpuValid = false, netValid = false; ULONG64 dRx = 0, dTx = 0;  // last real deltas (feed the history)
    bool wifiOn = false, wifiRadio = true; wchar_t ssid[40] = L""; int wifiQ = -1;
    bool btPresent = false; std::vector<std::wstring> btDevices; std::vector<BtDev> btAll;
    // brightness
    int bright = -1;
    // misc
    int deskCount = 1, deskCur = 1;
    ULONGLONG uptime = 0;
    bool dnd = false;
    std::vector<ProcInfo> top;
    std::vector<DriveInfo> drives;
} g_s;

static Ring hCpu, hRam, hGpu, hDown, hUp;

// bar/popover "needs" drive which expensive collectors run
static int g_popKind;       // 0 none
static bool g_popOpen() { return g_popKind != 0; }
enum { P_NONE, P_NET, P_CPU, P_MEM, P_GPU, P_DISK, P_BATT, P_CC, P_NOTIF, P_PREFS, P_WIFI, P_BT, P_SOUND, P_NETCFG };

// ---- CPU / memory ----
static bool g_cpuInit; static ULONGLONG g_pi, g_pk, g_pu;
static std::vector<ULONGLONG> g_coreIdle, g_coreTot;
typedef LONG(NTAPI* NtQSI)(ULONG, PVOID, ULONG, PULONG);
static NtQSI g_ntqsi; static bool g_ntTried;
struct SPPI { LARGE_INTEGER idle, kernel, user, r1[2]; ULONG r2; };
typedef LONG(WINAPI* CallNtPower)(int, PVOID, ULONG, PVOID, ULONG);
struct PPI { ULONG number, maxMhz, curMhz, mhzLimit, maxIdle, curIdle; };

static ULONGLONG U64(const FILETIME& f) { ULARGE_INTEGER v; v.LowPart = f.dwLowDateTime; v.HighPart = f.dwHighDateTime; return v.QuadPart; }

static void SampleCpu(bool detail) {
    FILETIME i, k, u;
    if (GetSystemTimes(&i, &k, &u)) {
        const ULONGLONG ii = U64(i), kk = U64(k), uu = U64(u);
        if (g_cpuInit) {
            const ULONGLONG tot = (kk - g_pk) + (uu - g_pu);
            if (tot) { g_s.cpu = std::clamp(100.0 * (1.0 - double(ii - g_pi) / double(tot)), 0.0, 100.0); g_s.cpuValid = true; }
        }
        g_pi = ii; g_pk = kk; g_pu = uu; g_cpuInit = true;
    }
    if (!detail) return;
    if (!g_ntTried) { g_ntTried = true; HMODULE m = GetModuleHandleW(L"ntdll.dll"); if (m) g_ntqsi = (NtQSI)GetProcAddress(m, "NtQuerySystemInformation"); }
    SYSTEM_INFO si; GetSystemInfo(&si);
    const int n = std::min<int>(si.dwNumberOfProcessors, 128);
    if (g_ntqsi && n > 0) {  // SystemProcessorPerformanceInformation (guarded: failure just hides per-core data)
        std::vector<SPPI> buf(n);
        ULONG ret = 0;
        if (g_ntqsi(8, buf.data(), (ULONG)(buf.size() * sizeof(SPPI)), &ret) == 0 && ret >= sizeof(SPPI) * n) {
            if ((int)g_coreIdle.size() != n) { g_coreIdle.assign(n, 0); g_coreTot.assign(n, 0); g_s.core.assign(n, 0); }
            for (int c = 0; c < n; ++c) {
                const ULONGLONG idle = buf[c].idle.QuadPart, tot = buf[c].kernel.QuadPart + buf[c].user.QuadPart;
                if (g_coreTot[c] && tot > g_coreTot[c])
                    g_s.core[c] = std::clamp(100.0 * (1.0 - double(idle - g_coreIdle[c]) / double(tot - g_coreTot[c])), 0.0, 100.0);
                g_coreIdle[c] = idle; g_coreTot[c] = tot;
            }
        }
    }
    static CallNtPower cnp = [] { HMODULE m = LoadLibraryExW(L"powrprof.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32); return m ? (CallNtPower)GetProcAddress(m, "CallNtPowerInformation") : nullptr; }();
    if (cnp && n > 0) {
        std::vector<PPI> p(n);
        if (cnp(11 /*ProcessorInformation*/, nullptr, 0, p.data(), (ULONG)(p.size() * sizeof(PPI))) == 0) g_s.freqMHz = p[0].curMhz;
    }
}

static void SampleMem() {
    MEMORYSTATUSEX m = {sizeof(m)};
    if (GlobalMemoryStatusEx(&m)) {
        g_s.ramTotal = double(m.ullTotalPhys); g_s.ramUsed = double(m.ullTotalPhys - m.ullAvailPhys); g_s.ramPct = m.dwMemoryLoad;
    }
    PERFORMANCE_INFORMATION pi = {sizeof(pi)};
    if (GetPerformanceInfo(&pi, sizeof(pi))) {
        g_s.commitUsed = double(pi.CommitTotal) * pi.PageSize; g_s.commitLimit = double(pi.CommitLimit) * pi.PageSize;
    }
    // page file usage (real, from the pagefile counters of the OS)
    PERFORMANCE_INFORMATION pf = {sizeof(pf)}; (void)pf;
    g_s.pageTotal = std::max(0.0, g_s.commitLimit - g_s.ramTotal);
    g_s.pageUsed = std::max(0.0, g_s.commitUsed - g_s.ramUsed);
    if (g_s.pageUsed > g_s.pageTotal) g_s.pageUsed = g_s.pageTotal;
    g_s.uptime = GetTickCount64();
}

// ---- NetMonitor service (the only place network data is read) ----
static ULONGLONG g_netPrevTick, g_nextAdapterScan;
static bool g_netInit;

static std::wstring IfTypeName(DWORD t) {
    switch (t) {
        case IF_TYPE_ETHERNET_CSMACD: return L"Ethernet";
        case IF_TYPE_IEEE80211: return L"Wi-Fi";
        case IF_TYPE_PPP: return L"PPP / Cellular";
        case 243: case 244: return L"Mobile broadband";
        case IF_TYPE_TUNNEL: return L"Tunnel / VPN";
        default: return L"Other";
    }
}

static void ScanAdapters() {
    std::vector<Adapter> old = g_s.adapters;
    std::vector<Adapter> now;
    ULONG sz = 32768;
    std::vector<BYTE> buf(sz);
    ULONG rc = GetAdaptersAddresses(AF_UNSPEC, GAA_FLAG_INCLUDE_GATEWAYS | GAA_FLAG_SKIP_ANYCAST | GAA_FLAG_SKIP_MULTICAST | GAA_FLAG_SKIP_DNS_SERVER, nullptr, (PIP_ADAPTER_ADDRESSES)buf.data(), &sz);
    if (rc == ERROR_BUFFER_OVERFLOW) { buf.resize(sz); rc = GetAdaptersAddresses(AF_UNSPEC, GAA_FLAG_INCLUDE_GATEWAYS | GAA_FLAG_SKIP_ANYCAST | GAA_FLAG_SKIP_MULTICAST | GAA_FLAG_SKIP_DNS_SERVER, nullptr, (PIP_ADAPTER_ADDRESSES)buf.data(), &sz); }
    if (rc != NO_ERROR) return;
    for (PIP_ADAPTER_ADDRESSES a = (PIP_ADAPTER_ADDRESSES)buf.data(); a; a = a->Next) {
        if (a->IfType == IF_TYPE_SOFTWARE_LOOPBACK) continue;
        Adapter ad;
        ad.luid = *reinterpret_cast<NET_LUID*>(&a->Luid);
        ad.name = a->FriendlyName ? a->FriendlyName : L"";
        ad.desc = a->Description ? a->Description : L"";
        ad.type = IfTypeName(a->IfType);
        ad.wifi = a->IfType == IF_TYPE_IEEE80211;
        ad.up = a->OperStatus == IfOperStatusUp;
        ad.linkBps = std::max<ULONG64>(a->TransmitLinkSpeed == (ULONG64)-1 ? 0 : a->TransmitLinkSpeed, a->ReceiveLinkSpeed == (ULONG64)-1 ? 0 : a->ReceiveLinkSpeed);
        ad.hasGw = a->FirstGatewayAddress != nullptr;
        for (auto u = a->FirstUnicastAddress; u; u = u->Next)
            if (u->Address.lpSockaddr && u->Address.lpSockaddr->sa_family == AF_INET) {
                const BYTE* q = reinterpret_cast<const BYTE*>(&reinterpret_cast<const sockaddr_in*>(u->Address.lpSockaddr)->sin_addr);
                wchar_t ip[24]; swprintf(ip, 24, L"%u.%u.%u.%u", q[0], q[1], q[2], q[3]);
                ad.ip = ip; break;
            }
        MIB_IF_ROW2 r = {}; r.InterfaceLuid = ad.luid;
        if (GetIfEntry2(&r) == NO_ERROR) { ad.hw = r.InterfaceAndOperStatusFlags.HardwareInterface != 0; ad.rx = r.InOctets; ad.tx = r.OutOctets; }
        for (const Adapter& o : old) if (o.luid.Value == ad.luid.Value) { ad.prevRx = o.prevRx; ad.prevTx = o.prevTx; ad.havePrev = o.havePrev; break; }
        now.push_back(std::move(ad));
    }
    g_s.adapters.swap(now);
    int best = -1;
    for (size_t i = 0; i < g_s.adapters.size(); ++i) {  // active = up + default gateway (hardware preferred)
        const Adapter& a = g_s.adapters[i];
        if (!a.up || !a.hasGw) continue;
        if (best < 0 || (a.hw && !g_s.adapters[best].hw)) best = (int)i;
    }
    g_s.activeAdapter = best;
    g_s.online = best >= 0;
}

static bool NetSelected(const Adapter& a) {
    if (!g_c.netAdapterName.empty()) return a.name == g_c.netAdapterName;
    if (g_c.hwOnly && !a.hw) return false;
    return a.up && a.type != L"Tunnel / VPN";
}

static void SampleNet(bool rescan) {
    const ULONGLONG now = GetTickCount64();
    if (rescan || now >= g_nextAdapterScan) { ScanAdapters(); g_nextAdapterScan = now + 15000; }
    ULONG64 dRx = 0, dTx = 0, totRx = 0, totTx = 0;
    for (Adapter& a : g_s.adapters) {
        MIB_IF_ROW2 r = {}; r.InterfaceLuid = a.luid;
        if (GetIfEntry2(&r) != NO_ERROR || r.OperStatus != IfOperStatusUp) { a.havePrev = false; continue; }
        a.rx = r.InOctets; a.tx = r.OutOctets;
        if (NetSelected(a)) {
            if (a.havePrev && a.rx >= a.prevRx && a.tx >= a.prevTx) { dRx += a.rx - a.prevRx; dTx += a.tx - a.prevTx; }  // counter reset -> skipped
            totRx += a.rx; totTx += a.tx;
        }
        a.prevRx = a.rx; a.prevTx = a.tx; a.havePrev = true;
    }
    if (g_netInit && now > g_netPrevTick) {
        const double e = double(now - g_netPrevTick) / 1000.0;
        g_s.down = double(dRx) / e; g_s.up = double(dTx) / e;
        g_s.dRx = dRx; g_s.dTx = dTx; g_s.netValid = true;
        g_s.sessRx += dRx; g_s.sessTx += dTx;
        g_s.peakDown = std::max(g_s.peakDown, g_s.down); g_s.peakUp = std::max(g_s.peakUp, g_s.up);
    } else { g_s.down = g_s.up = 0; g_s.dRx = g_s.dTx = 0; g_s.netValid = false; }
    g_s.totRx = totRx; g_s.totTx = totTx;
    g_netPrevTick = now; g_netInit = true;
}

// ---- power ----
typedef DWORD(WINAPI* PGetOverlay)(GUID*);
static void SamplePower() {
    SYSTEM_POWER_STATUS p;
    if (GetSystemPowerStatus(&p)) {
        g_s.batt = p.BatteryLifePercent == 255 ? -1 : p.BatteryLifePercent;
        g_s.ac = p.ACLineStatus == 1;
        g_s.charging = (p.BatteryFlag & 8) != 0;
        g_s.saver = (p.SystemStatusFlag & 1) != 0;
        g_s.battMinutes = p.BatteryLifeTime == (DWORD)-1 ? -1 : int(p.BatteryLifeTime / 60);
    }
    static PGetOverlay go = [] { HMODULE m = LoadLibraryExW(L"powrprof.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32); return m ? (PGetOverlay)GetProcAddress(m, "PowerGetEffectiveOverlayScheme") : nullptr; }();
    if (go) {  // documented in powersetting.h; guarded for older builds
        GUID g = {};
        if (go(&g) == 0) {
            static const GUID eff = {0x961cc777, 0x2547, 0x4f9d, {0x81, 0x74, 0x7d, 0x86, 0x18, 0x1b, 0x8a, 0x7a}};
            static const GUID perf = {0xded574b5, 0x45a0, 0x4f42, {0x87, 0x37, 0x46, 0x34, 0x5c, 0x09, 0xc2, 0x38}};
            lstrcpynW(g_s.powerMode, IsEqualGUID(g, eff) ? L"Best power efficiency" : IsEqualGUID(g, perf) ? L"Best performance" : L"Balanced", 32);
        }
    }
}

// ---- audio (volume, devices, activity) ----
// Minimal IAudioMeterInformation (identical vtable) so the code does not depend on SDK-specific headers.
struct IMdMeter : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetPeakValue(float* peak) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetMeteringChannelCount(UINT* n) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetChannelsPeakValues(UINT n, float* p) = 0;
    virtual HRESULT STDMETHODCALLTYPE QueryHardwareSupport(DWORD* m) = 0;
};
static const GUID IID_MdMeter = {0xC02216F6, 0x8C67, 0x4B5B, {0x9D, 0x00, 0xD0, 0x08, 0xE7, 0x3E, 0x00, 0x64}};
static IAudioEndpointVolume* g_vol;
static IAudioSessionManager2* g_sessMgr;

static const PROPERTYKEY kPkeyFriendlyName = {{0xa45c254e, 0xdf1c, 0x4efd, {0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0}}, 14};  // PKEY_Device_FriendlyName
static void DeviceName(IMMDeviceEnumerator* e, EDataFlow flow, wchar_t* out, size_t n) {
    out[0] = 0;
    IMMDevice* d = nullptr;
    if (SUCCEEDED(e->GetDefaultAudioEndpoint(flow, eConsole, &d)) && d) {
        IPropertyStore* ps = nullptr;
        if (SUCCEEDED(d->OpenPropertyStore(STGM_READ, &ps)) && ps) {
            PROPVARIANT pv; PropVariantInit(&pv);
            if (SUCCEEDED(ps->GetValue(kPkeyFriendlyName, &pv)) && pv.vt == VT_LPWSTR && pv.pwszVal) lstrcpynW(out, pv.pwszVal, (int)n);
            PropVariantClear(&pv);
            ps->Release();
        }
        d->Release();
    }
}

static void ReleaseAudio() {
    if (g_vol) { g_vol->Release(); g_vol = nullptr; }
    if (g_sessMgr) { g_sessMgr->Release(); g_sessMgr = nullptr; }
}

static ULONGLONG g_audRetry;
static void SampleAudio(bool devices, bool activity) {
    if (!g_vol && GetTickCount64() >= g_audRetry) {
        g_audRetry = GetTickCount64() + 10000;
        IMMDeviceEnumerator* e = nullptr;
        if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, __uuidof(IMMDeviceEnumerator), (void**)&e)) && e) {
            IMMDevice* d = nullptr;
            if (SUCCEEDED(e->GetDefaultAudioEndpoint(eRender, eConsole, &d)) && d) {
                d->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr, (void**)&g_vol);
                d->Activate(__uuidof(IAudioSessionManager2), CLSCTX_ALL, nullptr, (void**)&g_sessMgr);
                d->Release();
            }
            if (devices) { DeviceName(e, eRender, g_s.outDev, 96); DeviceName(e, eCapture, g_s.inDev, 96); }
            e->Release();
        }
    }
    if (g_vol) {
        float v = 0; BOOL m = FALSE;
        if (FAILED(g_vol->GetMasterVolumeLevelScalar(&v)) || FAILED(g_vol->GetMute(&m))) { ReleaseAudio(); g_s.vol = -1; return; }  // device changed: reacquire
        g_s.vol = v; g_s.mute = m != FALSE;
    }
    if (devices && g_vol) {
        IMMDeviceEnumerator* e = nullptr;
        if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, __uuidof(IMMDeviceEnumerator), (void**)&e)) && e) {
            DeviceName(e, eRender, g_s.outDev, 96); DeviceName(e, eCapture, g_s.inDev, 96); e->Release();
        }
    }
    g_s.audioActive = false; g_s.audioApp[0] = 0;
    if (activity && g_sessMgr) {
        IAudioSessionEnumerator* en = nullptr;
        int cnt = 0;
        if (SUCCEEDED(g_sessMgr->GetSessionEnumerator(&en)) && en && SUCCEEDED(en->GetCount(&cnt))) {
            for (int i = 0; i < cnt && !g_s.audioActive; ++i) {
                IAudioSessionControl* c = nullptr;
                if (FAILED(en->GetSession(i, &c)) || !c) continue;
                IAudioSessionControl2* c2 = nullptr;
                IMdMeter* mi = nullptr;
                AudioSessionState st = AudioSessionStateInactive;
                if (SUCCEEDED(c->QueryInterface(__uuidof(IAudioSessionControl2), (void**)&c2)) && c2 && SUCCEEDED(c->GetState(&st)) && st == AudioSessionStateActive && c2->IsSystemSoundsSession() != S_OK &&
                    SUCCEEDED(c->QueryInterface(IID_MdMeter, (void**)&mi)) && mi) {
                    float peak = 0;
                    if (SUCCEEDED(mi->GetPeakValue(&peak)) && peak > 0.002f) {
                        DWORD pid = 0; c2->GetProcessId(&pid);
                        HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
                        if (h) {
                            wchar_t path[MAX_PATH]; DWORD n = MAX_PATH;
                            if (QueryFullProcessImageNameW(h, 0, path, &n)) { const wchar_t* s = wcsrchr(path, L'\\'); lstrcpynW(g_s.audioApp, s ? s + 1 : path, 64); wchar_t* d = wcsrchr(g_s.audioApp, L'.'); if (d) *d = 0; }
                            CloseHandle(h);
                        }
                        g_s.audioActive = true;
                    }
                }
                if (mi) mi->Release();
                if (c2) c2->Release();
                c->Release();
            }
            en->Release();
        }
    }
}

// ---- Wi-Fi / Bluetooth ----
static HANDLE g_wlan; static HMODULE g_wlanMod; static GUID g_wlanGuid; static bool g_haveWlanGuid;
typedef DWORD(WINAPI* PWlanOpen)(DWORD, PVOID, PDWORD, PHANDLE);
typedef DWORD(WINAPI* PWlanEnum)(HANDLE, PVOID, PWLAN_INTERFACE_INFO_LIST*);
typedef DWORD(WINAPI* PWlanQuery)(HANDLE, const GUID*, WLAN_INTF_OPCODE, PVOID, PDWORD, PVOID*, PWLAN_OPCODE_VALUE_TYPE);
typedef DWORD(WINAPI* PWlanSet)(HANDLE, const GUID*, WLAN_INTF_OPCODE, DWORD, PVOID, PVOID);
typedef VOID(WINAPI* PWlanFree)(PVOID);
typedef DWORD(WINAPI* PWlanClose)(HANDLE, PVOID);
typedef DWORD(WINAPI* PWlanScan)(HANDLE, const GUID*, const DOT11_SSID*, const WLAN_RAW_DATA*, PVOID);
typedef DWORD(WINAPI* PWlanList)(HANDLE, const GUID*, DWORD, PVOID, PWLAN_AVAILABLE_NETWORK_LIST*);
typedef DWORD(WINAPI* PWlanConn)(HANDLE, const GUID*, const WLAN_CONNECTION_PARAMETERS*, PVOID);
typedef DWORD(WINAPI* PWlanDisc)(HANDLE, const GUID*, PVOID);
static PWlanScan pwScan; static PWlanList pwList; static PWlanConn pwConn; static PWlanDisc pwDisc;
static std::vector<WNet> g_wnets;
static int g_btSel = -1;   // connected Bluetooth device row expanded (shows Disconnect)
static int g_wSel = -1;   // expanded row in the Wi-Fi page (Windows-style: click a row, then Connect/Disconnect)
static PWlanEnum pwEnum; static PWlanQuery pwQuery; static PWlanSet pwSet; static PWlanFree pwFree; static PWlanClose pwClose;

static void SampleWifi() {
    if (!g_wlan) {
        static ULONGLONG retry = 0;
        if (GetTickCount64() < retry) return;
        retry = GetTickCount64() + 60000;
        if (!g_wlanMod) g_wlanMod = LoadLibraryExW(L"wlanapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (!g_wlanMod) return;
        auto o = (PWlanOpen)GetProcAddress(g_wlanMod, "WlanOpenHandle");
        pwEnum = (PWlanEnum)GetProcAddress(g_wlanMod, "WlanEnumInterfaces");
        pwQuery = (PWlanQuery)GetProcAddress(g_wlanMod, "WlanQueryInterface");
        pwSet = (PWlanSet)GetProcAddress(g_wlanMod, "WlanSetInterface");
        pwFree = (PWlanFree)GetProcAddress(g_wlanMod, "WlanFreeMemory");
        pwClose = (PWlanClose)GetProcAddress(g_wlanMod, "WlanCloseHandle");
        pwScan = (PWlanScan)GetProcAddress(g_wlanMod, "WlanScan");
        pwList = (PWlanList)GetProcAddress(g_wlanMod, "WlanGetAvailableNetworkList");
        pwConn = (PWlanConn)GetProcAddress(g_wlanMod, "WlanConnect");
        pwDisc = (PWlanDisc)GetProcAddress(g_wlanMod, "WlanDisconnect");
        DWORD ver;
        if (!o || !pwEnum || !pwQuery || !pwFree || o(2, nullptr, &ver, &g_wlan) != ERROR_SUCCESS) { g_wlan = nullptr; return; }
    }
    g_s.wifiOn = false; g_s.ssid[0] = 0; g_s.wifiQ = -1;
    PWLAN_INTERFACE_INFO_LIST l = nullptr;
    if (pwEnum(g_wlan, nullptr, &l) != ERROR_SUCCESS || !l) return;
    for (DWORD i = 0; i < l->dwNumberOfItems; ++i) {
        g_wlanGuid = l->InterfaceInfo[i].InterfaceGuid; g_haveWlanGuid = true;
        PWLAN_CONNECTION_ATTRIBUTES a = nullptr; DWORD sz = 0;
        if (pwQuery(g_wlan, &g_wlanGuid, wlan_intf_opcode_current_connection, nullptr, &sz, (PVOID*)&a, nullptr) == ERROR_SUCCESS && a) {
            if (a->isState == wlan_interface_state_connected) {
                g_s.wifiOn = true; g_s.wifiQ = (int)a->wlanAssociationAttributes.wlanSignalQuality;
                const DOT11_SSID& s = a->wlanAssociationAttributes.dot11Ssid;
                char tmp[40] = {}; memcpy(tmp, s.ucSSID, std::min<ULONG>(s.uSSIDLength, 32));
                MultiByteToWideChar(CP_UTF8, 0, tmp, -1, g_s.ssid, 40);
            }
            pwFree(a);
        }
        PWLAN_RADIO_STATE rs = nullptr; sz = 0;
        if (pwQuery(g_wlan, &g_wlanGuid, wlan_intf_opcode_radio_state, nullptr, &sz, (PVOID*)&rs, nullptr) == ERROR_SUCCESS && rs) {
            bool on = false;  // radio is on when at least one PHY is on in both software and hardware
            for (DWORD k = 0; k < rs->dwNumberOfPhys && k < 64; ++k)
                if (rs->PhyRadioState[k].dot11SoftwareRadioState == dot11_radio_state_on && rs->PhyRadioState[k].dot11HardwareRadioState == dot11_radio_state_on) on = true;
            g_s.wifiRadio = on;
            pwFree(rs);
        }
        if (g_s.wifiOn) g_s.wifiRadio = true;  // a live connection proves the radio is on
        break;
    }
    pwFree(l);
}
static void RefreshWifiList(bool scan) {
    if (!g_wlan || !g_haveWlanGuid || !pwList || !pwFree) return;
    if (scan && pwScan) pwScan(g_wlan, &g_wlanGuid, nullptr, nullptr, nullptr);
    PWLAN_AVAILABLE_NETWORK_LIST l = nullptr;
    if (pwList(g_wlan, &g_wlanGuid, 0, nullptr, &l) != ERROR_SUCCESS || !l) return;
    std::vector<WNet> out;
    for (DWORD i = 0; i < l->dwNumberOfItems; ++i) {
        const WLAN_AVAILABLE_NETWORK& n = l->Network[i];
        if (!n.dot11Ssid.uSSIDLength) continue;
        char tmp[40] = {}; memcpy(tmp, n.dot11Ssid.ucSSID, std::min<ULONG>(n.dot11Ssid.uSSIDLength, 32));
        wchar_t w[48] = {}; MultiByteToWideChar(CP_UTF8, 0, tmp, -1, w, 48);
        WNet x = {w, (int)n.wlanSignalQuality, n.bSecurityEnabled != 0, (n.dwFlags & 1u /*CONNECTED*/) != 0, (n.dwFlags & 2u /*HAS_PROFILE*/) != 0};
        bool dup = false;
        for (WNet& o : out) if (o.ssid == x.ssid) { o.q = std::max(o.q, x.q); o.connected |= x.connected; o.profile |= x.profile; dup = true; break; }
        if (!dup) out.push_back(x);
    }
    pwFree(l);
    std::sort(out.begin(), out.end(), [](const WNet& a, const WNet& b) { return a.connected != b.connected ? a.connected : a.q > b.q; });
    if (out.size() > 12) out.resize(12);
    g_wnets.swap(out);
}
static bool WifiConnect(const std::wstring& ssid) {
    if (!g_wlan || !pwConn || !g_haveWlanGuid) return false;
    WLAN_CONNECTION_PARAMETERS cp = {};
    cp.wlanConnectionMode = wlan_connection_mode_profile;
    cp.strProfile = ssid.c_str();
    cp.dot11BssType = dot11_BSS_type_any;
    return pwConn(g_wlan, &g_wlanGuid, &cp, nullptr) == ERROR_SUCCESS;
}
static bool WifiDisconnect() { return g_wlan && pwDisc && g_haveWlanGuid && pwDisc(g_wlan, &g_wlanGuid, nullptr) == ERROR_SUCCESS; }
static bool WifiSetRadio(bool on) {
    if (!g_wlan || !pwSet || !g_haveWlanGuid) return false;
    WLAN_PHY_RADIO_STATE rs = {};
    rs.dwPhyIndex = 0; rs.dot11SoftwareRadioState = on ? dot11_radio_state_on : dot11_radio_state_off;
    return pwSet(g_wlan, &g_wlanGuid, wlan_intf_opcode_radio_state, sizeof(rs), &rs, nullptr) == ERROR_SUCCESS;
}

typedef HBLUETOOTH_RADIO_FIND(WINAPI* PBtFirstRadio)(const BLUETOOTH_FIND_RADIO_PARAMS*, HANDLE*);
typedef BOOL(WINAPI* PBtCloseRadio)(HBLUETOOTH_RADIO_FIND);
typedef HBLUETOOTH_DEVICE_FIND(WINAPI* PBtFirstDev)(const BLUETOOTH_DEVICE_SEARCH_PARAMS*, BLUETOOTH_DEVICE_INFO*);
typedef BOOL(WINAPI* PBtNextDev)(HBLUETOOTH_DEVICE_FIND, BLUETOOTH_DEVICE_INFO*);
typedef BOOL(WINAPI* PBtCloseDev)(HBLUETOOTH_DEVICE_FIND);
static void SampleBluetooth() {
    static HMODULE m = LoadLibraryExW(L"bthprops.cpl", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!m) return;
    auto fr = (PBtFirstRadio)GetProcAddress(m, "BluetoothFindFirstRadio");
    auto cr = (PBtCloseRadio)GetProcAddress(m, "BluetoothFindRadioClose");
    auto fd = (PBtFirstDev)GetProcAddress(m, "BluetoothFindFirstDevice");
    auto nd = (PBtNextDev)GetProcAddress(m, "BluetoothFindNextDevice");
    auto cd = (PBtCloseDev)GetProcAddress(m, "BluetoothFindDeviceClose");
    if (!fr || !cr || !fd || !nd || !cd) return;
    g_s.btPresent = false; g_s.btDevices.clear(); g_s.btAll.clear();
    BLUETOOTH_FIND_RADIO_PARAMS rp = {sizeof(rp)};
    HANDLE radio = nullptr;
    HBLUETOOTH_RADIO_FIND h = fr(&rp, &radio);
    if (!h) return;
    g_s.btPresent = true;
    BLUETOOTH_DEVICE_SEARCH_PARAMS sp = {sizeof(sp)};
    sp.fReturnAuthenticated = TRUE; sp.fReturnRemembered = TRUE; sp.fReturnConnected = TRUE; sp.hRadio = radio;
    BLUETOOTH_DEVICE_INFO di = {sizeof(di)};
    HBLUETOOTH_DEVICE_FIND hd = fd(&sp, &di);
    if (hd) {
        do {
            if (g_s.btAll.size() < 12) g_s.btAll.push_back({di.szName, di.fConnected != 0, di.Address.ullLong});
            if (di.fConnected && g_s.btDevices.size() < 8) g_s.btDevices.push_back(di.szName);
            di.dwSize = sizeof(di);
        } while (nd(hd, &di));
        std::sort(g_s.btAll.begin(), g_s.btAll.end(), [](const BtDev& a, const BtDev& b) { return a.connected > b.connected; });
        cd(hd);
    }
    if (radio) CloseHandle(radio);
    cr(h);
}


// ---- Bluetooth radio on/off: Windows.Devices.Radios (WinRT) driven through a hidden PowerShell process.
static HWND g_ctl;  // controller window (created by the worker thread)
static constexpr UINT WM_MD_BT = WM_APP + 20;
static volatile LONG g_btJobs;
static constexpr UINT WM_MD_BTCONN = WM_APP + 25;
#ifndef BLUETOOTH_SERVICE_DISABLE
#define BLUETOOTH_SERVICE_DISABLE 0x00
#define BLUETOOTH_SERVICE_ENABLE 0x01
#endif
static volatile ULONGLONG g_btConnecting;   // device address being connected/disconnected (0 = none)
struct BtConnJob { ULONGLONG addr; bool connect; };
// Connect/disconnect through the documented BluetoothSetServiceState: toggles the audio / hands-free / HID services of a paired device.
static DWORD WINAPI BtConnProc(LPVOID p) {
    BtConnJob* j = static_cast<BtConnJob*>(p);
    static HMODULE m = LoadLibraryExW(L"bthprops.cpl", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    typedef DWORD(WINAPI* PSetSvc)(HANDLE, const BLUETOOTH_DEVICE_INFO*, GUID*, DWORD);
    auto fn = m ? (PSetSvc)GetProcAddress(m, "BluetoothSetServiceState") : nullptr;
    if (fn) {
        BLUETOOTH_DEVICE_INFO di = {sizeof(di)}; di.Address.ullLong = j->addr;
        static const GUID svc[] = {
            {0x0000110B, 0x0000, 0x1000, {0x80, 0x00, 0x00, 0x80, 0x5F, 0x9B, 0x34, 0xFB}},   // A2DP sink
            {0x0000111E, 0x0000, 0x1000, {0x80, 0x00, 0x00, 0x80, 0x5F, 0x9B, 0x34, 0xFB}},   // Hands-free
            {0x00001124, 0x0000, 0x1000, {0x80, 0x00, 0x00, 0x80, 0x5F, 0x9B, 0x34, 0xFB}}};  // HID
        for (GUID g : svc) {
            if (g_stopping) break;
            if (j->connect) { fn(nullptr, &di, &g, BLUETOOTH_SERVICE_DISABLE); Sleep(150); fn(nullptr, &di, &g, BLUETOOTH_SERVICE_ENABLE); }
            else fn(nullptr, &di, &g, BLUETOOTH_SERVICE_DISABLE);
        }
        Sleep(1200);
    }
    delete j;
    if (!g_stopping && g_ctl) PostMessageW(g_ctl, WM_MD_BTCONN, 0, 0);
    InterlockedDecrement(&g_btJobs);
    return 0;
}
static void BtConnect(ULONGLONG addr, bool connect) {
    if (g_btConnecting || g_stopping) return;
    BtConnJob* j = new (std::nothrow) BtConnJob{addr, connect}; if (!j) return;
    g_btConnecting = addr; InterlockedIncrement(&g_btJobs);
    HANDLE h = CreateThread(nullptr, 0, BtConnProc, j, 0, nullptr);
    if (h) CloseHandle(h); else { delete j; g_btConnecting = 0; InterlockedDecrement(&g_btJobs); }
}
static bool g_btBusy;
static std::string B64(const std::string& in) {
    static const char* t = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string o; size_t i = 0;
    for (; i + 2 < in.size(); i += 3) { const unsigned v = ((BYTE)in[i] << 16) | ((BYTE)in[i + 1] << 8) | (BYTE)in[i + 2]; o += t[v >> 18]; o += t[(v >> 12) & 63]; o += t[(v >> 6) & 63]; o += t[v & 63]; }
    if (i + 1 == in.size()) { const unsigned v = (BYTE)in[i] << 16; o += t[v >> 18]; o += t[(v >> 12) & 63]; o += "=="; }
    else if (i + 2 == in.size()) { const unsigned v = ((BYTE)in[i] << 16) | ((BYTE)in[i + 1] << 8); o += t[v >> 18]; o += t[(v >> 12) & 63]; o += t[(v >> 6) & 63]; o += '='; }
    return o;
}
struct BtJob { wchar_t mode[8]; };
static DWORD WINAPI BtJobProc(LPVOID p) {
    BtJob* job = static_cast<BtJob*>(p);
    std::wstring script =
        L"$ErrorActionPreference='Stop'\ntry{\n"
        L"Add-Type -AssemblyName System.Runtime.WindowsRuntime\n"
        L"$m=([System.WindowsRuntimeSystemExtensions].GetMethods()|Where-Object{$_.Name -eq 'AsTask' -and $_.GetParameters().Count -eq 1 -and $_.GetParameters()[0].ParameterType.Name -eq 'IAsyncOperation`1'})[0]\n"
        L"function Aw($t,$r){$x=$m.MakeGenericMethod($r).Invoke($null,@($t));$x.Wait(-1)|Out-Null;$x.Result}\n"
        L"[Windows.Devices.Radios.Radio,Windows.System.Devices,ContentType=WindowsRuntime]|Out-Null\n"
        L"[Windows.Devices.Radios.RadioAccessStatus,Windows.System.Devices,ContentType=WindowsRuntime]|Out-Null\n"
        L"[Windows.Devices.Radios.RadioState,Windows.System.Devices,ContentType=WindowsRuntime]|Out-Null\n"
        L"Aw ([Windows.Devices.Radios.Radio]::RequestAccessAsync()) ([Windows.Devices.Radios.RadioAccessStatus])|Out-Null\n"
        L"$rs=Aw ([Windows.Devices.Radios.Radio]::GetRadiosAsync()) ([System.Collections.Generic.IReadOnlyList[Windows.Devices.Radios.Radio]])\n"
        L"$b=$rs|Where-Object{$_.Kind -eq 'Bluetooth'}|Select-Object -First 1\n"
        L"if(-not $b){'NONE';exit}\n"
        L"$mode='" + std::wstring(job->mode) + L"'\n"
        L"if($mode -ne 'query'){$st=if($mode -eq 'on'){[Windows.Devices.Radios.RadioState]::On}else{[Windows.Devices.Radios.RadioState]::Off}\n"
        L"Aw ($b.SetStateAsync($st)) ([Windows.Devices.Radios.RadioAccessStatus])|Out-Null}\n"
        L"'STATE='+$b.State.ToString()\n}catch{'ERR'}\n";
    delete job;
    std::string bytes(reinterpret_cast<const char*>(script.data()), script.size() * sizeof(wchar_t));
    std::string b64 = B64(bytes);
    wchar_t sys[MAX_PATH]; GetSystemDirectoryW(sys, MAX_PATH);
    std::wstring cmd = L"\"" + std::wstring(sys) + L"\\WindowsPowerShell\\v1.0\\powershell.exe\" -NoProfile -NonInteractive -ExecutionPolicy Bypass -EncodedCommand " + std::wstring(b64.begin(), b64.end());
    int result = -1;
    SECURITY_ATTRIBUTES sa = {sizeof(sa), nullptr, TRUE};
    HANDLE rd = nullptr, wr = nullptr;
    if (CreatePipe(&rd, &wr, &sa, 0)) {
        SetHandleInformation(rd, HANDLE_FLAG_INHERIT, 0);
        HANDLE nul = CreateFileW(L"NUL", GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, &sa, OPEN_EXISTING, 0, nullptr);
        STARTUPINFOW si = {sizeof(si)}; si.dwFlags = STARTF_USESTDHANDLES | STARTF_USESHOWWINDOW; si.wShowWindow = SW_HIDE;
        si.hStdOutput = wr; si.hStdError = wr; si.hStdInput = nul;
        PROCESS_INFORMATION pi = {};
        if (CreateProcessW(nullptr, &cmd[0], nullptr, nullptr, TRUE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi)) {
            CloseHandle(wr); wr = nullptr;
            for (int i = 0; i < 100; ++i) {  // up to 20 s, abort quickly when the mod unloads
                if (WaitForSingleObject(pi.hProcess, 200) == WAIT_OBJECT_0) break;
                if (g_stopping) { TerminateProcess(pi.hProcess, 1); break; }
            }
            DWORD ec = STILL_ACTIVE; GetExitCodeProcess(pi.hProcess, &ec);
            if (ec == STILL_ACTIVE) TerminateProcess(pi.hProcess, 1);
            char buf[512] = {}; DWORD n = 0;
            ReadFile(rd, buf, sizeof(buf) - 1, &n, nullptr);
            const std::string out(buf, n);
            if (out.find("NONE") != std::string::npos) result = -2;
            else if (out.find("STATE=On") != std::string::npos) result = 1;
            else if (out.find("STATE=") != std::string::npos) result = 0;
            CloseHandle(pi.hThread); CloseHandle(pi.hProcess);
        }
        if (wr) CloseHandle(wr);
        if (nul != INVALID_HANDLE_VALUE) CloseHandle(nul);
        CloseHandle(rd);
    }
    if (!g_stopping && g_ctl) PostMessageW(g_ctl, WM_MD_BT, (WPARAM)(LONG_PTR)result, 0);
    InterlockedDecrement(&g_btJobs);
    return 0;
}
static ULONGLONG g_btQueryTick;
static void BtRadioJob(const wchar_t* mode);
static void BtQuerySoon() {   // the radio query starts PowerShell: not on every popover open
    const ULONGLONG n = GetTickCount64();
    if (n - g_btQueryTick < 15000 && g_s.btRadio != -1) return;
    g_btQueryTick = n; BtRadioJob(L"query");
}
static void BtRadioJob(const wchar_t* mode) {  // mode: query | on | off
    if (g_btBusy || g_stopping) return;
    BtJob* j = new (std::nothrow) BtJob();
    if (!j) return;
    lstrcpynW(j->mode, mode, 8);
    g_btBusy = true;
    InterlockedIncrement(&g_btJobs);
    HANDLE h = CreateThread(nullptr, 0, BtJobProc, j, 0, nullptr);
    if (h) CloseHandle(h); else { delete j; g_btBusy = false; InterlockedDecrement(&g_btJobs); }
}


// ---- Now Playing (title / artist / state) from the system media session (WinRT SMTC) via a hidden PowerShell helper.
// The helper only runs while audio is playing or the Control Center is open, and is stopped after 60 s of silence.
static constexpr UINT WM_MD_MEDIA = WM_APP + 21;
static HANDLE g_mediaProc; static HANDLE g_mediaIn;
static volatile LONG g_mediaThreads;
static ULONGLONG g_mediaIdle;
static DWORD WINAPI MediaReader(LPVOID p) {
    HANDLE rd = static_cast<HANDLE>(p);
    std::string acc; char buf[1024]; DWORD n = 0;
    while (ReadFile(rd, buf, sizeof(buf), &n, nullptr) && n) {
        acc.append(buf, n);
        size_t nl;
        while ((nl = acc.find('\n')) != std::string::npos) {
            std::string line = acc.substr(0, nl); acc.erase(0, nl + 1);
            while (!line.empty() && (line.back() == '\r')) line.pop_back();
            if (line.empty() || g_stopping || !g_ctl) continue;
            const int wn = MultiByteToWideChar(CP_UTF8, 0, line.c_str(), -1, nullptr, 0);
            std::wstring* w = new (std::nothrow) std::wstring();
            if (!w) continue;
            w->resize(wn > 0 ? wn - 1 : 0);
            if (wn > 1) MultiByteToWideChar(CP_UTF8, 0, line.c_str(), -1, &(*w)[0], wn);
            if (!PostMessageW(g_ctl, WM_MD_MEDIA, 0, (LPARAM)w)) delete w;
        }
        if (acc.size() > 8192) acc.clear();
    }
    CloseHandle(rd);
    InterlockedDecrement(&g_mediaThreads);
    return 0;
}
static void MediaStop() {
    if (g_mediaIn) { CloseHandle(g_mediaIn); g_mediaIn = nullptr; }
    if (g_mediaProc) { TerminateProcess(g_mediaProc, 0); CloseHandle(g_mediaProc); g_mediaProc = nullptr; }
    g_s.mediaOk = false;
}
static void MediaStart() {
    if (g_mediaProc || g_stopping) return;
    static const wchar_t* script = LR"PS([Console]::OutputEncoding=New-Object System.Text.UTF8Encoding($false)
$ErrorActionPreference='Stop'
trap{ [Console]::Out.WriteLine("E`tstartup: "+$_.Exception.Message); [Console]::Out.Flush(); exit }
Add-Type -AssemblyName System.Runtime.WindowsRuntime
$m=([System.WindowsRuntimeSystemExtensions].GetMethods()|Where-Object{$_.Name -eq 'AsTask' -and $_.GetParameters().Count -eq 1 -and $_.GetParameters()[0].ParameterType.Name -eq 'IAsyncOperation`1'})[0]
function Aw($t,$r){$x=$m.MakeGenericMethod($r).Invoke($null,@($t));$x.Wait(-1)|Out-Null;$x.Result}
[Windows.Media.Control.GlobalSystemMediaTransportControlsSessionManager,Windows.Media.Control,ContentType=WindowsRuntime]|Out-Null
[Windows.Media.Control.GlobalSystemMediaTransportControlsSessionMediaProperties,Windows.Media.Control,ContentType=WindowsRuntime]|Out-Null
[Windows.Storage.Streams.IRandomAccessStreamWithContentType,Windows.Storage.Streams,ContentType=WindowsRuntime]|Out-Null
[Windows.Storage.Streams.DataReader,Windows.Storage.Streams,ContentType=WindowsRuntime]|Out-Null
$global:lastErr=''
function Err($t){ if($t -ne $global:lastErr){$global:lastErr=$t;[Console]::Out.WriteLine("E`t"+$t);[Console]::Out.Flush()} }
$sw=[Diagnostics.Stopwatch]::StartNew()
$key='';$cov='';$n=0;$tries=0;$next=0;$sel='';$last=''
$mgr=Aw ([Windows.Media.Control.GlobalSystemMediaTransportControlsSessionManager]::RequestAsync()) ([Windows.Media.Control.GlobalSystemMediaTransportControlsSessionManager])
$q=New-Object 'System.Collections.Concurrent.ConcurrentQueue[string]'
$rs2=[runspacefactory]::CreateRunspace(); $rs2.Open(); $rs2.SessionStateProxy.SetVariable('q',$q)
$ps2=[powershell]::Create(); $ps2.Runspace=$rs2
[void]$ps2.AddScript({ while($true){ $l=[Console]::In.ReadLine(); if($l -eq $null){ $q.Enqueue('QUIT'); break }; $q.Enqueue($l) } })
[void]$ps2.BeginInvoke()
function Pick(){
 $all=@($mgr.GetSessions()); $s=$null
 if($sel -ne ''){ foreach($x in $all){ if($x.SourceAppUserModelId -eq $sel){$s=$x;break} } }
 if(-not $s){ $s=$mgr.GetCurrentSession() }
 if(-not $s -and $all.Count -gt 0){ $s=$all[0] }
 return @{S=$s;Cnt=$all.Count;All=$all}
}
while($true){
 try{
  $pk=Pick; $s=$pk.S
  if($s){
   $p=Aw ($s.TryGetMediaPropertiesAsync()) ([Windows.Media.Control.GlobalSystemMediaTransportControlsSessionMediaProperties])
   $pi=$s.GetPlaybackInfo(); $st=$pi.PlaybackStatus.ToString(); $c=$pi.Controls
   $fl=0; if($c.IsPlayPauseToggleEnabled -or $c.IsPlayEnabled -or $c.IsPauseEnabled){$fl+=1}; if($c.IsNextEnabled){$fl+=2}; if($c.IsPreviousEnabled){$fl+=4}
   $pos=0;$dur=0
   try{ $tl=$s.GetTimelineProperties(); $dur=[int]($tl.EndTime-$tl.StartTime).TotalSeconds; $pos=[int]($tl.Position.TotalSeconds); if($dur -le 0){$dur=0;$pos=0} }catch{}
   $k=$p.Title+'|'+$p.Artist+'|'+$s.SourceAppUserModelId
   if($k -ne $key){ $key=$k;$cov='';$tries=0;$next=0 }
   if($cov -eq '' -and $tries -lt 6 -and $sw.ElapsedMilliseconds -ge $next){
    $tries++; $next=$sw.ElapsedMilliseconds + (1000*[math]::Pow(2,$tries-1))
    try{
     $th=$p.Thumbnail
     if($th){
      $rs=Aw ($th.OpenReadAsync()) ([Windows.Storage.Streams.IRandomAccessStreamWithContentType])
      $sz=[uint32]$rs.Size
      if($sz -gt 0 -and $sz -lt 16777216){
       $dr=New-Object Windows.Storage.Streams.DataReader($rs)
       $ld=Aw ($dr.LoadAsync($sz)) ([uint32])
       $buf=New-Object byte[] $ld; $dr.ReadBytes($buf); $dr.Dispose(); $rs.Dispose()
       $n++;$f=Join-Path $env:TEMP ("macdock_cover_"+$n+".img")
       [IO.File]::WriteAllBytes($f,$buf); $cov=$f; $tries=99
      }
     }
    }catch{ Err ("artwork: "+$_.Exception.Message) }
   }
   $ln="M`t"+$p.Title+"`t"+$p.Artist+"`t"+$st+"`t"+$s.SourceAppUserModelId+"`t"+$cov+"`t"+$fl+"`t"+$pos+"`t"+$dur+"`t"+$pk.Cnt
   if($ln -ne $last){ $last=$ln; [Console]::Out.WriteLine($ln); [Console]::Out.Flush() }
  } else { if($last -ne 'N'){ $last='N'; [Console]::Out.WriteLine('N'); [Console]::Out.Flush() } }
 }catch{ Err ("session: "+$_.Exception.Message) }
 for($i=0;$i -lt 10;$i++){
  $cmd=$null
  if($q.TryDequeue([ref]$cmd)){
   if($cmd -eq 'QUIT'){ exit }
   try{
    $pk=Pick; $s=$pk.S
    if($cmd -eq 'SS'){ $ids=@($pk.All|ForEach-Object{$_.SourceAppUserModelId}); if($ids.Count -gt 1){ $ix=[array]::IndexOf($ids,$s.SourceAppUserModelId); $sel=$ids[($ix+1)%$ids.Count]; $key='';$last='' } }
    elseif($s){
     if($cmd -eq 'PP'){ $s.TryTogglePlayPauseAsync()|Out-Null }
     elseif($cmd -eq 'NX'){ $s.TrySkipNextAsync()|Out-Null }
     elseif($cmd -eq 'PV'){ $s.TrySkipPreviousAsync()|Out-Null }
    }
    $last=''
   }catch{ Err ("command: "+$_.Exception.Message) }
  }
  Start-Sleep -Milliseconds 100
 }
})PS";
    const std::wstring sc = script;
    const std::string b64 = B64(std::string(reinterpret_cast<const char*>(sc.data()), sc.size() * sizeof(wchar_t)));
    wchar_t sys[MAX_PATH]; GetSystemDirectoryW(sys, MAX_PATH);
    std::wstring cmd = L"\"" + std::wstring(sys) + L"\\WindowsPowerShell\\v1.0\\powershell.exe\" -NoProfile -NonInteractive -ExecutionPolicy Bypass -EncodedCommand " + std::wstring(b64.begin(), b64.end());
    SECURITY_ATTRIBUTES sa = {sizeof(sa), nullptr, TRUE};
    HANDLE rd = nullptr, wr = nullptr;
    if (!CreatePipe(&rd, &wr, &sa, 0)) return;
    SetHandleInformation(rd, HANDLE_FLAG_INHERIT, 0);
    HANDLE inR = nullptr, inW = nullptr;
    if (!CreatePipe(&inR, &inW, &sa, 0)) { CloseHandle(rd); CloseHandle(wr); return; }
    SetHandleInformation(inW, HANDLE_FLAG_INHERIT, 0);
    HANDLE nul = inR;
    STARTUPINFOW si = {sizeof(si)}; si.dwFlags = STARTF_USESTDHANDLES | STARTF_USESHOWWINDOW; si.wShowWindow = SW_HIDE;
    si.hStdOutput = wr; si.hStdError = wr; si.hStdInput = inR;
    PROCESS_INFORMATION pi = {};
    const BOOL ok = CreateProcessW(nullptr, &cmd[0], nullptr, nullptr, TRUE, CREATE_NO_WINDOW | BELOW_NORMAL_PRIORITY_CLASS, nullptr, nullptr, &si, &pi);
    CloseHandle(wr);
    CloseHandle(nul);
    if (!ok) { CloseHandle(rd); CloseHandle(inW); return; }
    CloseHandle(pi.hThread);
    g_mediaProc = pi.hProcess; g_mediaIn = inW;
    InterlockedIncrement(&g_mediaThreads);
    HANDLE th = CreateThread(nullptr, 0, MediaReader, rd, 0, nullptr);
    if (th) CloseHandle(th); else { CloseHandle(rd); InterlockedDecrement(&g_mediaThreads); MediaStop(); }
}
static void MediaSend(const char* c) {
    if (!g_mediaIn) return;
    char b[16]; const int n = wsprintfA(b, "%s\n", c); DWORD w = 0; WriteFile(g_mediaIn, b, n, &w, nullptr);
}
static void MediaLoadCover(const std::wstring& cov);
static void MediaApply(const std::wstring& line) {
    if (!line.empty() && line[0] == L'E') { Wh_Log(L"[MacDock] media helper: %ls", line.c_str() + (line.size() > 2 ? 2 : 1)); return; }
    if (line.empty() || line[0] != L'M') { g_s.mediaOk = false; return; }
    std::vector<std::wstring> f; size_t st = 0;
    for (size_t i = 0; i <= line.size(); ++i) if (i == line.size() || line[i] == L'\t') { f.push_back(line.substr(st, i - st)); st = i + 1; }
    if (f.size() < 5) { g_s.mediaOk = false; return; }
    g_s.mediaFlags = f.size() > 6 ? _wtoi(f[6].c_str()) : 7;
    g_s.mediaPos = f.size() > 7 ? _wtoi(f[7].c_str()) : 0;
    g_s.mediaDur = f.size() > 8 ? _wtoi(f[8].c_str()) : 0;
    g_s.mediaCount = f.size() > 9 ? _wtoi(f[9].c_str()) : 1;
    lstrcpynW(g_s.mediaTitle, f[1].c_str(), 128); lstrcpynW(g_s.mediaArtist, f[2].c_str(), 96);
    g_s.mediaPlaying = f[3] == L"Playing";
    std::wstring app = f[4]; const size_t dot = app.rfind(L'.'); if (dot != std::wstring::npos && app.find(L"!") == std::wstring::npos) app.resize(dot);
    const size_t ex = app.rfind(L'.'); if (ex != std::wstring::npos && app.size() - ex <= 5) app = app.substr(0, ex);
    lstrcpynW(g_s.mediaApp, app.c_str(), 64);
    g_s.mediaOk = g_s.mediaTitle[0] != 0 || g_s.mediaArtist[0] != 0;
    const std::wstring cov = f.size() > 5 ? f[5] : L"";
    if (wcscmp(cov.c_str(), g_s.mediaCoverPath) != 0) {
        if (g_s.mediaCover) { DeleteObject(g_s.mediaCover); g_s.mediaCover = nullptr; }
        lstrcpynW(g_s.mediaCoverPath, cov.c_str(), MAX_PATH);
        if (!cov.empty()) MediaLoadCover(cov);
    }
}

// ---- brightness (internal panel IOCTL; guarded) ----
static HANDLE g_lcd = INVALID_HANDLE_VALUE;
#define MD_IOCTL_QUERY_BRIGHT CTL_CODE(FILE_DEVICE_VIDEO, 0x126, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define MD_IOCTL_SET_BRIGHT CTL_CODE(FILE_DEVICE_VIDEO, 0x127, METHOD_BUFFERED, FILE_ANY_ACCESS)
struct MDBright { UCHAR policy, ac, dc; };
static void SampleBrightness() {
    if (g_lcd == INVALID_HANDLE_VALUE) {
        static ULONGLONG retry = 0;
        if (GetTickCount64() < retry) return;
        retry = GetTickCount64() + 30000;
        g_lcd = CreateFileW(L"\\\\.\\LCD", GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
        if (g_lcd == INVALID_HANDLE_VALUE) { g_s.bright = -1; return; }
    }
    MDBright b = {}; DWORD ret = 0;
    if (DeviceIoControl(g_lcd, MD_IOCTL_QUERY_BRIGHT, nullptr, 0, &b, sizeof(b), &ret, nullptr)) g_s.bright = g_s.ac ? b.ac : b.dc;
    else { CloseHandle(g_lcd); g_lcd = INVALID_HANDLE_VALUE; g_s.bright = -1; }
}
static void SetBrightness(int pct) {
    if (g_lcd == INVALID_HANDLE_VALUE) return;
    MDBright b = {3, (UCHAR)pct, (UCHAR)pct}; DWORD ret = 0;
    if (DeviceIoControl(g_lcd, MD_IOCTL_SET_BRIGHT, &b, sizeof(b), nullptr, 0, &ret, nullptr)) g_s.bright = pct;
}

// ---- DND (the documented "Get notifications" master switch) ----
static const wchar_t* kToastKey = L"Software\\Microsoft\\Windows\\CurrentVersion\\PushNotifications";
static int g_darkMode = -1;   // 1 = apps use the dark theme, 0 = light, -1 unknown
static void ReadDarkMode() {
    DWORD v = 1, sz = sizeof(v);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize", L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &v, &sz) == ERROR_SUCCESS) g_darkMode = v ? 0 : 1; else g_darkMode = -1;
}
static void SetDarkMode(bool dark) {   // same two values the Settings app writes; reversible with one more click
    HKEY k;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize", 0, KEY_SET_VALUE, &k) != ERROR_SUCCESS) return;
    const DWORD v = dark ? 0 : 1;
    RegSetValueExW(k, L"AppsUseLightTheme", 0, REG_DWORD, reinterpret_cast<const BYTE*>(&v), sizeof(v));
    RegSetValueExW(k, L"SystemUsesLightTheme", 0, REG_DWORD, reinterpret_cast<const BYTE*>(&v), sizeof(v));
    RegCloseKey(k);
    DWORD_PTR res = 0; SendMessageTimeoutW(HWND_BROADCAST, WM_SETTINGCHANGE, 0, (LPARAM)L"ImmersiveColorSet", SMTO_ABORTIFHUNG, 200, &res);
    g_darkMode = dark ? 1 : 0;
}
static void SampleDnd() {
    DWORD v = 1;
    if (RegDword(HKEY_CURRENT_USER, kToastKey, L"ToastEnabled", v)) g_s.dnd = v == 0; else g_s.dnd = false;
}
static void SetDnd(bool on) {
    DWORD v = on ? 0 : 1;
    HKEY k;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, kToastKey, 0, nullptr, 0, KEY_SET_VALUE, nullptr, &k, nullptr) == ERROR_SUCCESS) {
        RegSetValueExW(k, L"ToastEnabled", 0, REG_DWORD, (const BYTE*)&v, sizeof(v));
        RegCloseKey(k);
    }
    g_s.dnd = on;
}

// ---- virtual desktops (registry, no private COM) ----
static void SampleDesktops() {
    HKEY k;
    g_s.deskCount = 1; g_s.deskCur = 1;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\VirtualDesktops", 0, KEY_READ, &k) != ERROR_SUCCESS) return;
    BYTE ids[16 * 64]; DWORD sz = sizeof(ids), type;
    BYTE cur[16]; DWORD csz = sizeof(cur);
    if (RegQueryValueExW(k, L"VirtualDesktopIDs", nullptr, &type, ids, &sz) == ERROR_SUCCESS && sz >= 16) {
        g_s.deskCount = std::max<int>(1, sz / 16);
        if (RegQueryValueExW(k, L"CurrentVirtualDesktop", nullptr, &type, cur, &csz) == ERROR_SUCCESS && csz == 16)
            for (int i = 0; i < g_s.deskCount; ++i) if (memcmp(ids + i * 16, cur, 16) == 0) g_s.deskCur = i + 1;
    }
    RegCloseKey(k);
}

// ---- PDH (ONE query for disk + GPU; exists only while somebody needs it) ----
static HMODULE g_pdhMod;
static PDH_HQUERY g_q; static PDH_HCOUNTER cR, cW, cB, cG, cGD, cGS;
static ULONGLONG g_pdhBuilt, g_pdhLastNeed;
static bool g_pdhGpuFail;
struct PdhApi {
    decltype(&PdhOpenQueryW) open; decltype(&PdhAddEnglishCounterW) add; decltype(&PdhCollectQueryData) collect;
    decltype(&PdhGetFormattedCounterValue) get; decltype(&PdhGetFormattedCounterArrayW) arr; decltype(&PdhCloseQuery) close;
} g_pdh;
static bool PdhLoad() {
    if (g_pdh.open) return true;
    g_pdhMod = LoadLibraryExW(L"pdh.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!g_pdhMod) return false;
    g_pdh.open = (decltype(g_pdh.open))GetProcAddress(g_pdhMod, "PdhOpenQueryW");
    g_pdh.add = (decltype(g_pdh.add))GetProcAddress(g_pdhMod, "PdhAddEnglishCounterW");
    g_pdh.collect = (decltype(g_pdh.collect))GetProcAddress(g_pdhMod, "PdhCollectQueryData");
    g_pdh.get = (decltype(g_pdh.get))GetProcAddress(g_pdhMod, "PdhGetFormattedCounterValue");
    g_pdh.arr = (decltype(g_pdh.arr))GetProcAddress(g_pdhMod, "PdhGetFormattedCounterArrayW");
    g_pdh.close = (decltype(g_pdh.close))GetProcAddress(g_pdhMod, "PdhCloseQuery");
    if (!g_pdh.open || !g_pdh.add || !g_pdh.collect || !g_pdh.get || !g_pdh.arr || !g_pdh.close) { g_pdh = PdhApi(); return false; }
    return true;
}
static void PdhStop() {
    if (g_q && g_pdh.close) g_pdh.close(g_q);
    g_q = nullptr; cR = cW = cB = cG = cGD = cGS = nullptr;
    g_s.dRead = g_s.dWrite = g_s.dBusy = -1; g_s.gpuOk = false;
}
static double PdhSum(PDH_HCOUNTER c, bool maxInstead = false) {
    if (!c) return -1;
    DWORD sz = 0, cnt = 0;
    PDH_STATUS st = g_pdh.arr(c, PDH_FMT_DOUBLE, &sz, &cnt, nullptr);
    if (st != (PDH_STATUS)0x800007D2L /*PDH_MORE_DATA*/ || !sz) return -1;
    std::vector<BYTE> buf(sz);
    if (g_pdh.arr(c, PDH_FMT_DOUBLE, &sz, &cnt, (PDH_FMT_COUNTERVALUE_ITEM_W*)buf.data()) != ERROR_SUCCESS) return -1;
    double acc = 0;
    auto* it = (PDH_FMT_COUNTERVALUE_ITEM_W*)buf.data();
    for (DWORD i = 0; i < cnt; ++i) acc = maxInstead ? std::max(acc, it[i].FmtValue.doubleValue) : acc + it[i].FmtValue.doubleValue;
    return acc;
}
static void SamplePdh(bool needDisk, bool needGpu) {
    const ULONGLONG now = GetTickCount64();
    if (!needDisk && !needGpu) { if (g_q && now - g_pdhLastNeed > 10000) PdhStop(); return; }  // released after 10 s idle
    g_pdhLastNeed = now;
    if (g_q && now - g_pdhBuilt > 60000) PdhStop();  // wildcard instances change: rebuild once a minute
    if (!g_q) {
        if (!PdhLoad() || g_pdh.open(nullptr, 0, &g_q) != ERROR_SUCCESS) { g_q = nullptr; return; }
        g_pdhBuilt = now;
        g_pdh.add(g_q, L"\\PhysicalDisk(_Total)\\Disk Read Bytes/sec", 0, &cR);
        g_pdh.add(g_q, L"\\PhysicalDisk(_Total)\\Disk Write Bytes/sec", 0, &cW);
        g_pdh.add(g_q, L"\\PhysicalDisk(_Total)\\% Disk Time", 0, &cB);
        if (!g_pdhGpuFail) {
            if (g_pdh.add(g_q, L"\\GPU Engine(*engtype_3D)\\Utilization Percentage", 0, &cG) != ERROR_SUCCESS) { cG = nullptr; g_pdhGpuFail = true; }
            g_pdh.add(g_q, L"\\GPU Adapter Memory(*)\\Dedicated Usage", 0, &cGD);
            g_pdh.add(g_q, L"\\GPU Adapter Memory(*)\\Shared Usage", 0, &cGS);
        }
        g_pdh.collect(g_q);
        return;
    }
    if (g_pdh.collect(g_q) != ERROR_SUCCESS) return;
    PDH_FMT_COUNTERVALUE v; DWORD t;
    if (cR && g_pdh.get(cR, PDH_FMT_DOUBLE, &t, &v) == ERROR_SUCCESS) g_s.dRead = v.doubleValue;
    if (cW && g_pdh.get(cW, PDH_FMT_DOUBLE, &t, &v) == ERROR_SUCCESS) g_s.dWrite = v.doubleValue;
    if (cB && g_pdh.get(cB, PDH_FMT_DOUBLE, &t, &v) == ERROR_SUCCESS) g_s.dBusy = std::min(100.0, v.doubleValue);
    if (cG) {
        const double g = PdhSum(cG);
        if (g >= 0) { g_s.gpuOk = true; g_s.gpu = std::min(100.0, g); }
        const double d = PdhSum(cGD), s = PdhSum(cGS);
        if (d >= 0) g_s.gpuDed = d;
        if (s >= 0) g_s.gpuShared = s;
    }
}

// ---- top processes (only while the CPU popover is open) ----
struct PrevProc { ULONGLONG cpu; };
static std::map<DWORD, PrevProc> g_prevProc;
static ULONGLONG g_prevProcTick;
static void SampleProcesses() {
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return;
    PROCESSENTRY32W pe = {sizeof(pe)};
    SYSTEM_INFO si; GetSystemInfo(&si);
    const ULONGLONG now = GetTickCount64();
    const double wall = double(now - g_prevProcTick) * 10000.0 * std::max<DWORD>(1, si.dwNumberOfProcessors);  // 100-ns units
    std::map<DWORD, PrevProc> cur;
    std::vector<ProcInfo> all;
    if (Process32FirstW(snap, &pe)) do {
        if (!pe.th32ProcessID) continue;
        HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pe.th32ProcessID);
        if (!h) continue;
        FILETIME c, e, k, u;
        if (GetProcessTimes(h, &c, &e, &k, &u)) {
            const ULONGLONG t = U64(k) + U64(u);
            cur[pe.th32ProcessID] = {t};
            auto p = g_prevProc.find(pe.th32ProcessID);
            if (p != g_prevProc.end() && g_prevProcTick && wall > 0 && t >= p->second.cpu)
                all.push_back({pe.szExeFile, 100.0 * double(t - p->second.cpu) / wall, pe.th32ProcessID});
        }
        CloseHandle(h);
    } while (Process32NextW(snap, &pe) && cur.size() < 1024);
    CloseHandle(snap);
    g_prevProc.swap(cur); g_prevProcTick = now;
    std::sort(all.begin(), all.end(), [](const ProcInfo& a, const ProcInfo& b) { return a.cpu > b.cpu; });
    if (all.size() > 5) all.resize(5);
    g_s.top = all;
}
static void SampleDrives() {
    g_s.drives.clear();
    DWORD m = GetLogicalDrives();
    for (int i = 0; i < 26 && g_s.drives.size() < 8; ++i) {
        if (!(m & (1u << i))) continue;
        DriveInfo d = {}; d.root[0] = L'A' + i; d.root[1] = L':'; d.root[2] = L'\\';
        if (GetDriveTypeW(d.root) != DRIVE_FIXED) continue;
        ULARGE_INTEGER fa, tot, fr;
        if (GetDiskFreeSpaceExW(d.root, &fa, &tot, &fr)) { d.total = double(tot.QuadPart); d.free = double(fr.QuadPart); g_s.drives.push_back(d); }
    }
}

// ======================================================================
// Formatting + drawing helpers
// ======================================================================
static void FmtBytes(double b, wchar_t* o, int n) {
    static const wchar_t* u[] = {L"B", L"KB", L"MB", L"GB", L"TB"};
    int i = 0;
    while (b >= 1024 && i < 4) { b /= 1024; ++i; }
    swprintf(o, n, i == 0 ? L"%.0f %ls" : b >= 100 ? L"%.0f %ls" : b >= 10 ? L"%.1f %ls" : L"%.2f %ls", b, u[i]);
}
static void FmtRate(double b, wchar_t* o, int n) { wchar_t t[32]; FmtBytes(b, t, 32); swprintf(o, n, L"%ls/s", t); }
static void FmtRateParts(double b, wchar_t* num, int nn, wchar_t* unit, int un) {
    static const wchar_t* u[] = {L"B/s", L"KB/s", L"MB/s", L"GB/s"};
    int i = 0;
    while (b >= 1024 && i < 3) { b /= 1024; ++i; }
    swprintf(num, nn, i == 0 || b >= 100 ? L"%.0f" : b >= 10 ? L"%.1f" : L"%.2f", b);
    lstrcpynW(unit, u[i], un);
}
static void FmtRateShort(double b, wchar_t* o, int n) {
    static const wchar_t* u[] = {L"B", L"K", L"M", L"G"};
    int i = 0;
    while (b >= 1024 && i < 3) { b /= 1024; ++i; }
    swprintf(o, n, b >= 10 || i == 0 ? L"%.0f%ls" : L"%.1f%ls", b, u[i]);
}


// ======================================================================
// Anti-aliased drawing through GDI+ (loaded dynamically; plain GDI is the fallback)
// ======================================================================
struct GxApi {
    HMODULE mod = nullptr; ULONG_PTR token = 0; bool ok = false;
    int(WINAPI* Startup)(ULONG_PTR*, const void*, void*);
    void(WINAPI* Shutdown)(ULONG_PTR);
    int(WINAPI* FromHDC)(HDC, void**); int(WINAPI* DelG)(void*);
    int(WINAPI* Smooth)(void*, int); int(WINAPI* PixOff)(void*, int);
    int(WINAPI* Brush)(DWORD, void**); int(WINAPI* DelBrush)(void*);
    int(WINAPI* Pen)(DWORD, float, int, void**); int(WINAPI* DelPen)(void*);
    int(WINAPI* PenJoin)(void*, int); int(WINAPI* StartCap)(void*, int); int(WINAPI* EndCap)(void*, int);
    int(WINAPI* DrawArc)(void*, void*, int, int, int, int, float, float); int(WINAPI* DrawLine)(void*, void*, int, int, int, int);
    int(WINAPI* BmpFromFile)(const WCHAR*, void**); int(WINAPI* BmpToHBitmap)(void*, HBITMAP*, DWORD); int(WINAPI* DelImage)(void*);
    int(WINAPI* NewPath)(int, void**); int(WINAPI* DelPath)(void*);
    int(WINAPI* Arc)(void*, int, int, int, int, float, float); int(WINAPI* Close)(void*);
    int(WINAPI* FillPath)(void*, void*, void*); int(WINAPI* DrawPath)(void*, void*, void*);
    int(WINAPI* Curve)(void*, void*, const POINT*, int); int(WINAPI* Lines)(void*, void*, const POINT*, int);
    int(WINAPI* Poly)(void*, void*, const POINT*, int, int);
    int(WINAPI* ImgW)(void*, UINT*); int(WINAPI* ImgH)(void*, UINT*);
    int(WINAPI* Lock)(void*, const void*, UINT, int, void*); int(WINAPI* Unlock)(void*, void*);
    int(WINAPI* LinesF)(void*, void*, const void*, int); int(WINAPI* PolyDrawF)(void*, void*, const void*, int); int(WINAPI* PolyFillF)(void*, void*, const void*, int, int);
} gxa;
struct GxRectI { INT x, y, w, h; };
struct GxBitmapData { UINT w, h; INT stride; INT fmt; void* scan0; UINT_PTR reserved; };
static void MediaLoadCover(const std::wstring& cov) {
    if (!gxa.ok) return;
    void* bmp = nullptr;
    const int st = gxa.BmpFromFile(cov.c_str(), &bmp);
    if (st == 0 && bmp) { HBITMAP hb = nullptr; const int st2 = gxa.BmpToHBitmap(bmp, &hb, 0xFF202020); if (st2 == 0) g_s.mediaCover = hb; Wh_Log(L"[MacDock] cover loaded=%d (gdi+ %d)", hb != nullptr, st2); gxa.DelImage(bmp); }
    else Wh_Log(L"[MacDock] cover decode failed (gdi+ status %d)", st);
    DeleteFileW(cov.c_str());
}
static void* g_gx; static HDC g_gxdc;
struct GxStartupInput { UINT32 ver; void* cb; BOOL noThread; BOOL noCodecs; };
static void GxInit() {
    gxa.mod = GetModuleHandleW(L"gdiplus.dll");
    if (!gxa.mod) gxa.mod = LoadLibraryExW(L"gdiplus.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!gxa.mod) return;
#define GXF(m, n) gxa.m = reinterpret_cast<decltype(gxa.m)>(GetProcAddress(gxa.mod, n)); if (!gxa.m) return;
    GXF(Startup, "GdiplusStartup") GXF(Shutdown, "GdiplusShutdown") GXF(FromHDC, "GdipCreateFromHDC") GXF(DelG, "GdipDeleteGraphics")
    GXF(Smooth, "GdipSetSmoothingMode") GXF(PixOff, "GdipSetPixelOffsetMode") GXF(Brush, "GdipCreateSolidFill") GXF(DelBrush, "GdipDeleteBrush")
    GXF(Pen, "GdipCreatePen1") GXF(DelPen, "GdipDeletePen") GXF(PenJoin, "GdipSetPenLineJoin") GXF(BmpFromFile, "GdipCreateBitmapFromFile") GXF(BmpToHBitmap, "GdipCreateHBITMAPFromBitmap") GXF(DelImage, "GdipDisposeImage") GXF(StartCap, "GdipSetPenStartCap") GXF(EndCap, "GdipSetPenEndCap") GXF(DrawArc, "GdipDrawArcI") GXF(DrawLine, "GdipDrawLineI")
    GXF(NewPath, "GdipCreatePath") GXF(DelPath, "GdipDeletePath") GXF(Arc, "GdipAddPathArcI") GXF(Close, "GdipClosePathFigure")
    GXF(FillPath, "GdipFillPath") GXF(DrawPath, "GdipDrawPath") GXF(Curve, "GdipDrawCurveI") GXF(Lines, "GdipDrawLinesI") GXF(Poly, "GdipFillPolygonI") GXF(ImgW, "GdipGetImageWidth") GXF(ImgH, "GdipGetImageHeight") GXF(Lock, "GdipBitmapLockBits") GXF(Unlock, "GdipBitmapUnlockBits") GXF(LinesF, "GdipDrawLines") GXF(PolyDrawF, "GdipDrawPolygon") GXF(PolyFillF, "GdipFillPolygon")
#undef GXF
    GxStartupInput in = {1, nullptr, FALSE, FALSE};
    gxa.ok = gxa.Startup(&gxa.token, &in, nullptr) == 0;
}
static void GxExit() { if (gxa.ok) { gxa.Shutdown(gxa.token); gxa.ok = false; } }

// ==LUCIDE_BEGIN==
// ---------------------------------------------------------------------------------------------------------------
// Lucide icons (https://lucide.dev) - ISC License, Copyright (c) for portions of Lucide are held by Cole Bemis 2013-2022
// as part of Feather (MIT); all other copyright (c) for Lucide are held by Lucide Contributors 2022.
// Path data below is the 24x24 stroke geometry of the Lucide icons. Pure C++ (no Win32): SVG path parser + flattener.
// ---------------------------------------------------------------------------------------------------------------
enum LuId : int {
    LU_CHEV_R = 1,
    LU_CHEV_L = 2,
    LU_CHEV_U = 3,
    LU_CHEV_D = 4,
    LU_ARR_L = 5,
    LU_ARR_R = 6,
    LU_EXT = 7,
    LU_WIFI = 8,
    LU_WIFI_OFF = 9,
    LU_BT = 10,
    LU_BT_OFF = 11,
    LU_SPK = 12,
    LU_SPK_X = 13,
    LU_SPK_LOW = 14,
    LU_GEAR = 15,
    LU_INFO = 16,
    LU_CPU = 17,
    LU_RAM = 18,
    LU_GPU = 19,
    LU_DISK = 20,
    LU_NET = 21,
    LU_PLAY = 22,
    LU_PAUSE = 23,
    LU_NEXT = 24,
    LU_PREV = 25,
    LU_SUN = 26,
    LU_BELL = 27,
    LU_BELL_OFF = 28,
    LU_MOON = 29,
    LU_LOCK = 30,
    LU_SIGNOUT = 31,
    LU_RESTART = 32,
    LU_POWER = 33,
    LU_ZAP = 34,
    LU_CAMERA = 35,
    LU_ACTIVITY = 36,
    LU_DESKTOPS = 37,
    LU_CLIPBOARD = 38,
    LU_SLIDERS = 39,
    LU_CHECK = 40,
    LU_HEADPHONES = 41,
    LU_X = 42,
    LU_REFRESH = 43,
    LU_MENU = 44,
    LU_FOLDER = 45,
    LU_DOWNLOAD = 46,
    LU_DATABASE = 47,
    LU_TRASH = 48,
    LU_NETWORK = 49,
    LU_GLOBE = 50,
    LU_MONITOR = 51,
    LU_MUSIC = 52,
    LU_BATTERY = 53,
    LU_PLUG = 54,
    LU_CALENDAR = 55,
    LU_SHIELD = 56,
    LU_IMAGE = 57,
    LU_SHUFFLE = 58,
    LU_DOT = 59,
    LU_HISTORY = 60,
    LU_COUNT_
};
static const char* const kLuPaths[LU_COUNT_][16] = {
    {nullptr},
    {"m9 18 6-6-6-6", nullptr},
    {"m15 18-6-6 6-6", nullptr},
    {"m18 15-6-6-6 6", nullptr},
    {"m6 9 6 6 6-6", nullptr},
    {"m12 19-7-7 7-7", "M19 12H5", nullptr},
    {"M5 12h14", "m12 5 7 7-7 7", nullptr},
    {"M15 3h6v6", "M10 14 21 3", "M18 13v6a2 2 0 0 1-2 2H5a2 2 0 0 1-2-2V8a2 2 0 0 1 2-2h6", nullptr},
    {"M12 20h.01", "M2 8.82a15 15 0 0 1 20 0", "M5 12.859a10 10 0 0 1 14 0", "M8.5 16.429a5 5 0 0 1 7 0", nullptr},
    {"M12 20h.01", "M8.5 16.429a5 5 0 0 1 7 0", "M5 12.859a10 10 0 0 1 5.17-2.69", "M19 12.859a10 10 0 0 0-2.007-1.523", "M2 8.82a15 15 0 0 1 4.177-2.643", "M22 8.82a15 15 0 0 0-11.288-3.764", "m2 2 20 20", nullptr},
    {"m7 7 10 10-5 5V2l5 5L7 17", nullptr},
    {"m17 17-5 5V12l-5 5", "m2 2 20 20", "M14.5 9.5 17 7l-5-5v4.5", nullptr},
    {"M11 4.702a.705.705 0 0 0-1.203-.498L6.413 7.587A1.4 1.4 0 0 1 5.416 8H3a1 1 0 0 0-1 1v6a1 1 0 0 0 1 1h2.416a1.4 1.4 0 0 1 .997.413l3.383 3.384A.705.705 0 0 0 11 19.298z", "M16 9a5 5 0 0 1 0 6", "M19.364 18.364a9 9 0 0 0 0-12.728", nullptr},
    {"M11 4.702a.705.705 0 0 0-1.203-.498L6.413 7.587A1.4 1.4 0 0 1 5.416 8H3a1 1 0 0 0-1 1v6a1 1 0 0 0 1 1h2.416a1.4 1.4 0 0 1 .997.413l3.383 3.384A.705.705 0 0 0 11 19.298z", "m22 9-6 6", "m16 9 6 6", nullptr},
    {"M11 4.702a.705.705 0 0 0-1.203-.498L6.413 7.587A1.4 1.4 0 0 1 5.416 8H3a1 1 0 0 0-1 1v6a1 1 0 0 0 1 1h2.416a1.4 1.4 0 0 1 .997.413l3.383 3.384A.705.705 0 0 0 11 19.298z", "M16 9a5 5 0 0 1 0 6", nullptr},
    {"M9.671 4.136a2.34 2.34 0 0 1 4.659 0 2.34 2.34 0 0 0 3.319 1.915 2.34 2.34 0 0 1 2.33 4.033 2.34 2.34 0 0 0 0 3.831 2.34 2.34 0 0 1-2.33 4.033 2.34 2.34 0 0 0-3.319 1.915 2.34 2.34 0 0 1-4.659 0 2.34 2.34 0 0 0-3.32-1.915 2.34 2.34 0 0 1-2.33-4.033 2.34 2.34 0 0 0 0-3.831A2.34 2.34 0 0 1 6.35 6.051a2.34 2.34 0 0 0 3.319-1.915", "M9 12a3 3 0 1 0 6 0a3 3 0 1 0 -6 0", nullptr},
    {"M2 12a10 10 0 1 0 20 0a10 10 0 1 0 -20 0", "M12 16v-4", "M12 8h.01", nullptr},
    {"M12 20v2", "M12 2v2", "M17 20v2", "M17 2v2", "M2 12h2", "M2 17h2", "M2 7h2", "M20 12h2", "M20 17h2", "M20 7h2", "M7 20v2", "M7 2v2", "M6 4h12a2 2 0 0 1 2 2v12a2 2 0 0 1 -2 2h-12a2 2 0 0 1 -2 -2v-12a2 2 0 0 1 2 -2z", "M9 8h6a1 1 0 0 1 1 1v6a1 1 0 0 1 -1 1h-6a1 1 0 0 1 -1 -1v-6a1 1 0 0 1 1 -1z", nullptr},
    {"M6 19v-3", "M10 19v-3", "M14 19v-3", "M18 19v-3", "M8 11V9", "M16 11V9", "M12 11V9", "M2 15h20", "M2 7a2 2 0 0 1 2-2h16a2 2 0 0 1 2 2v1.1a2 2 0 0 0 0 3.837V17a2 2 0 0 1-2 2H4a2 2 0 0 1-2-2v-5.1a2 2 0 0 0 0-3.837Z", nullptr},
    {"M2 21V3", "M2 5h18a2 2 0 0 1 2 2v10a2 2 0 0 1-2 2H2.26", "M7 17v3a1 1 0 0 0 1 1h5a1 1 0 0 0 1-1v-3", "M14 11a2 2 0 1 0 4 0a2 2 0 1 0 -4 0", "M6 11a2 2 0 1 0 4 0a2 2 0 1 0 -4 0", nullptr},
    {"M10 16h.01", "M2.212 11.577a2 2 0 0 0-.212.896V18a2 2 0 0 0 2 2h16a2 2 0 0 0 2-2v-5.527a2 2 0 0 0-.212-.896L18.55 5.11A2 2 0 0 0 16.76 4H7.24a2 2 0 0 0-1.79 1.11z", "M21.946 12.013H2.054", "M6 16h.01", nullptr},
    {"m3 16 4 4 4-4", "M7 20V4", "m21 8-4-4-4 4", "M17 4v16", nullptr},
    {"M5 5a2 2 0 0 1 3.008-1.728l11.997 6.998a2 2 0 0 1 .003 3.458l-12 7A2 2 0 0 1 5 19z", nullptr},
    {"M15 3h3a1 1 0 0 1 1 1v16a1 1 0 0 1 -1 1h-3a1 1 0 0 1 -1 -1v-16a1 1 0 0 1 1 -1z", "M6 3h3a1 1 0 0 1 1 1v16a1 1 0 0 1 -1 1h-3a1 1 0 0 1 -1 -1v-16a1 1 0 0 1 1 -1z", nullptr},
    {"M5 4L15 12L5 20z", "M19 5L19 19", nullptr},
    {"M19 20L9 12L19 4z", "M5 19L5 5", nullptr},
    {"M8 12a4 4 0 1 0 8 0a4 4 0 1 0 -8 0", "M12 2v2", "M12 20v2", "m4.93 4.93 1.41 1.41", "m17.66 17.66 1.41 1.41", "M2 12h2", "M20 12h2", "m6.34 17.66-1.41 1.41", "m19.07 4.93-1.41 1.41", nullptr},
    {"M10.268 21a2 2 0 0 0 3.464 0", "M3.262 15.326A1 1 0 0 0 4 17h16a1 1 0 0 0 .74-1.673C19.41 13.956 18 12.499 18 8A6 6 0 0 0 6 8c0 4.499-1.411 5.956-2.738 7.326", nullptr},
    {"M10.268 21a2 2 0 0 0 3.464 0", "M17 17H4a1 1 0 0 1-.74-1.673C4.59 13.956 6 12.499 6 8a6 6 0 0 1 .258-1.742", "m2 2 20 20", "M8.668 3.01A6 6 0 0 1 18 8c0 2.687.77 4.653 1.707 6.05", nullptr},
    {"M20.985 12.486a9 9 0 1 1-9.473-9.472c.405-.022.617.46.402.803a6 6 0 0 0 8.268 8.268c.344-.215.825-.004.803.401", nullptr},
    {"M5 11h14a2 2 0 0 1 2 2v7a2 2 0 0 1 -2 2h-14a2 2 0 0 1 -2 -2v-7a2 2 0 0 1 2 -2z", "M7 11V7a5 5 0 0 1 10 0v4", nullptr},
    {"m16 17 5-5-5-5", "M21 12H9", "M9 21H5a2 2 0 0 1-2-2V5a2 2 0 0 1 2-2h4", nullptr},
    {"M21 12a9 9 0 1 1-9-9c2.52 0 4.93 1 6.74 2.74L21 8", "M21 3v5h-5", nullptr},
    {"M12 2v10", "M18.4 6.6a9 9 0 1 1-12.77.04", nullptr},
    {"M4 14a1 1 0 0 1-.78-1.63l9.9-10.2a.5.5 0 0 1 .86.46l-1.92 6.02A1 1 0 0 0 13 10h7a1 1 0 0 1 .78 1.63l-9.9 10.2a.5.5 0 0 1-.86-.46l1.92-6.02A1 1 0 0 0 11 14z", nullptr},
    {"M13.997 4a2 2 0 0 1 1.76 1.05l.486.9A2 2 0 0 0 18.003 7H20a2 2 0 0 1 2 2v9a2 2 0 0 1-2 2H4a2 2 0 0 1-2-2V9a2 2 0 0 1 2-2h1.997a2 2 0 0 0 1.759-1.048l.489-.904A2 2 0 0 1 10.004 4z", "M9 13a3 3 0 1 0 6 0a3 3 0 1 0 -6 0", nullptr},
    {"M22 12h-2.48a2 2 0 0 0-1.93 1.46l-2.35 8.36a.25.25 0 0 1-.48 0L9.24 2.18a.25.25 0 0 0-.48 0l-2.35 8.36A2 2 0 0 1 4.49 12H2", nullptr},
    {"M5 3h14a2 2 0 0 1 2 2v14a2 2 0 0 1 -2 2h-14a2 2 0 0 1 -2 -2v-14a2 2 0 0 1 2 -2z", "M3 9h18", "M9 21V9", nullptr},
    {"M9 2h6a1 1 0 0 1 1 1v2a1 1 0 0 1 -1 1h-6a1 1 0 0 1 -1 -1v-2a1 1 0 0 1 1 -1z", "M16 4h2a2 2 0 0 1 2 2v14a2 2 0 0 1-2 2H6a2 2 0 0 1-2-2V6a2 2 0 0 1 2-2h2", nullptr},
    {"M10 5H3", "M12 19H3", "M14 3v4", "M16 17v4", "M21 12h-9", "M21 19h-5", "M21 5h-7", "M8 10v4", "M8 12H3", nullptr},
    {"M20 6 9 17l-5-5", nullptr},
    {"M3 14h3a2 2 0 0 1 2 2v3a2 2 0 0 1-2 2H5a2 2 0 0 1-2-2v-7a9 9 0 0 1 18 0v7a2 2 0 0 1-2 2h-1a2 2 0 0 1-2-2v-3a2 2 0 0 1 2-2h3", nullptr},
    {"M18 6 6 18", "m6 6 12 12", nullptr},
    {"M3 12a9 9 0 0 1 9-9 9.75 9.75 0 0 1 6.74 2.74L21 8", "M21 3v5h-5", "M21 12a9 9 0 0 1-9 9 9.75 9.75 0 0 1-6.74-2.74L3 16", "M8 16H3v5", nullptr},
    {"M4 12h16", "M4 18h16", "M4 6h16", nullptr},
    {"m6 14 1.5-2.9A2 2 0 0 1 9.24 10H20a2 2 0 0 1 1.94 2.5l-1.54 6a2 2 0 0 1-1.95 1.5H4a2 2 0 0 1-2-2V5a2 2 0 0 1 2-2h3.9a2 2 0 0 1 1.69.9l.81 1.2a2 2 0 0 0 1.67.9H18a2 2 0 0 1 2 2v2", nullptr},
    {"M12 15V3", "M21 15v4a2 2 0 0 1-2 2H5a2 2 0 0 1-2-2v-4", "m7 10 5 5 5-5", nullptr},
    {"M3 5a9 3 0 1 0 18 0a9 3 0 1 0-18 0", "M3 5V19A9 3 0 0 0 21 19V5", "M3 12A9 3 0 0 0 21 12", nullptr},
    {"M10 11v6", "M14 11v6", "M19 6v14a2 2 0 0 1-2 2H7a2 2 0 0 1-2-2V6", "M3 6h18", "M8 6V4a2 2 0 0 1 2-2h4a2 2 0 0 1 2 2v2", nullptr},
    {"M17 16h4a1 1 0 0 1 1 1v4a1 1 0 0 1 -1 1h-4a1 1 0 0 1 -1 -1v-4a1 1 0 0 1 1 -1z", "M3 16h4a1 1 0 0 1 1 1v4a1 1 0 0 1 -1 1h-4a1 1 0 0 1 -1 -1v-4a1 1 0 0 1 1 -1z", "M10 2h4a1 1 0 0 1 1 1v4a1 1 0 0 1 -1 1h-4a1 1 0 0 1 -1 -1v-4a1 1 0 0 1 1 -1z", "M5 16v-3a1 1 0 0 1 1-1h12a1 1 0 0 1 1 1v3", "M12 12V8", nullptr},
    {"M2 12a10 10 0 1 0 20 0a10 10 0 1 0 -20 0", "M12 2a14.5 14.5 0 0 0 0 20 14.5 14.5 0 0 0 0-20", "M2 12h20", nullptr},
    {"M4 3h16a2 2 0 0 1 2 2v10a2 2 0 0 1 -2 2h-16a2 2 0 0 1 -2 -2v-10a2 2 0 0 1 2 -2z", "M8 21h8", "M12 17v4", nullptr},
    {"M9 18V5l12-2v13", "M3 18a3 3 0 1 0 6 0a3 3 0 1 0 -6 0", "M15 16a3 3 0 1 0 6 0a3 3 0 1 0 -6 0", nullptr},
    {"M10 10v4", "M14 10v4", "M22 14v-4", "M6 10v4", "M4 6h12a2 2 0 0 1 2 2v8a2 2 0 0 1 -2 2h-12a2 2 0 0 1 -2 -2v-8a2 2 0 0 1 2 -2z", nullptr},
    {"M12 22v-5", "M9 8V2", "M15 8V2", "M18 8v5a4 4 0 0 1-4 4h-4a4 4 0 0 1-4-4V8z", nullptr},
    {"M8 2v4", "M16 2v4", "M5 4h14a2 2 0 0 1 2 2v14a2 2 0 0 1 -2 2h-14a2 2 0 0 1 -2 -2v-14a2 2 0 0 1 2 -2z", "M3 10h18", nullptr},
    {"M20 13c0 5-3.5 7.5-7.66 8.95a1 1 0 0 1-.67-.01C7.5 20.5 4 18 4 13V6a1 1 0 0 1 1-1c2 0 4.5-1.2 6.24-2.72a1.17 1.17 0 0 1 1.52 0C14.51 3.81 17 5 19 5a1 1 0 0 1 1 1z", nullptr},
    {"M5 3h14a2 2 0 0 1 2 2v14a2 2 0 0 1 -2 2h-14a2 2 0 0 1 -2 -2v-14a2 2 0 0 1 2 -2z", "M7 9a2 2 0 1 0 4 0a2 2 0 1 0 -4 0", "m21 15-3.086-3.086a2 2 0 0 0-2.828 0L6 21", nullptr},
    {"m18 14 4 4-4 4", "m18 2 4 4-4 4", "M2 18h1.973a4 4 0 0 0 3.3-1.7l5.454-7.6a4 4 0 0 1 3.3-1.7H22", "M2 6h1.972a4 4 0 0 1 3.6 2.2", "M22 18h-6.041a4 4 0 0 1-3.3-1.8l-.359-.45", nullptr},
    {"M9 12a3 3 0 1 0 6 0a3 3 0 1 0 -6 0", nullptr},
    {"M3 12a9 9 0 1 0 9-9 9.75 9.75 0 0 0-6.74 2.74L3 8", "M3 3v5h5", "M12 7v5l4 2", nullptr},
};
static bool LuFilled(int id) { return id == 22 || id == 23 || id == 24 || id == 25 || id == 59; }
namespace lu {
struct Poly { std::vector<float> xy; bool closed = false; };   // flat x,y pairs in the 24x24 icon grid
struct Icon { std::vector<Poly> polys; bool ready = false; };
static bool IsNum(char c) { return (c >= '0' && c <= '9') || c == '.' || c == '-' || c == '+'; }
struct Rd {
    const char* s;
    void Ws() { while (*s == ' ' || *s == ',' || *s == '\t' || *s == '\n') ++s; }
    bool Num(float& v) {
        Ws();
        if (!IsNum(*s)) return false;
        char* e = nullptr; v = (float)std::strtod(s, &e);
        if (e == s) return false;
        s = e; return true;
    }
    bool Flag(int& v) { Ws(); if (*s == '0' || *s == '1') { v = *s - '0'; ++s; return true; } return false; }
};
static void Cubic(Poly& p, float x0, float y0, float x1, float y1, float x2, float y2, float x3, float y3) {
    const int n = 14;
    for (int i = 1; i <= n; ++i) {
        const float t = (float)i / n, u = 1 - t;
        p.xy.push_back(u * u * u * x0 + 3 * u * u * t * x1 + 3 * u * t * t * x2 + t * t * t * x3);
        p.xy.push_back(u * u * u * y0 + 3 * u * u * t * y1 + 3 * u * t * t * y2 + t * t * t * y3);
    }
}
// SVG elliptical arc (endpoint form -> centre form, SVG 1.1 appendix F.6.5), flattened.
static void Arc(Poly& p, float x1, float y1, float rx, float ry, float rotDeg, int large, int sweep, float x2, float y2) {
    if ((x1 == x2 && y1 == y2)) return;
    rx = std::fabs(rx); ry = std::fabs(ry);
    if (rx == 0 || ry == 0) { p.xy.push_back(x2); p.xy.push_back(y2); return; }
    const float phi = rotDeg * 3.14159265f / 180.f, cp = std::cos(phi), sp = std::sin(phi);
    const float dx = (x1 - x2) / 2, dy = (y1 - y2) / 2;
    const float x1p = cp * dx + sp * dy, y1p = -sp * dx + cp * dy;
    const float lam = (x1p * x1p) / (rx * rx) + (y1p * y1p) / (ry * ry);
    if (lam > 1) { const float s = std::sqrt(lam); rx *= s; ry *= s; }
    const float num = rx * rx * ry * ry - rx * rx * y1p * y1p - ry * ry * x1p * x1p;
    const float den = rx * rx * y1p * y1p + ry * ry * x1p * x1p;
    float co = den == 0 ? 0 : std::sqrt(std::max(0.f, num / den));
    if (large == sweep) co = -co;
    const float cxp = co * rx * y1p / ry, cyp = -co * ry * x1p / rx;
    const float cx = cp * cxp - sp * cyp + (x1 + x2) / 2, cy = sp * cxp + cp * cyp + (y1 + y2) / 2;
    auto ang = [](float ux, float uy, float vx, float vy) {
        float a = std::atan2(ux * vy - uy * vx, ux * vx + uy * vy); return a; };
    const float th1 = ang(1, 0, (x1p - cxp) / rx, (y1p - cyp) / ry);
    float dth = ang((x1p - cxp) / rx, (y1p - cyp) / ry, (-x1p - cxp) / rx, (-y1p - cyp) / ry);
    if (!sweep && dth > 0) dth -= 6.28318531f; else if (sweep && dth < 0) dth += 6.28318531f;
    const int n = std::max(3, (int)std::ceil(std::fabs(dth) / 0.2f));
    for (int i = 1; i <= n; ++i) {
        const float t = th1 + dth * i / n, ex = rx * std::cos(t), ey = ry * std::sin(t);
        p.xy.push_back(cp * ex - sp * ey + cx); p.xy.push_back(sp * ex + cp * ey + cy);
    }
}
static void Parse(const char* d, std::vector<Poly>& out) {
    Rd r{d}; Poly cur; float x = 0, y = 0, sx = 0, sy = 0, lcx = 0, lcy = 0; char cmd = 0, prev = 0;
    auto flush = [&]() { if (cur.xy.size() >= 2) out.push_back(cur); cur = Poly(); };
    for (;;) {
        r.Ws();
        if (!*r.s) break;
        if ((*r.s >= 'A' && *r.s <= 'Z') || (*r.s >= 'a' && *r.s <= 'z')) { cmd = *r.s++; }
        else if (cmd == 'M') cmd = 'L'; else if (cmd == 'm') cmd = 'l';
        const bool rel = cmd >= 'a';
        const char C = (char)(rel ? cmd - 32 : cmd);
        float a[7];
        if (C == 'Z') { cur.closed = true; x = sx; y = sy; flush(); prev = C; continue; }
        auto nums = [&](int n) { for (int i = 0; i < n; ++i) if (!r.Num(a[i])) return false; return true; };
        if (C == 'M') {
            if (!nums(2)) break;
            flush();
            x = a[0] + (rel ? x : 0); y = a[1] + (rel ? y : 0); sx = x; sy = y; cur.xy = {x, y};
        } else if (C == 'L') { if (!nums(2)) break; if (cur.xy.empty()) cur.xy = {x, y}; x = a[0] + (rel ? x : 0); y = a[1] + (rel ? y : 0); cur.xy.push_back(x); cur.xy.push_back(y); }
        else if (C == 'H') { if (!nums(1)) break; if (cur.xy.empty()) cur.xy = {x, y}; x = a[0] + (rel ? x : 0); cur.xy.push_back(x); cur.xy.push_back(y); }
        else if (C == 'V') { if (!nums(1)) break; if (cur.xy.empty()) cur.xy = {x, y}; y = a[0] + (rel ? y : 0); cur.xy.push_back(x); cur.xy.push_back(y); }
        else if (C == 'C') {
            if (!nums(6)) break;
            if (cur.xy.empty()) cur.xy = {x, y};
            const float ox = rel ? x : 0, oy = rel ? y : 0;
            Cubic(cur, x, y, a[0] + ox, a[1] + oy, a[2] + ox, a[3] + oy, a[4] + ox, a[5] + oy);
            lcx = a[2] + ox; lcy = a[3] + oy; x = a[4] + ox; y = a[5] + oy;
        } else if (C == 'S') {
            if (!nums(4)) break;
            if (cur.xy.empty()) cur.xy = {x, y};
            const float ox = rel ? x : 0, oy = rel ? y : 0;
            const float c1x = (prev == 'C' || prev == 'S') ? 2 * x - lcx : x, c1y = (prev == 'C' || prev == 'S') ? 2 * y - lcy : y;
            Cubic(cur, x, y, c1x, c1y, a[0] + ox, a[1] + oy, a[2] + ox, a[3] + oy);
            lcx = a[0] + ox; lcy = a[1] + oy; x = a[2] + ox; y = a[3] + oy;
        } else if (C == 'A') {
            int lf = 0, sf = 0; float v[3];
            if (!r.Num(v[0]) || !r.Num(v[1]) || !r.Num(v[2]) || !r.Flag(lf) || !r.Flag(sf) || !r.Num(a[0]) || !r.Num(a[1])) break;
            if (cur.xy.empty()) cur.xy = {x, y};
            const float ex = a[0] + (rel ? x : 0), ey = a[1] + (rel ? y : 0);
            Arc(cur, x, y, v[0], v[1], v[2], lf, sf, ex, ey); x = ex; y = ey;
        } else break;
        prev = C;
    }
    flush();
}
static const std::vector<Icon>& All() {   // parsed once; function-local static init is thread-safe (the analytics window paints on its own thread)
    static const std::vector<Icon> v = [] {
        std::vector<Icon> r(LU_COUNT_);
        for (int id = 1; id < LU_COUNT_; ++id) { for (int i = 0; kLuPaths[id][i]; ++i) Parse(kLuPaths[id][i], r[id].polys); r[id].ready = true; }
        return r;
    }();
    return v;
}
static const Icon& Get(int id) {
    static const Icon none;
    if (id <= 0 || id >= LU_COUNT_) return none;
    return All()[id];
}

}  // namespace lu
// ==LUCIDE_END==

// ==IE_CORE_BEGIN==
// ---------------------------------------------------------------------------------------------------------------
// Icon Engine - pixel core (pure C++, no Win32): resampling, squircle tile, tint, shadow.
// Technique reference: https://github.com/GodrezJr2/MacDock (MIT, Copyright (c) 2026 Jayson Christopher Lim),
// src/tile.rs: superellipse |x|^5+|y|^5=1 tile, "is this icon already a tile?" test (square bounding box and >84%
// solid), dominant-hue tint, 76% glyph on a plate, soft shadow. Re-implemented here from scratch in C++ (no code copied).
// ---------------------------------------------------------------------------------------------------------------
namespace ie {
struct Img { int w = 0, h = 0; std::vector<uint32_t> p; };   // premultiplied 0xAARRGGBB
static inline int cA(uint32_t c) { return (int)(c >> 24); }
static inline int cR(uint32_t c) { return (int)((c >> 16) & 255); }
static inline int cG(uint32_t c) { return (int)((c >> 8) & 255); }
static inline int cB(uint32_t c) { return (int)(c & 255); }
static inline uint32_t Pk(int a, int r, int g, int b) { return ((uint32_t)a << 24) | ((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)b; }

// Normalise whatever the decoder gave us: no alpha channel -> opaque; straight alpha -> premultiplied.
static void Normalize(Img& im) {
    bool anyA = false, straight = false;
    for (uint32_t c : im.p) { const int a = cA(c); if (a) anyA = true; if (cR(c) > a || cG(c) > a || cB(c) > a) straight = true; }
    if (!anyA) { bool anyRgb = false; for (uint32_t c : im.p) if (c & 0xFFFFFF) { anyRgb = true; break; }   // colour but no alpha channel -> opaque; all zero -> really empty
        if (anyRgb) for (auto& c : im.p) c |= 0xFF000000u;
        return; }
    if (!straight) return;
    for (auto& c : im.p) { const int a = cA(c); c = Pk(a, cR(c) * a / 255, cG(c) * a / 255, cB(c) * a / 255); }
}
// Area-average resize (premultiplied, separable). Works for both down- and up-scaling.
static Img Resize(const Img& s, int dw, int dh) {
    Img o; if (s.w <= 0 || s.h <= 0 || dw <= 0 || dh <= 0) return o;
    o.w = dw; o.h = dh; o.p.assign((size_t)dw * dh, 0);
    std::vector<float> tmp((size_t)dw * s.h * 4, 0.f);
    const double sx = (double)s.w / dw, sy = (double)s.h / dh;
    for (int y = 0; y < s.h; ++y) for (int x = 0; x < dw; ++x) {
        const double a0 = x * sx, a1 = (x + 1) * sx; double acc[4] = {0, 0, 0, 0}, wsum = 0;
        for (int i = (int)a0; i < s.w && i < a1; ++i) {
            const double w = std::min<double>(i + 1, a1) - std::max<double>(i, a0); if (w <= 0) continue;
            const uint32_t c = s.p[(size_t)y * s.w + i];
            acc[0] += w * cA(c); acc[1] += w * cR(c); acc[2] += w * cG(c); acc[3] += w * cB(c); wsum += w;
        }
        float* t = &tmp[((size_t)y * dw + x) * 4]; if (wsum > 0) for (int k = 0; k < 4; ++k) t[k] = (float)(acc[k] / wsum);
    }
    for (int y = 0; y < dh; ++y) for (int x = 0; x < dw; ++x) {
        const double a0 = y * sy, a1 = (y + 1) * sy; double acc[4] = {0, 0, 0, 0}, wsum = 0;
        for (int i = (int)a0; i < s.h && i < a1; ++i) {
            const double w = std::min<double>(i + 1, a1) - std::max<double>(i, a0); if (w <= 0) continue;
            const float* t = &tmp[((size_t)i * dw + x) * 4];
            for (int k = 0; k < 4; ++k) acc[k] += w * t[k];
            wsum += w;
        }
        if (wsum > 0) { const int a = (int)std::lround(acc[0] / wsum); o.p[(size_t)y * dw + x] = Pk(std::clamp(a, 0, 255), std::clamp((int)std::lround(acc[1] / wsum), 0, a), std::clamp((int)std::lround(acc[2] / wsum), 0, a), std::clamp((int)std::lround(acc[3] / wsum), 0, a)); }
    }
    return o;
}
struct Box { int l = 0, t = 0, r = -1, b = -1; bool any() const { return r >= l && b >= t; } int w() const { return r - l + 1; } int h() const { return b - t + 1; } };
static Box Bounds(const Img& im, int thr) {
    Box bx; bx.l = im.w; bx.t = im.h; bx.r = -1; bx.b = -1;
    for (int y = 0; y < im.h; ++y) for (int x = 0; x < im.w; ++x) if (cA(im.p[(size_t)y * im.w + x]) > thr) { bx.l = std::min(bx.l, x); bx.r = std::max(bx.r, x); bx.t = std::min(bx.t, y); bx.b = std::max(bx.b, y); }
    return bx;
}
static Img Crop(const Img& im, const Box& b) {
    Img o; o.w = b.w(); o.h = b.h(); o.p.resize((size_t)o.w * o.h);
    for (int y = 0; y < o.h; ++y) for (int x = 0; x < o.w; ++x) o.p[(size_t)y * o.w + x] = im.p[(size_t)(y + b.t) * im.w + x + b.l];
    return o;
}
// Main hue of the saturated opaque pixels (12 hue bins); false for grey / monochrome icons.
static bool Dominant(const Img& im, int& rr, int& gg, int& bb) {
    double sr[12] = {}, sg[12] = {}, sb[12] = {}; int cnt[12] = {}, total = 0;
    for (size_t i = 0; i < im.p.size(); i += 2) {
        const uint32_t c = im.p[i]; const int a = cA(c); if (a < 200) continue;
        ++total;
        const double r = cR(c) * 255.0 / a, g = cG(c) * 255.0 / a, b = cB(c) * 255.0 / a;
        const double mx = std::max({r, g, b}), mn = std::min({r, g, b});
        if (mx < 40 || (mx - mn) / mx < 0.35) continue;
        const double d = mx - mn;
        double h = mx == r ? std::fmod((g - b) / d + 6.0, 6.0) : mx == g ? (b - r) / d + 2.0 : (r - g) / d + 4.0;
        const int k = std::min(11, (int)(h * 2.0));
        ++cnt[k]; sr[k] += r; sg[k] += g; sb[k] += b;
    }
    int best = 0; for (int k = 1; k < 12; ++k) if (cnt[k] > cnt[best]) best = k;
    if (total == 0 || cnt[best] < total * 0.08) return false;
    rr = (int)(sr[best] / cnt[best]); gg = (int)(sg[best] / cnt[best]); bb = (int)(sb[best] / cnt[best]);
    return true;
}
static inline double P5(double v) { v = std::fabs(v); const double v2 = v * v; return v2 * v2 * v; }
// Superellipse coverage of pixel (x,y): 3x3 supersampling of |u|^5+|v|^5 <= 1.
static float Cov(double cx, double cy, double a, int x, int y) {
    int in = 0;
    for (int j = 0; j < 3; ++j) for (int i = 0; i < 3; ++i) { const double u = (x + (i + 0.5) / 3 - cx) / a, v = (y + (j + 0.5) / 3 - cy) / a; if (P5(u) + P5(v) <= 1.0) ++in; }
    return in / 9.0f;
}
static void BoxBlur(std::vector<float>& a, int n, int r) {
    if (r < 1) return;
    std::vector<float> t(a.size());
    for (int pass = 0; pass < 2; ++pass) {
        for (int y = 0; y < n; ++y) for (int x = 0; x < n; ++x) { float s = 0; for (int k = -r; k <= r; ++k) { const int xx = x + k; if (xx >= 0 && xx < n) s += a[(size_t)y * n + xx]; } t[(size_t)y * n + x] = s / (2 * r + 1); }
        for (int y = 0; y < n; ++y) for (int x = 0; x < n; ++x) { float s = 0; for (int k = -r; k <= r; ++k) { const int yy = y + k; if (yy >= 0 && yy < n) s += t[(size_t)yy * n + x]; } a[(size_t)y * n + x] = s / (2 * r + 1); }
    }
}
// What kind of picture is it? tile = already a (rounded) square plate: mask it, never add a second tile behind it.
struct Analysis { Box box; bool ok = false, isTile = false; };
static Analysis Analyze(const Img& im) {
    Analysis a; a.box = Bounds(im, 40); if (!a.box.any()) return a;
    a.ok = true; int solid = 0;
    for (int y = a.box.t; y <= a.box.b; ++y) for (int x = a.box.l; x <= a.box.r; ++x) if (cA(im.p[(size_t)y * im.w + x]) > 200) ++solid;
    const double fill = (double)solid / ((double)a.box.w() * a.box.h());
    const bool square = std::abs(a.box.w() - a.box.h()) <= 0.08 * std::max(a.box.w(), a.box.h());
    a.isTile = square && fill > 0.84;
    return a;
}
// Squircle tile at n x n px. dark: plate colours for a dark UI. Returns empty Img when the source has no visible pixels.
static Img Tile(const Img& src, int n, bool dark) {
    Img out; const Analysis an = Analyze(src); if (!an.ok || n < 8) return out;
    const double body = n * 226.0 / 256.0, tx = (n - body) / 2.0, ty = tx - 3.0 * n / 256.0, cx = tx + body / 2, cy = ty + body / 2, half = body / 2;
    std::vector<float> cov((size_t)n * n);
    for (int y = 0; y < n; ++y) for (int x = 0; x < n; ++x) cov[(size_t)y * n + x] = Cov(cx, cy, half, x, y);
    // content under the mask
    std::vector<uint32_t> content((size_t)n * n, 0);
    const Img crop = Crop(src, an.box);
    if (an.isTile) {
        const double over = body * 0.02; const int tw = (int)std::ceil(body + over * 2);
        const Img sc = Resize(crop, tw, tw); const int ox = (int)std::floor(tx - over), oy = (int)std::floor(ty - over);
        for (int y = 0; y < tw; ++y) for (int x = 0; x < tw; ++x) { const int X = x + ox, Y = y + oy; if (X >= 0 && Y >= 0 && X < n && Y < n) content[(size_t)Y * n + X] = sc.p[(size_t)y * tw + x]; }
    } else {
        int tr = 0, tg = 0, tb = 0; const bool tint = Dominant(crop, tr, tg, tb);
        auto mixLight = [&](int c, double k) { return (int)(255 - (255 - c) * k); };
        auto mixDark = [&](int base, int c, double k) { return (int)(base + (c - base) * k); };
        const double s = body * 0.76 / std::max(crop.w, crop.h);
        const int gw = std::max(1, (int)std::lround(crop.w * s)), gh = std::max(1, (int)std::lround(crop.h * s));
        const Img g = Resize(crop, gw, gh); const int gx = (int)std::lround(tx + (body - gw) / 2), gy = (int)std::lround(ty + (body - gh) / 2);
        for (int y = 0; y < n; ++y) {
            const double f = std::clamp((y - ty) / body, 0.0, 1.0);
            int pr, pg, pb;
            if (dark) { const int b0 = (int)(62 - 22 * f); const double k = 0.18 + 0.20 * f; pr = tint ? mixDark(b0, tr, k) : b0; pg = tint ? mixDark(b0, tg, k) : b0; pb = tint ? mixDark(b0 + 3, tb, k) : b0 + 3; }
            else { const double k = 0.10 + 0.16 * f; pr = tint ? mixLight(tr, k) : (int)(255 - 19 * f); pg = tint ? mixLight(tg, k) : (int)(255 - 24 * f); pb = tint ? mixLight(tb, k) : (int)(255 - 25 * f); }
            for (int x = 0; x < n; ++x) {
                uint32_t c = Pk(255, pr, pg, pb);
                const int X = x - gx, Y = y - gy;
                if (X >= 0 && Y >= 0 && X < gw && Y < gh) { const uint32_t gc = g.p[(size_t)Y * gw + X]; const int ga = cA(gc); c = Pk(255, cR(gc) + pr * (255 - ga) / 255, cG(gc) + pg * (255 - ga) / 255, cB(gc) + pb * (255 - ga) / 255); }
                content[(size_t)y * n + x] = c;
            }
        }
    }
    // drop shadow: the mask shifted down, blurred, 35 % black
    std::vector<float> sh((size_t)n * n, 0.f); const int dy = std::max(1, (int)std::lround(3.0 * n / 256));
    for (int y = dy; y < n; ++y) for (int x = 0; x < n; ++x) sh[(size_t)y * n + x] = cov[(size_t)(y - dy) * n + x];
    BoxBlur(sh, n, std::max(1, (int)std::lround(n * 5.0 / 256)));
    out.w = out.h = n; out.p.resize((size_t)n * n);
    for (size_t i = 0; i < out.p.size(); ++i) {
        const float cv = cov[i]; const uint32_t c = content[i];
        const int ca = (int)std::lround(cA(c) * cv), cr = (int)std::lround(cR(c) * cv), cg = (int)std::lround(cG(c) * cv), cb = (int)std::lround(cB(c) * cv);
        const int sa = (int)std::lround(255 * 0.35f * sh[i] * (255 - ca) / 255.0f);
        out.p[i] = Pk(std::min(255, ca + sa), cr, cg, cb);
    }
    return out;
}
// A user-picked icon brings its own shape: trim to the visible pixels and centre it in the tile box (no plate, no mask).
static Img Fit(const Img& src, int n) {
    Img out; const Box bx = Bounds(src, 8); if (!bx.any() || n < 8) return out;
    const Img crop = Crop(src, bx); const double body = n * 226.0 / 256.0, s = body / std::max(crop.w, crop.h);
    const int gw = std::max(1, (int)std::lround(crop.w * s)), gh = std::max(1, (int)std::lround(crop.h * s));
    const Img g = Resize(crop, gw, gh); out.w = out.h = n; out.p.assign((size_t)n * n, 0);
    const int ox = (n - gw) / 2, oy = (int)std::lround((n - gh) / 2.0 - 3.0 * n / 256);
    for (int y = 0; y < gh; ++y) for (int x = 0; x < gw; ++x) { const int X = x + ox, Y = y + oy; if (X >= 0 && Y >= 0 && X < n && Y < n) out.p[(size_t)Y * n + X] = g.p[(size_t)y * gw + x]; }
    return out;
}
// Native mode: the system icon as is, scaled to n x n.
static Img Native(const Img& src, int n) { return Resize(src, n, n); }
}  // namespace ie
// ==IE_CORE_END==

// ---------------------------------------------------------------------------------------------------------------
// Icon Engine - Windows layer. One worker thread (started on first request, blocked on an event while idle: no polling)
// extracts and decodes icons off the UI thread; the UI thread only blits ready bitmaps. Nothing is decoded or
// extracted while painting. Cache: in-memory LRU (HBITMAP, 128 entries) + raw files in %LOCALAPPDATA%\MacDock\iconcache.
// Overrides: %LOCALAPPDATA%\MacDock\icons\<app key>.png|.ico  (SVG is detected but not rendered - no rasteriser in this build).
// ---------------------------------------------------------------------------------------------------------------
static constexpr UINT WM_MD_ICON = WM_APP + 26;
namespace ie {
struct Job { std::wstring key, spec; int px = 0, mode = 1; bool dark = true; };
struct Result { std::wstring key; Img img; bool failed = false; };
struct Ent { HBITMAP hb = nullptr; bool failed = false; ULONGLONG used = 0; };
static std::map<std::wstring, Ent> g_cache;       // UI thread only
static std::map<std::wstring, bool> g_pending;    // UI thread only
static std::deque<Job> g_q; static SRWLOCK g_qLock = SRWLOCK_INIT;
static HANDLE g_ev, g_thread; static volatile LONG g_stopReq;
static std::map<std::wstring, bool> g_warned;      // worker thread: one log line per bad override

static std::wstring AppDataDir(const wchar_t* sub) {
    wchar_t la[MAX_PATH]; if (!GetEnvironmentVariableW(L"LOCALAPPDATA", la, MAX_PATH)) return L"";
    std::wstring d = std::wstring(la) + L"\\MacDock"; CreateDirectoryW(d.c_str(), nullptr);
    d += L"\\"; d += sub; CreateDirectoryW(d.c_str(), nullptr); return d;
}
static std::wstring AppKey(const std::wstring& spec) {   // stable, file-system safe name for an app
    std::wstring k = spec; const std::wstring pre = L"shell:AppsFolder\\";
    if (k.compare(0, pre.size(), pre) == 0) k = k.substr(pre.size());
    else { const size_t sl = k.find_last_of(L"\\/"); if (sl != std::wstring::npos) k = k.substr(sl + 1); const size_t dot = k.rfind(L'.'); if (dot != std::wstring::npos) k.resize(dot); }
    for (auto& c : k) { c = (wchar_t)towlower(c); if (!((c >= L'a' && c <= L'z') || (c >= L'0' && c <= L'9') || c == L'.' || c == L'-' || c == L'!')) c = L'_'; }
    return k;
}
static uint64_t Fnv(const std::wstring& s) { uint64_t h = 1469598103934665603ull; for (wchar_t c : s) { h ^= (uint64_t)c; h *= 1099511628211ull; } return h; }
static bool FromHBitmap(HBITMAP hb, Img& out) {
    BITMAP bm = {}; if (!GetObjectW(hb, sizeof(bm), &bm) || bm.bmWidth <= 0 || bm.bmHeight <= 0 || bm.bmWidth > 1024 || bm.bmHeight > 1024) return false;
    BITMAPINFO bi = {}; bi.bmiHeader.biSize = sizeof(bi.bmiHeader); bi.bmiHeader.biWidth = bm.bmWidth; bi.bmiHeader.biHeight = -bm.bmHeight; bi.bmiHeader.biPlanes = 1; bi.bmiHeader.biBitCount = 32; bi.bmiHeader.biCompression = BI_RGB;
    out.w = bm.bmWidth; out.h = bm.bmHeight; out.p.assign((size_t)out.w * out.h, 0);
    HDC dc = GetDC(nullptr); const int n = GetDIBits(dc, hb, 0, out.h, out.p.data(), &bi, DIB_RGB_COLORS); ReleaseDC(nullptr, dc);
    if (n != out.h) { out = Img(); return false; }
    Normalize(out); return true;
}
static bool LoadShell(const std::wstring& spec, Img& out) {
    bool ok = false; IShellItemImageFactory* f = nullptr;
    if (SUCCEEDED(SHCreateItemFromParsingName(spec.c_str(), nullptr, IID_PPV_ARGS(&f))) && f) {
        HBITMAP hb = nullptr; const SIZE sz = {256, 256};
        if (SUCCEEDED(f->GetImage(sz, SIIGBF_ICONONLY | SIIGBF_BIGGERSIZEOK, &hb)) && hb) { ok = FromHBitmap(hb, out); DeleteObject(hb); }
        f->Release();
    }
    if (ok) return true;
    if (spec.compare(0, 6, L"shell:") == 0) return false;
    SHFILEINFOW fi = {};   // fallback for plain files: the 32 px system icon
    if (SHGetFileInfoW(spec.c_str(), 0, &fi, sizeof(fi), SHGFI_ICON | SHGFI_LARGEICON) && fi.hIcon) {
        HDC sdc = GetDC(nullptr); HDC dc = CreateCompatibleDC(sdc);
        BITMAPINFO bi = {}; bi.bmiHeader.biSize = sizeof(bi.bmiHeader); bi.bmiHeader.biWidth = 32; bi.bmiHeader.biHeight = -32; bi.bmiHeader.biPlanes = 1; bi.bmiHeader.biBitCount = 32; bi.bmiHeader.biCompression = BI_RGB;
        void* bits = nullptr; HBITMAP dib = CreateDIBSection(sdc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (dib && bits) { HGDIOBJ old = SelectObject(dc, dib); DrawIconEx(dc, 0, 0, fi.hIcon, 32, 32, 0, nullptr, DI_NORMAL); GdiFlush(); out.w = out.h = 32; out.p.assign((const uint32_t*)bits, (const uint32_t*)bits + 1024); SelectObject(dc, old); Normalize(out); ok = true; }
        if (dib) DeleteObject(dib);
        DeleteDC(dc); ReleaseDC(nullptr, sdc); DestroyIcon(fi.hIcon);
    }
    return ok;
}
static bool LoadPng(const std::wstring& path, Img& out) {
    if (!gxa.ok) return false;
    void* bmp = nullptr; if (gxa.BmpFromFile(path.c_str(), &bmp) != 0 || !bmp) return false;
    UINT w = 0, h = 0; bool ok = false;
    if (gxa.ImgW(bmp, &w) == 0 && gxa.ImgH(bmp, &h) == 0 && w > 0 && h > 0 && w <= 2048 && h <= 2048) {
        GxRectI rc = {0, 0, (int)w, (int)h}; GxBitmapData bd = {};
        if (gxa.Lock(bmp, &rc, 1 /*read*/, 0xE200B /*32bppPARGB*/, &bd) == 0) {
            out.w = (int)w; out.h = (int)h; out.p.resize((size_t)w * h);
            for (UINT y = 0; y < h; ++y) memcpy(&out.p[(size_t)y * w], (const char*)bd.scan0 + (ptrdiff_t)y * bd.stride, (size_t)w * 4);
            gxa.Unlock(bmp, &bd); ok = true;
        }
    }
    gxa.DelImage(bmp); return ok;
}
// Returns 1 = override loaded, 0 = none, -1 = present but unusable (logged once).
static int LoadOverride(const std::wstring& spec, Img& out) {
    const std::wstring dir = AppDataDir(L"icons"); if (dir.empty()) return 0;
    const std::wstring base = dir + L"\\" + AppKey(spec);
    for (const wchar_t* ext : {L".png", L".ico"}) {
        const std::wstring f = base + ext; if (GetFileAttributesW(f.c_str()) == INVALID_FILE_ATTRIBUTES) continue;
        const bool ok = !wcscmp(ext, L".png") ? LoadPng(f, out) : LoadShell(f, out);
        if (ok && Bounds(out, 8).any()) return 1;
        if (!g_warned[f]) { g_warned[f] = true; Wh_Log(L"[MacDock] icon override ignored (cannot decode or empty): %ls", f.c_str()); }
        out = Img(); return -1;
    }
    const std::wstring svg = base + L".svg";
    if (GetFileAttributesW(svg.c_str()) != INVALID_FILE_ATTRIBUTES && !g_warned[svg]) { g_warned[svg] = true; Wh_Log(L"[MacDock] SVG icon override not supported in this build (use PNG/ICO): %ls", svg.c_str()); }
    return 0;
}
struct DiskHdr { uint32_t magic, w, h; };
static std::wstring DiskPath(const Job& j) {
    const std::wstring dir = AppDataDir(L"iconcache"); if (dir.empty()) return L"";
    std::wstring seed = j.key; WIN32_FILE_ATTRIBUTE_DATA fa;   // path-based sources: the file's timestamp is part of the key
    if (j.spec.compare(0, 6, L"shell:") != 0 && GetFileAttributesExW(j.spec.c_str(), GetFileExInfoStandard, &fa)) seed += std::to_wstring(((uint64_t)fa.ftLastWriteTime.dwHighDateTime << 32) | fa.ftLastWriteTime.dwLowDateTime);
    wchar_t nm[40]; swprintf(nm, 40, L"%016llx.mdi", (unsigned long long)Fnv(seed)); return dir + L"\\" + nm;
}
static bool DiskRead(const std::wstring& path, int px, Img& out) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr); if (h == INVALID_HANDLE_VALUE) return false;
    DiskHdr hd = {}; DWORD n = 0; bool ok = false;
    FILETIME ft; GetFileTime(h, nullptr, nullptr, &ft); FILETIME now; GetSystemTimeAsFileTime(&now);
    const long long age = (((long long)now.dwHighDateTime << 32) | now.dwLowDateTime) - (((long long)ft.dwHighDateTime << 32) | ft.dwLowDateTime);
    if (age < 14ll * 24 * 3600 * 10000000ll && ReadFile(h, &hd, sizeof(hd), &n, nullptr) && n == sizeof(hd) && hd.magic == 0x4349444Du && (int)hd.w == px && (int)hd.h == px) {
        out.w = px; out.h = px; out.p.resize((size_t)px * px);
        ok = ReadFile(h, out.p.data(), (DWORD)(out.p.size() * 4), &n, nullptr) && n == out.p.size() * 4;
        if (!ok) out = Img();
    }
    CloseHandle(h); return ok;
}
static void DiskWrite(const std::wstring& path, const Img& im) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr); if (h == INVALID_HANDLE_VALUE) return;
    const DiskHdr hd = {0x4349444Du, (uint32_t)im.w, (uint32_t)im.h}; DWORD n = 0;
    WriteFile(h, &hd, sizeof(hd), &n, nullptr); WriteFile(h, im.p.data(), (DWORD)(im.p.size() * 4), &n, nullptr); CloseHandle(h);
}
static void DiskPrune() {   // once per session: drop cache files not touched for 30 days
    const std::wstring dir = AppDataDir(L"iconcache"); if (dir.empty()) return;
    WIN32_FIND_DATAW fd; HANDLE h = FindFirstFileW((dir + L"\\*.mdi").c_str(), &fd); if (h == INVALID_HANDLE_VALUE) return;
    FILETIME now; GetSystemTimeAsFileTime(&now); const long long nowT = ((long long)now.dwHighDateTime << 32) | now.dwLowDateTime;
    do { const long long t = ((long long)fd.ftLastWriteTime.dwHighDateTime << 32) | fd.ftLastWriteTime.dwLowDateTime; if (nowT - t > 30ll * 24 * 3600 * 10000000ll) DeleteFileW((dir + L"\\" + fd.cFileName).c_str()); } while (FindNextFileW(h, &fd));
    FindClose(h);
}
static bool Produce(const Job& j, Img& out) {
    const std::wstring dp = DiskPath(j);
    if (!dp.empty() && DiskRead(dp, j.px, out)) return true;
    Img src; bool own = false;
    if (j.mode >= 1) { const int o = LoadOverride(j.spec, src); own = o == 1; }
    if (!own) { src = Img(); if (!LoadShell(j.spec, src)) return false; }
    if (j.mode == 0 && !own) out = Native(src, j.px);
    else if (own) out = Fit(src, j.px);
    else if (j.mode == 2) out = Native(src, j.px);      // "custom" pack: overrides only, everything else stays native
    else out = Tile(src, j.px, j.dark);
    if (out.p.empty()) return false;
    if (!dp.empty()) DiskWrite(dp, out);
    return true;
}
static DWORD WINAPI Worker(LPVOID) {
    const HRESULT co = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    DiskPrune();
    while (!g_stopReq) {
        Job j; bool have = false;
        AcquireSRWLockExclusive(&g_qLock); if (!g_q.empty()) { j = std::move(g_q.front()); g_q.pop_front(); have = true; } ReleaseSRWLockExclusive(&g_qLock);
        if (!have) { WaitForSingleObject(g_ev, INFINITE); continue; }   // idle: blocked, no timer
        Result* r = new (std::nothrow) Result(); if (!r) continue;
        r->key = j.key; r->failed = !Produce(j, r->img);
        if (g_stopReq || !g_ctl || !PostMessageW(g_ctl, WM_MD_ICON, 0, (LPARAM)r)) delete r;
    }
    if (SUCCEEDED(co)) CoUninitialize();
    return 0;
}
static void Evict() {
    while (g_cache.size() > 128) {
        auto oldest = g_cache.begin();
        for (auto it = g_cache.begin(); it != g_cache.end(); ++it) if (it->second.used < oldest->second.used) oldest = it;
        if (oldest->second.hb) DeleteObject(oldest->second.hb);
        g_cache.erase(oldest);
    }
}
// UI thread: takes a finished Result and turns it into a cached DIB section (the only GDI allocation of the engine).
static void Accept(Result* r) {
    g_pending.erase(r->key); Ent e; e.used = GetTickCount64(); e.failed = r->failed;
    if (!r->failed && r->img.w > 0) {
        BITMAPINFO bi = {}; bi.bmiHeader.biSize = sizeof(bi.bmiHeader); bi.bmiHeader.biWidth = r->img.w; bi.bmiHeader.biHeight = -r->img.h; bi.bmiHeader.biPlanes = 1; bi.bmiHeader.biBitCount = 32; bi.bmiHeader.biCompression = BI_RGB;
        void* bits = nullptr; HDC dc = GetDC(nullptr); e.hb = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0); ReleaseDC(nullptr, dc);
        if (e.hb && bits) memcpy(bits, r->img.p.data(), r->img.p.size() * 4); else { if (e.hb) DeleteObject(e.hb); e.hb = nullptr; e.failed = true; }
    }
    auto it = g_cache.find(r->key); if (it != g_cache.end() && it->second.hb) DeleteObject(it->second.hb);
    g_cache[r->key] = e; delete r; Evict();
}
static void EnsureWorker() {
    if (g_thread) return;
    if (!g_ev) g_ev = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_stopReq = 0; g_thread = CreateThread(nullptr, 0, Worker, nullptr, 0, nullptr);
}
// UI thread. Returns the finished bitmap or nullptr (not ready yet / unavailable); a miss queues exactly one async job.
static HBITMAP Get(const std::wstring& spec, int px) {
    if (spec.empty() || px < 8 || px > 512 || g_stopping) return nullptr;
    const int mode = g_c.iconMode; const bool dark = g_t.dark;
    const std::wstring key = spec + L"|" + std::to_wstring(px) + L"|" + std::to_wstring(mode) + (dark ? L"|d" : L"|l");
    auto it = g_cache.find(key);
    if (it != g_cache.end()) { it->second.used = GetTickCount64(); return it->second.hb; }
    if (g_pending.count(key)) return nullptr;
    g_pending[key] = true; EnsureWorker(); if (!g_thread) { g_pending.erase(key); return nullptr; }
    Job j; j.key = key; j.spec = spec; j.px = px; j.mode = mode; j.dark = dark;
    AcquireSRWLockExclusive(&g_qLock); g_q.push_back(std::move(j)); ReleaseSRWLockExclusive(&g_qLock);
    SetEvent(g_ev); return nullptr;
}
typedef BOOL(WINAPI* PAlphaBlend)(HDC, int, int, int, int, HDC, int, int, int, int, BLENDFUNCTION);
// Draw the icon at exactly r's size (pre-rendered at that size: no scaling at paint time). false -> caller draws a fallback.
static bool Draw(HDC dc, const RECT& r, const std::wstring& spec) {
    HBITMAP hb = Get(spec, r.right - r.left); if (!hb) return false;
    static PAlphaBlend ab = [] { HMODULE m = LoadLibraryExW(L"msimg32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32); return m ? (PAlphaBlend)GetProcAddress(m, "AlphaBlend") : nullptr; }();
    if (!ab) return false;
    HDC md = CreateCompatibleDC(dc); HGDIOBJ old = SelectObject(md, hb);
    const int w = r.right - r.left, h = r.bottom - r.top; BLENDFUNCTION bf = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    const BOOL ok = ab(dc, r.left, r.top, w, h, md, 0, 0, w, h, bf);
    SelectObject(md, old); DeleteDC(md); return ok != FALSE;
}
static void ClearMemory() {
    for (auto& kv : g_cache) if (kv.second.hb) DeleteObject(kv.second.hb);
    g_cache.clear();
    AcquireSRWLockExclusive(&g_qLock); g_q.clear(); ReleaseSRWLockExclusive(&g_qLock);
    g_pending.clear();   // an in-flight result for a cleared key is simply cached when it arrives
}
static void ClearAll() {   // "Reload icons": memory + disk cache (overrides are never touched)
    ClearMemory();
    const std::wstring dir = AppDataDir(L"iconcache"); if (dir.empty()) return;
    WIN32_FIND_DATAW fd; HANDLE h = FindFirstFileW((dir + L"\\*.mdi").c_str(), &fd); if (h == INVALID_HANDLE_VALUE) return;
    do DeleteFileW((dir + L"\\" + fd.cFileName).c_str()); while (FindNextFileW(h, &fd));
    FindClose(h);
}
static void Shutdown() {   // must run before GDI+ shuts down (the worker may be decoding an override)
    if (g_thread) { InterlockedExchange(&g_stopReq, 1); SetEvent(g_ev); if (WaitForSingleObject(g_thread, 4000) == WAIT_TIMEOUT) TerminateThread(g_thread, 0); CloseHandle(g_thread); g_thread = nullptr; }
    if (g_ev) { CloseHandle(g_ev); g_ev = nullptr; }
    ClearMemory();
}
}  // namespace ie

static void GxBegin(HDC dc) {
    g_gx = nullptr; g_gxdc = nullptr;
    if (!gxa.ok || gxa.FromHDC(dc, &g_gx) != 0) { g_gx = nullptr; return; }
    gxa.Smooth(g_gx, 4); gxa.PixOff(g_gx, 4);  // AntiAlias, half-pixel offset
    g_gxdc = dc;
}
static void GxEnd() { if (g_gx) { gxa.DelG(g_gx); g_gx = nullptr; g_gxdc = nullptr; } }
static DWORD Argb(COLORREF c, int a = 255) { return ((DWORD)a << 24) | (GetRValue(c) << 16) | (GetGValue(c) << 8) | GetBValue(c); }

// ---- Lucide renderer (GDI+). Icons are stroked at 1.75/24 of the icon size, round caps and joins; a few media icons are also filled.
struct GxPtF { float x, y; };
static void DrawLucide(HDC dc, int id, float cx, float cy, float size, COLORREF c, float sw = 1.75f) {
    if (!g_gx || g_gxdc != dc || !gxa.LinesF) return;
    const lu::Icon& ic = lu::Get(id);
    if (ic.polys.empty()) return;
    const float k = size / 24.f, ox = cx - size / 2.f, oy = cy - size / 2.f, pw = std::max(1.f, sw * k);
    void* pen = nullptr; void* br = nullptr;
    if (gxa.Pen(Argb(c), pw, 2, &pen) != 0) return;
    gxa.StartCap(pen, 2); gxa.EndCap(pen, 2); gxa.PenJoin(pen, 2);
    const bool fill = LuFilled(id);
    if (gxa.Brush(Argb(c), &br) != 0) br = nullptr;
    std::vector<GxPtF> pt;
    for (const lu::Poly& p : ic.polys) {
        const size_t n = p.xy.size() / 2;
        if (n < 2) continue;
        pt.clear();
        for (size_t i = 0; i < n; ++i) pt.push_back({ox + p.xy[2 * i] * k, oy + p.xy[2 * i + 1] * k});
        if (n == 2 && std::fabs(p.xy[0] - p.xy[2]) + std::fabs(p.xy[1] - p.xy[3]) < 0.1f) {   // a "dot" (zero-length segment): draw as a disc of the stroke width
            if (br) { GxPtF d[12]; for (int i = 0; i < 12; ++i) d[i] = {pt[0].x + std::cos(i * 0.5236f) * pw / 2, pt[0].y + std::sin(i * 0.5236f) * pw / 2}; gxa.PolyFillF(g_gx, br, d, 12, 0); }
            continue;
        }
        if (p.closed && n >= 3) { if (fill && br) gxa.PolyFillF(g_gx, br, pt.data(), (int)n, 0); gxa.PolyDrawF(g_gx, pen, pt.data(), (int)n); }
        else gxa.LinesF(g_gx, pen, pt.data(), (int)n);
    }
    if (br) gxa.DelBrush(br);
    gxa.DelPen(pen);
}
// A glyph string "\x01" + id selects a Lucide icon wherever a label/glyph text is accepted.
static const wchar_t* LiStr(int id) {
    static wchar_t t[LU_COUNT_ + 1][3];
    if (id < 1 || id >= LU_COUNT_) id = LU_DOT;
    if (!t[id][0]) { t[id][0] = 1; t[id][1] = (wchar_t)id; t[id][2] = 0; }
    return t[id];
}
#define LI(id) LiStr(id)
static void DrawVecIcon(HDC dc, int kind, RECT rc, COLORREF c, int px = 0);
static void* GxRoundPath(int x, int y, int w, int h, int rad) {
    void* p = nullptr;
    if (gxa.NewPath(0, &p) != 0) return nullptr;
    const int d = std::max(1, std::min({rad * 2, w, h}));
    gxa.Arc(p, x, y, d, d, 180, 90); gxa.Arc(p, x + w - d, y, d, d, 270, 90);
    gxa.Arc(p, x + w - d, y + h - d, d, d, 0, 90); gxa.Arc(p, x, y + h - d, d, d, 90, 90);
    gxa.Close(p);
    return p;
}
static bool GxRound(HDC dc, RECT r, int rad, COLORREF fill, int alpha, COLORREF border) {
    if (!g_gx || g_gxdc != dc) return false;
    const int w = r.right - r.left, h = r.bottom - r.top;
    if (w <= 0 || h <= 0) return true;
    void* path = GxRoundPath(r.left, r.top, w, h, rad);
    if (!path) return false;
    if (fill != CLR_INVALID) { void* b = nullptr; if (gxa.Brush(Argb(fill, alpha), &b) == 0) { gxa.FillPath(g_gx, b, path); gxa.DelBrush(b); } }
    if (border != CLR_INVALID) { void* pen = nullptr; if (gxa.Pen(Argb(border), 1.f, 2, &pen) == 0) { void* o = GxRoundPath(r.left, r.top, w - 1, h - 1, rad); if (o) { gxa.DrawPath(g_gx, pen, o); gxa.DelPath(o); } gxa.DelPen(pen); } }
    gxa.DelPath(path);
    return true;
}
// Smooth series: optional translucent area under the curve.
static bool GxSeries(HDC dc, const std::vector<POINT>& pts, int baseY, COLORREF c, float width, bool area) {
    if (!g_gx || g_gxdc != dc || pts.size() < 2) return false;
    if (area) {
        std::vector<POINT> poly = pts;
        poly.push_back({pts.back().x, baseY}); poly.push_back({pts.front().x, baseY});
        void* b = nullptr;
        if (gxa.Brush(Argb(c, 48), &b) == 0) { gxa.Poly(g_gx, b, poly.data(), (int)poly.size(), 0); gxa.DelBrush(b); }
    }
    void* pen = nullptr;
    if (gxa.Pen(Argb(c), width, 2, &pen) != 0) return false;
    gxa.PenJoin(pen, 2);
    if (pts.size() >= 3) gxa.Curve(g_gx, pen, pts.data(), (int)pts.size()); else gxa.Lines(g_gx, pen, pts.data(), (int)pts.size());
    gxa.DelPen(pen);
    return true;
}
static void Fill(HDC dc, const RECT& r, COLORREF c) { SetDCBrushColor(dc, c); FillRect(dc, &r, (HBRUSH)GetStockObject(DC_BRUSH)); }
static void RRect(HDC dc, RECT r, int rad, COLORREF fill, COLORREF border = CLR_INVALID) {
    if (GxRound(dc, r, rad, fill, 255, border)) return;
    HBRUSH b = CreateSolidBrush(fill);
    HPEN p = border == CLR_INVALID ? (HPEN)GetStockObject(NULL_PEN) : CreatePen(PS_SOLID, 1, border);
    HGDIOBJ ob = SelectObject(dc, b), op = SelectObject(dc, p);
    const int e = border == CLR_INVALID ? 1 : 0;
    RoundRect(dc, r.left, r.top, r.right + e, r.bottom + e, rad * 2, rad * 2);
    SelectObject(dc, ob); SelectObject(dc, op);
    DeleteObject(b);
    if (border != CLR_INVALID) DeleteObject(p);
}
static void Circle(HDC dc, int cx, int cy, int rad, COLORREF c) {
    RECT r = {cx - rad, cy - rad, cx + rad, cy + rad};
    RRect(dc, r, rad, c);
}
static SIZE TSize(HDC dc, HFONT f, const wchar_t* s) {
    HGDIOBJ o = SelectObject(dc, f); SIZE z = {};
    GetTextExtentPoint32W(dc, s, (int)wcslen(s), &z);
    SelectObject(dc, o);
    return z;
}
static void DT(HDC dc, HFONT f, COLORREF c, const wchar_t* s, RECT r, UINT fl = DT_LEFT | DT_VCENTER) {
    if (s && s[0] == 1) { DrawVecIcon(dc, (int)s[1], r, c, f == g_ficonL ? S(20) : S(15)); return; }
    HGDIOBJ o = SelectObject(dc, f);
    SetTextColor(dc, c); SetBkMode(dc, TRANSPARENT);
    DrawTextW(dc, s, -1, &r, fl | DT_NOPREFIX | DT_SINGLELINE | DT_END_ELLIPSIS);
    SelectObject(dc, o);
}
// Multi-line text (word wrap, ellipsis only when the rectangle is too short). DT() is always one line.
static void DTW(HDC dc, HFONT f, COLORREF c, const wchar_t* s, RECT r, UINT fl = DT_LEFT | DT_TOP) {
    HGDIOBJ o = SelectObject(dc, f);
    SetTextColor(dc, c); SetBkMode(dc, TRANSPARENT);
    DrawTextW(dc, s, -1, &r, (fl & ~(UINT)DT_SINGLELINE) | DT_NOPREFIX | DT_WORDBREAK | DT_END_ELLIPSIS);
    SelectObject(dc, o);
}
static int TextH(HDC dc, HFONT f, const wchar_t* s, int w) {
    HGDIOBJ o = SelectObject(dc, f); RECT r = {0, 0, std::max(1, w), 0};
    DrawTextW(dc, s, -1, &r, DT_CALCRECT | DT_WORDBREAK | DT_NOPREFIX);
    SelectObject(dc, o);
    return r.bottom;
}
static bool InR(const RECT& r, int x, int y) { return x >= r.left && x < r.right && y >= r.top && y < r.bottom; }
static RECT MkR(int l, int t, int w, int h) { RECT r = {l, t, l + w, t + h}; return r; }

static int CALLBACK FaceProbe(const LOGFONTW*, const TEXTMETRICW*, DWORD, LPARAM p) { *reinterpret_cast<bool*>(p) = true; return 0; }
static bool FaceExists(const wchar_t* name) {
    HDC dc = GetDC(nullptr);
    LOGFONTW lf = {}; lf.lfCharSet = DEFAULT_CHARSET; lstrcpynW(lf.lfFaceName, name, LF_FACESIZE);
    bool found = false;
    EnumFontFamiliesExW(dc, &lf, FaceProbe, reinterpret_cast<LPARAM>(&found), 0);
    ReleaseDC(nullptr, dc);
    return found;
}
// Font for numbers (Resource / Network monitor): JetBrains Mono when installed, otherwise a system monospace.
static const wchar_t* MonoFace() {
    static const wchar_t* cand[] = {L"JetBrains Mono", L"JetBrains Mono NL", L"JetBrainsMono Nerd Font", L"JetBrainsMono NF", L"Cascadia Mono", L"Consolas"};
    static const wchar_t* pick = nullptr;
    if (!pick) { pick = L"Consolas"; for (const wchar_t* c : cand) if (FaceExists(c)) { pick = c; break; } }
    return pick;
}
// Font for labels, titles and captions in the Resource Analytics window: a sans-serif, paired with the monospace used for numbers.
static const wchar_t* SansFace() {
    static const wchar_t* cand[] = {L"Segoe UI Variable Text", L"Segoe UI Variable", L"Segoe UI", L"Inter", L"Arial"};
    static const wchar_t* pick = nullptr;
    if (!pick) { pick = L"Segoe UI"; for (const wchar_t* c : cand) if (FaceExists(c)) { pick = c; break; } }
    return pick;
}
static void MakeFonts() {
    for (HFONT* f : {&g_f, &g_fb, &g_fs, &g_fbig, &g_ficon, &g_ficonL, &g_fmono, &g_fmonoB, &g_fmonoBig}) if (*f) { DeleteObject(*f); *f = nullptr; }
    auto mk = [](int h, int w, const wchar_t* face) { return CreateFontW(-S(h), 0, 0, 0, w, 0, 0, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY, DEFAULT_PITCH, face); };
    const wchar_t* icons = FaceExists(L"Segoe Fluent Icons") ? L"Segoe Fluent Icons" : L"Segoe MDL2 Assets";  // Windows' own icon font
    g_f = mk(14, FW_NORMAL, L"Segoe UI Variable Text");
    g_fb = mk(14, FW_SEMIBOLD, L"Segoe UI Variable Text");
    g_fs = mk(12, FW_NORMAL, L"Segoe UI Variable Text");
    g_fbig = mk(28, FW_SEMIBOLD, L"Segoe UI Variable Display");
    g_ficon = mk(14, FW_NORMAL, icons);
    g_ficonL = mk(19, FW_NORMAL, icons);
    g_fmono = mk(13, FW_NORMAL, MonoFace());
    g_fmonoB = mk(13, FW_SEMIBOLD, MonoFace());
    g_fmonoBig = mk(26, FW_SEMIBOLD, MonoFace());
}

// ======================================================================
// Input / shell action helpers
// ======================================================================
static void SendKeys(std::initializer_list<WORD> keys) {
    std::vector<INPUT> in;
    for (WORD k : keys) { INPUT i = {}; i.type = INPUT_KEYBOARD; i.ki.wVk = k; in.push_back(i); }
    for (auto it = keys.end(); it != keys.begin();) { --it; INPUT i = {}; i.type = INPUT_KEYBOARD; i.ki.wVk = *it; i.ki.dwFlags = KEYEVENTF_KEYUP; in.push_back(i); }
    SendInput((UINT)in.size(), in.data(), sizeof(INPUT));
}
// ---- Night Light: on/off lives in a binary value of the per-user cloud store (the value Windows Settings itself writes) ----
static const wchar_t* kNlKey = L"Software\\Microsoft\\Windows\\CurrentVersion\\CloudStore\\Store\\DefaultAccount\\Current\\default$windows.data.bluelightreduction.bluelightreductionstate\\windows.data.bluelightreduction.bluelightreductionstate";
static bool NlRead(std::vector<BYTE>& d) {
    HKEY k = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, kNlKey, 0, KEY_QUERY_VALUE, &k) != ERROR_SUCCESS) return false;
    DWORD sz = 0, ty = 0; bool ok = false;
    if (RegQueryValueExW(k, L"Data", nullptr, &ty, nullptr, &sz) == ERROR_SUCCESS && ty == REG_BINARY && sz >= 19 && sz < 4096) {
        d.assign(sz, 0);
        ok = RegQueryValueExW(k, L"Data", nullptr, &ty, d.data(), &sz) == ERROR_SUCCESS && sz >= 19;
        if (ok) d.resize(sz);
    }
    RegCloseKey(k);
    return ok;
}
static int NightLightState() {   // 1 on, 0 off, -1 unknown / not available
    std::vector<BYTE> d;
    if (!NlRead(d)) return -1;
    return d[18] == 0x15 ? 1 : d[18] == 0x13 ? 0 : -1;
}
static bool NightLightSet(bool on) {
    std::vector<BYTE> d;
    if (!NlRead(d)) return false;
    if ((d[18] == 0x15) == on) return d[18] == 0x15 || d[18] == 0x13;
    std::vector<BYTE> n(d.begin(), d.begin() + 23);
    if (on) {   // 41 -> 43 bytes
        if (d.size() != 41 || d[18] != 0x13) return false;
        n.push_back(0x10); n.push_back(0x00);
        n.insert(n.end(), d.begin() + 23, d.end());
        n[18] = 0x15;
    } else {    // 43 -> 41 bytes
        if (d.size() != 43 || d[18] != 0x15) return false;
        n.insert(n.end(), d.begin() + 25, d.end());
        n[18] = 0x13;
    }
    for (int i = 10; i < 15; ++i) if (n[i] != 0xFF) { ++n[i]; break; }   // change counter, so Windows notices the edit
    HKEY k = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, kNlKey, 0, KEY_SET_VALUE, &k) != ERROR_SUCCESS) return false;
    const bool ok = RegSetValueExW(k, L"Data", 0, REG_BINARY, n.data(), (DWORD)n.size()) == ERROR_SUCCESS;
    RegCloseKey(k);
    return ok;
}
static void OpenUri(const wchar_t* u) { ShellExecuteW(nullptr, L"open", u, nullptr, nullptr, SW_SHOWNORMAL); }
static bool EnableShutdownPriv() {
    HANDLE t;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &t)) return false;
    TOKEN_PRIVILEGES tp = {}; tp.PrivilegeCount = 1; tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
    const bool ok = LookupPrivilegeValueW(nullptr, SE_SHUTDOWN_NAME, &tp.Privileges[0].Luid) && AdjustTokenPrivileges(t, FALSE, &tp, 0, nullptr, nullptr);
    CloseHandle(t);
    return ok;
}
static bool Confirm(HWND owner, const wchar_t* what) {
    wchar_t m[128]; swprintf(m, 128, L"%ls?", what);
    return MessageBoxW(owner, m, L"MacDock", MB_YESNO | MB_ICONQUESTION | MB_TOPMOST | MB_DEFBUTTON2) == IDYES;
}
static void DoSleep() {
    typedef BOOLEAN(WINAPI * PSusp)(BOOLEAN, BOOLEAN, BOOLEAN);
    HMODULE m = LoadLibraryExW(L"powrprof.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    auto f = m ? (PSusp)GetProcAddress(m, "SetSuspendState") : nullptr;
    if (f) f(FALSE, FALSE, FALSE);
}

// ======================================================================
// Window state
// ======================================================================
static HWND g_bar, g_pop, g_tip;
static bool g_userOff, g_fullscreen, g_abReg, g_barHidden;
static HWINEVENTHOOK g_hookFg, g_hookName;
static RECT g_popAnchor;           // screen coordinates of the indicator that owns the popover
static int g_popW, g_popH;
static ULONGLONG g_popClosedTick, g_barDownTick; static int g_popClosedKind;
static HWND g_prevFg;
static std::wstring g_note;
static bool g_popDwm;

// foreground app
static HWND g_fgWnd;
static wchar_t g_appName[64] = L"Desktop", g_appTitle[160];
static HICON g_appIcon;
static std::map<std::wstring, std::wstring> g_descCache;

static std::wstring FileDesc(const wchar_t* path) {
    auto it = g_descCache.find(path);
    if (it != g_descCache.end()) return it->second;
    std::wstring r;
    DWORD h = 0, sz = GetFileVersionInfoSizeW(path, &h);
    if (sz) {
        std::vector<BYTE> d(sz);
        if (GetFileVersionInfoW(path, 0, sz, d.data())) {
            struct LC { WORD l, c; } *tr = nullptr; UINT n = 0;
            if (VerQueryValueW(d.data(), L"\\VarFileInfo\\Translation", (LPVOID*)&tr, &n) && tr && n >= sizeof(LC)) {
                wchar_t q[80]; swprintf(q, 80, L"\\StringFileInfo\\%04x%04x\\FileDescription", tr->l, tr->c);
                wchar_t* v = nullptr; UINT vn = 0;
                if (VerQueryValueW(d.data(), q, (LPVOID*)&v, &vn) && v && vn) r = v;
            }
        }
    }
    if (r.empty()) {
        const wchar_t* s = wcsrchr(path, L'\\'); r = s ? s + 1 : path;
        const size_t dot = r.rfind(L'.'); if (dot != std::wstring::npos) r.resize(dot);
        if (!r.empty()) r[0] = (wchar_t)towupper(r[0]);
    }
    if (g_descCache.size() > 64) g_descCache.clear();
    g_descCache[path] = r;
    return r;
}

static void UpdateForeground() {
    HWND h = GetForegroundWindow();
    if (!h) return;
    wchar_t cls[64] = {};
    GetClassNameW(h, cls, 64);
    if (!wcscmp(cls, BAR_CLASS) || !wcscmp(cls, POP_CLASS) || !wcscmp(cls, TIP_CLASS) || !wcscmp(cls, MIX_CLASS)) return;  // keep the previous app
    DWORD pid = 0; GetWindowThreadProcessId(h, &pid);
    const bool desktop = !wcscmp(cls, L"Shell_TrayWnd") || !wcscmp(cls, L"Progman") || !wcscmp(cls, L"WorkerW") || !wcscmp(cls, L"Shell_SecondaryTrayWnd") || !wcscmp(cls, L"TopLevelWindowForOverflowXamlIsland");
    if (g_appIcon) { DestroyIcon(g_appIcon); g_appIcon = nullptr; }
    g_fgWnd = desktop ? nullptr : h;
    g_appTitle[0] = 0;
    if (desktop) { lstrcpynW(g_appName, L"Desktop", 64); return; }
    if (!wcscmp(cls, L"CabinetWClass")) lstrcpynW(g_appName, L"File Explorer", 64);
    else {
        HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
        lstrcpynW(g_appName, L"Application", 64);
        if (p) {
            wchar_t path[MAX_PATH]; DWORD n = MAX_PATH;
            if (QueryFullProcessImageNameW(p, 0, path, &n)) lstrcpynW(g_appName, FileDesc(path).c_str(), 64);
            CloseHandle(p);
        }
    }
    GetWindowTextW(h, g_appTitle, 160);
    DWORD_PTR ic = 0;
    if (!SendMessageTimeoutW(h, WM_GETICON, ICON_SMALL2, 0, SMTO_ABORTIFHUNG | SMTO_BLOCK, 40, &ic) || !ic)
        ic = (DWORD_PTR)GetClassLongPtrW(h, GCLP_HICONSM);
    if (!ic) SendMessageTimeoutW(h, WM_GETICON, ICON_BIG, 0, SMTO_ABORTIFHUNG | SMTO_BLOCK, 40, &ic);
    if (ic) g_appIcon = CopyIcon((HICON)ic);
}

// ======================================================================
// Bar items
// ======================================================================
enum { IT_MENU = 1, IT_LAUNCH, IT_APP, IT_DESK, IT_CENTER, IT_WIDGET };
struct Item { RECT r; int kind; int pop; int arg; std::wstring name, tip; };
static std::vector<Item> g_items;
static int g_hot = -1, g_down = -1;

static const wchar_t* PrefKeyFor(const std::wstring& n) { return n == L"net" ? L"netw" : n.c_str(); }
static bool WidgetListed(const wchar_t* n) { return std::find(g_c.order.begin(), g_c.order.end(), n) != g_c.order.end(); }


// ---- Notifications: read-only snapshot of the Windows notification database (wpndatabase.db) ----
// Windows offers no API for desktop mods to read toasts (UserNotificationListener needs package identity), so a COPY of the
// database that Windows keeps for the Action Center is opened read-only. This is best effort and depends on an undocumented format.
struct NotifAct { std::wstring label, target; int kind = 0; };   // kind 0 = protocol link from the toast's own <action>, 1 = local image file from the toast
struct NotifItem { std::wstring app, rawId, title, body, launch, key, oldKey; bool protocol = false; long long arrival = 0; int rid = 0; std::vector<NotifAct> acts; };
static std::vector<std::wstring> g_dismissed;   // keys of notifications cleared inside MacDock (Windows' own list is not touched)
static bool g_dismissLoaded = false, g_calSet = false;
static void DismissLoad() {
    if (g_dismissLoaded) return;
    g_dismissLoaded = true;
    static wchar_t buf[8192]; buf[0] = 0;
    Wh_GetStringValue(L"notifDismissed", buf, 8192);
    std::wstring all = buf; size_t st = 0;
    for (size_t i = 0; i <= all.size(); ++i) if (i == all.size() || all[i] == L'\x1F') { if (i > st) g_dismissed.push_back(all.substr(st, i - st)); st = i + 1; }
}
static void DismissSave() {
    while (g_dismissed.size() > 80) g_dismissed.erase(g_dismissed.begin());
    std::wstring all; for (const auto& k : g_dismissed) { if (!all.empty()) all += L'\x1F'; all += k; }
    if (all.size() > 8000) all.clear();
    Wh_SetStringValue(L"notifDismissed", all.c_str());
}
static std::wstring XmlAttr(const std::wstring& tag, const wchar_t* name) {
    const std::wstring n = std::wstring(name) + L"=";
    size_t p = 0;
    while ((p = tag.find(n, p)) != std::wstring::npos) {
        if (p > 0 && tag[p - 1] != L' ' && tag[p - 1] != L'\t' && tag[p - 1] != L'\n') { p += n.size(); continue; }
        const size_t q = p + n.size();
        if (q >= tag.size() || (tag[q] != L'"' && tag[q] != L'\'')) return L"";
        const size_t e = tag.find(tag[q], q + 1);
        return e == std::wstring::npos ? L"" : tag.substr(q + 1, e - q - 1);
    }
    return L"";
}
static std::vector<NotifItem> g_notifs;
static std::wstring g_notifErr, g_notifNote;
static bool g_notifLoaded = false;
static std::wstring XmlUnescape(std::wstring t);
static std::wstring ToastImagePath(const std::wstring& xml) {   // first local raster image referenced by the toast, if it exists on disk
    size_t pos = 0;
    while ((pos = xml.find(L"<image", pos)) != std::wstring::npos) {
        const size_t gt = xml.find(L'>', pos); if (gt == std::wstring::npos) break;
        std::wstring src = XmlUnescape(XmlAttr(xml.substr(pos, gt - pos), L"src"));
        pos = gt;
        if (src.compare(0, 8, L"file:///") == 0) { src = src.substr(8); for (auto& ch : src) if (ch == L'/') ch = L'\\'; size_t q; while ((q = src.find(L"%20")) != std::wstring::npos) src.replace(q, 3, L" "); }
        if (src.size() < 5 || src[1] != L':') continue;
        const std::wstring ext = src.substr(src.size() - 4);
        if (_wcsicmp(ext.c_str(), L".png") && _wcsicmp(ext.c_str(), L".jpg") && _wcsicmp(ext.c_str(), L"jpeg") && _wcsicmp(ext.c_str(), L".bmp") && _wcsicmp(ext.c_str(), L".gif")) continue;
        if (GetFileAttributesW(src.c_str()) != INVALID_FILE_ATTRIBUTES) return src;
    }
    return L"";
}
static ULONGLONG g_notifTick;
static std::wstring Utf8ToW(const char* p, int n) {
    if (n <= 0) return L"";
    const int wn = MultiByteToWideChar(CP_UTF8, 0, p, n, nullptr, 0);
    std::wstring w(wn > 0 ? wn : 0, L'\0');
    if (wn > 0) MultiByteToWideChar(CP_UTF8, 0, p, n, &w[0], wn);
    return w;
}
// ---- toast links ----
// A toast may launch any URI scheme (ms-screenclip:, ms-settings:, mailto:, whatsapp:, https:, ...), with or without "//".
// Only schemes that can run code or scripts are refused, and file: links only when they point at a document, media file or folder.
static std::wstring FileUriToPath(const std::wstring& u) {   // file:///C:/x%20y.png -> C:\x y.png
    size_t i = 5;
    while (i < u.size() && u[i] == L'/') ++i;
    std::string b;
    for (size_t k = i; k < u.size(); ++k) {
        const wchar_t ch = u[k];
        if (ch == L'%' && k + 2 < u.size() && iswxdigit(u[k + 1]) && iswxdigit(u[k + 2])) { b += (char)wcstol(u.substr(k + 1, 2).c_str(), nullptr, 16); k += 2; }
        else if (ch < 0x80) b += (char)ch;
        else { char tmp[8]; const int n = WideCharToMultiByte(CP_UTF8, 0, &ch, 1, tmp, 8, nullptr, nullptr); if (n > 0) b.append(tmp, n); }
    }
    std::wstring p = Utf8ToW(b.data(), (int)b.size());
    for (auto& ch : p) if (ch == L'/') ch = L'\\';
    if (p.size() < 2 || p[1] != L':') p = L"\\\\" + p;   // file://server/share
    return p;
}
static bool SafeFileTarget(const std::wstring& path) {
    const DWORD at = GetFileAttributesW(path.c_str());
    if (at == INVALID_FILE_ATTRIBUTES) return false;
    if (at & FILE_ATTRIBUTE_DIRECTORY) return true;
    const size_t dot = path.find_last_of(L'.');
    if (dot == std::wstring::npos || path.size() - dot > 6) return false;
    std::wstring ext = path.substr(dot + 1); for (auto& ch : ext) ch = (wchar_t)towlower(ch);
    static const wchar_t* ok[] = {L"png", L"jpg", L"jpeg", L"bmp", L"gif", L"webp", L"tif", L"tiff", L"ico", L"mp4", L"mkv", L"mov", L"avi", L"webm", L"mp3", L"wav", L"flac", L"m4a", L"pdf", L"txt", L"md", L"log", L"csv", L"json", L"doc", L"docx", L"xls", L"xlsx", L"ppt", L"pptx", L"zip"};
    for (const wchar_t* e : ok) if (ext == e) return true;
    return false;
}
static bool SafeScheme(const std::wstring& u) {
    const size_t c = u.find(L':');
    if (c == std::wstring::npos || c < 2 || c > 40) return false;   // c < 2 also rules out drive letters
    std::wstring sc = u.substr(0, c);
    for (auto& ch : sc) { ch = (wchar_t)towlower(ch); if (!((ch >= L'a' && ch <= L'z') || (ch >= L'0' && ch <= L'9') || ch == L'-' || ch == L'+' || ch == L'.')) return false; }
    static const wchar_t* deny[] = {L"javascript", L"vbscript", L"data", L"jar", L"mhtml", L"ms-its", L"its", L"mk", L"res", L"ms-help", L"ms-msdt", L"msdt", L"search-ms", L"search", L"ms-officecmd", L"ms-appinstaller", L"ms-cxh", L"ms-cxh-full", L"shell", L"ms-shell"};
    for (const wchar_t* d : deny) if (sc == d) return false;
    if (sc == L"file") return SafeFileTarget(FileUriToPath(u));
    return true;
}
static void OpenLink(const std::wstring& u) {
    const std::wstring t = !_wcsnicmp(u.c_str(), L"file:", 5) ? FileUriToPath(u) : u;
    ShellExecuteW(nullptr, L"open", t.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
}
// Packaged apps are activated the way Windows does it for a toast click: through the activation manager, which brings an
// already-running instance to the front (instead of opening a second window) and hands it the toast's launch string.
static bool ActivatePackaged(const std::wstring& aumid, const std::wstring& args) {
    static const GUID clsid = {0x45BA127D, 0x10A8, 0x46EA, {0x8A, 0xB7, 0x56, 0xEA, 0x90, 0x78, 0x94, 0x3C}};
    static const GUID iid = {0x2e941141, 0x7f97, 0x4756, {0xba, 0x1d, 0x9d, 0xec, 0xde, 0x89, 0x4a, 0x3d}};
    void* am = nullptr;
    if (FAILED(CoCreateInstance(clsid, nullptr, CLSCTX_ALL, iid, &am)) || !am) return false;
    typedef HRESULT(STDMETHODCALLTYPE* ActFn)(void*, LPCWSTR, LPCWSTR, int, DWORD*);
    typedef ULONG(STDMETHODCALLTYPE* RelFn)(void*);
    void** vt = *reinterpret_cast<void***>(am);
    CoAllowSetForegroundWindow(reinterpret_cast<IUnknown*>(am), nullptr);
    DWORD pid = 0;
    const HRESULT hr = reinterpret_cast<ActFn>(vt[3])(am, aumid.c_str(), args.empty() ? nullptr : args.c_str(), 0, &pid);
    reinterpret_cast<RelFn>(vt[2])(am);
    return SUCCEEDED(hr);
}
static std::wstring XmlUnescape(std::wstring t) {
    static const struct { const wchar_t* a; const wchar_t* b; } m[] = {{L"&lt;", L"<"}, {L"&gt;", L">"}, {L"&quot;", L"\""}, {L"&apos;", L"'"}, {L"&amp;", L"&"}};
    for (const auto& e : m) { size_t pos = 0; const std::wstring a = e.a; while ((pos = t.find(a, pos)) != std::wstring::npos) { t.replace(pos, a.size(), e.b); ++pos; } }
    size_t pos = 0;  // numeric entities
    while ((pos = t.find(L"&#", pos)) != std::wstring::npos) {
        const size_t end = t.find(L';', pos);
        if (end == std::wstring::npos || end - pos > 8) { ++pos; continue; }
        const bool hex = t[pos + 2] == L'x' || t[pos + 2] == L'X';
        const long v = wcstol(t.c_str() + pos + (hex ? 3 : 2), nullptr, hex ? 16 : 10);
        if (v > 0 && v < 0xFFFF) { t.replace(pos, end - pos + 1, 1, (wchar_t)v); ++pos; } else pos = end + 1;
    }
    return t;
}
static std::vector<std::wstring> XmlTexts(const std::wstring& x) {  // contents of <text ...>...</text> elements, in order
    std::vector<std::wstring> out; size_t pos = 0;
    while ((pos = x.find(L"<text", pos)) != std::wstring::npos) {
        const wchar_t nx = pos + 5 < x.size() ? x[pos + 5] : 0;
        if (nx != L'>' && nx != L' ' && nx != L'/') { pos += 5; continue; }
        const size_t gt = x.find(L'>', pos);
        if (gt == std::wstring::npos) break;
        if (x[gt - 1] == L'/') { pos = gt; continue; }
        const size_t end = x.find(L"</text>", gt);
        if (end == std::wstring::npos) break;
        std::wstring v = XmlUnescape(x.substr(gt + 1, end - gt - 1));
        if (!v.empty()) out.push_back(v);
        pos = end + 7;
    }
    return out;
}
static std::wstring AppFromId(std::wstring id) {
    size_t b = id.find(L'!'); if (b != std::wstring::npos) id.resize(b);
    b = id.find(L'_'); if (b != std::wstring::npos) id.resize(b);
    b = id.rfind(L'.'); if (b != std::wstring::npos && id.find(L'\\') == std::wstring::npos && b + 1 < id.size()) id = id.substr(b + 1);
    b = id.rfind(L'\\'); if (b != std::wstring::npos) id = id.substr(b + 1);
    if (id.size() > 4 && !_wcsicmp(id.c_str() + id.size() - 4, L".exe")) id.resize(id.size() - 4);
    return id;
}
static void ReadNotifsWork(std::vector<NotifItem>& out, std::wstring& err, const std::vector<std::wstring>& dismissed) {
    typedef struct md_sqlite3 md_sqlite3; typedef struct md_stmt md_stmt;
    static HMODULE mod = LoadLibraryExW(L"winsqlite3.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    static int (*open_v2)(const char*, md_sqlite3**, int, const char*) = mod ? (decltype(open_v2))GetProcAddress(mod, "sqlite3_open_v2") : nullptr;
    static int (*close_)(md_sqlite3*) = mod ? (decltype(close_))GetProcAddress(mod, "sqlite3_close") : nullptr;
    static int (*prep)(md_sqlite3*, const char*, int, md_stmt**, const char**) = mod ? (decltype(prep))GetProcAddress(mod, "sqlite3_prepare_v2") : nullptr;
    static int (*step)(md_stmt*) = mod ? (decltype(step))GetProcAddress(mod, "sqlite3_step") : nullptr;
    static int (*fin)(md_stmt*) = mod ? (decltype(fin))GetProcAddress(mod, "sqlite3_finalize") : nullptr;
    static const void* (*blob)(md_stmt*, int) = mod ? (decltype(blob))GetProcAddress(mod, "sqlite3_column_blob") : nullptr;
    static int (*bytes)(md_stmt*, int) = mod ? (decltype(bytes))GetProcAddress(mod, "sqlite3_column_bytes") : nullptr;
    static long long (*i64)(md_stmt*, int) = mod ? (decltype(i64))GetProcAddress(mod, "sqlite3_column_int64") : nullptr;
    static const unsigned char* (*txt)(md_stmt*, int) = mod ? (decltype(txt))GetProcAddress(mod, "sqlite3_column_text") : nullptr;
    if (!open_v2 || !close_ || !prep || !step || !fin || !blob || !bytes || !i64 || !txt) { err = L"SQLite (winsqlite3.dll) is not available."; return; }
    wchar_t la[MAX_PATH], tmp[MAX_PATH];
    if (!GetEnvironmentVariableW(L"LOCALAPPDATA", la, MAX_PATH) || !GetTempPathW(MAX_PATH, tmp)) { err = L"Could not locate the notification database."; return; }
    const std::wstring src = std::wstring(la) + L"\\Microsoft\\Windows\\Notifications\\wpndatabase.db";
    const std::wstring dst = std::wstring(tmp) + L"macdock_wpn.db";
    if (!CopyFileW(src.c_str(), dst.c_str(), FALSE)) { err = GetLastError() == ERROR_ACCESS_DENIED ? L"Access to the Windows notification store was denied." : L"Windows' notification store is not readable on this system."; return; }
    CopyFileW((src + L"-wal").c_str(), (dst + L"-wal").c_str(), FALSE);
    CopyFileW((src + L"-shm").c_str(), (dst + L"-shm").c_str(), FALSE);
    char path8[MAX_PATH * 3]; WideCharToMultiByte(CP_UTF8, 0, dst.c_str(), -1, path8, sizeof(path8), nullptr, nullptr);
    md_sqlite3* db = nullptr;
    if (open_v2(path8, &db, 0x2 /*READWRITE: the private copy may need WAL recovery*/, nullptr) != 0 || !db) { err = L"Could not open the notification database."; if (db) close_(db); return; }
    md_stmt* st = nullptr;
    FILETIME ft; GetSystemTimeAsFileTime(&ft);
    const long long nowFt = ((long long)ft.dwHighDateTime << 32) | ft.dwLowDateTime;
    const char* sql = "SELECT n.Payload, n.ArrivalTime, n.ExpiryTime, h.PrimaryId, n.Id, n.HandlerId FROM Notification n LEFT JOIN NotificationHandler h ON n.HandlerId = h.RecordId WHERE n.Type = 'toast' ORDER BY n.ArrivalTime DESC LIMIT 40";
    if (prep(db, sql, -1, &st, nullptr) != 0 || !st) { err = L"The notification database has an unexpected layout."; close_(db); return; }
    while (step(st) == 100 && out.size() < 40) {
        const long long exp = i64(st, 2);
        if (exp > 0 && exp < nowFt) continue;
        const char* p = static_cast<const char*>(blob(st, 0)); const int n = bytes(st, 0);
        if (!p || n <= 0) continue;
        std::wstring xml;
        if (n >= 2 && (unsigned char)p[0] == 0xFF && (unsigned char)p[1] == 0xFE) xml.assign(reinterpret_cast<const wchar_t*>(p + 2), (n - 2) / 2);
        else xml = Utf8ToW(p, n);
        const auto tx = XmlTexts(xml);
        if (tx.empty()) continue;
        NotifItem it; it.title = tx[0];
        for (size_t k = 1; k < tx.size() && k < 3; ++k) { if (!it.body.empty()) it.body += L"  "; it.body += tx[k]; }
        it.arrival = i64(st, 1);
        {   // activation target: <toast launch="..." activationType="protocol">
            const size_t t0 = xml.find(L"<toast");
            if (t0 != std::wstring::npos) {
                const size_t t1 = xml.find(L'>', t0);
                const std::wstring tag = xml.substr(t0, t1 == std::wstring::npos ? std::wstring::npos : t1 - t0);
                it.launch = XmlUnescape(XmlAttr(tag, L"launch"));
                it.protocol = XmlAttr(tag, L"activationType") == L"protocol";
            }
        }
        const unsigned char* id = txt(st, 3);
        it.rawId = id ? Utf8ToW(reinterpret_cast<const char*>(id), (int)strlen(reinterpret_cast<const char*>(id))) : L"";
        it.app = AppFromId(it.rawId);
        const long long rowId = i64(st, 4), hid = i64(st, 5);
        it.rid = (int)(rowId & 0x1FFFFFFF);
        it.key = L"id" + std::to_wstring(rowId) + L"/h" + std::to_wstring(hid) + L"/" + std::to_wstring(it.arrival);   // provider row identity, independent of list order
        it.oldKey = std::to_wstring(it.arrival) + L"|" + it.title;
        {   // the toast's own protocol actions (separate buttons) and a local image, if any
            size_t ap = 0;
            while (it.acts.size() < 2 && (ap = xml.find(L"<action", ap)) != std::wstring::npos) {
                const size_t ag = xml.find(L'>', ap); if (ag == std::wstring::npos) break;
                const std::wstring tag = xml.substr(ap, ag - ap); ap = ag;
                const std::wstring args = XmlUnescape(XmlAttr(tag, L"arguments")), lab = XmlUnescape(XmlAttr(tag, L"content"));
                if (XmlAttr(tag, L"activationType") == L"protocol" && SafeScheme(args) && !lab.empty()) it.acts.push_back({lab, args, 0});
            }
            const std::wstring img = ToastImagePath(xml);
            if (!img.empty() && it.acts.size() < 2) it.acts.push_back({L"Open image", img, 1});
            if (it.protocol && !SafeScheme(it.launch)) it.protocol = false;
        }
        { bool gone = false; for (const auto& d : dismissed) if (d == it.key || d == it.oldKey) { gone = true; break; } if (gone) continue; }
        out.push_back(it);
    }
    fin(st); close_(db);
    DeleteFileW(dst.c_str()); DeleteFileW((dst + L"-wal").c_str()); DeleteFileW((dst + L"-shm").c_str());
}
static constexpr UINT WM_MD_NOTIF = WM_APP + 23;
static volatile LONG g_notifBusy, g_notifThreads;
struct NotifResult { std::vector<NotifItem> items; std::wstring err; };
struct NotifJob { std::vector<std::wstring> dismissed; };
static DWORD WINAPI NotifThread(LPVOID p) {
    NotifJob* job = static_cast<NotifJob*>(p);
    NotifResult* r = new (std::nothrow) NotifResult();
    if (r) {
        ReadNotifsWork(r->items, r->err, job->dismissed);
        if (g_stopping || !g_ctl || !PostMessageW(g_ctl, WM_MD_NOTIF, 0, (LPARAM)r)) delete r;
    }
    delete job;
    InterlockedExchange(&g_notifBusy, 0); InterlockedDecrement(&g_notifThreads);
    return 0;
}
// Reads on a short-lived worker thread (the database copy can take a while); the result is posted back to the UI thread.
static void ReadNotifs() {
    g_notifTick = GetTickCount64();
    if (g_notifBusy || g_stopping) return;
    DismissLoad();
    NotifJob* job = new (std::nothrow) NotifJob(); if (!job) return;
    job->dismissed = g_dismissed;
    InterlockedExchange(&g_notifBusy, 1); InterlockedIncrement(&g_notifThreads);
    HANDLE th = CreateThread(nullptr, 0, NotifThread, job, 0, nullptr);
    if (th) CloseHandle(th); else { delete job; InterlockedExchange(&g_notifBusy, 0); InterlockedDecrement(&g_notifThreads); }
}
static std::wstring NotifAge(long long arrival) {
    FILETIME ft; GetSystemTimeAsFileTime(&ft);
    const long long nowFt = ((long long)ft.dwHighDateTime << 32) | ft.dwLowDateTime;
    const long long sec = (nowFt - arrival) / 10000000LL;
    if (sec < 60) return L"now";
    if (sec < 3600) return std::to_wstring(sec / 60) + L"m";
    if (sec < 86400) return std::to_wstring(sec / 3600) + L"h";
    return std::to_wstring(sec / 86400) + L"d";
}

struct FindWin { std::wstring name; HWND found = nullptr; };
static BOOL CALLBACK FindWinProc(HWND h, LPARAM l) {
    FindWin* f = reinterpret_cast<FindWin*>(l);
    if (!IsWindowVisible(h) || GetWindow(h, GW_OWNER) || GetWindowTextLengthW(h) == 0) return TRUE;
    DWORD pid = 0; GetWindowThreadProcessId(h, &pid);
    HANDLE ph = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!ph) return TRUE;
    wchar_t path[MAX_PATH]; DWORD n = MAX_PATH; bool hit = false;
    if (QueryFullProcessImageNameW(ph, 0, path, &n)) {
        std::wstring b = path; const size_t sl = b.find_last_of(L'\\'); if (sl != std::wstring::npos) b = b.substr(sl + 1);
        if (b.size() > 4) b.resize(b.size() - 4);
        hit = !_wcsicmp(b.c_str(), f->name.c_str());
    }
    CloseHandle(ph);
    if (hit) { f->found = h; return FALSE; }
    return TRUE;
}
// Opens the notification's target: the toast's own link, else the app itself (a running instance is reused, never duplicated).
static void OpenNotifTarget(const NotifItem& n) {
    g_notifNote.clear();
    AllowSetForegroundWindow(ASFW_ANY);
    if (n.protocol && !n.launch.empty() && SafeScheme(n.launch)) { OpenLink(n.launch); return; }
    if (n.rawId.find(L'!') != std::wstring::npos) {   // packaged app: activate with the toast's launch string
        if (ActivatePackaged(n.rawId, n.protocol ? std::wstring() : n.launch)) return;
    }
    FindWin f; f.name = n.app;
    EnumWindows(FindWinProc, reinterpret_cast<LPARAM>(&f));
    if (f.found) { if (IsIconic(f.found)) ShowWindow(f.found, SW_RESTORE); SetForegroundWindow(f.found); return; }
    g_notifNote = n.app + L" was not running, so it was started. Use the buttons on the card for the notification's own links.";
    ShellExecuteW(nullptr, L"open", (L"shell:AppsFolder\\" + n.rawId).c_str(), nullptr, nullptr, SW_SHOWNORMAL);
}
static int NotifFind(int rid) { for (size_t i = 0; i < g_notifs.size(); ++i) if (g_notifs[i].rid == rid) return (int)i; return -1; }
static void DismissNotif(size_t i) {
    if (i >= g_notifs.size()) return;
    g_dismissed.push_back(g_notifs[i].key); g_notifs.erase(g_notifs.begin() + i); DismissSave();
}
static void DismissAllNotifs() { for (const auto& n : g_notifs) g_dismissed.push_back(n.key); g_notifs.clear(); DismissSave(); }
static int IsoWeekOf(const SYSTEMTIME& t) {
    const int y = t.wYear, m = t.wMonth, d = t.wDay;
    static const int cum[] = {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334};
    const bool leap = (y % 4 == 0 && y % 100) || y % 400 == 0;
    const int doy = cum[m - 1] + d + (m > 2 && leap ? 1 : 0);
    int wd = (t.wDayOfWeek + 6) % 7 + 1;  // Mon = 1 .. Sun = 7
    int w = (doy - wd + 10) / 7;
    auto weeksIn = [](int yy) { const int j1 = (yy + (yy - 1) / 4 - (yy - 1) / 100 + (yy - 1) / 400) % 7; const bool lp = (yy % 4 == 0 && yy % 100) || yy % 400 == 0; return (j1 == 4 || (lp && j1 == 3)) ? 53 : 52; };
    if (w < 1) return weeksIn(y - 1);
    if (w > weeksIn(y)) return 1;
    return w;
}

// ---- Calendar subscription (.ics / webcal://) ----
// Fetched with WinHTTP on a short-lived thread; parsed (VEVENT, RRULE DAILY/WEEKLY/MONTHLY/YEARLY, EXDATE, RECURRENCE-ID) and
// expanded for roughly -2 months .. +12 months. Times with a TZID are treated as local time (no time-zone database).
static constexpr UINT WM_MD_ICS = WM_APP + 22;
struct CalEvent { long long start = 0, end = 0; bool allDay = false; std::wstring title, loc; int src = 0; };
struct CalSrc { std::wstring name, url, host, status; COLORREF color = 0; bool enabled = true, ok = false, loaded = false; int count = 0; std::vector<CalEvent> ev; };
struct SrcRes { int idx = 0; bool ok = false; std::wstring status; std::vector<CalEvent> ev; };
struct IcsResult { std::vector<SrcRes> res; };
static std::vector<CalSrc> g_srcs;      // configured calendar sources (UI thread owns; URLs are never logged)
static std::vector<CalEvent> g_events;  // merged events of all enabled sources
static std::wstring g_icsStatus;
static ULONGLONG g_icsTick;
static volatile LONG g_icsBusy, g_icsThreads;
static int g_selDate;   // yyyymmdd of the day picked in the calendar; 0 = today
static constexpr long long kDay = 864000000000LL;
static long long TicksOf(int y, int m, int d, int hh = 0, int mi = 0, int ss = 0) {
    SYSTEMTIME st = {}; st.wYear = (WORD)y; st.wMonth = (WORD)m; st.wDay = (WORD)d; st.wHour = (WORD)hh; st.wMinute = (WORD)mi; st.wSecond = (WORD)ss;
    FILETIME ft; if (!SystemTimeToFileTime(&st, &ft)) return 0;
    return ((long long)ft.dwHighDateTime << 32) | ft.dwLowDateTime;
}
static SYSTEMTIME FromTicks(long long t) {
    FILETIME ft; ft.dwLowDateTime = (DWORD)(t & 0xFFFFFFFF); ft.dwHighDateTime = (DWORD)(t >> 32);
    SYSTEMTIME st = {}; FileTimeToSystemTime(&ft, &st); return st;
}
static int DimOf(int y, int m) { static const int d[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31}; return (m == 2 && ((y % 4 == 0 && y % 100) || y % 400 == 0)) ? 29 : d[m - 1]; }
static int WdayOfDayIdx(long long idx) { return (int)((idx + 1) % 7); }   // 1601-01-01 was a Monday; result 0 = Sunday
static long long ParseIcsTime(const std::wstring& v, bool* allDay) {
    if (v.size() < 8) return 0;
    auto num = [&](size_t o, size_t n) { return (int)wcstol(v.substr(o, n).c_str(), nullptr, 10); };
    const int y = num(0, 4), mo = num(4, 2), d = num(6, 2);
    if (v.size() < 15 || v[8] != L'T') { if (allDay) *allDay = true; return TicksOf(y, mo, d); }
    if (allDay) *allDay = false;
    const int hh = num(9, 2), mi = num(11, 2), ss = num(13, 2);
    if (v.back() == L'Z') {
        SYSTEMTIME u = {}, l = {}; u.wYear = (WORD)y; u.wMonth = (WORD)mo; u.wDay = (WORD)d; u.wHour = (WORD)hh; u.wMinute = (WORD)mi; u.wSecond = (WORD)ss;
        if (SystemTimeToTzSpecificLocalTime(nullptr, &u, &l)) return TicksOf(l.wYear, l.wMonth, l.wDay, l.wHour, l.wMinute, l.wSecond);
    }
    return TicksOf(y, mo, d, hh, mi, ss);
}
static std::wstring IcsText(std::wstring t) {
    std::wstring o;
    for (size_t i = 0; i < t.size(); ++i) {
        if (t[i] == L'\\' && i + 1 < t.size()) { const wchar_t c = t[++i]; o += (c == L'n' || c == L'N') ? L' ' : c; }
        else o += t[i];
    }
    return o;
}
struct RawEv { long long start = 0, end = 0, recurId = 0; bool allDay = false, cancelled = false; std::wstring title, loc, rrule, uid; std::vector<long long> ex; };
static void ExpandRaw(const RawEv& e, long long rs, long long re, const std::vector<std::pair<std::wstring, long long>>& overrides, std::vector<CalEvent>& out) {
    long long dur = e.end > e.start ? e.end - e.start : (e.allDay ? kDay : 0);
    auto add = [&](long long st) {
        for (long long x : e.ex) if (x == st || (e.allDay && x / kDay == st / kDay)) return;
        for (const auto& o : overrides) if (o.first == e.uid && !e.uid.empty() && (o.second == st || (e.allDay && o.second / kDay == st / kDay))) return;
        if (st + dur < rs || st > re) return;
        CalEvent c; c.start = st; c.end = st + dur; c.allDay = e.allDay; c.title = e.title; c.loc = e.loc; out.push_back(c);
    };
    if (e.rrule.empty()) { add(e.start); return; }
    std::map<std::wstring, std::wstring> rr; { size_t st = 0; const std::wstring& r = e.rrule; for (size_t i = 0; i <= r.size(); ++i) if (i == r.size() || r[i] == L';') { const std::wstring kv = r.substr(st, i - st); const size_t q = kv.find(L'='); if (q != std::wstring::npos) rr[kv.substr(0, q)] = kv.substr(q + 1); st = i + 1; } }
    const std::wstring freq = rr[L"FREQ"];
    const int interval = rr.count(L"INTERVAL") ? std::max(1, (int)wcstol(rr[L"INTERVAL"].c_str(), nullptr, 10)) : 1;
    const int count = rr.count(L"COUNT") ? (int)wcstol(rr[L"COUNT"].c_str(), nullptr, 10) : 0;
    long long until = 0; if (rr.count(L"UNTIL")) until = ParseIcsTime(rr[L"UNTIL"], nullptr);
    if (until && rr[L"UNTIL"].size() == 8) until += kDay - 1;
    struct BD { int ord, wd; }; std::vector<BD> byday;
    if (rr.count(L"BYDAY")) {
        const std::wstring& b = rr[L"BYDAY"]; size_t st = 0;
        for (size_t i = 0; i <= b.size(); ++i) if (i == b.size() || b[i] == L',') {
            std::wstring t = b.substr(st, i - st); st = i + 1;
            if (t.size() < 2) continue;
            const std::wstring dn = t.substr(t.size() - 2); const std::wstring on = t.substr(0, t.size() - 2);
            static const wchar_t* names[] = {L"SU", L"MO", L"TU", L"WE", L"TH", L"FR", L"SA"};
            int wd = -1; for (int k = 0; k < 7; ++k) if (dn == names[k]) wd = k;
            if (wd >= 0) byday.push_back({on.empty() ? 0 : (int)wcstol(on.c_str(), nullptr, 10), wd});
        }
    }
    const int bymd = rr.count(L"BYMONTHDAY") ? (int)wcstol(rr[L"BYMONTHDAY"].c_str(), nullptr, 10) : 0;
    const long long tod = e.start % kDay, sIdx = e.start / kDay;
    const SYSTEMTIME s0 = FromTicks(e.start);
    int emitted = 0; bool stop = false;
    auto emit = [&](long long dayIdx) {
        const long long st = dayIdx * kDay + tod;
        if (st < e.start) return;
        if (stop) return;
        if ((count && emitted >= count) || (until && st > until) || st > re) { stop = true; return; }
        ++emitted; add(st);
    };
    for (int k = 0; k < 4000 && !stop; ++k) {
        if (freq == L"DAILY") emit(sIdx + (long long)k * interval);
        else if (freq == L"WEEKLY") {
            const long long mon = sIdx - sIdx % 7 + (long long)k * interval * 7;
            std::vector<int> offs;
            if (byday.empty()) offs.push_back((int)(sIdx % 7)); else for (const auto& b : byday) offs.push_back((b.wd + 6) % 7);
            std::sort(offs.begin(), offs.end());
            for (int o : offs) emit(mon + o);
        } else if (freq == L"MONTHLY" || freq == L"YEARLY") {
            int y = s0.wYear, m = s0.wMonth;
            if (freq == L"MONTHLY") { const int tm = (m - 1) + k * interval; y += tm / 12; m = tm % 12 + 1; }
            else y += k * interval;
            if (freq == L"YEARLY") m = s0.wMonth;
            const int dim = DimOf(y, m);
            if (!byday.empty() && freq == L"MONTHLY") {
                std::vector<long long> days;
                for (const auto& b : byday) {
                    std::vector<int> match;
                    for (int d = 1; d <= dim; ++d) if (WdayOfDayIdx(TicksOf(y, m, d) / kDay) == b.wd) match.push_back(d);
                    if (b.ord == 0) for (int d : match) days.push_back(TicksOf(y, m, d) / kDay);
                    else { const int i = b.ord > 0 ? b.ord - 1 : (int)match.size() + b.ord; if (i >= 0 && i < (int)match.size()) days.push_back(TicksOf(y, m, match[i]) / kDay); }
                }
                std::sort(days.begin(), days.end()); for (long long dIdx : days) emit(dIdx);
            } else {
                const int d = freq == L"MONTHLY" && bymd ? (bymd < 0 ? dim + bymd + 1 : bymd) : s0.wDay;
                if (d >= 1 && d <= dim) emit(TicksOf(y, m, d) / kDay);
            }
        } else { add(e.start); break; }
        if (!stop && (sIdx + (long long)k * 28) * kDay > re + 400 * kDay) break;
    }
}
static void ParseIcs(const std::string& raw, long long rs, long long re, std::vector<CalEvent>& out) {
    std::string txt = raw;
    std::vector<std::string> lines; { std::string cur; for (size_t i = 0; i < txt.size(); ++i) { const char c = txt[i]; if (c == '\r') continue; if (c == '\n') { lines.push_back(cur); cur.clear(); } else cur += c; } if (!cur.empty()) lines.push_back(cur); }
    std::vector<std::string> un;  // unfold
    for (const auto& l : lines) { if (!l.empty() && (l[0] == ' ' || l[0] == '\t') && !un.empty()) un.back() += l.substr(1); else un.push_back(l); }
    std::vector<RawEv> evs; std::vector<std::pair<std::wstring, long long>> overrides;
    RawEv cur; bool in = false;
    for (const auto& l : un) {
        if (l == "BEGIN:VEVENT") { in = true; cur = RawEv(); continue; }
        if (l == "END:VEVENT") { if (in && cur.start) { if (cur.recurId) overrides.push_back({cur.uid, cur.recurId}); if (!cur.cancelled) evs.push_back(cur); } in = false; continue; }
        if (!in) continue;
        const size_t colon = l.find(':'); if (colon == std::string::npos) continue;
        std::string name = l.substr(0, colon); const std::wstring val = Utf8ToW(l.c_str() + colon + 1, (int)(l.size() - colon - 1));
        const size_t semi = name.find(';'); if (semi != std::string::npos) name.resize(semi);
        for (auto& ch : name) ch = (char)toupper((unsigned char)ch);
        if (name == "DTSTART") cur.start = ParseIcsTime(val, &cur.allDay);
        else if (name == "DTEND") cur.end = ParseIcsTime(val, nullptr);
        else if (name == "DURATION" && !cur.end && cur.start) {  // PnDTnHnMnS (basic)
            long long secs = 0; long n = 0; bool tpart = false;
            for (wchar_t c : val) { if (c >= L'0' && c <= L'9') n = n * 10 + (c - L'0'); else { if (c == L'T') tpart = true; else if (c == L'W') secs += n * 604800; else if (c == L'D') secs += n * 86400; else if (c == L'H') secs += n * 3600; else if (c == L'M' && tpart) secs += n * 60; else if (c == L'S') secs += n; n = 0; } }
            cur.end = cur.start + secs * 10000000LL;
        }
        else if (name == "SUMMARY") cur.title = IcsText(val);
        else if (name == "LOCATION") cur.loc = IcsText(val);
        else if (name == "RRULE") cur.rrule = val;
        else if (name == "UID") cur.uid = val;
        else if (name == "STATUS") cur.cancelled = val == L"CANCELLED";
        else if (name == "RECURRENCE-ID") cur.recurId = ParseIcsTime(val, nullptr);
        else if (name == "EXDATE") { size_t st = 0; for (size_t i = 0; i <= val.size(); ++i) if (i == val.size() || val[i] == L',') { const long long t = ParseIcsTime(val.substr(st, i - st), nullptr); if (t) cur.ex.push_back(t); st = i + 1; } }
    }
    for (const auto& e : evs) ExpandRaw(e, rs, re, overrides, out);
    std::sort(out.begin(), out.end(), [](const CalEvent& a, const CalEvent& b) { return a.start < b.start; });
}
static bool HttpGet(const std::wstring& url, std::string& body, std::wstring& err) {
    static HMODULE m = LoadLibraryExW(L"winhttp.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!m) { err = L"WinHTTP is not available"; return false; }
#define WH(n) static auto n##_ = reinterpret_cast<decltype(&n)>(GetProcAddress(m, #n)); if (!n##_) { err = L"WinHTTP is incomplete"; return false; }
    WH(WinHttpOpen) WH(WinHttpConnect) WH(WinHttpOpenRequest) WH(WinHttpSendRequest) WH(WinHttpReceiveResponse) WH(WinHttpQueryHeaders) WH(WinHttpReadData) WH(WinHttpCloseHandle) WH(WinHttpCrackUrl) WH(WinHttpSetTimeouts)
#undef WH
    wchar_t host[256] = {}, path[2048] = {};
    URL_COMPONENTS uc = {}; uc.dwStructSize = sizeof(uc); uc.lpszHostName = host; uc.dwHostNameLength = 256; uc.lpszUrlPath = path; uc.dwUrlPathLength = 2048; uc.dwExtraInfoLength = (DWORD)-1;
    std::wstring u = url;
    if (!WinHttpCrackUrl_(u.c_str(), (DWORD)u.size(), 0, &uc)) { err = L"Invalid URL"; return false; }
    std::wstring full = std::wstring(path, uc.dwUrlPathLength); if (uc.lpszExtraInfo && uc.dwExtraInfoLength) full.append(uc.lpszExtraInfo, uc.dwExtraInfoLength);
    HINTERNET ses = WinHttpOpen_(L"MacDock/0.2", 0 /*DEFAULT_PROXY*/, nullptr, nullptr, 0);
    if (!ses) { err = L"Network error"; return false; }
    WinHttpSetTimeouts_(ses, 5000, 5000, 5000, 8000);
    bool ok = false;
    HINTERNET con = WinHttpConnect_(ses, std::wstring(host, uc.dwHostNameLength).c_str(), uc.nPort, 0);
    if (con) {
        HINTERNET rq = WinHttpOpenRequest_(con, L"GET", full.c_str(), nullptr, nullptr, nullptr, uc.nScheme == INTERNET_SCHEME_HTTPS ? WINHTTP_FLAG_SECURE : 0);
        if (rq) {
            if (WinHttpSendRequest_(rq, nullptr, 0, nullptr, 0, 0, 0) && WinHttpReceiveResponse_(rq, nullptr)) {
                DWORD code = 0, sz = sizeof(code);
                WinHttpQueryHeaders_(rq, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, nullptr, &code, &sz, nullptr);
                if (code == 200) {
                    char buf[8192]; DWORD n = 0; ok = true;
                    while (!g_stopping && WinHttpReadData_(rq, buf, sizeof(buf), &n) && n) { body.append(buf, n); if (body.size() > 6u * 1024 * 1024) { err = L"Calendar file is too large"; ok = false; break; } }
                } else err = L"HTTP " + std::to_wstring(code);
            } else err = L"Could not connect";
            WinHttpCloseHandle_(rq);
        }
        WinHttpCloseHandle_(con);
    }
    WinHttpCloseHandle_(ses);
    return ok;
}
static COLORREF ParseHexColor(const std::wstring& t, COLORREF def) {
    if (t.size() != 7 || t[0] != L'#') return def;
    wchar_t* e = nullptr; const unsigned long v = wcstoul(t.c_str() + 1, &e, 16);
    if (!e || *e) return def;
    return RGB((v >> 16) & 255, (v >> 8) & 255, v & 255);
}
static std::wstring UrlHost(const std::wstring& u) {   // host only: a private token in the path/query must never be shown
    size_t a = u.find(L"://"); a = a == std::wstring::npos ? 0 : a + 3;
    size_t b = u.find_first_of(L"/?#", a); return u.substr(a, b == std::wstring::npos ? std::wstring::npos : b - a);
}
static std::wstring NormUrl(std::wstring u) {
    while (!u.empty() && iswspace(u.front())) u.erase(u.begin());
    while (!u.empty() && iswspace(u.back())) u.pop_back();
    if (u.compare(0, 9, L"webcal://") == 0) u = L"https://" + u.substr(9);
    else if (u.compare(0, 10, L"webcals://") == 0) u = L"https://" + u.substr(10);
    return u;
}
static void BuildCalSources() {   // rebuild from settings; keep cached events/status of sources whose URL did not change
    std::vector<CalSrc> n;
    static const COLORREF pal[] = {RGB(10, 132, 255), RGB(48, 209, 88), RGB(255, 159, 10), RGB(191, 90, 242), RGB(255, 69, 58), RGB(100, 210, 255)};
    for (int i = 1; i <= 4; ++i) {
        const std::wstring k = L"cal" + std::to_wstring(i);
        const std::wstring url = NormUrl(StrSetting((k + L"Url").c_str()));
        if (url.empty()) continue;
        CalSrc c; c.url = url; c.host = UrlHost(url);
        c.name = StrSetting((k + L"Name").c_str()); if (c.name.empty()) c.name = c.host.empty() ? L"Calendar " + std::to_wstring(i) : c.host;
        c.color = ParseHexColor(StrSetting((k + L"Color").c_str()), pal[(i - 1) % 6]);
        c.enabled = Wh_GetIntSetting((k + L"Enabled").c_str()) != 0;
        n.push_back(std::move(c));
    }
    {   // legacy comma-separated icsUrl: each link is its own source
        const std::wstring leg = StrSetting(L"icsUrl"); size_t st = 0; int li = 0;
        for (size_t i = 0; i <= leg.size(); ++i) if (i == leg.size() || leg[i] == L',' || leg[i] == L' ' || leg[i] == L';' || leg[i] == L'\n') {
            const std::wstring u = NormUrl(leg.substr(st, i - st)); st = i + 1;
            if (u.empty()) continue;
            CalSrc c; c.url = u; c.host = UrlHost(u); ++li;
            c.name = c.host.empty() ? L"Calendar" : c.host; c.color = pal[(4 + li - 1) % 6]; c.enabled = true;
            n.push_back(std::move(c));
        }
    }
    for (size_t i = 0; i < n.size(); ++i) {
        if (PrefGet((L"calOn" + std::to_wstring(i)).c_str(), 1) == 0) n[i].enabled = false;
        for (auto& o : g_srcs) if (o.url == n[i].url) { n[i].ev = o.ev; n[i].ok = o.ok; n[i].loaded = o.loaded; n[i].status = o.status; n[i].count = o.count; break; }
    }
    g_srcs.swap(n);
}
static void MergeCal() {
    g_events.clear();
    for (size_t i = 0; i < g_srcs.size(); ++i) if (g_srcs[i].enabled) for (auto e : g_srcs[i].ev) { e.src = (int)i; g_events.push_back(e); }
    std::sort(g_events.begin(), g_events.end(), [](const CalEvent& a, const CalEvent& b) { return a.start < b.start; });
}
struct IcsJobSrc { int idx; std::wstring url; };
static DWORD WINAPI IcsThread(LPVOID p) {
    std::vector<IcsJobSrc>* jobs = static_cast<std::vector<IcsJobSrc>*>(p);
    IcsResult* res = new (std::nothrow) IcsResult();
    if (res) {
        const long long now = [] { SYSTEMTIME l; GetLocalTime(&l); return TicksOf(l.wYear, l.wMonth, l.wDay); }();
        for (const auto& j : *jobs) {
            if (g_stopping) break;
            SrcRes sr; sr.idx = j.idx; std::string body; std::wstring err;
            bool ok = false;
            for (int attempt = 0; attempt < 2 && !ok && !g_stopping; ++attempt) { body.clear(); err.clear(); ok = HttpGet(j.url, body, err); if (!ok) Sleep(1500); }   // bounded retry
            if (ok) {
                ParseIcs(body, now - 62 * kDay, now + 370 * kDay, sr.ev);
                SYSTEMTIME l; GetLocalTime(&l); wchar_t b[96]; swprintf(b, 96, L"%d events - updated %02d:%02d", (int)sr.ev.size(), l.wHour, l.wMinute); sr.status = b; sr.ok = true;
            } else sr.status = L"Could not load: " + (err.empty() ? std::wstring(L"unknown error") : err);
            res->res.push_back(std::move(sr));
        }
        if (!g_stopping && g_ctl && PostMessageW(g_ctl, WM_MD_ICS, 0, (LPARAM)res)) res = nullptr;
        delete res;
    }
    delete jobs;
    InterlockedExchange(&g_icsBusy, 0);
    InterlockedDecrement(&g_icsThreads);
    return 0;
}
static void IcsKick(bool force) {
    BuildCalSources();
    MergeCal();
    if (g_srcs.empty()) { g_icsStatus.clear(); return; }
    if (g_stopping || g_icsBusy) return;
    if (!force && g_icsTick && GetTickCount64() - g_icsTick < 30ull * 60 * 1000) return;
    g_icsTick = GetTickCount64();
    auto* jobs = new (std::nothrow) std::vector<IcsJobSrc>(); if (!jobs) return;
    for (size_t i = 0; i < g_srcs.size(); ++i) if (g_srcs[i].enabled) { jobs->push_back({(int)i, g_srcs[i].url}); g_srcs[i].status = L"Updating..."; }
    if (jobs->empty()) { delete jobs; return; }
    g_icsStatus = L"Updating...";
    InterlockedExchange(&g_icsBusy, 1); InterlockedIncrement(&g_icsThreads);
    HANDLE th = CreateThread(nullptr, 0, IcsThread, jobs, 0, nullptr);
    if (th) CloseHandle(th); else { delete jobs; InterlockedExchange(&g_icsBusy, 0); InterlockedDecrement(&g_icsThreads); }
}
static bool EventOnDay(const CalEvent& e, long long d0) {
    const long long d1 = d0 + kDay;
    if (e.end > e.start) return e.start < d1 && e.end > d0;
    return e.start >= d0 && e.start < d1;
}
static bool HasEventsOn(int y, int m, int d) { const long long d0 = TicksOf(y, m, d); for (const auto& e : g_events) if (EventOnDay(e, d0)) return true; return false; }

// ---- Battery class driver (documented IOCTLs): capacity, cycle count, temperature, rate, voltage ----
// Declared locally (batclass.h is a WDK header). Read-only queries through the battery device interface; no EC / firmware access.
struct MdBattQuery { ULONG BatteryTag; ULONG InformationLevel; LONG AtRate; };
struct MdBattInfo { ULONG Capabilities; UCHAR Technology; UCHAR Reserved[3]; UCHAR Chemistry[4]; ULONG DesignedCapacity; ULONG FullChargedCapacity; ULONG DefaultAlert1; ULONG DefaultAlert2; ULONG CriticalBias; ULONG CycleCount; };
struct MdBattWait { ULONG BatteryTag; ULONG Timeout; ULONG PowerState; ULONG LowCapacity; ULONG HighCapacity; };
struct MdBattStatus { ULONG PowerState; ULONG Capacity; ULONG Voltage; LONG Rate; };
struct BattInfo {
    bool ok = false, relative = false;
    unsigned design = 0, full = 0, cycles = 0, voltage_mV = 0;
    int tempC10 = INT_MIN;      // tenths of a degree C, INT_MIN = not reported
    long rate_mW = 0; bool rateKnown = false;
    unsigned powerState = 0;
    wchar_t chem[8] = L"";
};
static BattInfo g_bi;
static ULONGLONG g_biTick;
// Wattage of the connected adapter is not exposed by any standard Windows API. A vendor provider could fill these; until then they stay 0 = unknown.
static int g_detectedW = 0, g_detectedMv = 0;
static void ReadBatteryClass() {
    g_biTick = GetTickCount64();
    BattInfo bi;
    static HMODULE sa = LoadLibraryExW(L"setupapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!sa) { g_bi = bi; return; }
    typedef HDEVINFO(WINAPI* PGetClassDevs)(const GUID*, PCWSTR, HWND, DWORD);
    typedef BOOL(WINAPI* PEnumIf)(HDEVINFO, PSP_DEVINFO_DATA, const GUID*, DWORD, PSP_DEVICE_INTERFACE_DATA);
    typedef BOOL(WINAPI* PGetDetail)(HDEVINFO, PSP_DEVICE_INTERFACE_DATA, PSP_DEVICE_INTERFACE_DETAIL_DATA_W, DWORD, PDWORD, PSP_DEVINFO_DATA);
    typedef BOOL(WINAPI* PDestroy)(HDEVINFO);
    static PGetClassDevs gcd = (PGetClassDevs)GetProcAddress(sa, "SetupDiGetClassDevsW");
    static PEnumIf eif = (PEnumIf)GetProcAddress(sa, "SetupDiEnumDeviceInterfaces");
    static PGetDetail gdt = (PGetDetail)GetProcAddress(sa, "SetupDiGetDeviceInterfaceDetailW");
    static PDestroy dst = (PDestroy)GetProcAddress(sa, "SetupDiDestroyDeviceInfoList");
    if (!gcd || !eif || !gdt || !dst) { g_bi = bi; return; }
    static const GUID guidBattery = {0x72631e54, 0x78a4, 0x11d0, {0xbc, 0xf7, 0x00, 0xaa, 0x00, 0xb7, 0xb3, 0x2a}};
    HDEVINFO set = gcd(&guidBattery, nullptr, nullptr, 0x2 | 0x10);  // DIGCF_PRESENT | DIGCF_DEVICEINTERFACE
    if (set == INVALID_HANDLE_VALUE) { g_bi = bi; return; }
    SP_DEVICE_INTERFACE_DATA did = {}; did.cbSize = sizeof(did);
    if (eif(set, nullptr, &guidBattery, 0, &did)) {
        DWORD need = 0; gdt(set, &did, nullptr, 0, &need, nullptr);
        std::vector<BYTE> buf(need ? need : 512);
        auto* det = reinterpret_cast<PSP_DEVICE_INTERFACE_DETAIL_DATA_W>(buf.data()); det->cbSize = sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA_W);
        if (gdt(set, &did, det, (DWORD)buf.size(), nullptr, nullptr)) {
            HANDLE h = CreateFileW(det->DevicePath, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
            if (h != INVALID_HANDLE_VALUE) {
                const DWORD IOCTL_TAG = CTL_CODE(0x29, 0x10, METHOD_BUFFERED, FILE_READ_ACCESS), IOCTL_INFO = CTL_CODE(0x29, 0x11, METHOD_BUFFERED, FILE_READ_ACCESS), IOCTL_STATUS = CTL_CODE(0x29, 0x13, METHOD_BUFFERED, FILE_READ_ACCESS);
                ULONG wait = 0, tag = 0; DWORD got = 0;
                if (DeviceIoControl(h, IOCTL_TAG, &wait, sizeof(wait), &tag, sizeof(tag), &got, nullptr) && tag) {
                    MdBattQuery q = {tag, 0, 0}; MdBattInfo info = {};
                    if (DeviceIoControl(h, IOCTL_INFO, &q, sizeof(q), &info, sizeof(info), &got, nullptr)) {
                        bi.ok = true; bi.relative = (info.Capabilities & 0x40000000) != 0;
                        bi.design = info.DesignedCapacity; bi.full = info.FullChargedCapacity; bi.cycles = info.CycleCount;
                        for (int i = 0; i < 4; ++i) bi.chem[i] = info.Chemistry[i] >= 32 && info.Chemistry[i] < 127 ? (wchar_t)info.Chemistry[i] : 0;
                    }
                    ULONG tk = 0; q.InformationLevel = 2;  // BatteryTemperature (tenths of a kelvin)
                    if (DeviceIoControl(h, IOCTL_INFO, &q, sizeof(q), &tk, sizeof(tk), &got, nullptr) && tk > 2000 && tk < 4000) bi.tempC10 = (int)tk - 2732;
                    MdBattWait w = {tag, 0, 0, 0, 0}; MdBattStatus bs = {};
                    if (DeviceIoControl(h, IOCTL_STATUS, &w, sizeof(w), &bs, sizeof(bs), &got, nullptr)) {
                        bi.powerState = bs.PowerState;
                        if (bs.Voltage != 0xFFFFFFFF) bi.voltage_mV = bs.Voltage;
                        if ((ULONG)bs.Rate != 0x80000000) { bi.rate_mW = bs.Rate; bi.rateKnown = true; }
                    }
                }
                CloseHandle(h);
            }
        }
    }
    dst(set);
    g_bi = bi;
}
enum ChargerState { CH_NONE, CH_INFO_UNAVAILABLE, CH_NOT_CHARGING, CH_LOW_WATTAGE, CH_LOW_VOLTAGE, CH_COMPATIBLE };
// Only conclusions backed by data are returned. Rated wattage (preference), negotiated wattage (unavailable here) and the battery's own charge rate stay separate.
static ChargerState EvalCharger(int expectedW, bool warnLow) {
    if (!g_s.ac) return CH_NONE;
    if (warnLow && g_detectedMv > 0 && g_detectedMv < 4500) return CH_LOW_VOLTAGE;
    if (warnLow && g_detectedW > 0 && expectedW > 0 && g_detectedW < expectedW) return CH_LOW_WATTAGE;
    if (g_detectedW > 0 && g_detectedW >= expectedW) return CH_COMPATIBLE;
    if (!g_s.charging && g_s.batt >= 0 && g_s.batt < 100 && !(g_bi.ok && (g_bi.powerState & 4))) return CH_NOT_CHARGING;
    return CH_INFO_UNAVAILABLE;
}
static bool ChargerWarns(ChargerState c) { return c == CH_LOW_WATTAGE || c == CH_LOW_VOLTAGE || (c == CH_NOT_CHARGING && g_s.batt >= 0 && g_s.batt <= 20); }

// ---- adaptive battery icon: level, charging / plugged in, battery saver, power mode ----
static COLORREF MixC(COLORREF a, COLORREF b, int pctB) {   // pctB percent of b
    return RGB((GetRValue(a) * (100 - pctB) + GetRValue(b) * pctB) / 100, (GetGValue(a) * (100 - pctB) + GetGValue(b) * pctB) / 100, (GetBValue(a) * (100 - pctB) + GetBValue(b) * pctB) / 100);
}
static void DrawBatteryIcon(HDC dc, RECT box, int pct, bool charging, bool ac, bool saver, COLORREF fg, COLORREF track) {
    // Rounded body with a hairline edge, a pill-shaped level inside, a rounded terminal and (when on power) a clean bolt. All anti-aliased through GDI+.
    const int h = box.bottom - box.top;
    const bool low = pct >= 0 && pct <= 20 && !ac;
    const COLORREF col = low ? g_t.bad : (charging || ac) ? g_t.good : saver ? RGB(240, 184, 48) : fg;
    const COLORREF edge = MixC(track, fg, 55);
    const int nubW = std::max(2, h / 5), nubH = std::max(3, h * 2 / 5);
    RECT body = {box.left, box.top, box.right - nubW - 1, box.bottom};
    const int rad = std::max(2, h * 3 / 10);
    const int ny = box.top + (h - nubH) / 2;
    RRect(dc, MkR(body.right + 1, ny, nubW, nubH), std::max(1, nubW / 2), edge);
    RRect(dc, body, rad, track, edge);
    const int pad = std::max(2, h / 7);
    RECT in = body; InflateRect(&in, -pad, -pad);
    const int iw = in.right - in.left;
    int fw = pct < 0 ? 0 : iw * std::clamp(pct, 0, 100) / 100;
    if (pct > 0) fw = std::max(fw, std::min(iw, std::max(3, (int)(in.bottom - in.top) / 2 + 1)));
    if (fw > 0) { RECT f = {in.left, in.top, in.left + fw, in.bottom}; RRect(dc, f, std::max(1, rad - pad), col); }
    const int cx = (body.left + body.right) / 2, cy = (body.top + body.bottom) / 2;
    const bool overFill = fw * 2 >= iw;   // is the centre of the icon on top of the level?
    const COLORREF mark = overFill ? (g_t.dark ? RGB(16, 20, 24) : RGB(255, 255, 255)) : fg;
    if (charging || ac) {  // lightning bolt
        const float k = h * 0.40f;
        GxPtF pt[6] = {{cx + 0.25f * k, cy - 1.0f * k}, {cx - 0.62f * k, cy + 0.12f * k}, {cx - 0.06f * k, cy + 0.12f * k}, {cx - 0.25f * k, cy + 1.0f * k}, {cx + 0.62f * k, cy - 0.12f * k}, {cx + 0.06f * k, cy - 0.12f * k}};
        void* br = nullptr;
        if (g_gx && g_gxdc == dc && gxa.Brush(Argb(mark), &br) == 0) { gxa.PolyFillF(g_gx, br, pt, 6, 0); gxa.DelBrush(br); }
        else {
            POINT ip[6]; for (int i = 0; i < 6; ++i) ip[i] = {(LONG)std::lround(pt[i].x), (LONG)std::lround(pt[i].y)};
            HBRUSH hb = CreateSolidBrush(mark); HPEN hp = CreatePen(PS_SOLID, 1, mark);
            HGDIOBJ ob = SelectObject(dc, hb), op = SelectObject(dc, hp);
            Polygon(dc, ip, 6);
            SelectObject(dc, ob); SelectObject(dc, op); DeleteObject(hb); DeleteObject(hp);
        }
    } else if (saver) {  // small plus (battery saver)
        const int u = std::max(2, h / 5);
        RRect(dc, MkR(cx - u, cy - 1, 2 * u + 1, 2), 1, mark); RRect(dc, MkR(cx - 1, cy - u, 2, 2 * u + 1), 1, mark);
    }
}

// ---- output devices (render endpoints) + default switching ----
struct AudDev { std::wstring id, name; bool def = false; };
static std::vector<AudDev> g_adev;
static void RefreshAudioDevices() {
    g_adev.clear();
    IMMDeviceEnumerator* e = nullptr;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, __uuidof(IMMDeviceEnumerator), (void**)&e)) || !e) return;
    std::wstring defId;
    IMMDevice* d = nullptr;
    if (SUCCEEDED(e->GetDefaultAudioEndpoint(eRender, eConsole, &d)) && d) { LPWSTR id = nullptr; if (SUCCEEDED(d->GetId(&id)) && id) { defId = id; CoTaskMemFree(id); } d->Release(); }
    IMMDeviceCollection* col = nullptr;
    if (SUCCEEDED(e->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE, &col)) && col) {
        UINT n = 0; col->GetCount(&n);
        for (UINT i = 0; i < n && i < 16; ++i) {
            IMMDevice* dev = nullptr;
            if (FAILED(col->Item(i, &dev)) || !dev) continue;
            AudDev ad; LPWSTR id = nullptr;
            if (SUCCEEDED(dev->GetId(&id)) && id) { ad.id = id; CoTaskMemFree(id); }
            IPropertyStore* ps = nullptr;
            if (SUCCEEDED(dev->OpenPropertyStore(STGM_READ, &ps)) && ps) {
                PROPVARIANT pv; PropVariantInit(&pv);
                if (SUCCEEDED(ps->GetValue(kPkeyFriendlyName, &pv)) && pv.vt == VT_LPWSTR && pv.pwszVal) ad.name = pv.pwszVal;
                PropVariantClear(&pv); ps->Release();
            }
            ad.def = ad.id == defId;
            if (!ad.id.empty()) g_adev.push_back(ad);
            dev->Release();
        }
        col->Release();
    }
    e->Release();
}
static bool SetDefaultAudio(const std::wstring& id) {
    // IPolicyConfig is the interface the Windows Sound settings use; it is not in the public SDK, so it is called through its vtable.
    static const GUID clsid = {0x870af99c, 0x171d, 0x4f9e, {0xaf, 0x0d, 0xe6, 0x3d, 0xf4, 0x0c, 0x2b, 0xc9}};
    static const GUID iid = {0xf8679f50, 0x850a, 0x41cf, {0x9c, 0x72, 0x43, 0x0f, 0x29, 0x02, 0x90, 0xc8}};
    void* pc = nullptr;
    if (FAILED(CoCreateInstance(clsid, nullptr, CLSCTX_ALL, iid, &pc)) || !pc) return false;
    typedef HRESULT(STDMETHODCALLTYPE* SetDefFn)(void*, LPCWSTR, ERole);
    typedef ULONG(STDMETHODCALLTYPE* RelFn)(void*);
    void** vt = *reinterpret_cast<void***>(pc);
    SetDefFn fn = reinterpret_cast<SetDefFn>(vt[13]);
    bool ok = true;
    for (ERole role : {eConsole, eMultimedia, eCommunications}) if (FAILED(fn(pc, id.c_str(), role))) ok = false;
    reinterpret_cast<RelFn>(vt[2])(pc);
    return ok;
}
static void SetPowerOverlay(int mode) {  // 0 = best efficiency, 1 = balanced, 2 = best performance
    typedef DWORD(WINAPI* PSetOverlay)(GUID);
    static PSetOverlay so = [] { HMODULE m = LoadLibraryExW(L"powrprof.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32); return m ? (PSetOverlay)GetProcAddress(m, "PowerSetActiveOverlayScheme") : nullptr; }();
    if (!so) return;
    static const GUID eff = {0x961cc777, 0x2547, 0x4f9d, {0x81, 0x74, 0x7d, 0x86, 0x18, 0x1b, 0x8a, 0x7a}};
    static const GUID perf = {0xded574b5, 0x45a0, 0x4f42, {0x87, 0x37, 0x46, 0x34, 0x5c, 0x09, 0xc2, 0x38}};
    static const GUID bal = {};
    so(mode == 0 ? eff : mode == 2 ? perf : bal);
}

struct WInfo { std::wstring text, glyph, tip; int pop = P_NONE; bool mono = false, show = false, spark = false, dim = false, toggles = false, battery = false, quick = false, qW = false, qB = false, qS = false; int sparkW = 0, quickN = 0; };

static WInfo WidgetInfo(const std::wstring& n) {
    WInfo w; wchar_t b[160], a[40], c[40];
    if (n == L"cpu") {
        w.show = g_c.sys; w.pop = P_CPU; swprintf(b, 160, L"%.0f%%", g_s.cpu); w.text = b; w.glyph = L"\x01";
        w.tip = L"CPU usage: " + std::to_wstring((int)g_s.cpu) + L"%";
    } else if (n == L"ram") {
        w.show = g_c.sys; w.pop = P_MEM; swprintf(b, 160, L"%.0f%%", g_s.ramPct); w.text = b; w.glyph = L"\x01";
        FmtBytes(g_s.ramUsed, a, 40); FmtBytes(g_s.ramTotal, c, 40); swprintf(b, 160, L"Memory: %ls of %ls in use", a, c); w.tip = b;
    } else if (n == L"gpu") {
        w.show = g_c.sys && g_s.gpuOk; w.pop = P_GPU; swprintf(b, 160, L"%.0f%%", g_s.gpu); w.text = b; w.glyph = L"\x01"; w.tip = L"GPU 3D engine usage";
    } else if (n == L"net") {
        w.show = g_c.net; w.pop = P_NET;
        FmtRateShort(g_s.down, a, 40); FmtRateShort(g_s.up, c, 40);
        const int f = g_c.netFormat;
        if (!g_s.online) { w.glyph = L"\x01"; w.dim = true; if (f >= 1) w.text = L"Offline"; }
        else if (f == 0) w.glyph = L"\x01";
        else if (f == 1) { swprintf(b, 160, L"↓ %ls", a); w.text = b; }
        else if (f == 2) { swprintf(b, 160, L"↓%ls ↑%ls", a, c); w.text = b; }
        else if (f == 3) { w.spark = true; w.sparkW = 46; }
        else { swprintf(b, 160, L"↓%ls ↑%ls", a, c); w.text = b; w.spark = true; w.sparkW = 38; }
        FmtRate(g_s.down, a, 40); FmtRate(g_s.up, c, 40);
        swprintf(b, 160, L"Network: down %ls, up %ls", a, c); w.tip = b;
    } else if (n == L"battery") {
        w.show = g_c.sys && g_s.batt >= 0; w.pop = P_BATT;
        w.battery = true;
        swprintf(b, 160, L"%d%%", g_s.batt); w.text = b;
        swprintf(b, 160, L"Battery %d%%%ls", g_s.batt, g_s.charging ? L" (charging)" : g_s.ac ? L" (plugged in)" : L""); w.tip = b;
    } else if (n == L"wifi") {
        w.show = g_wlan != nullptr || g_s.wifiOn; w.pop = P_WIFI; w.glyph = L"\x01"; w.dim = !g_s.wifiOn;
        if (g_s.wifiOn) swprintf(b, 160, L"Wi-Fi: %ls (%d%%)", g_s.ssid, g_s.wifiQ); else swprintf(b, 160, L"Wi-Fi: %ls", g_s.wifiRadio ? L"not connected" : L"off");
        w.tip = b;
    } else if (n == L"bluetooth") {
        w.show = g_s.btPresent || g_s.btRadio >= 0; w.pop = P_BT; w.glyph = L"\x01"; w.dim = g_s.btRadio == 0 || g_s.btDevices.empty();
        if (g_s.btRadio == 0) w.tip = L"Bluetooth: off"; else { swprintf(b, 160, L"Bluetooth: %d connected", (int)g_s.btDevices.size()); w.tip = b; }
    } else if (n == L"sound") {
        w.show = g_s.vol >= 0; w.pop = P_CC; w.glyph = L"\x01"; w.dim = g_s.mute;
        swprintf(b, 160, L"Volume %d%%%ls", (int)(g_s.vol * 100 + 0.5f), g_s.mute ? L" (muted)" : L""); w.tip = b;
    } else if (n == L"quick") {   // Wi-Fi + Bluetooth + sound in one item: a single trigger for the Control Center
        w.show = true; w.pop = P_CC; w.quick = true;
        w.qW = WidgetListed(L"wifi") && (g_wlan != nullptr || g_s.wifiOn);
        w.qB = WidgetListed(L"bluetooth") && (g_s.btPresent || g_s.btRadio >= 0);
        w.qS = WidgetListed(L"sound") && g_s.vol >= 0;
        w.quickN = std::max(1, (w.qW ? 1 : 0) + (w.qB ? 1 : 0) + (w.qS ? 1 : 0));
        std::wstring t = L"Control Center";
        if (w.qW) t += std::wstring(L"  -  Wi-Fi: ") + (g_s.wifiOn ? g_s.ssid : g_s.wifiRadio ? L"not connected" : L"off");
        if (w.qB) t += g_s.btRadio == 0 ? L"  -  Bluetooth: off" : (L"  -  Bluetooth: " + std::to_wstring(g_s.btDevices.size()) + L" connected");
        if (w.qS) t += L"  -  Volume " + std::to_wstring((int)(g_s.vol * 100 + 0.5f)) + L"%" + (g_s.mute ? L" (muted)" : L"");
        w.tip = t;
    } else if (n == L"disk") {
        w.show = g_c.sys && !g_s.drives.empty(); w.pop = P_DISK;
        if (w.show) { const DriveInfo& d = g_s.drives[0]; swprintf(b, 160, L"%.0f%%", d.total > 0 ? 100.0 * (d.total - d.free) / d.total : 0.0); w.text = b; w.glyph = L"\x01"; w.tip = L"Storage usage (system drive)"; }
    } else if (n == L"notif") {
        w.show = true; w.pop = P_NOTIF; w.glyph = L"\x01";
        w.tip = g_s.dnd ? L"Calendar & notifications - Do Not Disturb is on" : !g_notifs.empty() ? (L"Calendar & notifications - " + std::to_wstring(g_notifs.size()) + L" new") : L"Calendar & notifications";
    } else if (n == L"control") {
        w.show = true; w.pop = P_CC; w.toggles = true; w.tip = L"Control Center";
    } else if (n == L"clock") {
        w.show = true; w.pop = P_NOTIF; w.glyph = L"\x01";   // calendar icon (with the notification badge) + date and time
        SYSTEMTIME st; GetLocalTime(&st);
        wchar_t d[48], t[24];
        GetDateFormatW(LOCALE_USER_DEFAULT, 0, &st, L"ddd d MMM", d, 48);
        GetTimeFormatW(LOCALE_USER_DEFAULT, 0, &st, g_c.use24h ? L"HH:mm" : L"h:mm tt", t, 24);
        swprintf(b, 160, L"%ls  %ls", d, t); w.text = b;
        GetDateFormatW(LOCALE_USER_DEFAULT, DATE_LONGDATE, &st, nullptr, d, 48); w.tip = d;
        if (!g_notifs.empty()) w.tip += L"  -  " + std::to_wstring(g_notifs.size()) + L" notification" + (g_notifs.size() > 1 ? L"s" : L"") + (g_s.dnd ? L" (Do Not Disturb)" : L"");
    }
    w.mono = n == L"cpu" || n == L"ram" || n == L"gpu" || n == L"net" || n == L"disk";
    return w;
}

static void DrawSpark(HDC dc, RECT r, const Ring& a, const Ring& b, bool two, COLORREF ca, COLORREF cb) {
    float mx = 1024.f;
    for (int i = 0; i < a.n; ++i) mx = std::max(mx, a.At(i));
    if (two) for (int i = 0; i < b.n; ++i) mx = std::max(mx, b.At(i));
    const int w = r.right - r.left, h = r.bottom - r.top;
    for (int pass = 0; pass < (two ? 2 : 1); ++pass) {
        const Ring& s2 = pass ? b : a;
        const int cnt = std::min(s2.n, std::max(2, w / 2));
        std::vector<POINT> pts;
        for (int i = 0; i < cnt; ++i) {
            const int idx = s2.n - cnt + i;
            pts.push_back({r.left + (cnt <= 1 ? 0 : i * (w - 1) / (cnt - 1)), r.bottom - 1 - (int)(std::min(1.f, s2.At(idx) / mx) * (h - 2))});
        }
        if (GxSeries(dc, pts, r.bottom, pass ? cb : ca, 1.4f, false)) continue;
        HPEN p = CreatePen(PS_SOLID, std::max(1, S(1)), pass ? cb : ca);
        HGDIOBJ op = SelectObject(dc, p);
        for (size_t i = 0; i < pts.size(); ++i) { if (i == 0) MoveToEx(dc, pts[i].x, pts[i].y, nullptr); else LineTo(dc, pts[i].x, pts[i].y); }
        SelectObject(dc, op); DeleteObject(p);
    }
}

static void DrawControlGlyph(HDC dc, RECT r, COLORREF c) {   // Control Center: Lucide "sliders-horizontal"
    DrawVecIcon(dc, LU_SLIDERS, r, c, S(16));
}

// Shared icons: Lucide (see above). Old VI_* names are kept as aliases.
enum { VI_CHEV_R = LU_CHEV_R, VI_CHEV_L = LU_CHEV_L, VI_CHEV_U = LU_CHEV_U, VI_CHEV_D = LU_CHEV_D, VI_ARR_L = LU_ARR_L, VI_ARR_R = LU_ARR_R, VI_EXT = LU_EXT, VI_DOT = LU_DOT,
       VI_WIFI = LU_WIFI, VI_BT = LU_BT, VI_SPK = LU_SPK, VI_SPKX = LU_SPK_X, VI_GEAR = LU_GEAR, VI_INFO = LU_INFO, VI_CPU = LU_CPU, VI_RAM = LU_RAM, VI_GPU = LU_GPU, VI_DISK = LU_DISK,
       VI_NET = LU_NET, VI_PLAY = LU_PLAY, VI_PAUSE = LU_PAUSE, VI_PREV = LU_PREV, VI_NEXT = LU_NEXT, VI_SUN = LU_SUN, VI_BELL = LU_BELL };
static void DrawVecIcon(HDC dc, int kind, RECT rc, COLORREF c, int px) {
    const float cx = (rc.left + rc.right) / 2.f, cy = (rc.top + rc.bottom) / 2.f;
    if (px <= 0) px = std::max<int>(S(12), (int)std::lround(std::min<int>(rc.right - rc.left, rc.bottom - rc.top) * 0.58));
    if (!g_gx || g_gxdc != dc) {   // no GDI+: plain text for the few icons that have a sensible one
        const wchar_t* t = kind == LU_CHEV_L || kind == LU_ARR_L ? L"<" : kind == LU_CHEV_R || kind == LU_ARR_R ? L">" : kind == LU_CHEV_U ? L"^" : kind == LU_CHEV_D ? L"v" : nullptr;
        if (t) DT(dc, g_fb, c, t, rc, DT_CENTER | DT_VCENTER);
        return;
    }
    DrawLucide(dc, kind, cx, cy, (float)px, c);
}
static void BarPaint(HDC dc, int W, int H) {
    Fill(dc, MkR(0, 0, W, H), g_t.bar);
    Fill(dc, MkR(0, H - 1, W, 1), g_t.border);
    g_items.clear();
    const int pad = S(8), gap = S(2), ih = H - S(6), iy = S(3);
    auto itemBg = [&](const RECT& r, int idx, bool active) {
        if (active) RRect(dc, r, S(tok::kRadiusItem), g_t.active);
        else if (idx == g_hot) RRect(dc, r, S(tok::kRadiusItem), g_down == idx ? g_t.active : g_t.hover);
    };

    // ---- right: widgets (laid out right-to-left)
    // Layout contract: [dynamic: disk, CPU, RAM, GPU, network] | [stable: sound, Bluetooth, Wi-Fi, battery, notifications, Control Center] | clock.
    // Every slot has a reserved width (the widest value it can show), so a changing number never moves its neighbours.
    // Hiding an indicator in Preferences removes its slot; a mere status change keeps it.
    struct RW { std::wstring name; WInfo w; int width; int grp; int textW; };
    std::vector<RW> rw;
    {
        static const wchar_t* kDyn[] = {L"disk", L"cpu", L"ram", L"gpu", L"net"};
        std::vector<std::pair<std::wstring, int>> names;
        for (const wchar_t* n : kDyn) if (WidgetListed(n)) names.push_back({n, 0});
        if (WidgetListed(L"wifi") || WidgetListed(L"bluetooth") || WidgetListed(L"sound") || WidgetListed(L"control")) names.push_back({L"quick", 1});
        if (WidgetListed(L"battery")) names.push_back({L"battery", 2});   // right next to the clock
        if (WidgetListed(L"clock")) names.push_back({L"clock", 2});
        for (const auto& nm : names) {
            WInfo w = WidgetInfo(nm.first);
            if (!w.show) continue;
            int wd = pad, textW = 0;
            if (w.battery) wd += S(24) + S(4);
            else if (!w.glyph.empty()) wd += S(16) + ((!w.text.empty() || nm.second == 0) ? S(4) : 0);
            if (!w.text.empty() || (nm.second == 0 && w.spark)) {
                textW = w.text.empty() ? 0 : TSize(dc, w.mono ? g_fmono : g_f, w.text.c_str()).cx;
                if (nm.second == 0) {  // reserve the widest value this indicator can show
                    const wchar_t* tpl = nm.first == L"net" ? (g_c.netFormat == 1 ? L"\u2193 999M" : L"\u2193999M \u2191999M") : L"100%";
                    if (!(nm.first == L"net" && (g_c.netFormat == 0 || g_c.netFormat == 3))) textW = std::max(textW, (int)TSize(dc, g_fmono, tpl).cx);
                } else if (nm.first == L"battery") textW = std::max(textW, (int)TSize(dc, g_f, L"100%").cx);
                else if (nm.first == L"clock") textW = std::max(textW, (int)TSize(dc, w.mono ? g_fmono : g_f, g_c.use24h ? L"Wed 28 Sep 88:88" : L"Wed 28 Sep 88:88 PM").cx);
                wd += textW;
            }
            if (w.spark) wd += S(w.sparkW) + (textW ? S(4) : 0);
            if (w.toggles) wd += S(16);
            if (w.quick) wd += w.quickN * S(16) + (w.quickN - 1) * S(6);
            rw.push_back({nm.first, w, wd, nm.second, textW});
        }
    }
    int rx = W - S(6);
    std::vector<int> rIdx;
    for (int i = (int)rw.size() - 1; i >= 0; --i) {
        if (i + 1 < (int)rw.size() && rw[i].grp != rw[i + 1].grp) {
            rx -= S(4);
            if (rw[i].grp == 0 && rw[i + 1].grp == 1) Fill(dc, MkR(rx - S(1), iy + S(6), 1, ih - S(12)), g_t.border);
            rx -= S(5);
        }
        RECT r = {rx - rw[i].width, iy, rx, iy + ih};
        Item it = {r, IT_WIDGET, rw[i].w.pop, i, rw[i].name, rw[i].w.tip};
        g_items.push_back(it);
        const int idx = (int)g_items.size() - 1;
        itemBg(r, idx, g_popKind == rw[i].w.pop && g_popKind != P_NONE && g_popKind != P_CC ? true : (g_popKind == P_CC && rw[i].w.pop == P_CC && (rw[i].name == L"quick")));
        int x = r.left + pad / 2 + S(1);
        const COLORREF fg = rw[i].w.dim ? g_t.dim : g_t.text;
        if (rw[i].w.toggles) { DrawControlGlyph(dc, r, fg); }
        else if (rw[i].w.quick) {
            const WInfo& q = rw[i].w;
            int qx = x; const int isz = S(16);
            auto ic = [&](int lid, COLORREF c) { RECT gr = {qx, r.top, qx + isz, r.bottom}; DrawVecIcon(dc, lid, gr, c, isz); qx += isz + S(6); };
            if (q.qW) ic((g_s.wifiOn || g_s.wifiRadio) ? LU_WIFI : LU_WIFI_OFF, g_s.wifiOn ? fg : g_t.dim);
            if (q.qB) ic(g_s.btRadio == 0 ? LU_BT_OFF : LU_BT, (g_s.btRadio == 0 || g_s.btDevices.empty()) ? g_t.dim : fg);
            if (q.qS) ic(g_s.mute ? LU_SPK_X : g_s.vol < 0.34f ? LU_SPK_LOW : LU_SPK, g_s.mute ? g_t.dim : fg);
            if (!q.qW && !q.qB && !q.qS) DrawControlGlyph(dc, r, fg);
        }
        else {
            if (rw[i].w.battery) { const int bh = S(11); RECT br = {x, (r.top + r.bottom - bh) / 2, x + S(22), (r.top + r.bottom + bh) / 2}; DrawBatteryIcon(dc, br, g_s.batt, g_s.charging, g_s.ac, g_s.saver, fg, g_t.bar);
                if (ChargerWarns(EvalCharger(PrefGet(L"chgW", 65), PrefGet(L"chgWarn", 1) != 0))) { Circle(dc, br.right, br.top, S(4), g_t.bad); }
                x += S(24) + S(4); }
            else if (!rw[i].w.glyph.empty()) { RECT gr = {x, r.top, x + S(16), r.bottom};
                const std::wstring& nmw = rw[i].name;
                int lid = LU_DOT;
                if (nmw == L"wifi") lid = (g_s.wifiOn || g_s.wifiRadio) ? LU_WIFI : LU_WIFI_OFF;
                else if (nmw == L"bluetooth") lid = g_s.btRadio == 0 ? LU_BT_OFF : LU_BT;
                else if (nmw == L"sound") lid = g_s.mute ? LU_SPK_X : g_s.vol < 0.34f ? LU_SPK_LOW : LU_SPK;
                else if (nmw == L"notif" || nmw == L"clock") lid = LU_CALENDAR;
                else if (nmw == L"net") lid = LU_NET;
                else if (nmw == L"cpu") lid = LU_CPU;
                else if (nmw == L"ram") lid = LU_RAM;
                else if (nmw == L"gpu") lid = LU_GPU;
                else if (nmw == L"disk") lid = LU_DISK;
                DrawVecIcon(dc, lid, gr, fg, S(16));
                if (nmw == L"clock" && !g_notifs.empty()) {   // badge dot on the calendar icon: there are notifications
                    const int bx = x + S(13), by = (r.top + r.bottom) / 2 - S(6);
                    Circle(dc, bx, by, S(5), g_t.bar); Circle(dc, bx, by, S(3), RGB(255, 69, 58));
                }
                x += S(16) + (rw[i].w.text.empty() ? 0 : S(4)); }
            if (!rw[i].w.text.empty()) {
                HFONT tf = rw[i].w.mono ? g_fmono : g_f;
                if (rw[i].grp != 1) { RECT tr = {x, r.top, x + rw[i].textW, r.bottom}; DT(dc, tf, fg, rw[i].w.text.c_str(), tr, DT_RIGHT | DT_VCENTER | DT_SINGLELINE); x += rw[i].textW + S(4); }   // right-aligned inside its reserved slot
                else { RECT tr = {x, r.top, r.right, r.bottom}; DT(dc, tf, fg, rw[i].w.text.c_str(), tr, DT_LEFT | DT_VCENTER); x += TSize(dc, tf, rw[i].w.text.c_str()).cx + S(4); }
            } else if (rw[i].grp != 1 && rw[i].textW) x += rw[i].textW + S(4);
            if (rw[i].w.spark) { RECT sr = {x, r.top + S(5), x + S(rw[i].w.sparkW), r.bottom - S(5)}; DrawSpark(dc, sr, hDown, hUp, true, g_t.cDown, g_t.cUp); }
        }
        rx = r.left - gap;
    }
    const int rightStart = rx;

    // ---- left
    int x = S(6);
    auto addLeft = [&](int kind, const wchar_t* glyph, int wd, const wchar_t* tip, int arg = 0) {
        RECT r = {x, iy, x + wd, iy + ih};
        g_items.push_back({r, kind, P_NONE, arg, L"", tip});
        const int idx = (int)g_items.size() - 1;
        itemBg(r, idx, kind == IT_MENU && g_popKind == P_PREFS);
        if (glyph) DT(dc, g_ficon, g_t.text, glyph, r, DT_CENTER | DT_VCENTER);
        x = r.right + gap;
    };
    {   // Windows logo (four panes) in place of the Apple logo
        const int x0 = x; addLeft(IT_MENU, nullptr, S(30), L"MacDock menu");
        const int u = S(5), g = std::max(1, S(1)), cxm = x0 + S(15), cym = iy + ih / 2;
        const COLORREF lc = g_t.text;
        Fill(dc, MkR(cxm - u - g / 2 - 1, cym - u - g / 2 - 1, u, u), lc); Fill(dc, MkR(cxm + g / 2 + 1, cym - u - g / 2 - 1, u, u), lc);
        Fill(dc, MkR(cxm - u - g / 2 - 1, cym + g / 2 + 1, u, u), lc); Fill(dc, MkR(cxm + g / 2 + 1, cym + g / 2 + 1, u, u), lc);
    }
    // app
    {
        const int iconW = g_appIcon ? S(16) + S(6) : 0;
        const int nameW = TSize(dc, g_fb, g_appName).cx;
        int wd = pad + iconW + nameW + pad / 2;
        const int maxApp = std::max(S(80), (rightStart - x) / 2);
        wd = std::min(wd, maxApp);
        RECT r = {x, iy, x + wd, iy + ih};
        g_items.push_back({r, IT_APP, P_NONE, 0, L"", g_appTitle[0] ? g_appTitle : g_appName});
        const int idx = (int)g_items.size() - 1;
        itemBg(r, idx, false);
        int tx = r.left + pad / 2 + S(1);
        if (g_appIcon) { DrawIconEx(dc, tx, r.top + (ih - S(16)) / 2, g_appIcon, S(16), S(16), 0, nullptr, DI_NORMAL); tx += S(16) + S(6); }
        RECT tr = {tx, r.top, r.right - S(2), r.bottom};
        DT(dc, g_fb, g_t.text, g_appName, tr);
        x = r.right + gap;
    }
    if (g_c.showWs && g_s.deskCount > 1) {
        for (int d = 1; d <= g_s.deskCount && d <= 9; ++d) {
            wchar_t t[4]; swprintf(t, 4, L"%d", d);
            RECT r = {x, iy + S(2), x + S(22), iy + ih - S(2)};
            if (r.right > rightStart - S(60)) break;
            g_items.push_back({r, IT_DESK, P_NONE, d, L"", L"Switch to Desktop " + std::to_wstring(d)});
            const int idx = (int)g_items.size() - 1;
            if (d == g_s.deskCur) RRect(dc, r, S(tok::kRadiusItem), g_t.accent);
            else itemBg(r, idx, false);
            DT(dc, g_fs, d == g_s.deskCur ? g_t.accentText : g_t.dim, t, r, DT_CENTER | DT_VCENTER);
            x = r.right + S(2);
        }
    }
    if (g_c.showTitle && g_appTitle[0] && wcscmp(g_appTitle, g_appName) != 0) {
        RECT tr = {x + S(6), 0, std::min<int>(rightStart - S(180), x + S(380)), H};
        if (tr.right - tr.left > S(60)) { DT(dc, g_f, g_t.dim, g_appTitle, tr); x = tr.right; }
    }

    // ---- centre: audio activity / DND (only if something is happening and it fits)
    wchar_t cen[160] = L"";
    if (g_c.media && g_s.audioActive) swprintf(cen, 160, L"♪  %ls", g_s.audioApp[0] ? g_s.audioApp : L"Playing audio");
    else if (g_s.dnd) lstrcpynW(cen, L"Do Not Disturb", 160);
    if (!g_c.island) cen[0] = 0;
    if (cen[0]) {
        const int cw = TSize(dc, g_fb, cen).cx + pad * 2;
        RECT r = {(W - cw) / 2, iy, (W + cw) / 2, iy + ih};
        if (r.left > x + S(24) && r.right < rightStart - S(24)) {
            g_items.push_back({r, IT_CENTER, P_CC, 0, L"", g_s.audioActive ? L"Audio is playing (track info needs a packaged app API)" : L"Do Not Disturb is on"});
            const int idx = (int)g_items.size() - 1;
            itemBg(r, idx, false);
            DT(dc, g_fb, g_s.audioActive ? g_t.text : g_t.dim, cen, r, DT_CENTER | DT_VCENTER);
        }
    }
}

// ======================================================================
// Popovers
// ======================================================================
enum {
    A_NONE, A_NET_RESET, A_NET_HW, A_NET_AUTO, A_NET_ADAPTER, A_NET_FORMAT,
    A_WIFI, A_BT, A_DND, A_NIGHT, A_BRIGHT, A_VOL, A_MUTE, A_PREV, A_PLAY, A_NEXT, A_MSESS,
    A_LOCK, A_SLEEP, A_LOGOUT, A_RESTART, A_SHUT, A_SHOT, A_TASKMGR, A_SETTINGS, A_DESKTOPS, A_PREFS,
    A_POWERSET, A_SOUNDSET, A_NOTIFWIN, A_CAL_PREV, A_CAL_NEXT, A_CAL_TODAY,
    A_TOG, A_PROFILE, A_RESETPREFS, A_OPENPOP, A_STORAGE, A_NETSET, A_NETCFG_PAGE, A_DARK,
    A_DASH, A_WIFI_PAGE, A_BT_PAGE, A_BACK, A_WNET, A_WCONN, A_WPROPS, A_BTDEV, A_BTDISC, A_WIFI_SCAN, A_WIFISET, A_BTSET,
    A_SOUNDPAGE, A_ADEV, A_PMODE, A_CLIP, A_CALSET, A_CALOPT, A_NOPEN, A_NACT, A_NDISMISS, A_NCLEAR, A_CALDAY, A_ICSREFRESH, A_CALSRC, A_ICONMODE, A_ICONRELOAD, A_ICONDIR, A_PREFTAB, A_PREFB, A_PREFV, A_PREFR, A_PREFT, A_MIXER
};
struct PHit { RECT r; int id; int v; };
static std::vector<PHit> g_ph;
static int g_drag = -1, g_hotPh = -1, g_calY, g_calM, g_prefTab;

struct PY {  // painting cursor
    HDC dc; int W, y; int pad;
};

static bool g_popFromCC = false; static int g_popBackTo = 0;   // page a Back button returns to (0 = none: panel opened directly)   // true only when the current page was reached from the Control Center (so Back is real)
static void PBtn(PY& p, RECT r, const wchar_t* t, int id, int v = 0, bool on = false, const wchar_t* glyph = nullptr) {
    g_ph.push_back({r, id, v});
    const int idx = (int)g_ph.size() - 1;
    const COLORREF bg = on ? g_t.accent : idx == g_hotPh ? g_t.cardHi : g_t.card;
    RRect(p.dc, r, S(tok::kRadiusItem + 2), bg);
    RECT tr = r;
    if (glyph) { RECT gr = {r.left + S(8), r.top, r.left + S(26), r.bottom}; DT(p.dc, g_ficon, on ? g_t.accentText : g_t.text, glyph, gr, DT_CENTER | DT_VCENTER); tr.left += S(28); }
    if (t[0] == 1) { DrawVecIcon(p.dc, t[1], tr, on ? g_t.accentText : g_t.text); return; }
    const bool isGlyph = t[0] >= 0xE000 && t[0] < 0xF900;
    DT(p.dc, isGlyph ? g_ficon : g_f, on ? g_t.accentText : g_t.text, t, tr, glyph ? DT_LEFT | DT_VCENTER : DT_CENTER | DT_VCENTER);
}
// Power icons (Lucide): lock, moon, log-out, rotate-cw, power.
enum { PI_LOCK, PI_SLEEP, PI_SIGNOUT, PI_RESTART, PI_SHUT };
static void DrawPowerIcon(HDC dc, int kind, int cx, int cy, int r, COLORREF c, COLORREF) {
    static const int ids[] = {LU_LOCK, LU_MOON, LU_SIGNOUT, LU_RESTART, LU_POWER};
    RECT rc = {cx - r, cy - r, cx + r, cy + r};
    DrawVecIcon(dc, ids[kind], rc, c, 2 * r + S(2));
}

static void PTile(PY& p, RECT r, const wchar_t* glyph, const wchar_t* label, const wchar_t* sub, bool on, int id, int v = 0, int chevId = 0) {
    g_ph.push_back({r, id, v});   // Windows behaviour: the tile toggles, the chevron zone opens the details page
    const int idx = (int)g_ph.size() - 1;
    RRect(p.dc, r, S(tok::kRadiusCard), idx == g_hotPh ? g_t.cardHi : g_t.card);
    const int cr = S(17), cx = r.left + S(10) + cr, cy = (r.top + r.bottom) / 2;
    Circle(p.dc, cx, cy, cr, on ? g_t.accent : g_t.cardHi);
    RECT gr = {cx - cr, cy - cr, cx + cr, cy + cr};
    if (glyph[0] == 1) DrawVecIcon(p.dc, glyph[1], gr, on ? g_t.accentText : g_t.text); else DT(p.dc, g_ficonL, on ? g_t.accentText : g_t.text, glyph, gr, DT_CENTER | DT_VCENTER);
    const int rr = r.right - S(6) - (chevId ? S(22) : 0);
    if (chevId) {
        RECT z = {r.right - S(30), r.top, r.right, r.bottom};
        g_ph.push_back({z, chevId, 0});
        if ((int)g_ph.size() - 1 == g_hotPh) RRect(p.dc, MkR(z.left + S(2), z.top + S(8), S(26), z.bottom - z.top - S(16)), S(tok::kRadiusItem + 2), g_t.cardHi);
        DrawVecIcon(p.dc, VI_CHEV_R, z, g_t.dim, S(14));
    }
    RECT t1 = {cx + cr + S(8), r.top, rr, cy}, t2 = {cx + cr + S(8), cy, rr, r.bottom};
    t1.top += S(6); t2.bottom -= S(6);
    DT(p.dc, g_fb, g_t.text, label, t1, DT_LEFT | DT_BOTTOM);
    DT(p.dc, g_fs, g_t.dim, sub, t2, DT_LEFT | DT_TOP);
}
static void PSlider(PY& p, RECT r, double frac, const wchar_t* glyph, int id) {
    g_ph.push_back({r, id, 0});
    RRect(p.dc, r, S(tok::kRadiusPill), g_t.cardHi);
    frac = std::clamp(frac, 0.0, 1.0);
    const int minW = (r.bottom - r.top);
    RECT f = r; f.right = r.left + std::max(minW, (int)((r.right - r.left) * frac));
    if (f.right > r.right) f.right = r.right;
    RRect(p.dc, f, S(tok::kRadiusPill), g_t.dark ? RGB(240, 240, 242) : RGB(255, 255, 255), g_t.dark ? CLR_INVALID : g_t.border);
    RECT gr = {r.left + S(4), r.top, r.left + minW + S(4), r.bottom};
    if (glyph[0] == 1) DrawVecIcon(p.dc, glyph[1], gr, RGB(60, 60, 64)); else DT(p.dc, g_ficon, RGB(60, 60, 64), glyph, gr, DT_CENTER | DT_VCENTER);
}
static void PText(PY& p, const wchar_t* t, HFONT f, COLORREF c, int h, UINT fl = DT_LEFT | DT_VCENTER) {
    const int aw = p.W - 2 * p.pad;
    if (!(fl & DT_SINGLELINE) && !(fl & (DT_CENTER | DT_RIGHT)) && TSize(p.dc, f, t).cx > aw) {   // too wide for one line: wrap instead of clipping
        const int th = TextH(p.dc, f, t, aw);
        RECT r = {p.pad, p.y, p.W - p.pad, p.y + th};
        DTW(p.dc, f, c, t, r);
        p.y += std::max(h, th) + S(2);
        return;
    }
    RECT r = {p.pad, p.y, p.W - p.pad, p.y + h};
    DT(p.dc, f, c, t, r, fl);
    p.y += h;
}
static void PBar(PY& p, RECT r, double frac, COLORREF c) {
    RRect(p.dc, r, S(3), g_t.cardHi);
    frac = std::clamp(frac, 0.0, 1.0);
    RECT f = r; f.right = r.left + (int)((r.right - r.left) * frac);
    if (f.right - f.left >= S(3)) RRect(p.dc, f, S(3), c);
}
static void PGraph(PY& p, int h, const Ring& a, COLORREF ca, const Ring* b = nullptr, COLORREF cb = 0, bool pct = true) {
    RECT r = {p.pad, p.y, p.W - p.pad, p.y + h};
    RRect(p.dc, r, S(tok::kRadiusCard), g_t.card);
    RECT in = r; InflateRect(&in, -S(10), -S(10));
    for (int i = 1; i < 4; ++i) Fill(p.dc, MkR(in.left, in.top + (in.bottom - in.top) * i / 4, in.right - in.left, 1), g_t.grid);
    float mx = pct ? 100.f : 1024.f;
    if (!pct) { for (int i = 0; i < a.n; ++i) mx = std::max(mx, a.At(i)); if (b) for (int i = 0; i < b->n; ++i) mx = std::max(mx, b->At(i)); }
    const int w = in.right - in.left, hh = in.bottom - in.top;
    for (int pass = 0; pass < (b ? 2 : 1); ++pass) {
        const Ring& s2 = pass ? *b : a;
        if (s2.n < 2) continue;
        std::vector<POINT> pts;
        const int step = std::max(1, s2.n / std::max(2, w / S(3)));  // thin out dense data for a smooth curve
        for (int i = s2.n - 1; i >= 0; i -= step) {
            const int x = in.right - (s2.n - 1 - i) * w / (tok::kGraphPts - 1);
            float v = s2.At(i);
            if (!pct && i > 0 && i + 1 < s2.n) v = (s2.At(i - 1) + 2 * v + s2.At(i + 1)) / 4.f;  // light smoothing of rate spikes
            pts.push_back({x, in.bottom - (int)(std::min(1.f, v / mx) * hh)});
        }
        std::reverse(pts.begin(), pts.end());
        if (GxSeries(p.dc, pts, in.bottom, pass ? cb : ca, (float)std::max(2, S(2)), true)) continue;
        HPEN pen = CreatePen(PS_SOLID, std::max(1, S(2)), pass ? cb : ca);
        HGDIOBJ op = SelectObject(p.dc, pen);
        for (size_t i = 0; i < pts.size(); ++i) { if (i == 0) MoveToEx(p.dc, pts[i].x, pts[i].y, nullptr); else LineTo(p.dc, pts[i].x, pts[i].y); }
        SelectObject(p.dc, op); DeleteObject(pen);
    }
    if (!pct) { wchar_t t[40]; FmtRate(mx, t, 40); RECT tr = {in.left + S(2), in.top, in.right, in.top + S(14)}; DT(p.dc, g_fmono, g_t.dim, t, tr); }
    p.y += h + S(tok::kGap);
}
static void PHeader(PY& p, const wchar_t* title, const wchar_t* sub = nullptr) {
    RECT r = {p.pad, p.y, p.W - p.pad, p.y + S(24)};
    DT(p.dc, g_fb, g_t.text, title, r);
    p.y += S(24);
    if (sub && sub[0]) { RECT s = {p.pad, p.y, p.W - p.pad, p.y + S(18)}; DT(p.dc, g_fs, g_t.dim, sub, s); p.y += S(20); }
    p.y += S(4);
}

static int DaysIn(int y, int m) { static const int d[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31}; return (m == 2 && ((y % 4 == 0 && y % 100) || y % 400 == 0)) ? 29 : d[m - 1]; }
static int DowOf(int y, int m, int d) { static const int t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4}; if (m < 3) y -= 1; return (y + y / 4 - y / 100 + y / 400 + t[m - 1] + d) % 7; }

struct TogDef { const wchar_t* label; int kind; const wchar_t* key; };  // kind 0 = cfg bool, 1 = widget visibility
static bool* CfgBool(const wchar_t* key) {
    if (!wcscmp(key, L"net")) return &g_c.net;
    if (!wcscmp(key, L"sys")) return &g_c.sys;
    if (!wcscmp(key, L"notif")) return &g_c.notif;
    if (!wcscmp(key, L"cc")) return &g_c.cc;
    if (!wcscmp(key, L"media")) return &g_c.media;
    if (!wcscmp(key, L"replace")) return &g_c.replaceTaskbar;
    if (!wcscmp(key, L"use24h")) return &g_c.use24h;
    if (!wcscmp(key, L"showTitle")) return &g_c.showTitle;
    if (!wcscmp(key, L"showWs")) return &g_c.showWs;
    return nullptr;
}
static const TogDef kTogs[] = {
    {L"NetMonitor", 0, L"net"}, {L"System monitoring", 0, L"sys"}, {L"Notification Center", 0, L"notif"}, {L"Control Center", 0, L"cc"},
    {L"Media / audio activity", 0, L"media"}, {L"Replace Windows taskbar", 0, L"replace"}, {L"24-hour clock", 0, L"use24h"},
    {L"Window title in bar", 0, L"showTitle"}, {L"Desktop switcher", 0, L"showWs"},
    {L"Show CPU", 1, L"cpu"}, {L"Show RAM", 1, L"ram"}, {L"Show GPU", 1, L"gpu"}, {L"Show network", 1, L"net"},
    {L"Show storage", 1, L"disk"}, {L"Show battery", 1, L"battery"}, {L"Show Wi-Fi", 1, L"wifi"}, {L"Show Bluetooth", 1, L"bluetooth"}, {L"Show sound", 1, L"sound"}};


// ---- shared pieces for the resource panels ----
static void PChip(HDC dc, RECT r, const wchar_t* t, COLORREF c) {
    RRect(dc, r, S(9), c);
    DT(dc, g_fb, g_t.bar, t, r, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}
// Header card: coloured chip + title/subtitle on the left, big value on the right.
static void PHero(PY& p, const wchar_t* chip, const wchar_t* title, const wchar_t* sub, const wchar_t* big, COLORREF c) {
    const int h = S(56);
    RECT card = MkR(p.pad, p.y, p.W - 2 * p.pad, h); RRect(p.dc, card, S(tok::kRadiusCard), g_t.card);
    RECT ch = MkR(card.left + S(10), card.top + S(10), S(44), S(36)); PChip(p.dc, ch, chip, c);
    RECT t1 = {ch.right + S(10), card.top + S(8), card.right - S(110), card.top + S(30)};
    RECT t2 = {ch.right + S(10), card.top + S(30), card.right - S(110), card.bottom - S(8)};
    DT(p.dc, g_fb, g_t.text, title, t1, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    DT(p.dc, g_fs, g_t.dim, sub, t2, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    RECT bg = {card.right - S(112), card.top, card.right - S(10), card.bottom};
    DT(p.dc, g_fbig, c, big, bg, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
    p.y += h + S(8);
}
static void PStat(PY& p, int x, int w, const wchar_t* label, const wchar_t* value) {
    RECT c = MkR(x, p.y, w, S(46)); RRect(p.dc, c, S(tok::kRadiusCard), g_t.card);
    RECT a = {c.left + S(10), c.top + S(6), c.right - S(8), c.top + S(22)}, b = {c.left + S(10), c.top + S(22), c.right - S(8), c.bottom - S(4)};
    DT(p.dc, g_fs, g_t.dim, label, a, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    const int aw = b.right - b.left;   // largest UI font that fits the tile; ellipsis only as a last resort
    HFONT vf = g_fb; if (TSize(p.dc, vf, value).cx > aw) vf = g_f; if (TSize(p.dc, vf, value).cx > aw) vf = g_fs;
    DT(p.dc, vf, g_t.text, value, b, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
}
static void PStat2(PY& p, const wchar_t* l1, const wchar_t* v1, const wchar_t* l2 = nullptr, const wchar_t* v2 = nullptr) {
    const int cw = p.W - 2 * p.pad, hw = (cw - S(8)) / 2;
    if (l2) { PStat(p, p.pad, hw, l1, v1); PStat(p, p.pad + hw + S(8), hw, l2, v2); }
    else PStat(p, p.pad, cw, l1, v1);
    p.y += S(46) + S(8);
}
static void PLabel(PY& p, const wchar_t* t) { RECT r = {p.pad + S(2), p.y, p.W - p.pad, p.y + S(22)}; DT(p.dc, g_fb, g_t.text, t, r); p.y += S(24); }

// Paints the active popover; registers hit regions. endY receives content height.
// The bar is a layered window with per-pixel alpha: it is painted with GDI into a 32-bit DIB, then every pixel that still has the
// bar colour gets the configured opacity while everything else (text, icons, highlights) stays fully opaque.
static constexpr UINT WM_MD_BARDRAW = WM_APP + 40;
static volatile LONG g_barDirty;
// Glass: the wallpaper behind the bar is captured (the bar is hidden for ~1 frame), blurred in software, then tinted with the bar colour.
static std::vector<DWORD> g_bdPix;
static int g_bdW, g_bdH, g_bdX, g_bdBlur;
static ULONGLONG g_bdTick;
static void BoxBlurPass(DWORD* px, int W, int H, int r, bool horiz) {   // one box-blur pass with clamped edges
    const int len = horiz ? W : H, lines = horiz ? H : W;
    if (len < 2 || r < 1) return;
    std::vector<DWORD> tmp(len);
    const int win = 2 * r + 1;
    for (int l = 0; l < lines; ++l) {
        auto at = [&](int i) -> DWORD& { return horiz ? px[(size_t)l * W + i] : px[(size_t)i * W + l]; };
        int sr = 0, sg = 0, sb = 0;
        for (int i = -r; i <= r; ++i) { const DWORD c = at(std::clamp(i, 0, len - 1)); sr += (c >> 16) & 255; sg += (c >> 8) & 255; sb += c & 255; }
        for (int i = 0; i < len; ++i) {
            tmp[i] = ((DWORD)(sr / win) << 16) | ((DWORD)(sg / win) << 8) | (DWORD)(sb / win);
            const DWORD ci = at(std::min(len - 1, i + r + 1)), co = at(std::max(0, i - r));
            sr += (int)((ci >> 16) & 255) - (int)((co >> 16) & 255); sg += (int)((ci >> 8) & 255) - (int)((co >> 8) & 255); sb += (int)(ci & 255) - (int)(co & 255);
        }
        for (int i = 0; i < len; ++i) at(i) = tmp[i];
    }
}
static bool BarCaptureBackdrop(const RECT& wr) {
    const int W = wr.right - wr.left, H = wr.bottom - wr.top;
    HDC sdc = GetDC(nullptr);
    HDC dc = CreateCompatibleDC(sdc);
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER); bi.bmiHeader.biWidth = W; bi.bmiHeader.biHeight = -H;
    bi.bmiHeader.biPlanes = 1; bi.bmiHeader.biBitCount = 32; bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bm = CreateDIBSection(sdc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    bool ok = false;
    if (bm && bits) {
        HGDIOBJ ob = SelectObject(dc, bm);
        // hide the bar so only the desktop behind it is captured; DwmFlush waits until the change is on screen
        typedef HRESULT(WINAPI * PFlush)();
        static PFlush fl = [] { HMODULE m = LoadLibraryExW(L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32); return m ? reinterpret_cast<PFlush>(GetProcAddress(m, "DwmFlush")) : nullptr; }();
        ShowWindow(g_bar, SW_HIDE);
        if (fl) fl(); else Sleep(20);
        ok = BitBlt(dc, 0, 0, W, H, sdc, wr.left, wr.top, SRCCOPY | CAPTUREBLT) != FALSE;
        ShowWindow(g_bar, SW_SHOWNA);
        GdiFlush();
        if (ok) {
            g_bdPix.assign(static_cast<DWORD*>(bits), static_cast<DWORD*>(bits) + (size_t)W * H);
            const int r = std::max(1, S(g_c.barBlur));
            for (int pass = 0; pass < 3; ++pass) { BoxBlurPass(g_bdPix.data(), W, H, r, true); BoxBlurPass(g_bdPix.data(), W, H, std::max(1, std::min(r, H / 4)), false); }
            g_bdW = W; g_bdH = H; g_bdX = wr.left; g_bdBlur = g_c.barBlur; g_bdTick = GetTickCount64();
        }
        SelectObject(dc, ob);
    }
    if (bm) DeleteObject(bm);
    DeleteDC(dc); ReleaseDC(nullptr, sdc);
    return ok;
}
static void BarRender() {
    if (!g_bar) return;
    RECT wr; GetWindowRect(g_bar, &wr);
    const int W = wr.right - wr.left, H = wr.bottom - wr.top;
    if (W <= 0 || H <= 0) return;
    const ULONGLONG now = GetTickCount64();
    if (g_c.barBlur > 0 && wr.top >= 0 && (g_bdTick == 0 || g_bdW != W || g_bdH != H || g_bdX != wr.left || g_bdBlur != g_c.barBlur || now - g_bdTick > 10ull * 60 * 1000)) {
        if (!BarCaptureBackdrop(wr)) g_bdTick = now;   // do not retry every frame if the capture fails
    }
    const bool glass = g_c.barBlur > 0 && g_bdPix.size() == (size_t)W * H && g_bdW == W && g_bdH == H;
    HDC sdc = GetDC(nullptr);
    HDC dc = CreateCompatibleDC(sdc);
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER); bi.bmiHeader.biWidth = W; bi.bmiHeader.biHeight = -H;
    bi.bmiHeader.biPlanes = 1; bi.bmiHeader.biBitCount = 32; bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bm = CreateDIBSection(sdc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (bm && bits) {
        HGDIOBJ ob = SelectObject(dc, bm);
        GxBegin(dc); BarPaint(dc, W, H); GxEnd();
        GdiFlush();
        const DWORD bg = ((DWORD)GetRValue(g_t.bar) << 16) | ((DWORD)GetGValue(g_t.bar) << 8) | (DWORD)GetBValue(g_t.bar);
        const DWORD A = (DWORD)(255 * std::clamp(g_c.barOpacity, 0, 100) / 100);   // tint strength
        const DWORD A2 = std::max<DWORD>(A, 40);                                    // fallback (no blur): plain translucency
        const DWORD dim = g_t.dark ? 220u : 255u;                                   // dark theme: slightly darken the glass for legible text
        const DWORD br = (bg >> 16) & 255u, bgc = (bg >> 8) & 255u, bb = bg & 255u;
        DWORD* px = static_cast<DWORD*>(bits);
        const DWORD* bd = glass ? g_bdPix.data() : nullptr;
        const size_t n = (size_t)W * (size_t)H;
        for (size_t i = 0; i < n; ++i) {
            const DWORD c = px[i] & 0x00FFFFFFu;
            if (c != bg) { px[i] = 0xFF000000u | c; continue; }
            if (glass) {
                const DWORD d = bd[i];
                const DWORD r = ((((d >> 16) & 255u) * dim / 255u) * (255u - A) + br * A) / 255u;
                const DWORD g = ((((d >> 8) & 255u) * dim / 255u) * (255u - A) + bgc * A) / 255u;
                const DWORD b = (((d & 255u) * dim / 255u) * (255u - A) + bb * A) / 255u;
                px[i] = 0xFF000000u | (r << 16) | (g << 8) | b;
            } else px[i] = (A2 << 24) | ((br * A2 / 255u) << 16) | ((bgc * A2 / 255u) << 8) | (bb * A2 / 255u);   // premultiplied
        }
        POINT src = {0, 0}; SIZE sz = {W, H};
        BLENDFUNCTION bf = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        UpdateLayeredWindow(g_bar, sdc, nullptr, &sz, dc, &src, 0, &bf, ULW_ALPHA);
        SelectObject(dc, ob);
    }
    if (bm) DeleteObject(bm);
    DeleteDC(dc); ReleaseDC(nullptr, sdc);
}
static void BarInvalidate() {   // coalesced repaint request (layered windows get no WM_PAINT)
    if (!g_bar) return;
    if (!InterlockedExchange(&g_barDirty, 1) && !PostMessageW(g_bar, WM_MD_BARDRAW, 0, 0)) InterlockedExchange(&g_barDirty, 0);
}

static void PopPaint(HDC dc, int W, int& endY) {
    g_ph.clear();
    PY p = {dc, W, S(tok::kPad), S(tok::kPad)};
    wchar_t a[96], b[96], c[96];
    const int cw = W - p.pad * 2;
    switch (g_popKind) {
    case P_NETCFG: {
        {
            if (g_popFromCC) PBtn(p, MkR(p.pad, p.y, S(30), S(26)), LI(LU_CHEV_L), A_BACK);
            RECT t = {p.pad + (g_popFromCC ? S(38) : S(2)), p.y, p.W - p.pad, p.y + S(26)}; DT(dc, g_fb, g_t.text, L"Options", t);
            p.y += S(36);
        }
        // ---- menu bar indicator (segmented)
        {
            PText(p, L"Menu bar indicator", g_fb, g_t.text, S(22));
            static const wchar_t* fn[] = {L"Icon", L"Down", L"Up+Down", L"Graph", L"Full"};
            RECT seg = MkR(p.pad, p.y, cw, S(30));
            RRect(dc, seg, S(9), g_t.card);
            const int sw = (cw - S(6)) / 5;
            for (int i = 0; i < 5; ++i) {
                RECT r = MkR(p.pad + S(3) + i * sw, p.y + S(3), sw, S(24));
                g_ph.push_back({r, A_NET_FORMAT, i});
                const bool on = g_c.netFormat == i;
                if (on) RRect(dc, r, S(7), g_t.accent);
                else if ((int)g_ph.size() - 1 == g_hotPh) RRect(dc, r, S(7), g_t.cardHi);
                DT(dc, g_fs, on ? g_t.accentText : g_t.text, fn[i], r, DT_CENTER | DT_VCENTER);
            }
            p.y += S(38);
        }
        // ---- adapter selection (radio rows)
        {
            PText(p, L"Adapter", g_fb, g_t.text, S(22));
            std::vector<int> list;
            for (size_t i = 0; i < g_s.adapters.size() && list.size() < 5; ++i) if (g_s.adapters[i].up) list.push_back((int)i);
            const int rh = S(30), chh = ((int)list.size() + 1) * rh + S(8);
            RRect(dc, MkR(p.pad, p.y, cw, chh), S(tok::kRadiusCard), g_t.card);
            int y = p.y + S(4);
            auto radio = [&](const wchar_t* label, const wchar_t* sub, bool sel, int id, int v) {
                RECT r = MkR(p.pad + S(4), y, cw - S(8), rh);
                g_ph.push_back({r, id, v});
                if ((int)g_ph.size() - 1 == g_hotPh) RRect(dc, r, S(tok::kRadiusItem + 2), g_t.cardHi);
                const int cy = y + rh / 2, cx = r.left + S(16);
                Circle(dc, cx, cy, S(8), sel ? g_t.accent : g_t.cardHi);
                if (sel) Circle(dc, cx, cy, S(3), g_t.accentText);
                RECT t = {cx + S(16), y, r.right - S(90), y + rh}; DT(dc, g_f, g_t.text, label, t);
                RECT st = {r.right - S(130), y, r.right - S(8), y + rh}; DT(dc, g_fs, g_t.dim, sub, st, DT_RIGHT | DT_VCENTER);
                y += rh;
            };
            radio(L"Automatic", L"all active hardware", g_c.netAdapterName.empty(), A_NET_AUTO, 0);
            for (int i : list) radio(g_s.adapters[i].name.c_str(), g_s.adapters[i].type.c_str(), g_c.netAdapterName == g_s.adapters[i].name, A_NET_ADAPTER, i);
            p.y += chh + S(10);
        }
        {
            RECT row = MkR(p.pad, p.y, cw, S(34));
            RRect(dc, row, S(tok::kRadiusCard), g_t.card);
            g_ph.push_back({row, A_NET_HW, 0});
            RECT lt = {row.left + S(12), row.top, row.right - S(60), row.bottom}; DT(dc, g_f, g_t.text, L"Hardware adapters only", lt);
            RECT sws = {row.right - S(48), row.top + S(7), row.right - S(10), row.bottom - S(7)};
            RRect(dc, sws, S(10), g_c.hwOnly ? g_t.accent : g_t.cardHi);
            Circle(dc, g_c.hwOnly ? sws.right - S(10) : sws.left + S(10), (sws.top + sws.bottom) / 2, S(8), g_t.accentText);
            p.y += S(42);
            const int bw = (cw - S(8)) / 2;
            PBtn(p, MkR(p.pad, p.y, bw, S(30)), L"Reset session", A_NET_RESET);
            PBtn(p, MkR(p.pad + bw + S(8), p.y, bw, S(30)), L"Network settings", A_NETSET, 0, false, LI(LU_GEAR));
            p.y += S(38);
        }
        break;
    }
    case P_NET: {
        const Adapter* ad = g_s.activeAdapter >= 0 && g_s.activeAdapter < (int)g_s.adapters.size() ? &g_s.adapters[g_s.activeAdapter] : nullptr;
        // ---- header with connection chip
        {
            RECT t = {p.pad, p.y, p.W - p.pad - S(120), p.y + S(26)};
            DT(dc, g_fb, g_t.text, L"NetMonitor", t);
            wchar_t chip[64]; lstrcpynW(chip, ad ? ad->type.c_str() : L"Offline", 64);
            const int cwid = TSize(dc, g_fs, chip).cx + S(28);
            RECT cr = {p.W - p.pad - cwid, p.y + S(2), p.W - p.pad, p.y + S(24)};
            RRect(dc, cr, S(11), g_t.card);
            Circle(dc, cr.left + S(12), (cr.top + cr.bottom) / 2, S(4), g_s.online ? g_t.good : g_t.bad);
            RECT ct = {cr.left + S(22), cr.top, cr.right - S(4), cr.bottom};
            DT(dc, g_fs, g_t.text, chip, ct);
            p.y += S(34);
        }
        // ---- download / upload cards
        {
            const int hw = (cw - S(8)) / 2, chh = S(88);
            auto statCard = [&](int x, const wchar_t* label, COLORREF col, double val, double peak, double sess) {
                RECT c = MkR(x, p.y, hw, chh);
                RRect(dc, c, S(tok::kRadiusCard), g_t.card);
                Circle(dc, c.left + S(14), c.top + S(17), S(4), col);
                RECT l = {c.left + S(24), c.top + S(7), c.right - S(8), c.top + S(27)};
                DT(dc, g_fs, g_t.dim, label, l);
                wchar_t num[24], unit[16], t[48];
                FmtRateParts(val, num, 24, unit, 16);
                const int nw = TSize(dc, g_fmonoBig, num).cx;
                RECT nr = {c.left + S(12), c.top + S(26), c.right - S(4), c.top + S(60)};
                DT(dc, g_fmonoBig, col, num, nr);
                RECT ur = {c.left + S(14) + nw, c.top + S(26), c.right - S(4), c.top + S(58)};
                DT(dc, g_fmono, g_t.dim, unit, ur, DT_LEFT | DT_BOTTOM);
                wchar_t pk[24], ss[24]; FmtRate(peak, pk, 24); FmtBytes(sess, ss, 24);
                swprintf(t, 48, L"Peak %ls  ·  %ls", pk, ss);
                RECT pr = {c.left + S(12), c.top + S(62), c.right - S(6), c.bottom - S(4)};
                DT(dc, g_fmono, g_t.dim, t, pr);
            };
            statCard(p.pad, L"Download", g_t.cDown, g_s.down, g_s.peakDown, double(g_s.sessRx));
            statCard(p.pad + hw + S(8), L"Upload", g_t.cUp, g_s.up, g_s.peakUp, double(g_s.sessTx));
            p.y += chh + S(10);
        }
        // ---- activity graph
        {
            RECT t = {p.pad, p.y, p.W - p.pad - S(140), p.y + S(20)};
            DT(dc, g_fb, g_t.text, L"Activity", t);
            const int lx = p.W - p.pad - S(130);
            Circle(dc, lx + S(4), p.y + S(10), S(4), g_t.cDown); RECT l1 = {lx + S(12), p.y, lx + S(66), p.y + S(20)}; DT(dc, g_fs, g_t.dim, L"Download", l1);
            Circle(dc, lx + S(76), p.y + S(10), S(4), g_t.cUp); RECT l2 = {lx + S(84), p.y, lx + S(130), p.y + S(20)}; DT(dc, g_fs, g_t.dim, L"Upload", l2);
            p.y += S(24);
            PGraph(p, S(104), hDown, g_t.cDown, &hUp, g_t.cUp, false);
        }
        // ---- details card
        {
            std::vector<std::pair<std::wstring, std::wstring>> rows;
            if (ad) {
                rows.push_back({L"Adapter", ad->name});
                rows.push_back({L"Local IP", ad->ip.empty() ? L"-" : ad->ip});
                if (ad->linkBps) { swprintf(a, 96, L"%.0f Mbps", double(ad->linkBps) / 1e6); rows.push_back({L"Link speed", a}); }
                if (ad->wifi && g_s.wifiOn) { swprintf(a, 96, L"%ls (%d%%)", g_s.ssid, g_s.wifiQ); rows.push_back({L"Wi-Fi network", a}); }
            }
            FmtBytes(double(g_s.totRx), a, 96); FmtBytes(double(g_s.totTx), b, 96); swprintf(c, 96, L"↓ %ls   ↑ %ls", a, b); rows.push_back({L"Since boot*", c});
            FmtBytes(double(g_s.sessRx), a, 96); FmtBytes(double(g_s.sessTx), b, 96); swprintf(c, 96, L"↓ %ls   ↑ %ls", a, b); rows.push_back({L"This session", c});
            const int rh = S(26), chh = (int)rows.size() * rh + S(12);
            RRect(dc, MkR(p.pad, p.y, cw, chh), S(tok::kRadiusCard), g_t.card);
            int y = p.y + S(6);
            for (size_t i = 0; i < rows.size(); ++i) {
                RECT k = {p.pad + S(12), y, p.pad + cw / 2, y + rh}, v = {p.pad + cw / 3, y, p.W - p.pad - S(12), y + rh};
                DT(dc, g_f, g_t.dim, rows[i].first.c_str(), k);
                DT(dc, g_fmono, g_t.text, rows[i].second.c_str(), v, DT_RIGHT | DT_VCENTER);
                if (i + 1 < rows.size()) Fill(dc, MkR(p.pad + S(12), y + rh - 1, cw - S(24), 1), g_t.grid);
                y += rh;
            }
            p.y += chh + S(10);
        }
        {
            {   // navigation row to the dedicated Options page
                RECT row = MkR(p.pad, p.y, cw, S(46));
                g_ph.push_back({row, A_NETCFG_PAGE, 0});
                RRect(dc, row, S(tok::kRadiusCard), (int)g_ph.size() - 1 == g_hotPh ? g_t.cardHi : g_t.card);
                RECT l1 = {row.left + S(14), row.top + S(6), row.right - S(34), row.top + S(24)};
                DT(dc, g_fb, g_t.text, L"Options", l1, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
                RECT l2 = {row.left + S(14), row.top + S(24), row.right - S(34), row.bottom - S(4)};
                DT(dc, g_fs, g_t.dim, g_c.netAdapterName.empty() ? L"Automatic - all active hardware" : g_c.netAdapterName.c_str(), l2, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
                DrawVecIcon(dc, VI_CHEV_R, MkR(row.right - S(30), row.top, S(26), S(46)), g_t.dim, S(14));
                p.y += S(54);
            }
            PBtn(p, MkR(p.pad, p.y, cw, S(32)), L"Usage history & analytics...", A_DASH, 4, true);
            p.y += S(40);
        }
        PText(p, L"*Counters of the selected adapters since Windows started.", g_fs, g_t.dim, S(16));
        break;
    }
    case P_CPU: {
        swprintf(a, 96, L"%.0f%%", g_s.cpu);
        swprintf(b, 96, L"%d logical cores", (int)g_s.core.size());
        PHero(p, L"CPU", L"Processor", g_s.core.empty() ? L"" : b, a, g_t.cCpu);
        PGraph(p, S(88), hCpu, g_t.cCpu);
        swprintf(a, 96, L"%d MHz", (int)g_s.freqMHz);
        { const ULONGLONG u = g_s.uptime / 1000; swprintf(c, 96, L"%llud %lluh %llum", u / 86400, (u / 3600) % 24, (u / 60) % 60); }
        PStat2(p, L"Current speed", g_s.freqMHz > 0 ? a : L"-", L"Uptime", c);
        if (!g_s.core.empty()) {
            PLabel(p, L"Cores");
            const int n = (int)std::min<size_t>(g_s.core.size(), 32);
            RECT card = MkR(p.pad, p.y, cw, S(78)); RRect(dc, card, S(tok::kRadiusCard), g_t.card);
            const int gp = S(3), bwid = std::max(S(4), (cw - S(20) - gp * (n - 1)) / n), total = bwid * n + gp * (n - 1), x0 = card.left + (cw - total) / 2;
            const int top = card.top + S(10), bot = card.bottom - S(10);
            for (int k = 0; k < n; ++k) {
                RECT t = {x0 + k * (bwid + gp), top, x0 + k * (bwid + gp) + bwid, bot};
                RRect(dc, t, std::min(S(3), bwid / 2), g_t.cardHi);
                const int fh = (int)((bot - top) * std::clamp(g_s.core[k] / 100.0, 0.0, 1.0));
                if (fh >= 2) { RECT f = {t.left, bot - fh, t.right, bot}; RRect(dc, f, std::min(S(3), bwid / 2), g_t.cCpu); }
            }
            p.y += S(78) + S(8);
        }
        PLabel(p, L"Top processes");
        if (g_s.top.empty()) PText(p, L"Measuring...", g_f, g_t.dim, S(tok::kRowH));
        else {
            double mx = 1; for (const auto& pr : g_s.top) mx = std::max(mx, (double)pr.cpu);
            RECT card = MkR(p.pad, p.y, cw, (int)g_s.top.size() * S(30) + S(8)); RRect(dc, card, S(tok::kRadiusCard), g_t.card);
            int y = card.top + S(4);
            for (const auto& pr : g_s.top) {
                RECT nr = {card.left + S(12), y + S(2), card.right - S(70), y + S(18)};
                DT(dc, g_f, g_t.text, pr.name.c_str(), nr, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
                swprintf(a, 96, L"%.1f%%", pr.cpu); RECT vr = {card.right - S(70), y + S(2), card.right - S(12), y + S(18)};
                DT(dc, g_fmono, g_t.dim, a, vr, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
                PBar(p, MkR(card.left + S(12), y + S(20), cw - S(24), S(4)), pr.cpu / mx, g_t.cCpu);
                y += S(30);
            }
            p.y += card.bottom - card.top + S(8);
        }
        PBtn(p, MkR(p.pad, p.y, cw, S(30)), L"CPU history & analytics...", A_DASH, 2, false, LI(LU_ACTIVITY));
        p.y += S(36);
        break;
    }
    case P_MEM: {
        swprintf(a, 96, L"%.0f%%", g_s.ramPct);
        FmtBytes(g_s.ramUsed, b, 96); FmtBytes(g_s.ramTotal, c, 96);
        { wchar_t sub[96]; swprintf(sub, 96, L"%ls of %ls in use", b, c); PHero(p, L"RAM", L"Memory", sub, a, g_t.cRam); }
        PGraph(p, S(88), hRam, g_t.cRam);
        {   // composition bar: in use vs available
            RECT card = MkR(p.pad, p.y, cw, S(44)); RRect(dc, card, S(tok::kRadiusCard), g_t.card);
            RECT l1 = {card.left + S(12), card.top + S(6), card.right - S(12), card.top + S(22)};
            FmtBytes(g_s.ramUsed, b, 96); FmtBytes(g_s.ramTotal - g_s.ramUsed, c, 96);
            swprintf(a, 96, L"In use %ls", b); DT(dc, g_fs, g_t.text, a, l1, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
            swprintf(a, 96, L"Available %ls", c); DT(dc, g_fs, g_t.dim, a, l1, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
            PBar(p, MkR(card.left + S(12), card.top + S(26), cw - S(24), S(10)), g_s.ramPct / 100.0, g_t.cRam);
            p.y += S(44) + S(8);
        }
        FmtBytes(g_s.commitUsed, a, 96); FmtBytes(g_s.commitLimit, b, 96); swprintf(c, 96, L"%ls / %ls", a, b);
        wchar_t sw[96]; FmtBytes(g_s.pageUsed, a, 96); FmtBytes(g_s.pageTotal, b, 96); swprintf(sw, 96, L"%ls / %ls", a, b);
        PStat2(p, L"Committed", c, L"Page file", sw);
        { const ULONGLONG u = g_s.uptime / 1000; swprintf(a, 96, L"%llud %lluh %llum", u / 86400, (u / 3600) % 24, (u / 60) % 60); PStat2(p, L"Uptime", a); }
        PBtn(p, MkR(p.pad, p.y, cw, S(30)), L"Memory history & analytics...", A_DASH, 3, false, LI(LU_ACTIVITY));
        p.y += S(36);
        break;
    }
    case P_GPU: {
        if (g_s.gpuOk) {
            swprintf(a, 96, L"%.0f%%", g_s.gpu);
            PHero(p, L"GPU", L"Graphics", L"3D engine, all adapters", a, g_t.cGpu);
            PGraph(p, S(88), hGpu, g_t.cGpu);
            FmtBytes(g_s.gpuDed, a, 96); FmtBytes(g_s.gpuShared, b, 96);
            PStat2(p, L"Dedicated memory", a, L"Shared memory", b);
        } else PHero(p, L"GPU", L"Graphics", L"Performance counters unavailable", L"-", g_t.cGpu);
        break;
    }
    case P_DISK: {
        if (g_s.dBusy >= 0) swprintf(a, 96, L"%.0f%%", g_s.dBusy); else wcscpy(a, L"-");
        PHero(p, L"SSD", L"Storage", L"Active time, fixed drives", a, g_t.cDisk);
        if (g_s.dRead >= 0) { FmtRate(g_s.dRead, b, 96); FmtRate(g_s.dWrite, c, 96); PStat2(p, L"Read", b, L"Write", c); }
        for (const auto& d : g_s.drives) {
            RECT card = MkR(p.pad, p.y, cw, S(58)); RRect(dc, card, S(tok::kRadiusCard), g_t.card);
            wchar_t rt[8] = {d.root[0], L':', 0};
            RECT lt = MkR(card.left + S(10), card.top + S(10), S(34), S(26)); PChip(dc, lt, rt, g_t.cDisk);
            FmtBytes(d.total - d.free, a, 96); FmtBytes(d.total, b, 96); FmtBytes(d.free, c, 96);
            wchar_t l1[96], l2[96]; swprintf(l1, 96, L"%ls used of %ls", a, b); swprintf(l2, 96, L"%ls free", c);
            RECT r1 = {lt.right + S(10), card.top + S(8), card.right - S(12), card.top + S(26)};
            DT(dc, g_f, g_t.text, l1, r1, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
            DT(dc, g_fs, g_t.dim, l2, r1, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
            const double fr = d.total > 0 ? (d.total - d.free) / d.total : 0;
            PBar(p, MkR(lt.right + S(10), card.top + S(34), card.right - lt.right - S(22), S(8)), fr, fr > 0.9 ? g_t.bad : g_t.cDisk);
            p.y += S(58) + S(8);
        }
        break;
    }
    case P_BATT: {
        const bool low = g_s.batt >= 0 && g_s.batt <= 20 && !g_s.ac;
        const COLORREF accent = low ? g_t.bad : (g_s.ac || g_s.charging) ? g_t.good : g_s.saver ? RGB(240, 184, 48) : g_t.text;
        {   // hero: big adaptive icon + percentage + status
            RECT card = MkR(p.pad, p.y, cw, S(92)); RRect(dc, card, S(tok::kRadiusCard), g_t.card);
            RECT ic = MkR(card.left + S(14), card.top + S(24), S(74), S(40));
            DrawBatteryIcon(dc, ic, g_s.batt, g_s.charging, g_s.ac, g_s.saver, g_t.text, g_t.cardHi);
            swprintf(a, 96, L"%d%%", g_s.batt);
            RECT pr = {ic.right + S(14), card.top + S(10), card.right - S(10), card.top + S(52)}; DT(dc, g_fbig, accent, a, pr, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
            std::wstring st = g_s.charging ? L"Charging" : g_s.ac ? L"Plugged in" : L"On battery";
            if (g_s.battMinutes >= 0 && !g_s.ac) st += L"  -  " + std::to_wstring(g_s.battMinutes / 60) + L"h " + std::to_wstring(g_s.battMinutes % 60) + L"m left";
            RECT sr = {ic.right + S(14), card.top + S(54), card.right - S(10), card.bottom - S(10)}; DT(dc, g_fs, g_t.dim, st.c_str(), sr, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
            p.y += S(92) + S(8);
        }
        PLabel(p, L"Power mode");
        {
            const int m = !wcscmp(g_s.powerMode, L"Best power efficiency") ? 0 : !wcscmp(g_s.powerMode, L"Best performance") ? 2 : 1;
            const wchar_t* nm[] = {L"Efficiency", L"Balanced", L"Performance"};
            const int bw = (cw - S(12)) / 3;
            for (int k = 0; k < 3; ++k) {
                RECT b2 = MkR(p.pad + k * (bw + S(6)), p.y, bw, S(34));
                g_ph.push_back({b2, A_PMODE, k});
                const bool hot = (int)g_ph.size() - 1 == g_hotPh;
                RRect(dc, b2, S(tok::kRadiusItem + 2), k == m ? g_t.accent : hot ? g_t.cardHi : g_t.card);
                DT(dc, g_f, k == m ? g_t.accentText : g_t.text, nm[k], b2, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            }
            p.y += S(34) + S(8);
        }
        {   // charger intelligence
            const int expW = PrefGet(L"chgW", 65); const bool warnOn = PrefGet(L"chgWarn", 1) != 0;
            const ChargerState cs = g_s.ac ? EvalCharger(expW, warnOn) : CH_NONE;
            if (g_s.ac) {
                const wchar_t* ttl = L""; const wchar_t* msg = L"";
                switch (cs) {
                case CH_LOW_WATTAGE: ttl = L"Low Wattage Charger"; msg = L"The connected power adapter may not provide sufficient power for this device."; break;
                case CH_LOW_VOLTAGE: ttl = L"Low Voltage Charger"; msg = L"The connected power adapter is supplying insufficient voltage."; break;
                case CH_NOT_CHARGING: ttl = L"Plugged In, Not Charging"; msg = L"Windows reports AC power but the battery is not charging. This is normal with a charge limit or a full battery."; break;
                case CH_COMPATIBLE: ttl = L"Compatible Charger"; msg = L"The detected adapter meets the expected wattage."; break;
                default: ttl = L"Charger Information Unavailable"; msg = L"This hardware does not report the adapter's wattage or voltage to Windows."; break;
                }
                const bool bad = ChargerWarns(cs);
                const int tw = cw - S(46), mh = TextH(dc, g_fs, msg, tw), ch = std::max(S(54), S(34) + mh);
                RECT card = MkR(p.pad, p.y, cw, ch); RRect(dc, card, S(tok::kRadiusCard), bad ? RGB(74, 36, 36) : g_t.card);
                RECT ib = {card.left + S(10), card.top + S(6), card.left + S(34), card.top + S(30)};
                DrawVecIcon(dc, LU_PLUG, ib, bad ? g_t.bad : cs == CH_COMPATIBLE ? g_t.good : g_t.dim, S(16));
                RECT t1 = {card.left + S(38), card.top + S(6), card.right - S(10), card.top + S(30)}; DT(dc, g_fb, g_t.text, ttl, t1, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
                RECT t2 = {card.left + S(38), card.top + S(30), card.right - S(10), card.bottom - S(6)}; DTW(dc, g_fs, g_t.dim, msg, t2, DT_LEFT | DT_TOP);
                p.y += ch + S(8);
                wchar_t ex[32], de[32]; swprintf(ex, 32, L"%d W (setting)", expW);
                if (g_detectedW > 0) swprintf(de, 32, L"%d W", g_detectedW); else wcscpy(de, L"Unavailable");
                PStat2(p, L"Expected adapter", ex, L"Detected adapter", de);
            }
            wchar_t rt[40] = L"Not reported", vt[40] = L"Not reported";
            if (g_bi.ok && g_bi.rateKnown && g_bi.rate_mW != 0) swprintf(rt, 40, L"%.1f W", std::abs((double)g_bi.rate_mW) / 1000.0);
            else if (g_bi.ok && g_bi.rateKnown) wcscpy(rt, L"0 W");
            if (g_bi.ok && g_bi.voltage_mV) swprintf(vt, 40, L"%.2f V", g_bi.voltage_mV / 1000.0);
            const wchar_t* rl = g_bi.rate_mW < 0 ? L"Discharge rate" : g_bi.rate_mW > 0 ? L"Battery charge rate" : L"Battery power flow";
            PStat2(p, rl, rt, L"Battery voltage", vt);
            wchar_t hl[40] = L"Not reported", cy[40] = L"Not reported", cp[64] = L"Not reported", tp[40] = L"Not reported";
            if (g_bi.ok && g_bi.design > 0 && g_bi.full > 0) { swprintf(hl, 40, L"%d%%", (int)(100.0 * g_bi.full / g_bi.design + 0.5)); if (!g_bi.relative) swprintf(cp, 64, L"%.1f / %.1f Wh", g_bi.full / 1000.0, g_bi.design / 1000.0); }
            if (g_bi.ok && g_bi.cycles > 0) swprintf(cy, 40, L"%u", g_bi.cycles);
            if (g_bi.tempC10 != INT_MIN) swprintf(tp, 40, L"%.1f C", g_bi.tempC10 / 10.0);
            PStat2(p, L"Battery health", hl, L"Cycle count", cy);
            PStat2(p, L"Capacity (full / design)", cp, L"Temperature", tp);
        }
        PStat2(p, L"Battery saver", g_s.saver ? L"On" : L"Off", L"Source", g_s.ac ? L"AC power" : L"Battery");
        PBtn(p, MkR(p.pad, p.y, cw, S(30)), L"Power & battery settings", A_POWERSET, 0, false, LI(LU_GEAR)); p.y += S(36);
        break;
    }
    case P_SOUND: {
        {
            if (g_popFromCC) PBtn(p, MkR(p.pad, p.y, S(30), S(26)), LI(LU_CHEV_L), A_BACK);
            RECT t = {p.pad + (g_popFromCC ? S(38) : S(2)), p.y, p.W - p.pad, p.y + S(26)}; DT(dc, g_fb, g_t.text, L"Sound output", t);
            p.y += S(36);
        }
        if (g_s.vol >= 0) {
            PSlider(p, MkR(p.pad, p.y, cw - S(40), S(28)), g_s.mute ? 0.0 : g_s.vol, g_s.mute ? LI(LU_SPK_X) : LI(LU_SPK), A_VOL);
            PBtn(p, MkR(p.W - p.pad - S(32), p.y, S(32), S(28)), LI(LU_SPK_X), A_MUTE, 0, g_s.mute);
            p.y += S(38);
        }
        PLabel(p, L"Output device");
        if (g_adev.empty()) PText(p, L"No active output devices.", g_f, g_t.dim, S(26));
        for (size_t k = 0; k < g_adev.size(); ++k) {
            RECT row = MkR(p.pad, p.y, cw, S(38));
            g_ph.push_back({row, A_ADEV, (int)k});
            const bool hot = (int)g_ph.size() - 1 == g_hotPh;
            RRect(dc, row, S(tok::kRadiusItem + 2), g_adev[k].def ? g_t.cardHi : hot ? g_t.cardHi : g_t.card);
            if (g_adev[k].def) Fill(dc, MkR(row.left, row.top + S(9), S(3), S(20)), g_t.accent);
            RECT ir = {row.left + S(10), row.top, row.left + S(34), row.bottom};
            DT(dc, g_ficon, g_adev[k].def ? g_t.accent : g_t.dim, g_adev[k].name.find(L"eadphone") != std::wstring::npos || g_adev[k].name.find(L"eadset") != std::wstring::npos ? LI(LU_HEADPHONES) : LI(LU_SPK), ir, DT_CENTER | DT_VCENTER);
            RECT nr = {ir.right + S(6), row.top, row.right - S(10), row.bottom};
            DT(dc, g_f, g_t.text, g_adev[k].name.c_str(), nr, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
            p.y += S(40);
        }
        p.y += S(6);
        if (g_s.inDev[0]) { swprintf(a, 96, L"Input: %ls", g_s.inDev); PText(p, a, g_fs, g_t.dim, S(18)); }
        PBtn(p, MkR(p.pad, p.y + S(4), cw, S(30)), L"Open Volume Mixer", A_MIXER, 0, false, LI(LU_SPK)); p.y += S(38);
        PBtn(p, MkR(p.pad, p.y + S(2), cw, S(30)), L"Sound settings", A_SOUNDSET, 0, false, LI(LU_GEAR)); p.y += S(38);
        if (!g_note.empty()) PText(p, g_note.c_str(), g_fs, g_t.bad, S(16));
        break;
    }
    case P_NOTIF: {
        SYSTEMTIME now; GetLocalTime(&now);
        const bool mon = PrefGet(L"calMon", 1) != 0, wkn = PrefGet(L"calWk", 0) != 0, secs = PrefGet(L"calSec", 1) != 0;
        {   // clock card (JetBrains Mono)
            RECT card = MkR(p.pad, p.y, cw, S(78)); RRect(dc, card, S(tok::kRadiusCard), g_t.card);
            wchar_t tm[32];
            if (g_c.use24h) swprintf(tm, 32, secs ? L"%02d:%02d:%02d" : L"%02d:%02d", now.wHour, now.wMinute, now.wSecond);
            else { const int h12 = now.wHour % 12 ? now.wHour % 12 : 12; const wchar_t* ap = now.wHour < 12 ? L"AM" : L"PM"; if (secs) swprintf(tm, 32, L"%d:%02d:%02d %ls", h12, now.wMinute, now.wSecond, ap); else swprintf(tm, 32, L"%d:%02d %ls", h12, now.wMinute, ap); }
            RECT t1 = {card.left, card.top + S(8), card.right, card.top + S(48)};
            DT(dc, g_fmonoBig, g_t.text, tm, t1, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            GetDateFormatW(LOCALE_USER_DEFAULT, 0, &now, L"dddd, d MMMM yyyy", a, 96);
            RECT t2 = {card.left, card.top + S(48), card.right, card.bottom - S(6)};
            DT(dc, g_f, g_t.dim, a, t2, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            p.y += S(78) + S(10);
        }
        if (!g_calY) { g_calY = now.wYear; g_calM = now.wMonth; }
        SYSTEMTIME ms = {}; ms.wYear = (WORD)g_calY; ms.wMonth = (WORD)g_calM; ms.wDay = 1;
        GetDateFormatW(LOCALE_USER_DEFAULT, 0, &ms, L"MMMM yyyy", a, 96);
        RECT t = {p.pad + S(2), p.y, p.W - p.pad - S(130), p.y + S(26)}; DT(dc, g_fb, g_t.text, a, t);
        PBtn(p, MkR(p.W - p.pad - S(130), p.y, S(30), S(26)), LI(LU_GEAR), A_CALSET, 0, g_calSet);
        PBtn(p, MkR(p.W - p.pad - S(96), p.y, S(30), S(26)), LI(LU_CHEV_L), A_CAL_PREV);
        PBtn(p, MkR(p.W - p.pad - S(62), p.y, S(30), S(26)), LI(LU_DOT), A_CAL_TODAY);
        PBtn(p, MkR(p.W - p.pad - S(28), p.y, S(28), S(26)), LI(LU_CHEV_R), A_CAL_NEXT);
        p.y += S(32);
        if (g_calSet) {
            const struct { const wchar_t* t; bool on; } opt[] = {{L"Week starts on Monday", mon}, {L"Show week numbers", wkn}, {L"Show seconds in clock", secs}};
            RECT card = MkR(p.pad, p.y, cw, S(34) * 3 + S(4)); RRect(dc, card, S(tok::kRadiusCard), g_t.card);
            for (int k = 0; k < 3; ++k) {
                RECT row = MkR(card.left, card.top + S(2) + k * S(34), cw, S(34));
                g_ph.push_back({row, A_CALOPT, k});
                if ((int)g_ph.size() - 1 == g_hotPh) RRect(dc, MkR(row.left + S(4), row.top + S(1), cw - S(8), S(32)), S(8), g_t.cardHi);
                RECT lt = {row.left + S(14), row.top, row.right - S(60), row.bottom};
                DT(dc, g_f, g_t.text, opt[k].t, lt, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
                RECT sw = {row.right - S(54), row.top + S(7), row.right - S(10), row.top + S(27)};
                RRect(dc, sw, S(10), opt[k].on ? g_t.accent : g_t.cardHi);
                Circle(dc, opt[k].on ? sw.right - S(10) : sw.left + S(10), (sw.top + sw.bottom) / 2, S(8), opt[k].on ? g_t.accentText : g_t.dim);
            }
            p.y += S(34) * 3 + S(4) + S(8);
        }
        {   // month grid
            const int cols = wkn ? 8 : 7, cell = cw / cols, gx = p.pad + (cw - cell * cols) / 2, c0 = wkn ? 1 : 0;
            for (int i = 0; i < 7; ++i) {
                SYSTEMTIME dn = {}; dn.wYear = 2024; dn.wMonth = 1; dn.wDay = (WORD)((mon ? 1 : 7) + i);
                wchar_t nm[16]; GetDateFormatW(LOCALE_USER_DEFAULT, 0, &dn, L"ddd", nm, 16); nm[2] = 0;
                RECT r = MkR(gx + (c0 + i) * cell, p.y, cell, S(18)); DT(dc, g_fs, g_t.dim, nm, r, DT_CENTER | DT_VCENTER);
            }
            if (wkn) { RECT r = MkR(gx, p.y, cell, S(18)); DT(dc, g_fs, g_t.dim, L"Wk", r, DT_CENTER | DT_VCENTER); }
            p.y += S(20);
            const int off = mon ? (DowOf(g_calY, g_calM, 1) + 6) % 7 : DowOf(g_calY, g_calM, 1), dim = DaysIn(g_calY, g_calM);
            const int rows = (off + dim + 6) / 7;
            for (int d = 1; d <= dim; ++d) {
                const int idx = off + d - 1, col = idx % 7, row = idx / 7;
                RECT r = MkR(gx + (c0 + col) * cell, p.y + row * S(26), cell, S(26));
                const bool today = d == now.wDay && g_calM == now.wMonth && g_calY == now.wYear;
                const int dateKey = g_calY * 10000 + g_calM * 100 + d;
                g_ph.push_back({r, A_CALDAY, dateKey});
                const bool hotDay = (int)g_ph.size() - 1 == g_hotPh;
                const bool sel = g_selDate == dateKey;
                const int ccx = (r.left + r.right) / 2, ccy = (r.top + r.bottom) / 2;
                if (today) Circle(dc, ccx, ccy, S(12), g_t.accent);
                else if (sel || hotDay) Circle(dc, ccx, ccy, S(12), sel ? g_t.active : g_t.cardHi);
                wchar_t n[4]; swprintf(n, 4, L"%d", d);
                DT(dc, g_f, today ? g_t.accentText : g_t.text, n, r, DT_CENTER | DT_VCENTER);
                if (!g_events.empty() && HasEventsOn(g_calY, g_calM, d)) Circle(dc, ccx, r.bottom - S(3), S(2), today ? g_t.accentText : g_t.accent);
            }
            if (wkn) for (int row = 0; row < rows; ++row) {
                FILETIME ft; SystemTimeToFileTime(&ms, &ft);
                ULARGE_INTEGER u; u.LowPart = ft.dwLowDateTime; u.HighPart = ft.dwHighDateTime;
                u.QuadPart += (ULONGLONG)((long long)(row * 7 + 3 - off)) * 864000000000ULL;
                ft.dwLowDateTime = u.LowPart; ft.dwHighDateTime = u.HighPart;
                SYSTEMTIME mid; FileTimeToSystemTime(&ft, &mid);
                wchar_t n[8]; swprintf(n, 8, L"%d", IsoWeekOf(mid));
                RECT r = MkR(gx, p.y + row * S(26), cell, S(26)); DT(dc, g_fs, g_t.dim, n, r, DT_CENTER | DT_VCENTER);
            }
            p.y += rows * S(26) + S(10);
        }
        {   // agenda
            SYSTEMTIME sd = now;
            if (g_selDate) { sd.wYear = (WORD)(g_selDate / 10000); sd.wMonth = (WORD)(g_selDate / 100 % 100); sd.wDay = (WORD)(g_selDate % 100); }
            const bool hasUrl = !g_srcs.empty();
            const bool todaySel = !g_selDate || (sd.wYear == now.wYear && sd.wMonth == now.wMonth && sd.wDay == now.wDay);
            if (todaySel) wcscpy(a, L"Agenda  -  Today"); else GetDateFormatW(LOCALE_USER_DEFAULT, 0, &sd, L"'Agenda  -  'ddd d MMM", a, 96);
            RECT ht = {p.pad + S(2), p.y, p.W - p.pad - S(40), p.y + S(26)}; DT(dc, g_fb, g_t.text, a, ht);
            if (hasUrl) PBtn(p, MkR(p.W - p.pad - S(32), p.y, S(32), S(26)), LI(LU_REFRESH), A_ICSREFRESH);
            p.y += S(30);
            if (!hasUrl) {
                RECT card = MkR(p.pad, p.y, cw, S(52)); RRect(dc, card, S(tok::kRadiusCard), g_t.card);
                RECT t1 = {card.left + S(12), card.top + S(6), card.right - S(12), card.bottom - S(6)};
                DTW(dc, g_fs, g_t.dim, L"Add a calendar: Windhawk > MacDock settings > Calendar subscription URL (.ics or webcal://).", t1, DT_LEFT | DT_VCENTER);
                p.y += S(52) + S(10);
            } else {
                const long long d0 = TicksOf(sd.wYear, sd.wMonth, sd.wDay);
                int n = 0, total = 0;
                for (const auto& e : g_events) if (EventOnDay(e, d0)) ++total;
                for (const auto& e : g_events) {
                    if (!EventOnDay(e, d0)) continue;
                    if (n >= 4) break;
                    ++n;
                    RECT card = MkR(p.pad, p.y, cw, S(48)); RRect(dc, card, S(tok::kRadiusCard), g_t.card);
                    Fill(dc, MkR(card.left + S(8), card.top + S(9), S(3), S(30)), e.src >= 0 && e.src < (int)g_srcs.size() ? g_srcs[e.src].color : g_t.accent);
                    wchar_t tm[40];
                    if (e.allDay) wcscpy(tm, L"All day");
                    else {
                        const SYSTEMTIME a1 = FromTicks(e.start), b1 = FromTicks(e.end > e.start ? e.end : e.start);
                        auto f = [&](const SYSTEMTIME& t, wchar_t* o) { if (g_c.use24h) swprintf(o, 16, L"%02d:%02d", t.wHour, t.wMinute); else swprintf(o, 16, L"%d:%02d%ls", t.wHour % 12 ? t.wHour % 12 : 12, t.wMinute, t.wHour < 12 ? L"a" : L"p"); };
                        wchar_t x1[16], x2[16]; f(a1, x1); f(b1, x2);
                        if (e.end > e.start) swprintf(tm, 40, L"%ls - %ls", x1, x2); else wcscpy(tm, x1);
                    }
                    RECT tr = {card.left + S(18), card.top + S(5), card.right - S(10), card.top + S(22)};
                    DT(dc, g_fmono, g_t.dim, tm, tr, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
                    RECT t1 = {card.left + S(18), card.top + S(22), card.right - S(10), card.top + S(42)};
                    std::wstring line = e.title.empty() ? L"(no title)" : e.title;
                    DT(dc, g_fb, g_t.text, line.c_str(), t1, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
                    if (!e.loc.empty()) { RECT lr = {card.left + S(18), card.top + S(22), card.right - S(10), card.top + S(42)}; const int w1 = TSize(dc, g_fb, line.c_str()).cx; if (w1 + S(100) < cw) { lr.left += w1 + S(8); DT(dc, g_fs, g_t.dim, e.loc.c_str(), lr, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS); } }
                    p.y += S(48) + S(6);
                }
                if (total == 0) {
                    RECT card = MkR(p.pad, p.y, cw, S(40)); RRect(dc, card, S(tok::kRadiusCard), g_t.card);
                    DT(dc, g_f, g_t.dim, g_icsStatus.compare(0, 6, L"Could ") == 0 ? g_icsStatus.c_str() : L"No events", card, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
                    p.y += S(40) + S(6);
                } else if (total > n) { swprintf(a, 96, L"+ %d more", total - n); PText(p, a, g_fs, g_t.dim, S(18)); }
                p.y += S(4);
            }
        }
        {   // notifications header
            swprintf(a, 96, L"Notifications%ls", g_notifs.empty() ? L"" : (L"  " + std::to_wstring(g_notifs.size())).c_str());
            RECT ht = {p.pad + S(2), p.y, p.W - p.pad - S(96), p.y + S(26)}; DT(dc, g_fb, g_t.text, a, ht);
            if (!g_notifs.empty()) PBtn(p, MkR(p.W - p.pad - S(92), p.y, S(92), S(26)), L"Clear all", A_NCLEAR, 0, false, LI(LU_TRASH));
            p.y += S(32);
        }
        if (!g_notifNote.empty()) PText(p, g_notifNote.c_str(), g_fs, g_t.dim, S(34));
        if (!g_notifLoaded) {
            RECT card = MkR(p.pad, p.y, cw, S(54)); RRect(dc, card, S(tok::kRadiusCard), g_t.card);
            DT(dc, g_f, g_t.dim, L"Loading notifications...", card, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            p.y += S(54) + S(8);
        } else if (!g_notifErr.empty()) PText(p, (g_notifErr + L" Use the Windows Notification Center below.").c_str(), g_fs, g_t.dim, S(34));
        else if (g_notifs.empty()) {
            RECT card = MkR(p.pad, p.y, cw, S(54)); RRect(dc, card, S(tok::kRadiusCard), g_t.card);
            DT(dc, g_f, g_t.dim, L"No notifications in Windows' list", card, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            p.y += S(54) + S(8);
        }
        const int budget = GetSystemMetrics(SM_CYSCREEN) - S(150);
        int shown = 0;
        for (size_t k = 0; k < g_notifs.size() && p.y + S(106) < budget; ++k, ++shown) {
            const NotifItem& n = g_notifs[k];
            RECT card = MkR(p.pad, p.y, cw, S(72));
            const int acth = n.acts.empty() ? 0 : S(28);
            card.bottom += acth;
            g_ph.push_back({card, A_NOPEN, n.rid});
            const bool hot = (int)g_ph.size() - 1 == g_hotPh;
            RRect(dc, card, S(tok::kRadiusCard), hot ? g_t.cardHi : g_t.card);
            const int cr = S(15), cx = card.left + S(12) + cr, cy = card.top + S(12) + cr;
            const std::wstring ispec = n.rawId.empty() ? std::wstring() : L"shell:AppsFolder\\" + n.rawId;
            if (ispec.empty() || !ie::Draw(dc, MkR(cx - cr - S(3), cy - cr - S(3), 2 * cr + S(6), 2 * cr + S(6)), ispec)) {   // app icon from the engine; letter badge until it is ready / when unavailable
                Circle(dc, cx, cy, cr, g_t.accent);
                wchar_t ini[2] = {n.app.empty() ? L'?' : (wchar_t)towupper(n.app[0]), 0};
                RECT ir = {cx - cr, cy - cr, cx + cr, cy + cr}; DT(dc, g_fb, g_t.accentText, ini, ir, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            }
            const int tx = cx + cr + S(10);
            const std::wstring age = NotifAge(n.arrival);
            RECT ar = {tx, card.top + S(6), card.right - S(40), card.top + S(22)};
            const std::wstring head = n.app + L"  -  " + age;
            DT(dc, g_fs, g_t.dim, head.c_str(), ar, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
            RECT t1 = {tx, card.top + S(22), card.right - S(12), card.top + S(41)};
            DT(dc, g_fb, g_t.text, n.title.c_str(), t1, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
            RECT t2 = {tx, card.top + S(41), card.right - S(12), card.bottom - S(5)};
            DTW(dc, g_fs, g_t.dim, n.body.c_str(), t2, DT_LEFT | DT_TOP);
            RECT xr = MkR(card.right - S(32), card.top + S(4), S(26), S(22));
            g_ph.push_back({xr, A_NDISMISS, n.rid});
            if ((int)g_ph.size() - 1 == g_hotPh) RRect(dc, xr, S(6), g_t.hover);
            DT(dc, g_ficon, g_t.dim, LI(LU_X), xr, DT_CENTER | DT_VCENTER);
            for (size_t ai = 0; ai < n.acts.size(); ++ai) {
                const int bw = (cw - S(24) - S(8) * ((int)n.acts.size() - 1)) / (int)n.acts.size();
                RECT ab = MkR(card.left + S(12) + (int)ai * (bw + S(8)), card.bottom - S(30), bw, S(24));
                g_ph.push_back({ab, A_NACT, n.rid * 4 + (int)ai});
                RRect(dc, ab, S(8), (int)g_ph.size() - 1 == g_hotPh ? g_t.hover : g_t.cardHi);
                DT(dc, g_fs, g_t.text, n.acts[ai].label.c_str(), ab, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
            }
            p.y += S(72) + acth + S(6);
        }
        if ((int)g_notifs.size() > shown && shown > 0) { swprintf(a, 96, L"+ %d more - open Windows Notification Center", (int)g_notifs.size() - shown); PText(p, a, g_fs, g_t.dim, S(18)); }
        p.y += S(4);
        PTile(p, MkR(p.pad, p.y, cw, S(52)), g_s.dnd ? LI(LU_BELL_OFF) : LI(LU_BELL), L"Do Not Disturb", g_s.dnd ? L"On - toast notifications are suppressed" : L"Off", g_s.dnd, A_DND);
        p.y += S(60);
        PBtn(p, MkR(p.pad, p.y, cw, S(30)), L"Open Windows Notification Center", A_NOTIFWIN, 0, false, LI(LU_EXT)); p.y += S(36);
        break;
    }
    case P_WIFI: {
        {   // header: back + title + radio switch
            if (g_popFromCC) PBtn(p, MkR(p.pad, p.y, S(30), S(26)), LI(LU_CHEV_L), A_BACK);
            RECT t = {p.pad + (g_popFromCC ? S(38) : S(2)), p.y, p.W - p.pad - S(60), p.y + S(26)}; DT(dc, g_fb, g_t.text, L"Wi-Fi", t);
            RECT sw = {p.W - p.pad - S(44), p.y + S(3), p.W - p.pad, p.y + S(23)};
            g_ph.push_back({sw, A_WIFI, 0});
            RRect(dc, sw, S(10), g_s.wifiRadio ? g_t.accent : g_t.cardHi);
            Circle(dc, g_s.wifiRadio ? sw.right - S(10) : sw.left + S(10), (sw.top + sw.bottom) / 2, S(8), g_t.accentText);
            p.y += S(34);
        }
        if (!g_s.wifiRadio) PText(p, L"Wi-Fi is turned off.", g_f, g_t.dim, S(28));
        else if (g_wnets.empty()) PText(p, L"Looking for networks...", g_f, g_t.dim, S(28));
        for (size_t i = 0; i < g_wnets.size(); ++i) {
            const WNet& n = g_wnets[i];
            const bool sel = (int)i == g_wSel;
            RECT r = MkR(p.pad, p.y, cw, S(34));
            g_ph.push_back({r, A_WNET, (int)i});
            if ((int)g_ph.size() - 1 == g_hotPh) RRect(dc, r, S(tok::kRadiusItem + 2), g_t.cardHi);
            RECT ck = {r.left + S(4), r.top, r.left + S(26), r.bottom};
            if (n.connected) DT(dc, g_ficon, g_t.accent, LI(LU_CHECK), ck, DT_CENTER | DT_VCENTER);
            RECT nm = {r.left + S(30), r.top, r.right - S(86), r.bottom}; DT(dc, n.connected ? g_fb : g_f, g_t.text, n.ssid.c_str(), nm);
            RECT sg = {r.right - S(84), r.top, r.right - S(30), r.bottom};
            wchar_t q[16]; swprintf(q, 16, L"%d%%", n.q);
            DT(dc, g_fs, g_t.dim, n.connected ? L"Connected" : n.profile ? L"Saved" : q, sg, DT_RIGHT | DT_VCENTER);
            RECT ic = {r.right - S(28), r.top, r.right - S(4), r.bottom};
            DT(dc, g_ficon, n.q >= 50 ? g_t.text : g_t.dim, n.secure ? LI(LU_LOCK) : LI(LU_WIFI), ic, DT_CENTER | DT_VCENTER);
            p.y += S(36);
            if (sel) {
                const wchar_t* lab = n.connected ? L"Disconnect" : (n.profile || !n.secure) ? L"Connect" : L"Connect (opens Wi-Fi settings)";
                const int bw = n.connected ? (cw - S(38)) / 2 : cw - S(30);
                PBtn(p, MkR(p.pad + S(30), p.y, bw, S(30)), lab, A_WCONN, (int)i, !n.connected);
                if (n.connected) PBtn(p, MkR(p.pad + S(34) + bw, p.y, bw, S(30)), L"Properties", A_WPROPS, 0, false, L"");
                p.y += S(36);
            }
        }
        p.y += S(4);
        const int hb = (cw - S(8)) / 2;
        PBtn(p, MkR(p.pad, p.y, hb, S(28)), L"Scan again", A_WIFI_SCAN);
        PBtn(p, MkR(p.pad + hb + S(8), p.y, hb, S(28)), L"Wi-Fi settings", A_WIFISET, 0, false, LI(LU_GEAR));
        p.y += S(34);
        PText(p, L"New secured networks need a password: use Wi-Fi settings.", g_fs, g_t.dim, S(16));
        if (!g_note.empty()) PText(p, g_note.c_str(), g_fs, g_t.bad, S(16));
        break;
    }
    case P_BT: {
        if (g_popFromCC) PBtn(p, MkR(p.pad, p.y, S(30), S(26)), LI(LU_CHEV_L), A_BACK);
        { RECT t = {p.pad + (g_popFromCC ? S(38) : S(2)), p.y, p.W - p.pad - S(60), p.y + S(26)}; DT(dc, g_fb, g_t.text, L"Bluetooth", t); }
        if (g_s.btRadio != -2) {
            RECT sw = {p.W - p.pad - S(44), p.y + S(3), p.W - p.pad, p.y + S(23)};
            g_ph.push_back({sw, A_BT, 0});
            RRect(dc, sw, S(10), g_s.btRadio == 1 ? g_t.accent : g_t.cardHi);
            Circle(dc, g_s.btRadio == 1 ? sw.right - S(10) : sw.left + S(10), (sw.top + sw.bottom) / 2, S(8), g_t.accentText);
        }
        p.y += S(34);
        if (g_s.btRadio == -2) PText(p, L"No Bluetooth adapter found.", g_f, g_t.dim, S(28));
        else if (g_s.btRadio == 0) PText(p, L"Bluetooth is turned off.", g_f, g_t.dim, S(28));
        else if (g_s.btRadio < 0 && g_btBusy) PText(p, L"Checking Bluetooth...", g_f, g_t.dim, S(28));
        else if (g_s.btAll.empty()) PText(p, L"No paired devices.", g_f, g_t.dim, S(28));
        for (size_t i = 0; i < g_s.btAll.size(); ++i) {
            const BtDev& d = g_s.btAll[i];
            const bool busy = g_btConnecting && g_btConnecting == d.addr, sel = (int)i == g_btSel && d.connected;
            RECT r = MkR(p.pad, p.y, cw, S(46));
            g_ph.push_back({r, A_BTDEV, (int)i});
            if ((int)g_ph.size() - 1 == g_hotPh) RRect(dc, r, S(tok::kRadiusItem + 2), g_t.cardHi);
            const int cy = (r.top + r.bottom) / 2;
            Circle(dc, r.left + S(20), cy, S(15), d.connected ? g_t.accent : g_t.cardHi);
            DrawVecIcon(dc, VI_BT, MkR(r.left + S(5), cy - S(15), S(30), S(30)), d.connected ? g_t.accentText : g_t.text);
            RECT nm = {r.left + S(44), r.top + S(5), r.right - S(40), cy + S(1)}; DT(dc, d.connected ? g_fb : g_f, g_t.text, d.name.c_str(), nm, DT_LEFT | DT_BOTTOM | DT_SINGLELINE | DT_END_ELLIPSIS);
            RECT st = {r.left + S(44), cy + S(1), r.right - S(40), r.bottom - S(4)}; DT(dc, g_fs, g_t.dim, busy ? L"Connecting..." : d.connected ? L"Connected" : L"Paired", st, DT_LEFT | DT_TOP | DT_SINGLELINE);
            if (d.connected) {
                RECT ib = MkR(r.right - S(34), cy - S(13), S(26), S(26));
                g_ph.push_back({ib, A_BTSET, 0});
                if ((int)g_ph.size() - 1 == g_hotPh) RRect(dc, ib, S(8), g_t.hover);
                DrawVecIcon(dc, VI_INFO, ib, g_t.dim);
            }
            p.y += S(48);
            if (sel) { PBtn(p, MkR(p.pad + S(44), p.y, cw - S(44), S(30)), L"Disconnect", A_BTDISC, (int)i); p.y += S(36); }
        }
        p.y += S(4);
        PBtn(p, MkR(p.pad, p.y, cw, S(28)), L"Bluetooth settings (pair / connect devices)", A_BTSET, 0, false, LI(LU_GEAR));
        p.y += S(34);
        PText(p, L"The switch uses the Windows Radios API (hidden PowerShell step, 1-2 s).", g_fs, g_t.dim, S(15));
        PText(p, L"Pairing and connecting devices are done in Bluetooth settings.", g_fs, g_t.dim, S(15));
        break;
    }
    case P_CC: {
        const int gp8 = S(8), hw = (cw - gp8) / 2, th = S(56), ip = S(12);
        {   // top block: Wi-Fi + Bluetooth stacked in one card (left), Dark Mode + Focus (right)
            const int lw = (cw - gp8) / 2, rw = cw - gp8 - lw, bigH = th * 2 + gp8;
            RECT big = MkR(p.pad, p.y, lw, bigH); RRect(dc, big, S(tok::kRadiusCard), g_t.card);
            auto row = [&](RECT rr, const wchar_t* vg, const wchar_t* label, const wchar_t* sub, bool on, int id, int chev) {
                g_ph.push_back({rr, id, 0});
                if ((int)g_ph.size() - 1 == g_hotPh) RRect(dc, MkR(rr.left + S(3), rr.top + S(2), rr.right - rr.left - S(6), rr.bottom - rr.top - S(4)), S(tok::kRadiusCard - 2), g_t.cardHi);
                const int cr = S(16), cx = rr.left + S(12) + cr, cy = (rr.top + rr.bottom) / 2;
                Circle(dc, cx, cy, cr, on ? g_t.accent : g_t.cardHi);
                DrawVecIcon(dc, vg[1], MkR(cx - cr, cy - cr, 2 * cr, 2 * cr), on ? g_t.accentText : g_t.text);
                RECT z = {rr.right - S(26), rr.top, rr.right - S(2), rr.bottom};
                g_ph.push_back({z, chev, 0});
                if ((int)g_ph.size() - 1 == g_hotPh) RRect(dc, MkR(z.left, cy - S(14), z.right - z.left, S(28)), S(8), g_t.hover);
                DrawVecIcon(dc, VI_CHEV_R, z, g_t.dim, S(14));
                RECT t1 = {cx + cr + S(8), rr.top + S(7), z.left, cy + S(2)}, t2 = {cx + cr + S(8), cy + S(1), z.left, rr.bottom - S(6)};
                DT(dc, g_fb, g_t.text, label, t1, DT_LEFT | DT_BOTTOM | DT_SINGLELINE | DT_END_ELLIPSIS);
                DT(dc, g_fs, g_t.dim, sub, t2, DT_LEFT | DT_TOP | DT_SINGLELINE | DT_END_ELLIPSIS);
            };
            swprintf(a, 96, L"%ls", g_s.wifiOn ? g_s.ssid : g_s.wifiRadio ? L"Not connected" : L"Off");
            row(MkR(p.pad, p.y, lw, th), LI(LU_WIFI), L"Wi-Fi", a, g_s.wifiOn, A_WIFI, A_WIFI_PAGE);
            swprintf(b, 96, L"%d connected", (int)g_s.btDevices.size());
            row(MkR(p.pad, p.y + th + gp8, lw, th), LI(LU_BT), L"Bluetooth", g_s.btRadio == 0 ? L"Off" : g_s.btRadio == -2 ? L"Not available" : (g_s.btPresent || g_s.btRadio == 1) ? b : L"Checking...", g_s.btRadio == 1 || (g_s.btRadio < 0 && !g_s.btDevices.empty()), A_BT, A_BT_PAGE);
            Fill(dc, MkR(p.pad + S(14), p.y + th + gp8 / 2, lw - S(28), 1), g_t.border);
            PTile(p, MkR(p.pad + lw + gp8, p.y, rw, th), LI(LU_MOON), L"Dark Mode", g_darkMode == 1 ? L"On" : g_darkMode == 0 ? L"Off" : L"-", g_darkMode == 1, A_DARK);
            PTile(p, MkR(p.pad + lw + gp8, p.y + th + gp8, rw, th), LI(LU_BELL_OFF), L"Focus", g_s.dnd ? L"Do Not Disturb" : L"Off", g_s.dnd, A_DND);
            p.y += bigH + gp8;
        }
        { const int nl = NightLightState(); PTile(p, MkR(p.pad, p.y, hw, th), LI(LU_SUN), L"Night Light", nl < 0 ? L"Open settings" : nl ? L"On" : L"Off", nl == 1, A_NIGHT); }
        PTile(p, MkR(p.pad + hw + gp8, p.y, hw, th), LI(LU_ZAP), L"Power Mode", g_s.powerMode[0] ? g_s.powerMode : L"Battery", false, A_OPENPOP, P_BATT);
        p.y += th + gp8;
        {   // Display card: label + slider with the icon inside the fill (macOS style); scroll over it changes brightness
            const RECT card = MkR(p.pad, p.y, cw, S(76)); RRect(dc, card, S(tok::kRadiusCard), g_t.card);
            g_ph.push_back({card, A_NONE, 1});
            RECT t = {p.pad + ip, p.y + S(8), p.W - p.pad - ip, p.y + S(28)}; DT(dc, g_fb, g_t.text, L"Display", t);
            if (g_s.bright >= 0) PSlider(p, MkR(p.pad + ip, p.y + S(36), cw - 2 * ip, S(30)), g_s.bright / 100.0, LI(LU_SUN), A_BRIGHT);
            else { RECT n = {p.pad + ip, p.y + S(34), p.W - p.pad - ip, p.y + S(62)}; DT(dc, g_fs, g_t.dim, L"Brightness control is not available for this display.", n); }
            p.y += S(76) + gp8;
        }
        {   // Sound card: header (output device, opens the device page) + slider; scroll over it changes volume
            const RECT card = MkR(p.pad, p.y, cw, S(76)); RRect(dc, card, S(tok::kRadiusCard), g_t.card);
            g_ph.push_back({card, A_NONE, 2});
            RECT hd = MkR(p.pad + S(4), p.y + S(4), cw - S(8), S(30));
            g_ph.push_back({hd, A_SOUNDPAGE, 0});
            if ((int)g_ph.size() - 1 == g_hotPh) RRect(dc, hd, S(8), g_t.cardHi);
            RECT t = {p.pad + ip, p.y + S(8), p.W - p.pad - S(150), p.y + S(28)}; DT(dc, g_fb, g_t.text, L"Sound", t);
            RECT od = {p.W - p.pad - S(190), p.y + S(8), p.W - p.pad - ip - S(18), p.y + S(28)};
            DT(dc, g_fs, g_t.dim, g_s.outDev[0] ? g_s.outDev : L"Output", od, DT_RIGHT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
            DrawVecIcon(dc, VI_CHEV_R, MkR(p.W - p.pad - ip - S(18), p.y + S(8), S(18), S(20)), g_t.dim, S(14));
            if (g_s.vol >= 0) {
                PSlider(p, MkR(p.pad + ip, p.y + S(36), cw - 2 * ip - S(38), S(30)), g_s.mute ? 0.0 : g_s.vol, g_s.mute ? LI(LU_SPK_X) : LI(LU_SPK), A_VOL);
                PBtn(p, MkR(p.W - p.pad - ip - S(32), p.y + S(36), S(32), S(30)), LI(LU_SPK_X), A_MUTE, 0, g_s.mute);
            }
            p.y += S(76) + gp8;
             if (g_c.media) {
            const bool have = g_s.mediaOk;
            const bool prog = have && g_s.mediaDur > 0;
            const int ch = S(prog ? 108 : 92);
            RECT card = MkR(p.pad, p.y, cw, ch); RRect(dc, card, S(tok::kRadiusCard), g_t.card);
            RECT ic = MkR(card.left + S(12), card.top + S(12), S(52), S(52));
            RRect(dc, ic, S(10), g_t.cardHi);
            if (have && g_s.mediaCover) {
                BITMAP bm = {}; GetObject(g_s.mediaCover, sizeof(bm), &bm);
                HDC md = CreateCompatibleDC(dc); HGDIOBJ ob = SelectObject(md, g_s.mediaCover);
                SetStretchBltMode(dc, HALFTONE); SetBrushOrgEx(dc, 0, 0, nullptr);
                const int side = std::min(bm.bmWidth, bm.bmHeight), sx = (bm.bmWidth - side) / 2, sy = (bm.bmHeight - side) / 2;  // centre-crop to a square
                const int sv = SaveDC(dc);
                HRGN rg = CreateRoundRectRgn(ic.left, ic.top, ic.right + 1, ic.bottom + 1, S(10), S(10)); SelectClipRgn(dc, rg);
                StretchBlt(dc, ic.left, ic.top, ic.right - ic.left, ic.bottom - ic.top, md, sx, sy, side, side, SRCCOPY);
                RestoreDC(dc, sv); DeleteObject(rg);
                SelectObject(md, ob); DeleteDC(md);
            } else DT(dc, g_ficonL, g_t.dim, LI(LU_MUSIC), ic, DT_CENTER | DT_VCENTER);
            const bool multi = have && g_s.mediaCount > 1;
            RECT t1 = {ic.right + S(10), card.top + S(12), card.right - S(12) - (multi ? S(26) : 0), card.top + S(32)};
            if (multi) {
                RECT sb = MkR(card.right - S(36), card.top + S(8), S(26), S(26));
                g_ph.push_back({sb, A_MSESS, 0});
                const bool hs = (int)g_ph.size() - 1 == g_hotPh;
                if (hs) RRect(dc, sb, S(8), g_t.cardHi);
                DT(dc, g_ficon, g_t.dim, LI(LU_SHUFFLE), sb, DT_CENTER | DT_VCENTER);
            }
            RECT t2 = {ic.right + S(10), card.top + S(32), card.right - S(12), card.top + S(54)};
            const wchar_t* title = have ? g_s.mediaTitle : (g_s.audioActive ? L"Audio playing" : L"Nothing playing");
            const wchar_t* sub = have ? (g_s.mediaArtist[0] ? g_s.mediaArtist : g_s.mediaApp) : (g_s.audioActive ? g_s.audioApp : L"Start music or a video to control it here");
            DT(dc, g_fb, g_t.text, title, t1, DT_LEFT | DT_VCENTER | DT_END_ELLIPSIS | DT_SINGLELINE);
            DT(dc, g_fs, g_t.dim, sub, t2, DT_LEFT | DT_VCENTER | DT_END_ELLIPSIS | DT_SINGLELINE);
            const int bs = S(30), gap = S(10), bx = card.left + (cw - (bs * 3 + gap * 2)) / 2, by = card.bottom - bs - S(8);
            if (prog) {
                RECT pb = MkR(card.left + S(12), card.top + S(60), cw - S(24), S(4));
                RRect(dc, pb, S(2), g_t.cardHi);
                const int pw = (int)((pb.right - pb.left) * std::min(1.0, (double)g_s.mediaPos / g_s.mediaDur));
                if (pw > 0) { RECT pf = pb; pf.right = pf.left + pw; RRect(dc, pf, S(2), g_t.accent); }
            }
            const int enMask[3] = {4, 1, 2};
            const bool playing = have ? g_s.mediaPlaying : g_s.audioActive;
            const struct { const wchar_t* g; int id; } mb[] = {{LI(LU_PREV), A_PREV}, {playing ? LI(LU_PAUSE) : LI(LU_PLAY), A_PLAY}, {LI(LU_NEXT), A_NEXT}};
            for (int k = 0; k < 3; ++k) {
                RECT b = MkR(bx + k * (bs + gap), by, bs, bs);
                const bool en = !have || (g_s.mediaFlags & enMask[k]);
                if (en) g_ph.push_back({b, mb[k].id, 0});
                const bool hot = en && (int)g_ph.size() - 1 == g_hotPh;
                const bool main = k == 1;
                Circle(dc, (b.left + b.right) / 2, (b.top + b.bottom) / 2, bs / 2, main ? g_t.accent : hot ? g_t.cardHi : g_t.card);
                DrawVecIcon(dc, mb[k].g[1], MkR(b.left + S(2), b.top + S(2), bs - S(4), bs - S(4)), !en ? g_t.dim : main ? g_t.accentText : g_t.text);
            }
            p.y += ch + S(8);
        }
        {
            const int ch = S(104);
            RECT card = MkR(p.pad, p.y, cw, ch); RRect(dc, card, S(tok::kRadiusCard), g_t.card);
            // status row: opens Power & sleep settings
            RECT row = MkR(card.left + S(4), card.top + S(4), cw - S(8), S(30));
            g_ph.push_back({row, A_POWERSET, 0});
            if ((int)g_ph.size() - 1 == g_hotPh) RRect(dc, row, S(8), g_t.cardHi);
            std::wstring st = g_s.powerMode[0] ? g_s.powerMode : L"Power";
            if (g_s.saver) st += L"  -  Battery saver";
            if (g_s.batt >= 0) st += L"  -  " + std::to_wstring(g_s.batt) + L"%";
            RECT ri = {row.left + S(6), row.top, row.left + S(28), row.bottom};
            DT(dc, g_ficon, g_t.dim, LI(LU_POWER), ri, DT_CENTER | DT_VCENTER);
            RECT rt = {ri.right + S(4), row.top, row.right - S(24), row.bottom};
            const wchar_t* cap = nullptr;
            const struct { const wchar_t* t; int id; int k; } pw[] = {{L"Lock", A_LOCK, PI_LOCK}, {L"Sleep", A_SLEEP, PI_SLEEP}, {L"Sign out", A_LOGOUT, PI_SIGNOUT}, {L"Restart", A_RESTART, PI_RESTART}, {L"Shut down", A_SHUT, PI_SHUT}};
            const int d = S(40), gp = (cw - S(16) - d * 5) / 4, by = card.bottom - d - S(10);
            std::vector<std::pair<RECT, int>> circ;
            for (int k = 0; k < 5; ++k) {
                RECT b = MkR(card.left + S(8) + k * (d + gp), by, d, d);
                g_ph.push_back({b, pw[k].id, 0});
                const bool hot = (int)g_ph.size() - 1 == g_hotPh;
                if (hot) cap = pw[k].t;
                const bool danger = pw[k].id == A_SHUT || pw[k].id == A_RESTART;
                const COLORREF bg = hot ? (danger ? RGB(200, 60, 60) : g_t.accent) : g_t.cardHi;
                const COLORREF fg = hot ? (danger ? RGB(255, 255, 255) : g_t.accentText) : g_t.text;
                const int cx = (b.left + b.right) / 2, cy = (b.top + b.bottom) / 2;
                Circle(dc, cx, cy, d / 2, bg);
                DrawPowerIcon(dc, pw[k].k, cx, cy, S(8), fg, bg);
            }
            DT(dc, g_fs, cap ? g_t.text : g_t.dim, cap ? cap : st.c_str(), rt, DT_LEFT | DT_VCENTER | DT_END_ELLIPSIS | DT_SINGLELINE);
            p.y += ch + S(8);
        }
   }
        PText(p, L"Quick tools", g_fb, g_t.text, S(22));
        {
            const struct { const wchar_t* g; const wchar_t* t; int id; } qt[] = {
                {LI(LU_CAMERA), L"Screenshot", A_SHOT}, {LI(LU_ACTIVITY), L"Task Manager", A_TASKMGR}, {LI(LU_GEAR), L"Settings", A_SETTINGS},
                {LI(LU_DESKTOPS), L"Desktops", A_DESKTOPS}, {LI(LU_CLIPBOARD), L"Clipboard", A_CLIP}, {LI(LU_SLIDERS), L"Preferences", A_PREFS}};
            const int gp = S(8), tw = (cw - gp * 2) / 3, th = S(62);
            for (int k = 0; k < 6; ++k) {
                RECT t = MkR(p.pad + (k % 3) * (tw + gp), p.y + (k / 3) * (th + gp), tw, th);
                g_ph.push_back({t, qt[k].id, 0});
                const bool hot = (int)g_ph.size() - 1 == g_hotPh;
                RRect(dc, t, S(tok::kRadiusCard), hot ? g_t.cardHi : g_t.card);
                RECT gr = {t.left, t.top + S(8), t.right, t.top + S(34)};
                DT(dc, g_ficonL, hot ? g_t.accent : g_t.text, qt[k].g, gr, DT_CENTER | DT_VCENTER);
                RECT lr = {t.left + S(2), t.top + S(36), t.right - S(2), t.bottom - S(4)};
                DT(dc, g_fs, g_t.dim, qt[k].t, lr, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            }
            p.y += th * 2 + gp + S(8);
        }
        if (!g_note.empty()) PText(p, g_note.c_str(), g_fs, g_t.bad, S(16));
        break;
    }
    case P_PREFS: {
        PHeader(p, L"Preferences", L"Changes apply instantly and override Windhawk settings");
        {   // tabs
            static const wchar_t* tn[] = {L"General", L"Indicators", L"Power", L"More"};
            const int gp = S(4), tw = (cw - gp * 3) / 4;
            for (int k = 0; k < 4; ++k) PBtn(p, MkR(p.pad + k * (tw + gp), p.y, tw, S(30)), tn[k], A_PREFTAB, k, g_prefTab == k);
            p.y += S(30) + S(10);
        }
        auto switchRow = [&](int y, const wchar_t* label, bool on, int id, int v) {
            RECT row = MkR(p.pad, y, cw, S(34));
            g_ph.push_back({row, id, v});
            if ((int)g_ph.size() - 1 == g_hotPh) RRect(dc, MkR(row.left + S(4), row.top + S(1), cw - S(8), S(32)), S(8), g_t.cardHi);
            RECT lab = {row.left + S(14), row.top, row.right - S(64), row.bottom}; DT(dc, g_f, g_t.text, label, lab, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
            RECT sw = {row.right - S(54), row.top + S(7), row.right - S(10), row.top + S(27)};
            RRect(dc, sw, S(10), on ? g_t.accent : g_t.cardHi);
            Circle(dc, on ? sw.right - S(10) : sw.left + S(10), (sw.top + sw.bottom) / 2, S(8), on ? g_t.accentText : g_t.dim);
        };
        auto togRow = [&](int idx, int y) { const TogDef& t = kTogs[idx]; switchRow(y, t.label, t.kind == 0 ? *CfgBool(t.key) : WidgetListed(t.key), A_TOG, idx); };
        auto group = [&](const wchar_t* title, int first, int count, int extra) {
            PLabel(p, title);
            RECT card = MkR(p.pad, p.y, cw, S(34) * (count + extra) + S(4)); RRect(dc, card, S(tok::kRadiusCard), g_t.card);
            for (int k = 0; k < count; ++k) togRow(first + k, p.y + S(2) + k * S(34));
            return card;
        };
        auto chips = [&](const wchar_t* const* names, const int* vals, int n, int cur, int id, int cols) {
            const int gp = S(6), chw = (cw - gp * (cols - 1)) / cols, chh = S(32);
            for (int k = 0; k < n; ++k) {
                RECT c = MkR(p.pad + (k % cols) * (chw + gp), p.y + (k / cols) * (chh + gp), chw, chh);
                g_ph.push_back({c, id, vals[k]});
                const bool hot = (int)g_ph.size() - 1 == g_hotPh, on = vals[k] == cur;
                RRect(dc, c, S(tok::kRadiusItem + 2), on ? g_t.accent : hot ? g_t.cardHi : g_t.card);
                DT(dc, g_f, on ? g_t.accentText : g_t.text, names[k], c, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            }
            p.y += ((n + cols - 1) / cols) * (chh + gp) + S(2);
        };
        if (g_prefTab == 0) {   // General: modules + menu bar
            group(L"Modules", 0, 5, 0); p.y += S(34) * 5 + S(4) + S(8);
            RECT card = group(L"Menu bar", 5, 4, 2);
            switchRow(p.y + S(2) + 4 * S(34), L"Dynamic Island (centre)", g_c.island, A_PREFB, 0);
            switchRow(p.y + S(2) + 5 * S(34), L"Reduced motion", g_c.reduceMotion, A_PREFB, 1);
            p.y += S(34) * 6 + S(4) + S(8); (void)card;
        } else if (g_prefTab == 1) {   // Indicators
            PLabel(p, L"Visible in the menu bar");
            const int gp = S(6), chw = (cw - gp * 2) / 3, chh = S(32);
            for (int k = 0; k < 9; ++k) {
                const int idx = 9 + k; const TogDef& t = kTogs[idx];
                const bool on = WidgetListed(t.key);
                RECT c = MkR(p.pad + (k % 3) * (chw + gp), p.y + (k / 3) * (chh + gp), chw, chh);
                g_ph.push_back({c, A_TOG, idx});
                const bool hot = (int)g_ph.size() - 1 == g_hotPh;
                RRect(dc, c, S(tok::kRadiusItem + 2), on ? g_t.accent : hot ? g_t.cardHi : g_t.card);
                DT(dc, g_f, on ? g_t.accentText : g_t.dim, t.label + (wcsncmp(t.label, L"Show ", 5) == 0 ? 5 : 0), c, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            }
            p.y += 3 * (chh + gp) + S(6);
            PText(p, L"Dynamic indicators sit left, system indicators right.", g_fs, g_t.dim, S(18));
            PText(p, L"Slots keep a fixed width so nothing shifts.", g_fs, g_t.dim, S(18));
            p.y += S(6);
        } else if (g_prefTab == 2) {   // Power: charger + performance
            PLabel(p, L"Charger");
            { RECT card = MkR(p.pad, p.y, cw, S(34) + S(4)); RRect(dc, card, S(tok::kRadiusCard), g_t.card); switchRow(p.y + S(2), L"Charger warnings", PrefGet(L"chgWarn", 1) != 0, A_PREFB, 2); p.y += S(34) + S(4) + S(8); }
            PLabel(p, L"Expected adapter wattage");
            { static const wchar_t* nm[] = {L"45 W", L"65 W", L"90 W", L"100 W"}; static const int vv[] = {45, 65, 90, 100}; chips(nm, vv, 4, PrefGet(L"chgW", 65), A_PREFV, 4); }
            PText(p, L"Used only to compare with a detected adapter. Windows", g_fs, g_t.dim, S(16));
            PText(p, L"does not report adapter wattage on most laptops.", g_fs, g_t.dim, S(16));
            p.y += S(10);
            PLabel(p, L"Performance");
            { static const wchar_t* pn[] = {L"Eco", L"Balanced", L"Visual"}; static const int pv[] = {0, 1, 2}; chips(pn, pv, 3, g_c.profile, A_PROFILE, 3); }
            p.y += S(6);
            PLabel(p, L"Refresh interval");
            { static const wchar_t* rn[] = {L"Auto", L"1 s", L"2 s", L"5 s"}; static const int rv[] = {0, 1000, 2000, 5000}; chips(rn, rv, 4, g_c.refreshMs, A_PREFR, 4); }
            p.y += S(6);
        } else {   // More: appearance + calendar
            PLabel(p, L"Appearance");
            { static const wchar_t* tn[] = {L"Follow Windows", L"Dark", L"Light"}; static const int tv[] = {0, 1, 2}; chips(tn, tv, 3, g_c.theme, A_PREFT, 3); }
            p.y += S(6);
            PLabel(p, L"Icons");
            { static const wchar_t* in[] = {L"Native", L"Squircle", L"Custom"}; static const int iv[] = {0, 1, 2}; chips(in, iv, 3, g_c.iconMode, A_ICONMODE, 3); }
            p.y += S(6);
            { const int bw2 = (cw - S(8)) / 2; PBtn(p, MkR(p.pad, p.y, bw2, S(28)), L"Reload icons", A_ICONRELOAD); PBtn(p, MkR(p.pad + bw2 + S(8), p.y, bw2, S(28)), L"Overrides folder", A_ICONDIR); p.y += S(34); }
            PLabel(p, L"Calendar");
            if (g_srcs.empty()) {
                RECT card = MkR(p.pad, p.y, cw, S(58)); RRect(dc, card, S(tok::kRadiusCard), g_t.card);
                RECT l1 = {card.left + S(14), card.top + S(8), card.right - S(14), card.top + S(28)};
                DT(dc, g_f, g_t.text, L"No calendar sources", l1, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
                RECT l2 = {card.left + S(14), card.top + S(28), card.right - S(14), card.top + S(50)};
                DT(dc, g_fs, g_t.dim, L"Add up to 4 in Windhawk > MacDock > Calendar 1-4", l2, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
                p.y += S(58) + S(8);
            }
            for (size_t i = 0; i < g_srcs.size(); ++i) {
                const CalSrc& c = g_srcs[i];
                RECT card = MkR(p.pad, p.y, cw, S(50)); RRect(dc, card, S(tok::kRadiusCard), g_t.card);
                Circle(dc, card.left + S(16), card.top + S(17), S(5), c.color);
                RECT l1 = {card.left + S(30), card.top + S(6), card.right - S(64), card.top + S(26)};
                DT(dc, g_fb, c.enabled ? g_t.text : g_t.dim, c.name.c_str(), l1, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
                RECT l2 = {card.left + S(30), card.top + S(26), card.right - S(64), card.top + S(46)};
                DT(dc, g_fs, g_t.dim, c.enabled ? (c.status.empty() ? L"Not loaded yet" : c.status.c_str()) : L"Disabled", l2, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
                RECT sw = {card.right - S(52), card.top + S(15), card.right - S(10), card.top + S(35)};
                g_ph.push_back({MkR(card.left, card.top, cw, S(50)), A_CALSRC, (int)i});
                RRect(dc, sw, S(10), c.enabled ? g_t.accent : g_t.cardHi);
                Circle(dc, c.enabled ? sw.right - S(10) : sw.left + S(10), (sw.top + sw.bottom) / 2, S(8), g_t.accentText);
                p.y += S(50) + S(6);
            }
            if (!g_srcs.empty()) { PBtn(p, MkR(p.pad, p.y, cw, S(28)), L"Refresh all", A_ICSREFRESH, 0, false, L""); p.y += S(34); }
            p.y += S(4);
        }
        PBtn(p, MkR(p.pad, p.y, cw, S(32)), L"Reset to Windhawk settings", A_RESETPREFS, 0, false, LI(LU_RESTART)); p.y += S(38);
        break;
    }
    default: break;
    }
    endY = p.y + S(tok::kPad) - S(4);
}

// ======================================================================
// About This PC (custom window; static hardware facts are gathered once on a worker thread and cached)
// ======================================================================
static const wchar_t* ABOUT_CLASS = L"WindhawkMacDockAbout";
static constexpr UINT WM_MD_ABOUT = WM_APP + 24;
static constexpr const wchar_t* kMacDockVersion = L"0.5.1";
struct AboutInfo { std::wstring host, maker, model, windows, cpu, ram, gpu, storage, arch; bool ready = false; };
static AboutInfo g_about;
static HWND g_aboutWnd;
static volatile LONG g_aboutBusy, g_aboutThreads;
static int g_aboutHot = -1; static ULONGLONG g_aboutCopied;
static std::wstring RegStr(HKEY root, const wchar_t* path, const wchar_t* name) {
    wchar_t buf[512]; DWORD sz = sizeof(buf), type = 0; HKEY k = nullptr; std::wstring out;
    if (RegOpenKeyExW(root, path, 0, KEY_READ | KEY_WOW64_64KEY, &k) == ERROR_SUCCESS) {
        if (RegQueryValueExW(k, name, nullptr, &type, reinterpret_cast<LPBYTE>(buf), &sz) == ERROR_SUCCESS && type == REG_SZ) out = buf;
        RegCloseKey(k);
    }
    while (!out.empty() && (out.back() == L' ' || out.back() == L'\0')) out.pop_back();
    size_t b = 0; while (b < out.size() && out[b] == L' ') ++b;
    return out.substr(b);
}
static DWORD RegDword(HKEY root, const wchar_t* path, const wchar_t* name) {
    DWORD v = 0, sz = sizeof(v), type = 0; HKEY k = nullptr;
    if (RegOpenKeyExW(root, path, 0, KEY_READ | KEY_WOW64_64KEY, &k) == ERROR_SUCCESS) { RegQueryValueExW(k, name, nullptr, &type, reinterpret_cast<LPBYTE>(&v), &sz); RegCloseKey(k); }
    return v;
}
static std::wstring FmtGB(double bytes) {
    wchar_t b[48];
    if (bytes >= 1099511627776.0 * 0.95) swprintf(b, 48, L"%.2f TB", bytes / 1099511627776.0); else swprintf(b, 48, L"%.0f GB", bytes / 1073741824.0);
    return b;
}
static DWORD WINAPI AboutThread(LPVOID) {
    AboutInfo* a = new (std::nothrow) AboutInfo();
    if (a) {
        wchar_t host[256]; DWORD n = 256;
        if (GetComputerNameExW(ComputerNamePhysicalDnsHostname, host, &n)) a->host = host;
        a->maker = RegStr(HKEY_LOCAL_MACHINE, L"HARDWARE\\DESCRIPTION\\System\\BIOS", L"SystemManufacturer");
        a->model = RegStr(HKEY_LOCAL_MACHINE, L"HARDWARE\\DESCRIPTION\\System\\BIOS", L"SystemProductName");
        const wchar_t* cv = L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion";
        std::wstring prod = RegStr(HKEY_LOCAL_MACHINE, cv, L"ProductName");
        const std::wstring build = RegStr(HKEY_LOCAL_MACHINE, cv, L"CurrentBuild"), ver = RegStr(HKEY_LOCAL_MACHINE, cv, L"DisplayVersion");
        const DWORD ubr = RegDword(HKEY_LOCAL_MACHINE, cv, L"UBR");
        if (_wtoi(build.c_str()) >= 22000) { const size_t p = prod.find(L"Windows 10"); if (p != std::wstring::npos) prod.replace(p, 10, L"Windows 11"); }  // the registry value still says "Windows 10" on Windows 11
        a->windows = prod + (ver.empty() ? L"" : L"  " + ver) + (build.empty() ? L"" : L"  (build " + build + (ubr ? L"." + std::to_wstring(ubr) : L"") + L")");
        a->cpu = RegStr(HKEY_LOCAL_MACHINE, L"HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0", L"ProcessorNameString");
        ULONGLONG kb = 0; typedef BOOL(WINAPI* PGetPhys)(PULONGLONG);
        static PGetPhys gp = (PGetPhys)GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "GetPhysicallyInstalledSystemMemory");
        double bytes = 0;
        if (gp && gp(&kb) && kb) bytes = (double)kb * 1024.0; else { MEMORYSTATUSEX ms = {sizeof(ms)}; if (GlobalMemoryStatusEx(&ms)) bytes = (double)ms.ullTotalPhys; }
        a->ram = bytes > 0 ? FmtGB(bytes) : L"-";
        std::vector<std::wstring> gpus;
        for (DWORD i = 0;; ++i) {
            DISPLAY_DEVICEW dd = {sizeof(dd)};
            if (!EnumDisplayDevicesW(nullptr, i, &dd, 0)) break;
            if (dd.StateFlags & DISPLAY_DEVICE_MIRRORING_DRIVER) continue;
            std::wstring nm = dd.DeviceString; if (nm.empty() || nm.find(L"Basic") != std::wstring::npos) continue;
            if (std::find(gpus.begin(), gpus.end(), nm) == gpus.end()) gpus.push_back(nm);
        }
        for (size_t i = 0; i < gpus.size(); ++i) { if (i) a->gpu += L"  /  "; a->gpu += gpus[i]; }
        if (a->gpu.empty()) a->gpu = L"-";
        double total = 0; wchar_t drives[256];
        const DWORD dn = GetLogicalDriveStringsW(255, drives);
        for (DWORD i = 0; i < dn;) { const wchar_t* d = drives + i; if (GetDriveTypeW(d) == DRIVE_FIXED) { ULARGE_INTEGER fr, tt, tf; if (GetDiskFreeSpaceExW(d, &fr, &tt, &tf)) total += (double)tt.QuadPart; } i += (DWORD)wcslen(d) + 1; }
        a->storage = total > 0 ? FmtGB(total) + L" (fixed drives)" : L"-";
        SYSTEM_INFO si; GetNativeSystemInfo(&si);
        a->arch = si.wProcessorArchitecture == PROCESSOR_ARCHITECTURE_AMD64 ? L"x64 (AMD64)" : si.wProcessorArchitecture == PROCESSOR_ARCHITECTURE_ARM64 ? L"ARM64" : si.wProcessorArchitecture == PROCESSOR_ARCHITECTURE_INTEL ? L"x86" : L"Unknown";
        a->ready = true;
        if (g_stopping || !g_ctl || !PostMessageW(g_ctl, WM_MD_ABOUT, 0, (LPARAM)a)) delete a;
    }
    InterlockedExchange(&g_aboutBusy, 0); InterlockedDecrement(&g_aboutThreads);
    return 0;
}
static std::wstring AboutText() {
    std::wstring t;
    t += L"Device: " + g_about.host + L"\r\n";
    t += L"Manufacturer: " + g_about.maker + L"\r\nModel: " + g_about.model + L"\r\n";
    t += L"Windows: " + g_about.windows + L"\r\nProcessor: " + g_about.cpu + L"\r\nMemory: " + g_about.ram + L"\r\n";
    t += L"Graphics: " + g_about.gpu + L"\r\nStorage: " + g_about.storage + L"\r\nArchitecture: " + g_about.arch + L"\r\n";
    t += std::wstring(L"MacDock: ") + kMacDockVersion + L"\r\n";
    return t;
}
struct AboutBtn { RECT r; int id; const wchar_t* t; };
static std::vector<AboutBtn> g_aboutBtns; static RECT g_aboutClose;
static void AboutPaint(HDC dc, int W, int H) {
    Fill(dc, MkR(0, 0, W, H), g_t.surface);
    g_aboutBtns.clear();
    GxBegin(dc);
    const int cx = W / 2;
    // close dot (the only window control)
    g_aboutClose = {0, 0, 0, 0};   // the standard title bar provides the window controls
    // device illustration (generic laptop, vector)
    {
        const int sw = S(150), sh = S(92), top = S(26);
        RECT scr = MkR(cx - sw / 2, top, sw, sh); RRect(dc, scr, S(8), g_t.card, g_t.border);
        RECT in = scr; InflateRect(&in, -S(6), -S(6)); RRect(dc, in, S(4), g_t.cardHi);
        RECT glow = in; glow.left += (in.right - in.left) / 3; glow.top += (in.bottom - in.top) / 2; RRect(dc, glow, S(4), g_t.accent);
        RECT base = MkR(cx - sw / 2 - S(16), top + sh + S(2), sw + S(32), S(8)); RRect(dc, base, S(4), g_t.card, g_t.border);
        RECT notch = MkR(cx - S(18), base.top, S(36), S(3)); Fill(dc, notch, g_t.cardHi);
    }
    int y = S(134);
    RECT nm = {S(20), y, W - S(20), y + S(34)};
    DT(dc, g_fbig, g_t.text, g_about.ready ? g_about.host.c_str() : L"This PC", nm, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    y += S(34);
    std::wstring mm = g_about.maker + (g_about.maker.empty() || g_about.model.empty() ? L"" : L"  ") + g_about.model;
    RECT md = {S(20), y, W - S(20), y + S(22)};
    DT(dc, g_f, g_t.dim, g_about.ready ? mm.c_str() : L"Reading system information...", md, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    y += S(40);
    if (g_about.ready) {
        const struct { const wchar_t* k; const std::wstring* v; } rows[] = {
            {L"Processor", &g_about.cpu}, {L"Memory", &g_about.ram}, {L"Graphics", &g_about.gpu}, {L"Storage", &g_about.storage},
            {L"Windows", &g_about.windows}, {L"Architecture", &g_about.arch}};
        for (const auto& rw : rows) {
            RECT k = {S(20), y, cx - S(8), y + S(24)}, v = {cx + S(8), y, W - S(20), y + S(24)};
            DT(dc, g_fb, g_t.text, rw.k, k, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
            DT(dc, g_f, g_t.dim, rw.v->c_str(), v, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
            y += S(26);
        }
        RECT k = {S(20), y, cx - S(8), y + S(24)}, v = {cx + S(8), y, W - S(20), y + S(24)};
        DT(dc, g_fb, g_t.text, L"MacDock", k, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
        DT(dc, g_f, g_t.dim, kMacDockVersion, v, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
        y += S(40);
    }
    const bool copied = g_aboutCopied && GetTickCount64() - g_aboutCopied < 1800;
    const struct { int id; const wchar_t* t; } bt[] = {{1, L"More Info..."}, {2, L"System Report..."}, {3, copied ? L"Copied" : L"Copy Info"}};
    const int gp = S(8), bw = (W - S(40) - gp * 2) / 3;
    for (int k = 0; k < 3; ++k) {
        RECT b = MkR(S(20) + k * (bw + gp), y, bw, S(32));
        g_aboutBtns.push_back({b, bt[k].id, bt[k].t});
        RRect(dc, b, S(tok::kRadiusItem + 2), g_aboutHot == bt[k].id ? g_t.cardHi : g_t.card);
        DT(dc, g_f, g_t.text, bt[k].t, b, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    }
    GxEnd();
}
static LRESULT CALLBACK AboutProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
    case WM_PAINT: {
        PAINTSTRUCT ps; BeginPaint(h, &ps); EndPaint(h, &ps);
        RECT rc; GetClientRect(h, &rc);
        HDC sdc = GetDC(h); HDC dc = CreateCompatibleDC(sdc);
        HBITMAP bm = CreateCompatibleBitmap(sdc, rc.right, rc.bottom); HGDIOBJ ob = SelectObject(dc, bm);
        AboutPaint(dc, rc.right, rc.bottom);
        BitBlt(sdc, 0, 0, rc.right, rc.bottom, dc, 0, 0, SRCCOPY);
        SelectObject(dc, ob); DeleteObject(bm); DeleteDC(dc); ReleaseDC(h, sdc);
        return 0;
    }
    case WM_ERASEBKGND: return 1;
    case WM_MOUSEMOVE: {
        const POINT pt = {(short)LOWORD(l), (short)HIWORD(l)};
        int hot = PtInRect(&g_aboutClose, pt) ? 100 : -1;
        for (const auto& b : g_aboutBtns) if (PtInRect(&b.r, pt)) hot = b.id;
        if (hot != g_aboutHot) { g_aboutHot = hot; InvalidateRect(h, nullptr, FALSE); }
        TRACKMOUSEEVENT te = {sizeof(te), TME_LEAVE, h, 0}; TrackMouseEvent(&te);
        return 0;
    }
    case WM_MOUSELEAVE: g_aboutHot = -1; InvalidateRect(h, nullptr, FALSE); return 0;
    case WM_LBUTTONUP: {
        const POINT pt = {(short)LOWORD(l), (short)HIWORD(l)};
        if (PtInRect(&g_aboutClose, pt)) { DestroyWindow(h); return 0; }
        for (const auto& b : g_aboutBtns) if (PtInRect(&b.r, pt)) {
            if (b.id == 1) OpenUri(L"ms-settings:about");
            else if (b.id == 2) ShellExecuteW(nullptr, L"open", L"msinfo32.exe", nullptr, nullptr, SW_SHOWNORMAL);
            else if (b.id == 3 && g_about.ready) {
                const std::wstring t = AboutText();
                if (OpenClipboard(h)) {
                    EmptyClipboard();
                    HGLOBAL mem = GlobalAlloc(GMEM_MOVEABLE, (t.size() + 1) * sizeof(wchar_t));
                    if (mem) { memcpy(GlobalLock(mem), t.c_str(), (t.size() + 1) * sizeof(wchar_t)); GlobalUnlock(mem); if (!SetClipboardData(CF_UNICODETEXT, mem)) GlobalFree(mem); }
                    CloseClipboard();
                }
                g_aboutCopied = GetTickCount64(); SetTimer(h, 1, 1900, nullptr); InvalidateRect(h, nullptr, FALSE);
            }
            return 0;
        }
        return 0;
    }
    case WM_TIMER: KillTimer(h, 1); InvalidateRect(h, nullptr, FALSE); return 0;
    case WM_KEYDOWN: if (w == VK_ESCAPE) DestroyWindow(h); return 0;
    case WM_DESTROY: if (h == g_aboutWnd) g_aboutWnd = nullptr; return 0;
    }
    return DefWindowProcW(h, m, w, l);
}
static void ShowAbout() {
    if (g_aboutWnd && IsWindow(g_aboutWnd)) { SetForegroundWindow(g_aboutWnd); return; }
    if (!g_about.ready && !g_aboutBusy && !g_stopping) {   // first open: gather once, cached afterwards
        InterlockedExchange(&g_aboutBusy, 1); InterlockedIncrement(&g_aboutThreads);
        HANDLE th = CreateThread(nullptr, 0, AboutThread, nullptr, 0, nullptr);
        if (th) CloseHandle(th); else { InterlockedExchange(&g_aboutBusy, 0); InterlockedDecrement(&g_aboutThreads); }
    }
    const DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;   // ordinary Windows title bar
    RECT wr = {0, 0, S(440), S(500)}; AdjustWindowRectEx(&wr, style, FALSE, 0);
    const int W = wr.right - wr.left, H = wr.bottom - wr.top;
    MONITORINFO mi = {sizeof(mi)}; GetMonitorInfoW(MonitorFromWindow(g_bar, MONITOR_DEFAULTTOPRIMARY), &mi);
    const int x = (mi.rcWork.left + mi.rcWork.right - W) / 2, y = std::max<int>(mi.rcWork.top + S(20), (mi.rcWork.top + mi.rcWork.bottom - H) / 2 - S(30));
    g_aboutWnd = CreateWindowExW(0, ABOUT_CLASS, L"About This PC", style, x, y, W, H, nullptr, nullptr, g_inst, nullptr);
    if (!g_aboutWnd) return;
    SetAttr(g_aboutWnd, 20, (DWORD)(g_t.dark ? 1 : 0));   // dark title bar when the theme is dark
    ShowWindow(g_aboutWnd, SW_SHOW); SetForegroundWindow(g_aboutWnd); SetFocus(g_aboutWnd);
}

// ---- Wi-Fi properties window (separate, like the About window). Read-only facts from the WLAN API; nothing is faked.
static const wchar_t* WIFIP_CLASS = L"WindhawkMacDockWifi";
static HWND g_wpWnd;
static int g_wpHot = -1;
static RECT g_wpClose, g_wpBtn[2];
struct WifiProps { bool ok = false; std::wstring ssid, bssid, state, phy, auth, cipher, adapter; int signal = -1; ULONG rx = 0, tx = 0; };
static WifiProps g_wp;
static void ReadWifiProps() {
    WifiProps w; SampleWifi();
    if (!g_wlan || !g_haveWlanGuid || !pwQuery || !pwFree) { g_wp = w; return; }
    PWLAN_INTERFACE_INFO_LIST l = nullptr;
    if (pwEnum && pwEnum(g_wlan, nullptr, &l) == ERROR_SUCCESS && l) {
        for (DWORD i = 0; i < l->dwNumberOfItems; ++i) if (!memcmp(&l->InterfaceInfo[i].InterfaceGuid, &g_wlanGuid, sizeof(GUID))) w.adapter = l->InterfaceInfo[i].strInterfaceDescription;
        pwFree(l);
    }
    PWLAN_CONNECTION_ATTRIBUTES a = nullptr; DWORD sz = 0;
    if (pwQuery(g_wlan, &g_wlanGuid, wlan_intf_opcode_current_connection, nullptr, &sz, (PVOID*)&a, nullptr) == ERROR_SUCCESS && a) {
        w.ok = true;
        w.state = a->isState == wlan_interface_state_connected ? L"Connected" : a->isState == wlan_interface_state_disconnected ? L"Not connected" : L"Connecting...";
        if (a->isState == wlan_interface_state_connected) {
            const auto& as = a->wlanAssociationAttributes;
            char tmp[40] = {}; memcpy(tmp, as.dot11Ssid.ucSSID, std::min<ULONG>(as.dot11Ssid.uSSIDLength, 32));
            wchar_t ws[40] = {}; MultiByteToWideChar(CP_UTF8, 0, tmp, -1, ws, 40); w.ssid = ws;
            wchar_t b[24]; swprintf(b, 24, L"%02X:%02X:%02X:%02X:%02X:%02X", as.dot11Bssid[0], as.dot11Bssid[1], as.dot11Bssid[2], as.dot11Bssid[3], as.dot11Bssid[4], as.dot11Bssid[5]); w.bssid = b;
            w.signal = (int)as.wlanSignalQuality; w.rx = as.ulRxRate; w.tx = as.ulTxRate;
            static const wchar_t* phy[] = {L"", L"FHSS", L"DSSS", L"IR", L"802.11a", L"802.11b", L"802.11g", L"802.11n (Wi-Fi 4)", L"802.11ac (Wi-Fi 5)", L"802.11ad", L"802.11ax (Wi-Fi 6)", L"802.11be (Wi-Fi 7)"};
            const int pt = (int)as.dot11PhyType; w.phy = pt > 0 && pt < 12 ? phy[pt] : L"Unknown";
            const auto& sc = a->wlanSecurityAttributes;
            switch ((int)sc.dot11AuthAlgorithm) {
                case 1: w.auth = L"Open"; break; case 2: w.auth = L"Shared key"; break; case 3: w.auth = L"WPA-Enterprise"; break; case 4: w.auth = L"WPA-Personal"; break;
                case 6: w.auth = L"WPA2-Enterprise"; break; case 7: w.auth = L"WPA2-Personal"; break; case 8: w.auth = L"WPA3-Enterprise 192"; break; case 9: w.auth = L"WPA3-Personal"; break; case 10: w.auth = L"Enhanced Open (OWE)"; break;
                default: w.auth = L"Unknown"; }
            switch ((int)sc.dot11CipherAlgorithm) { case 0: w.cipher = L"None"; break; case 1: case 5: w.cipher = L"WEP"; break; case 2: w.cipher = L"TKIP"; break; case 4: w.cipher = L"AES-CCMP"; break; case 8: w.cipher = L"GCMP"; break; default: w.cipher = L"Unknown"; }
        }
        pwFree(a);
    }
    g_wp = w;
}
static void WifiPropsPaint(HDC dc, int W, int H) {
    Fill(dc, MkR(0, 0, W, H), g_t.surface);
    GxBegin(dc);
    g_wpClose = MkR(S(14), S(12), S(14), S(14));
    Circle(dc, g_wpClose.left + S(7), g_wpClose.top + S(7), S(6), g_wpHot == 100 ? RGB(255, 95, 86) : g_t.cardHi);
    const int cx = W / 2, hy = S(70);
    Circle(dc, cx, hy, S(30), g_wp.state == L"Connected" ? g_t.accent : g_t.cardHi);
    RECT ir = MkR(cx - S(30), hy - S(30), S(60), S(60)); ir.left += 0;
    DrawVecIcon(dc, VI_WIFI, MkR(cx - S(18), hy - S(16), S(36), S(36)), g_wp.state == L"Connected" ? g_t.accentText : g_t.dim, S(26));
    int y = S(112);
    RECT nm = {S(20), y, W - S(20), y + S(30)};
    DT(dc, g_fbig, g_t.text, g_wp.ssid.empty() ? L"Wi-Fi" : g_wp.ssid.c_str(), nm, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    y += S(30);
    RECT st = {S(20), y, W - S(20), y + S(22)};
    DT(dc, g_f, g_t.dim, g_wp.ok ? g_wp.state.c_str() : L"Wi-Fi information is not available", st, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    y += S(34);
    if (g_wp.ok && g_wp.state == L"Connected") {
        wchar_t a[64], b[64], c[64];
        swprintf(a, 64, L"%d%%", g_wp.signal); swprintf(b, 64, L"%lu Mbps", g_wp.rx / 1000); swprintf(c, 64, L"%lu Mbps", g_wp.tx / 1000);
        const struct { const wchar_t* k; std::wstring v; } rows[] = {
            {L"Signal", a}, {L"Security", g_wp.auth + (g_wp.cipher.empty() ? L"" : L"  (" + g_wp.cipher + L")")}, {L"Protocol", g_wp.phy},
            {L"Receive rate", b}, {L"Transmit rate", c}, {L"BSSID", g_wp.bssid}, {L"Adapter", g_wp.adapter}};
        for (const auto& rw : rows) {
            RECT k = {S(20), y, cx - S(8), y + S(24)}, v = {cx + S(8), y, W - S(20), y + S(24)};
            DT(dc, g_fb, g_t.text, rw.k, k, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
            DT(dc, g_f, g_t.dim, rw.v.c_str(), v, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
            y += S(26);
        }
    }
    const int bw = (W - S(40) - S(8)) / 2, by = H - S(50);
    static const wchar_t* lab[2] = {L"Wi-Fi settings", L"Refresh"};
    for (int i = 0; i < 2; ++i) {
        g_wpBtn[i] = MkR(S(20) + i * (bw + S(8)), by, bw, S(32));
        RRect(dc, g_wpBtn[i], S(10), g_wpHot == i ? g_t.cardHi : g_t.card);
        DT(dc, g_f, g_t.text, lab[i], g_wpBtn[i], DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    }
    GxEnd();
}
static LRESULT CALLBACK WifiPropsProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
    case WM_PAINT: {
        PAINTSTRUCT ps; BeginPaint(h, &ps); EndPaint(h, &ps);
        RECT rc; GetClientRect(h, &rc);
        HDC sdc = GetDC(h); HDC dc = CreateCompatibleDC(sdc);
        HBITMAP bm = CreateCompatibleBitmap(sdc, rc.right, rc.bottom); HGDIOBJ ob = SelectObject(dc, bm);
        WifiPropsPaint(dc, rc.right, rc.bottom);
        BitBlt(sdc, 0, 0, rc.right, rc.bottom, dc, 0, 0, SRCCOPY);
        SelectObject(dc, ob); DeleteObject(bm); DeleteDC(dc); ReleaseDC(h, sdc);
        return 0;
    }
    case WM_ERASEBKGND: return 1;
    case WM_NCHITTEST: {
        POINT pt = {(short)LOWORD(l), (short)HIWORD(l)}; ScreenToClient(h, &pt);
        if (PtInRect(&g_wpClose, pt) || PtInRect(&g_wpBtn[0], pt) || PtInRect(&g_wpBtn[1], pt)) return HTCLIENT;
        return HTCAPTION;
    }
    case WM_MOUSEMOVE: {
        const POINT pt = {(short)LOWORD(l), (short)HIWORD(l)};
        int hot = PtInRect(&g_wpClose, pt) ? 100 : PtInRect(&g_wpBtn[0], pt) ? 0 : PtInRect(&g_wpBtn[1], pt) ? 1 : -1;
        if (hot != g_wpHot) { g_wpHot = hot; InvalidateRect(h, nullptr, FALSE); }
        TRACKMOUSEEVENT te = {sizeof(te), TME_LEAVE, h, 0}; TrackMouseEvent(&te);
        return 0;
    }
    case WM_MOUSELEAVE: g_wpHot = -1; InvalidateRect(h, nullptr, FALSE); return 0;
    case WM_LBUTTONUP: {
        const POINT pt = {(short)LOWORD(l), (short)HIWORD(l)};
        if (PtInRect(&g_wpClose, pt)) { DestroyWindow(h); return 0; }
        if (PtInRect(&g_wpBtn[0], pt)) { OpenUri(L"ms-settings:network-wifi"); return 0; }
        if (PtInRect(&g_wpBtn[1], pt)) { ReadWifiProps(); InvalidateRect(h, nullptr, FALSE); return 0; }
        return 0;
    }
    case WM_KEYDOWN: if (w == VK_ESCAPE) DestroyWindow(h); return 0;
    case WM_DESTROY: if (h == g_wpWnd) g_wpWnd = nullptr; return 0;
    }
    return DefWindowProcW(h, m, w, l);
}
static void ShowWifiProps() {
    ReadWifiProps();
    if (g_wpWnd && IsWindow(g_wpWnd)) { InvalidateRect(g_wpWnd, nullptr, FALSE); SetForegroundWindow(g_wpWnd); return; }
    const int W = S(400), H = S(470);
    MONITORINFO mi = {sizeof(mi)}; GetMonitorInfoW(MonitorFromWindow(g_bar, MONITOR_DEFAULTTOPRIMARY), &mi);
    const int x = (mi.rcWork.left + mi.rcWork.right - W) / 2, y = std::max<int>(mi.rcWork.top + S(20), (mi.rcWork.top + mi.rcWork.bottom - H) / 2 - S(30));
    g_wpWnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST, WIFIP_CLASS, L"Wi-Fi Properties", WS_POPUP, x, y, W, H, nullptr, nullptr, g_inst, nullptr);
    if (!g_wpWnd) return;
    if (SetAttr(g_wpWnd, 33, 2)) { SetAttr(g_wpWnd, 34, (DWORD)g_t.border); SetAttr(g_wpWnd, 20, (DWORD)(g_t.dark ? 1 : 0)); }
    ShowWindow(g_wpWnd, SW_SHOW); SetForegroundWindow(g_wpWnd); SetFocus(g_wpWnd);
}

// ---- popover lifecycle
static void PopPlace() {
    if (!g_pop) return;
    for (const Item& it : g_items) if (it.pop == g_popKind && it.kind == IT_WIDGET) {
        POINT tl = {it.r.left, it.r.top}, br = {it.r.right, it.r.bottom};
        ClientToScreen(g_bar, &tl); ClientToScreen(g_bar, &br);
        g_popAnchor = {tl.x, tl.y, br.x, br.y};
        break;
    }
    HMONITOR hm = MonitorFromRect(&g_popAnchor, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi = {sizeof(mi)}; GetMonitorInfoW(hm, &mi);
    RECT wr; GetWindowRect(g_bar, &wr);
    const int cx = (g_popAnchor.left + g_popAnchor.right) / 2, mid = (mi.rcMonitor.left + mi.rcMonitor.right) / 2;
    int x = cx < mid ? g_popAnchor.left : g_popAnchor.right - g_popW;
    x = std::clamp(x, (int)mi.rcWork.left + S(8), std::max((int)mi.rcWork.left + S(8), (int)mi.rcWork.right - g_popW - S(8)));
    int y = std::max<int>(wr.bottom, mi.rcMonitor.top + S(g_c.height)) + S(4);
    if (y + g_popH > mi.rcWork.bottom) y = std::max<int>(mi.rcWork.top, mi.rcWork.bottom - g_popH);
    SetWindowPos(g_pop, HWND_TOPMOST, x, y, g_popW, g_popH, SWP_NOACTIVATE);
    if (!g_popDwm) SetWindowRgn(g_pop, CreateRoundRectRgn(0, 0, g_popW + 1, g_popH + 1, S(tok::kRadiusPopover) * 2, S(tok::kRadiusPopover) * 2), TRUE);
}
// The popover is painted into an off-screen bitmap sized to the current content (not a fixed 900 px), so repaints while a slider
// is dragged or the mouse moves stay cheap. If the content outgrew the bitmap, it is painted once more at full size.
static void PopRenderEx(bool full) {
    if (!g_pop) return;
    HDC sdc = GetDC(g_pop);
    HDC dc = CreateCompatibleDC(sdc);
    const int maxH = S(900);
    const int bmH = (full || g_popH <= 0) ? maxH : std::min(maxH, g_popH + S(160));
    HBITMAP bm = CreateCompatibleBitmap(sdc, g_popW, bmH);
    HGDIOBJ ob = SelectObject(dc, bm);
    Fill(dc, MkR(0, 0, g_popW, bmH), g_t.surface);
    int endY = 0;
    GxBegin(dc);
    PopPaint(dc, g_popW, endY);
    if (!full && bmH < maxH && endY > bmH - S(4)) {   // content grew: redo at full size
        GxEnd();
        SelectObject(dc, ob); DeleteObject(bm); DeleteDC(dc); ReleaseDC(g_pop, sdc);
        PopRenderEx(true);
        return;
    }
    endY = std::clamp(endY, S(60), maxH);
    if (endY != g_popH) { g_popH = endY; PopPlace(); }
    if (!g_popDwm) RRect(dc, MkR(0, 0, g_popW, g_popH), S(tok::kRadiusPopover), CLR_INVALID, g_t.border);  // Win10 fallback outline
    GxEnd();
    BitBlt(sdc, 0, 0, g_popW, g_popH, dc, 0, 0, SRCCOPY);
    SelectObject(dc, ob); DeleteObject(bm); DeleteDC(dc); ReleaseDC(g_pop, sdc);
}
static void PopRender() { PopRenderEx(false); }
// While a slider is dragged / the wheel turns: repaint at most every ~16 ms; a timer paints the final state.
static ULONGLONG g_popLastRender;
static int g_wifiSettle;   // remaining follow-up refreshes after a Wi-Fi action
static void WifiRefreshLater(int ms, int rounds) { g_wifiSettle = rounds; if (g_pop) SetTimer(g_pop, T_WIFI, ms, nullptr); }
static void PopRenderThrottled() {
    if (!g_pop) return;
    const ULONGLONG now = GetTickCount64();
    if (now - g_popLastRender >= 16) { g_popLastRender = now; KillTimer(g_pop, T_SLIDER); PopRender(); }
    else SetTimer(g_pop, T_SLIDER, 16, nullptr);
}

// ======================================================================
// Taskbar manager (save -> modify -> restore; persisted so a crash can be recovered)
// ======================================================================
static UINT TbGetState() { APPBARDATA a = {sizeof(a)}; a.hWnd = FindWindowW(L"Shell_TrayWnd", nullptr); return (UINT)SHAppBarMessage(ABM_GETSTATE, &a); }
static void TbSetState(UINT st) { APPBARDATA a = {sizeof(a)}; a.hWnd = FindWindowW(L"Shell_TrayWnd", nullptr); a.lParam = (LPARAM)st; SHAppBarMessage(ABM_SETSTATE, &a); }
static void HideTaskbar() {
    if (!Wh_GetIntValue(L"tb_mod", 0)) {
        const UINT s = TbGetState();
        if (s & ABS_AUTOHIDE) return;  // already auto-hidden by the user: nothing of ours to restore
        Wh_SetIntValue(L"tb_orig", (int)s);
        Wh_SetIntValue(L"tb_mod", 1);
    }
    TbSetState((UINT)Wh_GetIntValue(L"tb_orig", ABS_ALWAYSONTOP) | ABS_AUTOHIDE);
}
static void RestoreTaskbar() {
    if (!Wh_GetIntValue(L"tb_mod", 0)) return;
    TbSetState((UINT)Wh_GetIntValue(L"tb_orig", ABS_ALWAYSONTOP) & ~(UINT)ABS_AUTOHIDE);
    Wh_SetIntValue(L"tb_mod", 0);
}

static void ApplyConfig();

// ======================================================================
// Tooltip
// ======================================================================
static std::wstring g_tipText;
static void HideTip() { if (g_tip) { DestroyWindow(g_tip); g_tip = nullptr; } KillTimer(g_bar, T_TIP); }
static LRESULT CALLBACK TipProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_PAINT) {
        PAINTSTRUCT ps; HDC dc = BeginPaint(h, &ps);
        RECT r; GetClientRect(h, &r);
        RRect(dc, MkR(0, 0, r.right - 1, r.bottom - 1), S(6), g_t.surface, g_t.border);
        RECT t = {S(8), 0, r.right - S(8), r.bottom};
        DT(dc, g_f, g_t.text, g_tipText.c_str(), t, DT_LEFT | DT_VCENTER);
        EndPaint(h, &ps); return 0;
    }
    if (m == WM_NCHITTEST) return HTTRANSPARENT;
    if (m == WM_ERASEBKGND) return 1;
    return DefWindowProcW(h, m, w, l);
}
static void ShowTip(const wchar_t* text, RECT anchorScreen) {
    HideTip();
    if (!text || !text[0] || !g_bar) return;
    g_tipText = text;
    HDC dc = GetDC(nullptr);
    const SIZE z = TSize(dc, g_f, text);
    ReleaseDC(nullptr, dc);
    const int w = z.cx + S(16), h = z.cy + S(10);
    HMONITOR hm = MonitorFromRect(&anchorScreen, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi = {sizeof(mi)}; GetMonitorInfoW(hm, &mi);
    int x = std::clamp((int)((anchorScreen.left + anchorScreen.right) / 2 - w / 2), (int)mi.rcMonitor.left + S(4), (int)mi.rcMonitor.right - w - S(4));
    g_tip = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE, TIP_CLASS, L"", WS_POPUP, x, anchorScreen.bottom + S(6), w, h, nullptr, nullptr, g_inst, nullptr);
    if (g_tip) ShowWindow(g_tip, SW_SHOWNOACTIVATE);
}


// ======================================================================
// v4 persistent history (SQLite) + analytics dashboard (reused from Resource Monitor 4.0.0)
// Lives in its own namespace; fed by the shared sampler (no second sampling loop).
// ======================================================================
namespace v4 {
struct Settings {
    bool enableHistory = true, enableCpuHistory = true, enableRamHistory = true, enableNetworkHistory = true, continueHidden = true;
    int historyFlushInterval = 30, liveBufferMinutes = 15, minuteRetentionDays = 30, hourRetentionDays = 365, dailyRetentionDays = 1825,
        dashboardRefresh = 1000, refreshInterval = 1000;
};
static Settings g_set;
static HWND& g_monitor = ::g_ctl;      // the controller window receives the flush timer and worker results
static HINSTANCE& g_instance = ::g_inst;

static UINT g_dpi = 96;
static constexpr UINT_PTR TIMER_FLUSH = 1005;
static bool g_inModal = false;
static void FormatSpeed(double s, wchar_t* out, size_t n) {
    if (s >= 1e9)      swprintf(out, n, L"%.1f GB/s", s / 1e9);
    else if (s >= 1e6) swprintf(out, n, L"%.1f MB/s", s / 1e6);
    else if (s >= 1e3) swprintf(out, n, L"%.1f KB/s", s / 1e3);
    else               swprintf(out, n, L"%.0f B/s", s);
}
static int CALLBACK EnumFontProc(const LOGFONTW*, const TEXTMETRICW*, DWORD, LPARAM p) { *reinterpret_cast<bool*>(p) = true; return 0; }
static bool FontExists(const wchar_t* name) {
    HDC dc = GetDC(nullptr);
    LOGFONTW lf = {}; lf.lfCharSet = DEFAULT_CHARSET; lstrcpynW(lf.lfFaceName, name, LF_FACESIZE);
    bool found = false;
    EnumFontFamiliesExW(dc, &lf, EnumFontProc, reinterpret_cast<LPARAM>(&found), 0);
    ReleaseDC(nullptr, dc);
    return found;
}
template <size_t N> static void Cpy(wchar_t (&d)[N], const wchar_t* s) { lstrcpynW(d, s, (int)N); }
static void Cpy(wchar_t* d, size_t n, const wchar_t* s) { lstrcpynW(d, s, (int)n); }

// ==================================================
// Persistent history (v4): time helpers, aggregation, SQLite storage
// ==================================================
// Threading model
//  * Monitor thread (the existing window thread): sampling, ring buffer,
//    per-minute accumulator, dashboard UI. Nothing here touches the disk.
//  * Storage worker (ONE extra thread, low priority): owns the only SQLite
//    connection. It writes batches, answers history queries, runs retention,
//    export and backup. Jobs arrive through a bounded queue.
// Data flow: Sample -> ring buffer + minute accumulator -> (every N s) batch
// -> worker -> UPSERT into minute/hour/day tables in ONE transaction.

namespace hist {

struct Bucket {
    int64_t start = 0;     // UTC seconds of the bucket (minute / hour / day / group)
    int64_t dayStart = 0;  // UTC seconds of the *local* day containing it
    int64_t samples = 0, durMs = 0;
    int64_t cpuDur = 0;  double cpuSum = 0, cpuMin = 0, cpuMax = 0;       // percent * ms
    int64_t ramDur = 0;  double ramSum = 0, ramUsedSum = 0, ramMin = 0, ramMax = 0;
    int64_t ramTotal = 0;
    int64_t netDur = 0;  int64_t up = 0, down = 0;  double upPeak = 0, downPeak = 0;
    int64_t updated = 0;
    double CpuAvg() const { return cpuDur ? cpuSum / cpuDur : NAN; }
    double RamAvg() const { return ramDur ? ramSum / ramDur : NAN; }
    double RamUsedAvg() const { return ramDur ? ramUsedSum / ramDur : NAN; }  // bytes
    double UpAvg() const { return netDur ? up * 1000.0 / netDur : NAN; }      // B/s
    double DownAvg() const { return netDur ? down * 1000.0 / netDur : NAN; }
};

// Same semantics as the SQL UPSERT, so memory merges and DB merges agree.
static void Merge(Bucket& d, const Bucket& s) {
    d.samples += s.samples;
    d.durMs += s.durMs;
    if (s.cpuDur) {
        if (d.cpuDur) { d.cpuMin = std::min(d.cpuMin, s.cpuMin); d.cpuMax = std::max(d.cpuMax, s.cpuMax); }
        else { d.cpuMin = s.cpuMin; d.cpuMax = s.cpuMax; }
        d.cpuDur += s.cpuDur; d.cpuSum += s.cpuSum;
    }
    if (s.ramDur) {
        if (d.ramDur) { d.ramMin = std::min(d.ramMin, s.ramMin); d.ramMax = std::max(d.ramMax, s.ramMax); }
        else { d.ramMin = s.ramMin; d.ramMax = s.ramMax; }
        d.ramDur += s.ramDur; d.ramSum += s.ramSum; d.ramUsedSum += s.ramUsedSum;
        if (s.ramTotal) d.ramTotal = s.ramTotal;
    }
    if (s.netDur) {
        d.netDur += s.netDur; d.up += s.up; d.down += s.down;
        d.upPeak = std::max(d.upPeak, s.upPeak); d.downPeak = std::max(d.downPeak, s.downPeak);
    }
    d.updated = std::max(d.updated, s.updated);
}

struct Snapshot {  // one sample; written once, read only on the monitor thread
    int64_t utcMs = 0;
    int dtMs = 0;
    bool cpuOk = false, ramOk = false, netOk = false;
    float cpu = 0, ram = 0;
    uint64_t ramUsed = 0, ramTotal = 0;
    uint64_t rx = 0, tx = 0;
    float upBps = 0, downBps = 0;
};

// ---------------- time helpers (UTC seconds <-> local civil time) -------------

static int64_t UnixNowMs() {
    FILETIME ft; GetSystemTimeAsFileTime(&ft);
    ULARGE_INTEGER u; u.LowPart = ft.dwLowDateTime; u.HighPart = ft.dwHighDateTime;
    return static_cast<int64_t>((u.QuadPart - 116444736000000000ULL) / 10000ULL);
}
static int64_t UnixNow() { return UnixNowMs() / 1000; }

static void UnixToLocal(int64_t sec, SYSTEMTIME& out) {
    if (sec < 0) sec = 0;
    ULARGE_INTEGER u; u.QuadPart = static_cast<ULONGLONG>(sec) * 10000000ULL + 116444736000000000ULL;
    FILETIME ft = {u.LowPart, u.HighPart};
    SYSTEMTIME s;
    FileTimeToSystemTime(&ft, &s);
    if (!SystemTimeToTzSpecificLocalTime(nullptr, &s, &out)) out = s;
}
static void UnixToUtcST(int64_t sec, SYSTEMTIME& out) {
    if (sec < 0) sec = 0;
    ULARGE_INTEGER u; u.QuadPart = static_cast<ULONGLONG>(sec) * 10000000ULL + 116444736000000000ULL;
    FILETIME ft = {u.LowPart, u.HighPart};
    FileTimeToSystemTime(&ft, &out);
}
static int64_t LocalToUnix(const SYSTEMTIME& l) {
    SYSTEMTIME s;
    if (!TzSpecificLocalTimeToSystemTime(nullptr, &l, &s)) s = l;
    FILETIME ft; SystemTimeToFileTime(&s, &ft);
    ULARGE_INTEGER u; u.LowPart = ft.dwLowDateTime; u.HighPart = ft.dwHighDateTime;
    return static_cast<int64_t>((u.QuadPart - 116444736000000000ULL) / 10000000ULL);
}

// Howard Hinnant's civil-date algorithms: pure integer calendar arithmetic
// (leap years included), so ranges never depend on 86400-second days (DST).
static int64_t DaysFromCivil(int y, int m, int d) {
    y -= m <= 2;
    const int64_t era = (y >= 0 ? y : y - 399) / 400;
    const unsigned yoe = static_cast<unsigned>(y - era * 400);
    const unsigned doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    const unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + static_cast<int64_t>(doe) - 719468;
}
static void CivilFromDays(int64_t z, int& y, int& m, int& d) {
    z += 719468;
    const int64_t era = (z >= 0 ? z : z - 146096) / 146097;
    const unsigned doe = static_cast<unsigned>(z - era * 146097);
    const unsigned yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    y = static_cast<int>(yoe) + static_cast<int>(era) * 400;
    const unsigned doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    const unsigned mp = (5 * doy + 2) / 153;
    d = static_cast<int>(doy - (153 * mp + 2) / 5 + 1);
    m = static_cast<int>(mp < 10 ? mp + 3 : mp - 9);
    y += (m <= 2);
}
static int64_t LocalDayToUnix(int64_t day) {
    int y, m, d; CivilFromDays(day, y, m, d);
    SYSTEMTIME st = {};
    st.wYear = static_cast<WORD>(y); st.wMonth = static_cast<WORD>(m); st.wDay = static_cast<WORD>(d);
    return LocalToUnix(st);
}
static int64_t LocalDayOfUnix(int64_t sec) {
    SYSTEMTIME st; UnixToLocal(sec, st);
    return DaysFromCivil(st.wYear, st.wMonth, st.wDay);
}
static int64_t LocalDayStart(int64_t sec) { return LocalDayToUnix(LocalDayOfUnix(sec)); }
static int64_t MonthStartDay(int64_t day) { int y, m, d; CivilFromDays(day, y, m, d); return DaysFromCivil(y, m, 1); }
static int64_t AddMonthsDay(int64_t day, int n) {  // first day of month `n` months away
    int y, m, d; CivilFromDays(day, y, m, d);
    int t = (y * 12 + (m - 1)) + n;
    return DaysFromCivil(t / 12, t % 12 + 1, 1);
}

// ------------------------------- constants ------------------------------------

constexpr size_t RING_CAP = 1800;     // 15 min at the fastest (500 ms) refresh
constexpr size_t PENDING_CAP = 240;   // unsent minute deltas (4 h) if storage stalls
constexpr size_t QUEUE_CAP = 32;      // bounded worker queue
constexpr int SCHEMA_VERSION = 1;

enum { T_MIN = 0, T_HOUR = 1, T_DAY = 2 };
static const char* const TBL[3] = {"resource_history_minute", "resource_history_hour",
                                   "resource_history_day"};

// ----------------------------- ring + accumulator -----------------------------
// Monitor thread only (the dashboard lives on the same thread) -> no locks.

static Snapshot* g_ring = nullptr;      // fixed capacity, allocated once
static size_t g_ringHead = 0, g_ringCount = 0;
static Bucket g_cur;                    // delta of the current minute not yet sent
static int64_t g_curStart = 0;
static std::vector<Bucket> g_pending;   // finished minute deltas not yet sent
static int64_t g_droppedLocal = 0;

static void RingPush(const Snapshot& s) {
    if (!g_ring) return;
    g_ring[g_ringHead] = s;
    g_ringHead = (g_ringHead + 1) % RING_CAP;
    if (g_ringCount < RING_CAP) ++g_ringCount;
}
static const Snapshot& RingAt(size_t i) {  // 0 = oldest
    const size_t first = (g_ringHead + RING_CAP - g_ringCount) % RING_CAP;
    return g_ring[(first + i) % RING_CAP];
}

static void ResetCur(int64_t start) {
    g_cur = Bucket();
    g_cur.start = start;
    g_cur.dayStart = LocalDayStart(start);
    g_curStart = start;
}

static void Accumulate(const Snapshot& s) {
    const int64_t sec = s.utcMs / 1000;
    const int64_t ms = sec - sec % 60;
    if (ms != g_curStart) {
        if (g_cur.samples > 0) {
            if (g_pending.size() >= PENDING_CAP) {
                g_pending.erase(g_pending.begin());
                ++g_droppedLocal;
            }
            g_pending.push_back(g_cur);
        }
        ResetCur(ms);
    }
    Bucket& b = g_cur;
    const int dt = s.dtMs;
    b.samples++;
    b.durMs += dt;
    b.updated = sec;
    if (s.cpuOk && g_set.enableCpuHistory) {
        if (!b.cpuDur) { b.cpuMin = b.cpuMax = s.cpu; }
        b.cpuMin = std::min<double>(b.cpuMin, s.cpu);
        b.cpuMax = std::max<double>(b.cpuMax, s.cpu);
        b.cpuDur += dt; b.cpuSum += double(s.cpu) * dt;
    }
    if (s.ramOk && g_set.enableRamHistory) {
        if (!b.ramDur) { b.ramMin = b.ramMax = s.ram; }
        b.ramMin = std::min<double>(b.ramMin, s.ram);
        b.ramMax = std::max<double>(b.ramMax, s.ram);
        b.ramDur += dt; b.ramSum += double(s.ram) * dt;
        b.ramUsedSum += double(s.ramUsed) * dt;
        b.ramTotal = static_cast<int64_t>(s.ramTotal);
    }
    if (s.netOk && g_set.enableNetworkHistory) {
        b.netDur += dt;
        b.up += static_cast<int64_t>(s.tx);       // real counter deltas, not speed*interval
        b.down += static_cast<int64_t>(s.rx);
        b.upPeak = std::max<double>(b.upPeak, s.upBps);
        b.downPeak = std::max<double>(b.downPeak, s.downBps);
    }
}

// ----------------------------------- SQLite -----------------------------------
// winsqlite3.dll ships with Windows 10/11 in System32. It is loaded by *absolute
// system path with LOAD_LIBRARY_SEARCH_SYSTEM32* only; no download, no other
// location, no linking against an external sqlite3 library.

struct sqlite3;
struct sqlite3_stmt;
struct sqlite3_backup;

constexpr int SQ_OK = 0, SQ_BUSY = 5, SQ_LOCKED = 6, SQ_CORRUPT = 11, SQ_NOTADB = 26,
              SQ_ROW = 100, SQ_DONE = 101;
constexpr int SQ_OPEN_RW = 0x2, SQ_OPEN_CREATE = 0x4, SQ_OPEN_NOMUTEX = 0x8000;

struct SqlApi {
    HMODULE mod = nullptr;
    int (*open_v2)(const char*, sqlite3**, int, const char*) = nullptr;
    int (*close)(sqlite3*) = nullptr;
    int (*exec)(sqlite3*, const char*, void*, void*, char**) = nullptr;
    int (*prepare_v2)(sqlite3*, const char*, int, sqlite3_stmt**, const char**) = nullptr;
    int (*bind_int64)(sqlite3_stmt*, int, long long) = nullptr;
    int (*bind_double)(sqlite3_stmt*, int, double) = nullptr;
    int (*step)(sqlite3_stmt*) = nullptr;
    int (*reset)(sqlite3_stmt*) = nullptr;
    int (*clear_bindings)(sqlite3_stmt*) = nullptr;
    int (*finalize)(sqlite3_stmt*) = nullptr;
    long long (*column_int64)(sqlite3_stmt*, int) = nullptr;
    double (*column_double)(sqlite3_stmt*, int) = nullptr;
    const unsigned char* (*column_text)(sqlite3_stmt*, int) = nullptr;
    const char* (*errmsg)(sqlite3*) = nullptr;
    int (*busy_timeout)(sqlite3*, int) = nullptr;
    int (*changes)(sqlite3*) = nullptr;
    void (*interrupt)(sqlite3*) = nullptr;
    int (*libversion_number)() = nullptr;
    sqlite3_backup* (*backup_init)(sqlite3*, const char*, sqlite3*, const char*) = nullptr;
    int (*backup_step)(sqlite3_backup*, int) = nullptr;
    int (*backup_finish)(sqlite3_backup*) = nullptr;
    int (*wal_checkpoint_v2)(sqlite3*, const char*, int, int*, int*) = nullptr;

    template <class F> bool Get(F& f, const char* n) {
        f = reinterpret_cast<F>(GetProcAddress(mod, n));
        return f != nullptr;
    }
    bool Load() {
        if (mod) return true;
        mod = LoadLibraryExW(L"winsqlite3.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (!mod) return false;
        bool ok = Get(open_v2, "sqlite3_open_v2") && Get(close, "sqlite3_close") &&
                  Get(exec, "sqlite3_exec") && Get(prepare_v2, "sqlite3_prepare_v2") &&
                  Get(bind_int64, "sqlite3_bind_int64") && Get(bind_double, "sqlite3_bind_double") &&
                  Get(step, "sqlite3_step") && Get(reset, "sqlite3_reset") &&
                  Get(clear_bindings, "sqlite3_clear_bindings") && Get(finalize, "sqlite3_finalize") &&
                  Get(column_int64, "sqlite3_column_int64") && Get(column_double, "sqlite3_column_double") &&
                  Get(column_text, "sqlite3_column_text") && Get(errmsg, "sqlite3_errmsg") &&
                  Get(busy_timeout, "sqlite3_busy_timeout") && Get(changes, "sqlite3_changes") &&
                  Get(interrupt, "sqlite3_interrupt") && Get(libversion_number, "sqlite3_libversion_number");
        Get(backup_init, "sqlite3_backup_init");  // optional: VACUUM INTO is the fallback
        Get(backup_step, "sqlite3_backup_step");
        Get(backup_finish, "sqlite3_backup_finish");
        Get(wal_checkpoint_v2, "sqlite3_wal_checkpoint_v2");
        if (!ok || libversion_number() < 3024000) {  // UPSERT needs >= 3.24
            FreeLibrary(mod); mod = nullptr; return false;
        }
        return true;
    }
};

// ----------------------------- query / job types -----------------------------

enum { Q_RANGE = 0, Q_TABLE = 1, Q_INFO = 2, Q_EXPORT = 3, Q_ACTION = 4 };

struct QueryReq {
    int kind = Q_RANGE;
    LONG id = 0;
    int table = T_MIN;
    int64_t from = 0, to = 0, pfrom = 0, pto = 0, todayStart = 0;
    int sortCol = 0; bool desc = true; int offset = 0, limit = 25;
    std::vector<Bucket> pending;  // snapshot taken when the request is issued
};

struct DbInfo {
    bool valid = false;
    int64_t dbBytes = 0, walBytes = 0, oldest = 0, latest = 0, dropped = 0;
    int64_t minuteRows = 0, hourRows = 0, dayRows = 0;
    std::wstring path, error;
};

struct QueryRes {
    int kind = 0; LONG id = 0; int table = 0; bool ok = true;
    std::wstring msg;
    std::vector<Bucket> cur, prev;
    Bucket today; bool haveToday = false;
    Bucket sum;
    int64_t totalRows = 0;
    int64_t from = 0, to = 0;
    DbInfo info;
    std::vector<Bucket> pending;
};

struct ExportReq {
    std::wstring path;
    int table = T_DAY; int64_t from = 0, to = 0; int mask = 7;  // 1 cpu, 2 ram, 4 network
    bool backup = false;
};

enum JobType { J_FLUSH, J_QUERY, J_CLEANUP, J_CLEAR, J_OPTIMIZE, J_EXPORT };

struct Job {
    JobType type = J_FLUSH;
    std::vector<Bucket> batch;
    QueryReq q;
    ExportReq ex;
    int64_t cut[3] = {0, 0, 0};
};

static volatile LONG g_latestQuery = 0;   // queries with a smaller id are cancelled
static volatile LONG g_dbState = 0;       // 0 starting, 1 ok, 2 SQLite unavailable, 3 error, 4 off

static std::wstring DbDirectory() {
    wchar_t base[MAX_PATH] = {};
    DWORD n = GetEnvironmentVariableW(L"LOCALAPPDATA", base, MAX_PATH);
    if (!n || n >= MAX_PATH) return L"";
    return std::wstring(base) + L"\\Windhawk\\minimal-taskbar-resource-monitor";
}
static void EnsureDir(const std::wstring& dir) {
    for (size_t i = 3; i <= dir.size(); ++i)
        if (i == dir.size() || dir[i] == L'\\')
            CreateDirectoryW(dir.substr(0, i).c_str(), nullptr);
}
static std::string Utf8(const std::wstring& w) {
    if (w.empty()) return "";
    int n = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), nullptr, 0, nullptr, nullptr);
    std::string s(n, 0);
    WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), &s[0], n, nullptr, nullptr);
    return s;
}
static std::wstring Wide(const char* s) {
    if (!s || !*s) return L"";
    int n = MultiByteToWideChar(CP_UTF8, 0, s, -1, nullptr, 0);
    std::wstring w(n > 0 ? n - 1 : 0, 0);
    if (n > 1) MultiByteToWideChar(CP_UTF8, 0, s, -1, &w[0], n);
    return w;
}
static int64_t FileSizeOf(const std::wstring& p) {
    WIN32_FILE_ATTRIBUTE_DATA d;
    if (!GetFileAttributesExW(p.c_str(), GetFileExInfoStandard, &d)) return 0;
    return (static_cast<int64_t>(d.nFileSizeHigh) << 32) | d.nFileSizeLow;
}

static const char* kColumns =
    "bucket_start_utc,sample_count,observed_duration_ms,cpu_dur_ms,cpu_weighted_sum,cpu_min,"
    "cpu_max,ram_dur_ms,ram_weighted_sum,ram_used_bytes_weighted_sum,ram_min,ram_max,"
    "ram_total_bytes,net_dur_ms,upload_bytes,download_bytes,upload_peak_bps,download_peak_bps,"
    "updated_at";

class Store {
public:
    SqlApi api;
    sqlite3* db = nullptr;
    sqlite3_stmt* up[3] = {nullptr, nullptr, nullptr};
    HANDLE thread = nullptr;
    CRITICAL_SECTION cs;
    CONDITION_VARIABLE cv;
    std::deque<Job> q;
    bool stop = false, inJob = false, started = false;
    JobType curType = J_FLUSH;
    std::wstring dir, path;
    HWND notify = nullptr;
    std::vector<Bucket> retry;
    int64_t dropped = 0;
    int flushes = 0;
    ULONGLONG nextOpen = 0;
    std::wstring lastErr;

    Store() { InitializeCriticalSection(&cs); InitializeConditionVariable(&cv); }
    ~Store() { DeleteCriticalSection(&cs); }

    bool Start(HWND hwnd) {
        if (started) return true;
        notify = hwnd;
        dir = DbDirectory();
        if (dir.empty()) { InterlockedExchange(&g_dbState, 3); return false; }
        path = dir + L"\\resource-history.sqlite3";
        stop = false;
        thread = CreateThread(nullptr, 0, &Store::Entry, this, 0, nullptr);
        if (!thread) { InterlockedExchange(&g_dbState, 3); return false; }
        started = true;
        return true;
    }

    // Cooperative shutdown: the worker drains pending flush jobs, closes the
    // database and exits. No TerminateThread, ever.
    void Stop() {
        if (!started) return;
        EnterCriticalSection(&cs);
        stop = true;
        if (db && inJob && curType != J_FLUSH) api.interrupt(db);  // never abort the final flush
        LeaveCriticalSection(&cs);
        WakeAllConditionVariable(&cv);
        WaitForSingleObject(thread, INFINITE);  // bounded: busy_timeout 2 s + interrupt
        CloseHandle(thread);
        thread = nullptr;
        started = false;
    }

    bool Push(Job&& j) {
        bool ok = true;
        EnterCriticalSection(&cs);
        if (!started || stop) ok = false;
        else {
            if (q.size() >= QUEUE_CAP) {  // overflow: drop the oldest *flush*, count a gap
                for (auto it = q.begin(); it != q.end(); ++it)
                    if (it->type == J_FLUSH) { dropped += it->batch.size(); q.erase(it); break; }
            }
            if (q.size() < QUEUE_CAP + 8) q.push_back(std::move(j)); else ok = false;
        }
        LeaveCriticalSection(&cs);
        if (ok) WakeConditionVariable(&cv);
        return ok;
    }

private:
    static DWORD WINAPI Entry(LPVOID p) { static_cast<Store*>(p)->Run(); return 0; }

    bool Cancelled(const QueryReq& r) {
        return stop || (r.kind <= Q_TABLE && r.id < g_latestQuery);
    }

    int Exec(const char* sql) { return api.exec(db, sql, nullptr, nullptr, nullptr); }

    void SetErr(const char* ctx) {
        lastErr = Wide(ctx);
        if (db) { lastErr += L": "; lastErr += Wide(api.errmsg(db)); }
    }

    bool Prepare(const std::string& sql, sqlite3_stmt** s) {
        return api.prepare_v2(db, sql.c_str(), -1, s, nullptr) == SQ_OK;
    }

    void CloseDb() {
        EnterCriticalSection(&cs);
        sqlite3* d = db;
        db = nullptr;
        LeaveCriticalSection(&cs);
        for (auto& s : up) if (s) { api.finalize(s); s = nullptr; }
        if (d) api.close(d);
    }

    static std::string CreateSql(const char* t) {
        std::string s = "CREATE TABLE IF NOT EXISTS ";
        s += t;
        s += "(bucket_start_utc INTEGER PRIMARY KEY NOT NULL,"
             "sample_count INTEGER NOT NULL DEFAULT 0,observed_duration_ms INTEGER NOT NULL DEFAULT 0,"
             "cpu_dur_ms INTEGER NOT NULL DEFAULT 0,cpu_weighted_sum REAL NOT NULL DEFAULT 0,"
             "cpu_min REAL NOT NULL DEFAULT 0,cpu_max REAL NOT NULL DEFAULT 0,"
             "ram_dur_ms INTEGER NOT NULL DEFAULT 0,ram_weighted_sum REAL NOT NULL DEFAULT 0,"
             "ram_used_bytes_weighted_sum REAL NOT NULL DEFAULT 0,"
             "ram_min REAL NOT NULL DEFAULT 0,ram_max REAL NOT NULL DEFAULT 0,"
             "ram_total_bytes INTEGER NOT NULL DEFAULT 0,"
             "net_dur_ms INTEGER NOT NULL DEFAULT 0,upload_bytes INTEGER NOT NULL DEFAULT 0,"
             "download_bytes INTEGER NOT NULL DEFAULT 0,upload_peak_bps REAL NOT NULL DEFAULT 0,"
             "download_peak_bps REAL NOT NULL DEFAULT 0,updated_at INTEGER NOT NULL DEFAULT 0);";
        return s;
    }

    static std::string UpsertSql(const char* t) {
        std::string s = std::string("INSERT INTO ") + t + "(" + kColumns + ") VALUES(?1,?2,?3,?4,?5,"
            "?6,?7,?8,?9,?10,?11,?12,?13,?14,?15,?16,?17,?18,?19) ON CONFLICT(bucket_start_utc) DO UPDATE SET "
            "sample_count=sample_count+excluded.sample_count,"
            "observed_duration_ms=observed_duration_ms+excluded.observed_duration_ms,"
            "cpu_min=CASE WHEN excluded.cpu_dur_ms=0 THEN cpu_min WHEN cpu_dur_ms=0 THEN excluded.cpu_min ELSE MIN(cpu_min,excluded.cpu_min) END,"
            "cpu_max=CASE WHEN excluded.cpu_dur_ms=0 THEN cpu_max WHEN cpu_dur_ms=0 THEN excluded.cpu_max ELSE MAX(cpu_max,excluded.cpu_max) END,"
            "cpu_dur_ms=cpu_dur_ms+excluded.cpu_dur_ms,cpu_weighted_sum=cpu_weighted_sum+excluded.cpu_weighted_sum,"
            "ram_min=CASE WHEN excluded.ram_dur_ms=0 THEN ram_min WHEN ram_dur_ms=0 THEN excluded.ram_min ELSE MIN(ram_min,excluded.ram_min) END,"
            "ram_max=CASE WHEN excluded.ram_dur_ms=0 THEN ram_max WHEN ram_dur_ms=0 THEN excluded.ram_max ELSE MAX(ram_max,excluded.ram_max) END,"
            "ram_dur_ms=ram_dur_ms+excluded.ram_dur_ms,ram_weighted_sum=ram_weighted_sum+excluded.ram_weighted_sum,"
            "ram_used_bytes_weighted_sum=ram_used_bytes_weighted_sum+excluded.ram_used_bytes_weighted_sum,"
            "ram_total_bytes=CASE WHEN excluded.ram_total_bytes>0 THEN excluded.ram_total_bytes ELSE ram_total_bytes END,"
            "net_dur_ms=net_dur_ms+excluded.net_dur_ms,upload_bytes=upload_bytes+excluded.upload_bytes,"
            "download_bytes=download_bytes+excluded.download_bytes,"
            "upload_peak_bps=MAX(upload_peak_bps,excluded.upload_peak_bps),"
            "download_peak_bps=MAX(download_peak_bps,excluded.download_peak_bps),"
            "updated_at=MAX(updated_at,excluded.updated_at)";
        return s;
    }

    bool Migrate() {
        sqlite3_stmt* s = nullptr;
        if (!Prepare("PRAGMA user_version", &s)) { SetErr("user_version"); return false; }
        int ver = 0;
        if (api.step(s) == SQ_ROW) ver = static_cast<int>(api.column_int64(s, 0));
        api.finalize(s);
        if (ver > SCHEMA_VERSION) { lastErr = L"Database was created by a newer version"; return false; }
        if (ver < 1) {  // fresh database (or v0): create schema in one transaction
            if (Exec("BEGIN IMMEDIATE") != SQ_OK) { SetErr("begin"); return false; }
            bool ok = true;
            for (int i = 0; i < 3 && ok; ++i) ok = Exec(CreateSql(TBL[i]).c_str()) == SQ_OK;
            ok = ok && Exec("CREATE TABLE IF NOT EXISTS monitoring_metadata(key TEXT PRIMARY KEY NOT NULL,value TEXT);") == SQ_OK;
            ok = ok && Exec("PRAGMA user_version=1") == SQ_OK;
            if (!ok) { SetErr("schema"); Exec("ROLLBACK"); return false; }
            Exec("COMMIT");
            ver = 1;
        }
        // Future migrations: if (ver < 2) { ...; ver = 2; }
        return true;
    }

    bool OpenDb() {
        if (!api.Load()) {
            InterlockedExchange(&g_dbState, 2);
            lastErr = L"winsqlite3.dll is not available (or older than 3.24)";
            return false;
        }
        EnsureDir(dir);
        std::string p = Utf8(path);
        int rc = api.open_v2(p.c_str(), &db, SQ_OPEN_RW | SQ_OPEN_CREATE | SQ_OPEN_NOMUTEX, nullptr);
        if (rc != SQ_OK) { SetErr("open"); CloseDb(); InterlockedExchange(&g_dbState, 3); return false; }
        api.busy_timeout(db, 2000);
        Exec("PRAGMA journal_mode=WAL");
        Exec("PRAGMA synchronous=NORMAL");
        Exec("PRAGMA temp_store=MEMORY");
        Exec("PRAGMA cache_size=-2048");
        Exec("PRAGMA journal_size_limit=4194304");  // keep the WAL file small
        // Corruption check (small database -> fast); NOTADB/CORRUPT are fatal here.
        sqlite3_stmt* s = nullptr;
        bool bad = false;
        if (!Prepare("PRAGMA quick_check(1)", &s)) bad = true;
        else {
            int r = api.step(s);
            if (r == SQ_ROW) {
                const unsigned char* t = api.column_text(s, 0);
                if (!t || strcmp(reinterpret_cast<const char*>(t), "ok") != 0) bad = true;
            } else if (r != SQ_DONE) bad = true;
            api.finalize(s);
        }
        if (bad) { lastErr = L"Database is corrupted"; CloseDb(); InterlockedExchange(&g_dbState, 3); return false; }
        if (!Migrate()) { CloseDb(); InterlockedExchange(&g_dbState, 3); return false; }
        for (int i = 0; i < 3; ++i)
            if (!Prepare(UpsertSql(TBL[i]), &up[i])) { SetErr("prepare"); CloseDb(); InterlockedExchange(&g_dbState, 3); return false; }
        lastErr.clear();
        InterlockedExchange(&g_dbState, 1);
        return true;
    }

    // A corrupted file is moved aside (never deleted) and a fresh one is created.
    void Quarantine() {
        SYSTEMTIME st; GetSystemTime(&st);
        wchar_t tag[48];
        swprintf(tag, 48, L".corrupt-%04d%02d%02d%02d%02d%02d", st.wYear, st.wMonth, st.wDay,
                 st.wHour, st.wMinute, st.wSecond);
        MoveFileExW(path.c_str(), (path + tag).c_str(), 0);
        MoveFileExW((path + L"-wal").c_str(), (path + tag + L"-wal").c_str(), 0);
        MoveFileExW((path + L"-shm").c_str(), (path + tag + L"-shm").c_str(), 0);
        Wh_Log(L"History database moved aside: %s%s", path.c_str(), tag);
    }

    void Run() {
        SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
        bool ok = OpenDb();
        if (!ok && lastErr == L"Database is corrupted") { Quarantine(); ok = OpenDb(); }
        if (!ok) Wh_Log(L"History disabled: %s", lastErr.c_str());
        nextOpen = GetTickCount64() + 300000;
        for (;;) {
            Job j;
            EnterCriticalSection(&cs);
            while (q.empty() && !stop) SleepConditionVariableCS(&cv, &cs, INFINITE);
            if (q.empty()) { LeaveCriticalSection(&cs); break; }
            j = std::move(q.front());
            q.pop_front();
            const bool skip = stop && j.type != J_FLUSH;
            inJob = !skip;
            curType = j.type;
            LeaveCriticalSection(&cs);
            if (!skip) Process(j);
            EnterCriticalSection(&cs);
            inJob = false;
            LeaveCriticalSection(&cs);
        }
        if (db) {
            if (api.wal_checkpoint_v2) api.wal_checkpoint_v2(db, nullptr, 0, nullptr, nullptr);
            CloseDb();
        }
    }

    bool Alive() {
        if (db) return true;
        if (GetTickCount64() < nextOpen) return false;
        nextOpen = GetTickCount64() + 300000;
        bool ok = OpenDb();
        if (!ok && lastErr == L"Database is corrupted") { Quarantine(); ok = OpenDb(); }
        return ok;
    }

    void Process(Job& j) {
        switch (j.type) {
            case J_FLUSH: DoFlush(j.batch); break;
            case J_QUERY: DoQuery(j.q); break;
            case J_CLEANUP: DoCleanup(j); break;
            case J_CLEAR: DoClear(); break;
            case J_OPTIMIZE: DoOptimize(); break;
            case J_EXPORT: DoExport(j.ex); break;
        }
    }

    // ---- writing ----

    void BindBucket(sqlite3_stmt* s, const Bucket& b, int64_t key) {
        api.bind_int64(s, 1, key);            api.bind_int64(s, 2, b.samples);
        api.bind_int64(s, 3, b.durMs);        api.bind_int64(s, 4, b.cpuDur);
        api.bind_double(s, 5, b.cpuSum);      api.bind_double(s, 6, b.cpuMin);
        api.bind_double(s, 7, b.cpuMax);      api.bind_int64(s, 8, b.ramDur);
        api.bind_double(s, 9, b.ramSum);      api.bind_double(s, 10, b.ramUsedSum);
        api.bind_double(s, 11, b.ramMin);     api.bind_double(s, 12, b.ramMax);
        api.bind_int64(s, 13, b.ramTotal);    api.bind_int64(s, 14, b.netDur);
        api.bind_int64(s, 15, b.up);          api.bind_int64(s, 16, b.down);
        api.bind_double(s, 17, b.upPeak);     api.bind_double(s, 18, b.downPeak);
        api.bind_int64(s, 19, b.updated);
    }

    // One transaction = minute + hour + day rollups for the whole batch. If
    // anything fails the transaction is rolled back and the batch is retried
    // as a unit, so nothing is ever counted twice.
    int WriteBatch(const std::vector<Bucket>& batch) {
        int rc = Exec("BEGIN IMMEDIATE");
        if (rc != SQ_OK) return rc;
        for (const Bucket& b : batch) {
            const int64_t keys[3] = {b.start, b.start - b.start % 3600, b.dayStart};
            for (int t = 0; t < 3; ++t) {
                api.reset(up[t]);
                BindBucket(up[t], b, keys[t]);
                rc = api.step(up[t]);
                if (rc != SQ_DONE) { api.reset(up[t]); Exec("ROLLBACK"); return rc; }
                api.reset(up[t]);
            }
        }
        rc = Exec("COMMIT");
        if (rc != SQ_OK) { Exec("ROLLBACK"); return rc; }
        return SQ_OK;
    }

    void DoFlush(std::vector<Bucket>& batch) {
        if (!retry.empty()) { batch.insert(batch.begin(), retry.begin(), retry.end()); retry.clear(); }
        if (batch.empty()) return;
        if (!Alive()) { dropped += batch.size(); return; }
        int rc = SQ_OK;
        for (int attempt = 0; attempt < 3; ++attempt) {
            rc = WriteBatch(batch);
            if (rc == SQ_OK) break;
            if (rc != SQ_BUSY && rc != SQ_LOCKED) break;
            // exponential backoff that stays responsive to shutdown
            EnterCriticalSection(&cs);
            if (!stop) SleepConditionVariableCS(&cv, &cs, 250u << attempt);
            const bool s = stop;
            LeaveCriticalSection(&cs);
            if (s) break;
        }
        if (rc == SQ_OK) {
            lastErr.clear();
            if (++flushes % 10 == 0 && api.wal_checkpoint_v2)
                api.wal_checkpoint_v2(db, nullptr, 0 /*PASSIVE*/, nullptr, nullptr);
            return;
        }
        SetErr("write");
        InterlockedExchange(&g_dbState, 3);
        if (rc == SQ_CORRUPT || rc == SQ_NOTADB) CloseDb();
        if (retry.size() + batch.size() <= PENDING_CAP && !stop) retry = batch;
        else dropped += batch.size();  // data-gap, counted in monitoring_metadata
    }

    void SaveDropped() {
        if (!db || !dropped) return;
        char sql[160];
        snprintf(sql, sizeof(sql),
                 "INSERT INTO monitoring_metadata(key,value) VALUES('dropped_buckets','%lld') "
                 "ON CONFLICT(key) DO UPDATE SET value=CAST(value AS INTEGER)+%lld",
                 (long long)dropped, (long long)dropped);
        if (Exec(sql) == SQ_OK) dropped = 0;
    }

    void DoCleanup(const Job& j) {
        if (!Alive()) return;
        for (int t = 0; t < 3 && !stop; ++t) {
            if (j.cut[t] <= 0) continue;
            std::string sql = std::string("DELETE FROM ") + TBL[t] +
                " WHERE bucket_start_utc IN (SELECT bucket_start_utc FROM " + TBL[t] +
                " WHERE bucket_start_utc<?1 ORDER BY bucket_start_utc LIMIT 500)";
            sqlite3_stmt* s = nullptr;
            if (!Prepare(sql, &s)) continue;
            for (int guard = 0; guard < 400 && !stop; ++guard) {  // small batches, never a full scan
                api.reset(s);
                api.bind_int64(s, 1, j.cut[t]);
                if (api.step(s) != SQ_DONE || api.changes(db) < 500) break;
            }
            api.finalize(s);
        }
        SaveDropped();
        if (api.wal_checkpoint_v2) api.wal_checkpoint_v2(db, nullptr, 0, nullptr, nullptr);
    }

    void Post(QueryRes* r) {
        if (!notify || !PostMessageW(notify, WM_APP + 3, 0, reinterpret_cast<LPARAM>(r))) delete r;
    }

    void DoClear() {
        QueryRes* r = new QueryRes;
        r->kind = Q_ACTION;
        if (!Alive()) { r->ok = false; r->msg = lastErr; Post(r); return; }
        bool ok = Exec("BEGIN IMMEDIATE") == SQ_OK;
        for (int t = 0; t < 3 && ok; ++t)
            ok = Exec((std::string("DELETE FROM ") + TBL[t]).c_str()) == SQ_OK;
        ok = ok && Exec("DELETE FROM monitoring_metadata WHERE key='dropped_buckets'") == SQ_OK;
        if (ok) Exec("COMMIT"); else Exec("ROLLBACK");
        if (api.wal_checkpoint_v2) api.wal_checkpoint_v2(db, nullptr, 3 /*TRUNCATE*/, nullptr, nullptr);
        r->ok = ok; r->msg = ok ? L"History cleared" : L"Could not clear history";
        Post(r);
    }

    void DoOptimize() {  // manual only: VACUUM is never run automatically
        QueryRes* r = new QueryRes;
        r->kind = Q_ACTION;
        if (!Alive()) { r->ok = false; r->msg = lastErr; Post(r); return; }
        if (api.wal_checkpoint_v2) api.wal_checkpoint_v2(db, nullptr, 3, nullptr, nullptr);
        Exec("PRAGMA optimize");
        int rc = Exec("VACUUM");
        r->ok = rc == SQ_OK;
        r->msg = r->ok ? L"Database optimized" : L"Optimize failed (database busy?)";
        Post(r);
    }

    // ---- reading ----

    static void ReadBucket(SqlApi& a, sqlite3_stmt* s, Bucket& b) {
        b.start = a.column_int64(s, 0);  b.samples = a.column_int64(s, 1);
        b.durMs = a.column_int64(s, 2);  b.cpuDur = a.column_int64(s, 3);
        b.cpuSum = a.column_double(s, 4); b.cpuMin = a.column_double(s, 5);
        b.cpuMax = a.column_double(s, 6); b.ramDur = a.column_int64(s, 7);
        b.ramSum = a.column_double(s, 8); b.ramUsedSum = a.column_double(s, 9);
        b.ramMin = a.column_double(s, 10); b.ramMax = a.column_double(s, 11);
        b.ramTotal = a.column_int64(s, 12); b.netDur = a.column_int64(s, 13);
        b.up = a.column_int64(s, 14);    b.down = a.column_int64(s, 15);
        b.upPeak = a.column_double(s, 16); b.downPeak = a.column_double(s, 17);
        b.updated = a.column_int64(s, 18);
    }

    // Streams rows of [from,to) through f(bucket). Indexed range scan only.
    template <class F>
    bool Range(int table, int64_t from, int64_t to, const QueryReq& req, F f,
               const char* order = "bucket_start_utc", const char* dir = "ASC",
               int offset = -1, int limit = -1) {
        std::string sql = std::string("SELECT ") + kColumns + " FROM " + TBL[table] +
                          " WHERE bucket_start_utc>=?1 AND bucket_start_utc<?2 ORDER BY " + order + " " + dir;
        if (limit >= 0) sql += " LIMIT " + std::to_string(limit) + " OFFSET " + std::to_string(offset);
        sqlite3_stmt* s = nullptr;
        if (!Prepare(sql, &s)) return false;
        api.bind_int64(s, 1, from);
        api.bind_int64(s, 2, to);
        int n = 0, rc;
        bool ok = true;
        while ((rc = api.step(s)) == SQ_ROW) {
            Bucket b; ReadBucket(api, s, b);
            f(b);
            if ((++n & 127) == 0 && Cancelled(req)) { ok = false; break; }
        }
        if (rc != SQ_DONE && rc != SQ_ROW) ok = false;
        api.finalize(s);
        return ok;
    }

    int64_t Scalar(const char* sql) {
        sqlite3_stmt* s = nullptr;
        int64_t v = 0;
        if (!Prepare(sql, &s)) return 0;
        if (api.step(s) == SQ_ROW) v = api.column_int64(s, 0);
        api.finalize(s);
        return v;
    }

    void DoQuery(QueryReq& rq) {
        if (rq.kind <= Q_TABLE && Cancelled(rq)) return;  // superseded: no result at all
        QueryRes* r = new QueryRes;
        r->kind = rq.kind; r->id = rq.id; r->table = rq.table;
        r->from = rq.from; r->to = rq.to;
        r->pending = std::move(rq.pending);
        if (!Alive()) {
            r->ok = false;
            r->msg = lastErr;
            r->info.error = lastErr;
            r->info.path = path;
            Post(r);
            return;
        }
        if (rq.kind == Q_INFO) {
            DbInfo& i = r->info;
            i.valid = true; i.path = path; i.error = lastErr;
            i.dbBytes = FileSizeOf(path);
            i.walBytes = FileSizeOf(path + L"-wal");
            i.oldest = Scalar("SELECT MIN(bucket_start_utc) FROM resource_history_day");
            if (!i.oldest) i.oldest = Scalar("SELECT MIN(bucket_start_utc) FROM resource_history_minute");
            i.latest = Scalar("SELECT MAX(bucket_start_utc) FROM resource_history_minute");
            i.minuteRows = Scalar("SELECT COUNT(*) FROM resource_history_minute");
            i.hourRows = Scalar("SELECT COUNT(*) FROM resource_history_hour");
            i.dayRows = Scalar("SELECT COUNT(*) FROM resource_history_day");
            i.dropped = Scalar("SELECT COALESCE(CAST(value AS INTEGER),0) FROM monitoring_metadata WHERE key='dropped_buckets'");
            Post(r);
            return;
        }
        bool ok = true;
        if (rq.kind == Q_RANGE) {
            ok = Range(rq.table, rq.from, rq.to, rq, [&](Bucket& b) { r->cur.push_back(b); });
            if (ok && rq.pto > rq.pfrom)
                ok = Range(rq.table, rq.pfrom, rq.pto, rq, [&](Bucket& b) { r->prev.push_back(b); });
            if (ok && rq.todayStart) {
                ok = Range(T_DAY, rq.todayStart, rq.todayStart + 1, rq, [&](Bucket& b) { r->today = b; r->haveToday = true; });
            }
        } else {  // Q_TABLE: paginated + sorted in SQL, summary streamed over the whole range
            static const char* const ord[9] = {
                "bucket_start_utc", "(cpu_weighted_sum*1.0/NULLIF(cpu_dur_ms,0))", "cpu_max",
                "(ram_weighted_sum*1.0/NULLIF(ram_dur_ms,0))", "ram_max", "upload_bytes",
                "download_bytes", "(upload_bytes+download_bytes)", "observed_duration_ms"};
            const char* o = ord[std::clamp(rq.sortCol, 0, 8)];
            ok = Range(T_DAY, rq.from, rq.to, rq, [&](Bucket& b) { r->cur.push_back(b); }, o,
                       rq.desc ? "DESC" : "ASC", rq.offset, rq.limit);
            if (ok) ok = Range(T_DAY, rq.from, rq.to, rq, [&](Bucket& b) { Merge(r->sum, b); ++r->totalRows; });
        }
        if (!ok && Cancelled(rq)) { delete r; return; }
        r->ok = ok;
        if (!ok) r->msg = lastErr;
        Post(r);
    }

    // ---- export / backup ----

    static void CsvTime(int64_t sec, std::string& out) {
        SYSTEMTIME u, l; UnixToUtcST(sec, u); UnixToLocal(sec, l);
        char b[64];
        snprintf(b, sizeof(b), "%04d-%02d-%02dT%02d:%02d:%02dZ,%04d-%02d-%02d %02d:%02d:%02d",
                 u.wYear, u.wMonth, u.wDay, u.wHour, u.wMinute, u.wSecond,
                 l.wYear, l.wMonth, l.wDay, l.wHour, l.wMinute, l.wSecond);
        out += b;
    }

    void DoExport(ExportReq& e) {
        QueryRes* r = new QueryRes;
        r->kind = Q_EXPORT;
        if (!Alive()) { r->ok = false; r->msg = lastErr; Post(r); return; }
        if (e.backup) { DoBackup(e, r); return; }
        HANDLE f = CreateFileW(e.path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                               FILE_ATTRIBUTE_NORMAL, nullptr);
        if (f == INVALID_HANDLE_VALUE) {
            r->ok = false; r->msg = L"Cannot create the export file"; Post(r); return;
        }
        std::string buf = "\xEF\xBB\xBF";
        buf += "bucket_start_utc,bucket_start_local,samples,observed_duration_ms";
        if (e.mask & 1) buf += ",cpu_avg_percent,cpu_min_percent,cpu_max_percent";
        if (e.mask & 2) buf += ",ram_avg_percent,ram_min_percent,ram_max_percent,ram_used_avg_bytes,ram_total_bytes";
        if (e.mask & 4) buf += ",upload_bytes,download_bytes,upload_avg_bps,download_avg_bps,upload_peak_bps,download_peak_bps";
        buf += "\r\n";
        bool werr = false;
        int64_t rows = 0;
        QueryReq dummy; dummy.kind = Q_EXPORT;
        auto flush = [&](bool force) {
            if (buf.size() < 60000 && !force) return;
            DWORD w = 0;
            if (!WriteFile(f, buf.data(), (DWORD)buf.size(), &w, nullptr) || w != buf.size()) werr = true;
            buf.clear();
        };
        char b[256];
        bool ok = Range(e.table, e.from, e.to, dummy, [&](Bucket& k) {
            CsvTime(k.start, buf);
            snprintf(b, sizeof(b), ",%lld,%lld", (long long)k.samples, (long long)k.durMs); buf += b;
            if (e.mask & 1) {
                if (k.cpuDur) snprintf(b, sizeof(b), ",%.2f,%.2f,%.2f", k.CpuAvg(), k.cpuMin, k.cpuMax);
                else snprintf(b, sizeof(b), ",,,");
                buf += b;
            }
            if (e.mask & 2) {
                if (k.ramDur) snprintf(b, sizeof(b), ",%.2f,%.2f,%.2f,%.0f,%lld", k.RamAvg(), k.ramMin, k.ramMax, k.RamUsedAvg(), (long long)k.ramTotal);
                else snprintf(b, sizeof(b), ",,,,,");
                buf += b;
            }
            if (e.mask & 4) {
                if (k.netDur) snprintf(b, sizeof(b), ",%lld,%lld,%.0f,%.0f,%.0f,%.0f", (long long)k.up, (long long)k.down, k.UpAvg(), k.DownAvg(), k.upPeak, k.downPeak);
                else snprintf(b, sizeof(b), ",,,,,,");
                buf += b;
            }
            buf += "\r\n";
            ++rows;
            flush(false);
        });
        flush(true);
        CloseHandle(f);
        r->ok = ok && !werr;
        wchar_t m[160];
        swprintf(m, 160, r->ok ? L"Exported %lld rows" : L"Export failed or was cancelled", (long long)rows);
        r->msg = m;
        Post(r);
    }

    void DoBackup(ExportReq& e, QueryRes* r) {
        std::string p = Utf8(e.path);
        DeleteFileW(e.path.c_str());
        bool ok = false;
        if (api.backup_init && api.backup_step && api.backup_finish) {
            sqlite3* dst = nullptr;
            if (api.open_v2(p.c_str(), &dst, SQ_OPEN_RW | SQ_OPEN_CREATE | SQ_OPEN_NOMUTEX, nullptr) == SQ_OK) {
                sqlite3_backup* b = api.backup_init(dst, "main", db, "main");
                if (b) {
                    int rc;
                    do { rc = api.backup_step(b, 200); if (stop) break; if (rc == SQ_BUSY || rc == SQ_LOCKED) Sleep(50); }
                    while (rc == SQ_OK || rc == SQ_BUSY || rc == SQ_LOCKED);
                    ok = api.backup_finish(b) == SQ_OK && rc == SQ_DONE;
                }
            }
            if (dst) api.close(dst);
        } else {  // consistent snapshot without the backup API
            std::string esc;
            for (char c : p) { if (c == '\'') esc += '\''; esc += c; }
            ok = Exec(("VACUUM INTO '" + esc + "'").c_str()) == SQ_OK;
        }
        if (!ok) DeleteFileW(e.path.c_str());
        r->ok = ok;
        r->msg = ok ? L"Database backup created" : L"Database backup failed";
        Post(r);
    }
};

static Store* g_store = nullptr;

}  // namespace hist

// ==================================================
// History controller (runs on the monitor thread)
// ==================================================

using hist::Bucket;
using hist::Snapshot;
using hist::g_store;
using hist::g_dbState;

static ULONGLONG g_nextCleanup = 0;
static bool g_histOn = false;

static std::vector<Bucket> PendingSnapshot() {
    std::vector<Bucket> v = hist::g_pending;
    if (hist::g_cur.samples > 0) v.push_back(hist::g_cur);
    return v;
}

static void History_Flush(bool final) {
    using namespace hist;
    if (!g_store || !g_histOn) return;
    std::vector<Bucket> batch;
    batch.swap(g_pending);
    if (g_cur.samples > 0) {
        batch.push_back(g_cur);
        ResetCur(g_curStart);  // keep the minute, restart its delta
    }
    if (!batch.empty()) {
        Job j; j.type = J_FLUSH; j.batch = std::move(batch);
        g_store->Push(std::move(j));
    }
    if (final) return;
    const ULONGLONG now = GetTickCount64();
    if (now >= g_nextCleanup) {
        g_nextCleanup = now + 24ull * 3600 * 1000;  // daily
        const int64_t t = UnixNow();
        Job c; c.type = J_CLEANUP;
        c.cut[T_MIN] = t - int64_t(g_set.minuteRetentionDays) * 86400;
        c.cut[T_HOUR] = t - int64_t(g_set.hourRetentionDays) * 86400;
        c.cut[T_DAY] = t - int64_t(g_set.dailyRetentionDays) * 86400;
        g_store->Push(std::move(c));
    }
}

static void Dash_Requery();

static void History_Start() {
    using namespace hist;
    if (!g_ring) g_ring = new (std::nothrow) Snapshot[RING_CAP];
    if (g_histOn) return;
    if (!g_set.enableHistory) { InterlockedExchange(&g_dbState, 4); return; }
    if (!g_store) g_store = new (std::nothrow) Store();
    if (!g_store) return;
    InterlockedExchange(&g_dbState, 0);
    ResetCur(0);
    g_pending.clear();
    g_histOn = g_store->Start(g_monitor);
    g_nextCleanup = GetTickCount64() + 120000;  // first cleanup 2 min after start
    if (g_monitor) SetTimer(g_monitor, TIMER_FLUSH, g_set.historyFlushInterval * 1000, nullptr);
}

static void History_Stop() {  // flush + cooperative worker shutdown (DB file is kept)
    using namespace hist;
    if (g_histOn) {
        History_Flush(true);
        g_histOn = false;
    }
    if (g_monitor) KillTimer(g_monitor, TIMER_FLUSH);
    if (g_store) g_store->Stop();
    // Results posted by the worker that nobody handled: free them.
    MSG m;
    while (PeekMessageW(&m, g_monitor, WM_APP + 3, WM_APP + 3, PM_REMOVE))
        delete reinterpret_cast<QueryRes*>(m.lParam);
}

static void History_Reconfigure() {  // after settings reload
    using namespace hist;
    if (g_set.enableHistory && !g_histOn) {
        if (g_store) { delete g_store; g_store = nullptr; }
        History_Start();
    } else if (!g_set.enableHistory && g_histOn) {
        History_Stop();
        InterlockedExchange(&g_dbState, 4);
    } else if (g_histOn && g_monitor) {
        SetTimer(g_monitor, TIMER_FLUSH, g_set.historyFlushInterval * 1000, nullptr);
    }
}

static void History_Shutdown() {
    using namespace hist;
    History_Stop();
    if (g_store) { delete g_store; g_store = nullptr; }
    delete[] g_ring; g_ring = nullptr;
    g_ringHead = g_ringCount = 0;
}


// ==================================================
// Analytics dashboard (native Win32 + GDI, double-buffered, event driven)
// ==================================================

static const wchar_t* DASH_CLASS = L"WindhawkResourceAnalyticsWnd";
constexpr UINT_PTR DT_DEBOUNCE = 1, DT_MODAL = 2;

enum { P_OVERVIEW, P_LIVE, P_CPU, P_MEM, P_NET, P_HISTORY, P_SETTINGS, P_COUNT };
static const wchar_t* kPageNames[P_COUNT] = {L"Overview", L"Live Monitoring", L"CPU", L"Memory",
                                             L"Network", L"Usage History", L"Settings"};
enum { R_TODAY, R_YESTERDAY, R_THISWEEK, R_LASTWEEK, R_L7, R_THISMONTH, R_LASTMONTH, R_L30,
       R_THISYEAR, R_LASTYEAR, R_ALL, R_CUSTOM, R_COUNT };
static const wchar_t* kRangeNames[R_COUNT] = {
    L"Today", L"Yesterday", L"This Week", L"Last Week", L"Last 7 Days", L"This Month",
    L"Last Month", L"Last 30 Days", L"This Year", L"Last Year", L"All Time", L"Custom Date Range"};
enum { G_NONE, G_HOUR, G_DAY, G_MONTH };
enum { U_PCT, U_BPS, U_BYTES, U_GIB };
enum { H_NAV = 1, H_COLLAPSE, H_RANGE, H_PREV, H_NEXT, H_REFRESH, H_EXPORT, H_LIVE, H_SORT, H_ROW,
       H_TPREV, H_TNEXT, H_OPENDIR, H_BACKUP, H_CLEAR, H_OPT, H_EXPCSV, H_BAR };

struct Theme {
    bool dark = true, hc = false;
    COLORREF bg, side, card, border, text, dim, accent, accentText, grid, cpu, ram, up, down, hover, good, bad;
};
struct Hit { RECT rc; int id; int arg; };
struct BarRange { int64_t from, to; int group; };
struct View {
    std::vector<Bucket> g;          // grouped rows (with pending merged)
    int group = G_DAY;
    Bucket sum, prevSum, today;
    bool havePrev = false, haveToday = false;
    double coverage = -1;
    int64_t t0 = 0, t1 = 0;
    Bucket hod[24]; bool hodOk = false;
};
struct Dash {
    HWND hwnd = nullptr;
    UINT dpi = 96;
    int page = P_OVERVIEW;
    bool collapsed = false;
    int preset = R_TODAY, shift = 0, liveRange = 0;
    int64_t customFrom = 0, customTo = 0;  // inclusive civil days
    HWND dtpFrom = nullptr, dtpTo = nullptr;
    Theme th;
    HFONT fTitle = nullptr, fBig = nullptr, fBody = nullptr, fSmall = nullptr, fBold = nullptr, fIcon = nullptr, fMono = nullptr, fMonoB = nullptr, fMonoS = nullptr;
    HDC mdc = nullptr; HBITMAP mbmp = nullptr; HGDIOBJ mold = nullptr; int mw = 0, mh = 0;
    POINT mouse = {-1, -1}; bool tracking = false, overChart = false;
    int hoverHit = -1;
    std::vector<Hit> hits;
    std::vector<BarRange> bars;
    std::vector<std::wstring> tip; POINT tipAt = {0, 0}; bool tipOn = false;
    View view; bool haveView = false, loading = false; std::wstring error;
    LONG queryId = 0;
    hist::DbInfo info; bool haveInfo = false;
    int sortCol = 0; bool sortDesc = true; int tablePage = 0; int selRow = -1;
    std::vector<Bucket> rows; int64_t totalRows = 0; int pageSize = 10;
    Bucket tableSum;
    std::wstring toast; ULONGLONG toastUntil = 0;
    ULONGLONG lastLiveDraw = 0;
    struct PenKey { COLORREF c; int w; HPEN p; };
    std::vector<PenKey> pens;
    struct BrKey { COLORREF c; HBRUSH b; };
    std::vector<BrKey> brushes;
};
static Dash* g_d = nullptr;
static HWND g_dash = nullptr;

static int S(int v) { return MulDiv(v, g_d ? g_d->dpi : 96, 96); }
static COLORREF Mix(COLORREF a, COLORREF b, int pctB) {
    return RGB((GetRValue(a) * (100 - pctB) + GetRValue(b) * pctB) / 100,
               (GetGValue(a) * (100 - pctB) + GetGValue(b) * pctB) / 100,
               (GetBValue(a) * (100 - pctB) + GetBValue(b) * pctB) / 100);
}
static HBRUSH Br(COLORREF c) {
    for (auto& k : g_d->brushes) if (k.c == c) return k.b;
    if (g_d->brushes.size() > 48) { for (auto& k : g_d->brushes) DeleteObject(k.b); g_d->brushes.clear(); }
    HBRUSH b = CreateSolidBrush(c);
    g_d->brushes.push_back({c, b});
    return b;
}
static HPEN Pn(COLORREF c, int w) {
    for (auto& k : g_d->pens) if (k.c == c && k.w == w) return k.p;
    if (g_d->pens.size() > 48) { for (auto& k : g_d->pens) DeleteObject(k.p); g_d->pens.clear(); }
    LOGBRUSH lb = {BS_SOLID, c, 0};
    HPEN p = ExtCreatePen(PS_GEOMETRIC | PS_SOLID | PS_ENDCAP_ROUND | PS_JOIN_ROUND, w, &lb, 0, nullptr);
    g_d->pens.push_back({c, w, p});
    return p;
}

// ------------------------------- theme ------------------------------------------

static void Dash_LoadTheme() {
    Theme t;
    DWORD v = 1, sz = sizeof(v);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &v, &sz) != ERROR_SUCCESS) v = 1;
    t.dark = v == 0;
    COLORREF accent = RGB(0, 120, 212);
    DWORD ac = 0; sz = sizeof(ac);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\DWM", L"AccentColor",
                     RRF_RT_REG_DWORD, nullptr, &ac, &sz) == ERROR_SUCCESS)
        accent = RGB(ac & 0xFF, (ac >> 8) & 0xFF, (ac >> 16) & 0xFF);  // ABGR
    HIGHCONTRASTW hc = {sizeof(hc)};
    t.hc = SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(hc), &hc, 0) && (hc.dwFlags & HCF_HIGHCONTRASTON);
    if (t.hc) {
        t.bg = GetSysColor(COLOR_WINDOW); t.side = t.bg; t.card = t.bg;
        t.border = GetSysColor(COLOR_WINDOWTEXT); t.text = GetSysColor(COLOR_WINDOWTEXT);
        t.dim = t.text; t.accent = GetSysColor(COLOR_HOTLIGHT); t.accentText = GetSysColor(COLOR_HIGHLIGHTTEXT);
        t.grid = GetSysColor(COLOR_GRAYTEXT); t.cpu = t.ram = t.accent;
        t.up = GetSysColor(COLOR_HIGHLIGHT); t.down = GetSysColor(COLOR_HOTLIGHT);
        t.hover = GetSysColor(COLOR_HIGHLIGHT); t.good = t.bad = t.text;
    } else if (t.dark) {
        t.bg = RGB(32, 32, 32); t.side = RGB(40, 40, 40); t.card = RGB(46, 46, 46);
        t.border = RGB(66, 66, 66); t.text = RGB(255, 255, 255); t.dim = RGB(170, 170, 170);
        t.accent = Mix(accent, RGB(255, 255, 255), 25); t.accentText = RGB(0, 0, 0);
        t.grid = RGB(62, 62, 62); t.cpu = RGB(96, 165, 250); t.ram = RGB(192, 132, 252);
        t.up = RGB(248, 113, 113); t.down = RGB(74, 222, 128); t.hover = RGB(58, 58, 58);
        t.good = RGB(74, 222, 128); t.bad = RGB(248, 113, 113);
    } else {
        t.bg = RGB(243, 243, 243); t.side = RGB(236, 236, 236); t.card = RGB(255, 255, 255);
        t.border = RGB(224, 224, 224); t.text = RGB(26, 26, 26); t.dim = RGB(96, 96, 96);
        t.accent = accent; t.accentText = RGB(255, 255, 255);
        t.grid = RGB(232, 232, 232); t.cpu = RGB(0, 95, 184); t.ram = RGB(124, 58, 237);
        t.up = RGB(200, 30, 30); t.down = RGB(16, 140, 60); t.hover = RGB(244, 244, 244);
        t.good = RGB(16, 140, 60); t.bad = RGB(200, 30, 30);
    }
    g_d->th = t;
    // Title bar follows the app theme; Mica is NOT used (the client area is
    // painted opaque with GDI), documented in the readme.
    HMODULE dwm = LoadLibraryExW(L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (dwm) {
        typedef HRESULT(WINAPI * SetAttr)(HWND, DWORD, LPCVOID, DWORD);
        auto f = reinterpret_cast<SetAttr>(GetProcAddress(dwm, "DwmSetWindowAttribute"));
        if (f) {
            BOOL d = t.dark; f(g_d->hwnd, 20, &d, sizeof(d));           // immersive dark mode
            COLORREF cap = t.bg; f(g_d->hwnd, 35, &cap, sizeof(cap));    // caption colour (Win11)
        }
        FreeLibrary(dwm);
    }
}

static void Dash_MakeFonts() {
    auto del = [](HFONT& f) { if (f) { DeleteObject(f); f = nullptr; } };
    del(g_d->fTitle); del(g_d->fBig); del(g_d->fBody); del(g_d->fSmall); del(g_d->fBold); del(g_d->fIcon); del(g_d->fMono); del(g_d->fMonoB); del(g_d->fMonoS);
    const wchar_t* face = ::MonoFace();    // numbers: JetBrains Mono when installed
    const wchar_t* sans = ::SansFace();    // titles, labels, captions
    auto mk = [&](int px, int w, const wchar_t* f) {
        return CreateFontW(-S(px), 0, 0, 0, w, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_TT_PRECIS,
                           CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, f);
    };
    g_d->fTitle = mk(24, FW_SEMIBOLD, sans);
    g_d->fBig = mk(26, FW_SEMIBOLD, face);
    g_d->fBody = mk(14, FW_NORMAL, sans);
    g_d->fBold = mk(14, FW_SEMIBOLD, sans);
    g_d->fSmall = mk(12, FW_NORMAL, sans);
    g_d->fMono = mk(14, FW_NORMAL, face);
    g_d->fMonoB = mk(14, FW_SEMIBOLD, face);
    g_d->fMonoS = mk(12, FW_NORMAL, face);
    const wchar_t* ic = FontExists(L"Segoe Fluent Icons") ? L"Segoe Fluent Icons"
                        : FontExists(L"Segoe MDL2 Assets") ? L"Segoe MDL2 Assets" : nullptr;
    if (ic) g_d->fIcon = mk(16, FW_NORMAL, ic);
}

// ------------------------------- formatting -------------------------------------

static void FmtBytes(double v, wchar_t* o, size_t n) {  // decimal (SI) units: 1 KB = 1000 B
    if (std::isnan(v)) { Cpy(o, n, L"—"); return; }
    if (v >= 1e12) swprintf(o, n, L"%.2f TB", v / 1e12);
    else if (v >= 1e9) swprintf(o, n, L"%.2f GB", v / 1e9);
    else if (v >= 1e6) swprintf(o, n, L"%.1f MB", v / 1e6);
    else if (v >= 1e3) swprintf(o, n, L"%.1f KB", v / 1e3);
    else swprintf(o, n, L"%.0f B", v);
}
static void FmtBps(double v, wchar_t* o, size_t n) {
    if (std::isnan(v)) { Cpy(o, n, L"—"); return; }
    FormatSpeed(v, o, n);
}
static void FmtGiB(double bytes, wchar_t* o, size_t n) {  // binary, same as the taskbar widget
    if (std::isnan(bytes)) { Cpy(o, n, L"—"); return; }
    swprintf(o, n, L"%.1f GB", bytes / 1073741824.0);
}
static void FmtPct(double v, wchar_t* o, size_t n) {
    if (std::isnan(v)) Cpy(o, n, L"—"); else swprintf(o, n, L"%.1f%%", v);
}
static void FmtVal(int unit, double v, wchar_t* o, size_t n) {
    switch (unit) {
        case U_PCT: FmtPct(v, o, n); break;
        case U_BPS: FmtBps(v, o, n); break;
        case U_GIB: FmtGiB(v, o, n); break;
        default: FmtBytes(v, o, n);
    }
}
static void FmtDur(int64_t ms, wchar_t* o, size_t n) {
    int64_t s = ms / 1000;
    if (s >= 86400) swprintf(o, n, L"%lldd %lldh", (long long)(s / 86400), (long long)(s % 86400 / 3600));
    else if (s >= 3600) swprintf(o, n, L"%lldh %lldm", (long long)(s / 3600), (long long)(s % 3600 / 60));
    else swprintf(o, n, L"%lldm %llds", (long long)(s / 60), (long long)(s % 60));
}
static const wchar_t* kMon[12] = {L"Jan", L"Feb", L"Mar", L"Apr", L"May", L"Jun",
                                  L"Jul", L"Aug", L"Sep", L"Oct", L"Nov", L"Dec"};
static void FmtDate(int64_t sec, wchar_t* o, size_t n, int mode) {  // 0 date, 1 time, 2 date+time, 3 month, 4 s-time
    SYSTEMTIME st; hist::UnixToLocal(sec, st);
    switch (mode) {
        case 0: swprintf(o, n, L"%02d %s %d", st.wDay, kMon[st.wMonth - 1], st.wYear); break;
        case 1: swprintf(o, n, L"%02d:%02d", st.wHour, st.wMinute); break;
        case 2: swprintf(o, n, L"%02d %s %02d:%02d", st.wDay, kMon[st.wMonth - 1], st.wHour, st.wMinute); break;
        case 3: swprintf(o, n, L"%s %d", kMon[st.wMonth - 1], st.wYear); break;
        default: swprintf(o, n, L"%02d:%02d:%02d", st.wHour, st.wMinute, st.wSecond);
    }
}
static void FmtAxisTime(int64_t sec, double span, wchar_t* o, size_t n) {
    if (span <= 1200) FmtDate(sec, o, n, 4);
    else if (span <= 2 * 86400.0) FmtDate(sec, o, n, 1);
    else if (span <= 400 * 86400.0) {
        SYSTEMTIME st; hist::UnixToLocal(sec, st);
        swprintf(o, n, L"%02d %s", st.wDay, kMon[st.wMonth - 1]);
    } else FmtDate(sec, o, n, 3);
}
static double NiceCeil(double v) {
    if (!(v > 0)) return 1;
    double e = std::pow(10.0, std::floor(std::log10(v)));
    double f = v / e;
    double nf = f <= 1 ? 1 : f <= 2 ? 2 : f <= 2.5 ? 2.5 : f <= 5 ? 5 : 10;
    return nf * e;
}

// ------------------------------ GDI helpers --------------------------------------

static void FillRR(HDC dc, const RECT& r, int rad, COLORREF fill, COLORREF border = CLR_INVALID) {
    HGDIOBJ ob = SelectObject(dc, Br(fill));
    HGDIOBJ op = SelectObject(dc, border == CLR_INVALID ? GetStockObject(NULL_PEN) : Pn(border, 1));
    if (rad > 0) RoundRect(dc, r.left, r.top, r.right + (border == CLR_INVALID ? 1 : 0),
                           r.bottom + (border == CLR_INVALID ? 1 : 0), rad * 2, rad * 2);
    else Rectangle(dc, r.left, r.top, r.right + 1, r.bottom + 1);
    SelectObject(dc, ob); SelectObject(dc, op);
}
static void Txt(HDC dc, const RECT& r, const wchar_t* t, HFONT f, COLORREF c, UINT fl = DT_LEFT) {
    SelectObject(dc, f); SetTextColor(dc, c); SetBkMode(dc, TRANSPARENT);
    RECT rr = r;
    DrawTextW(dc, t, -1, &rr, fl | DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX | DT_END_ELLIPSIS);
}
static int TxtW(HDC dc, const wchar_t* t, HFONT f) {
    SelectObject(dc, f);
    SIZE sz = {}; GetTextExtentPoint32W(dc, t, (int)wcslen(t), &sz);
    return sz.cx;
}
static void AddHit(const RECT& rc, int id, int arg = 0) { g_d->hits.push_back({rc, id, arg}); }
static bool Hovered(const RECT& rc) { return PtInRect(&rc, g_d->mouse) != 0; }
static RECT Rc(int l, int t, int r, int b) { RECT x = {l, t, r, b}; return x; }

static void DrawIcon(HDC dc, const RECT& r, const wchar_t* glyph, COLORREF c, const wchar_t* fallback) {
    if (glyph && glyph[0] == 1 && g_gx && g_gxdc == dc) DrawLucide(dc, (int)glyph[1], (r.left + r.right) / 2.f, (r.top + r.bottom) / 2.f, (float)S(16), c);
    else Txt(dc, r, fallback, g_d->fBold, c, DT_CENTER);
}

static bool Button(HDC dc, const RECT& r, const wchar_t* label, int id, int arg = 0, bool accent = false,
                   const wchar_t* glyph = nullptr) {
    const Theme& t = g_d->th;
    const bool h = Hovered(r);
    COLORREF bg = accent ? (h ? Mix(t.accent, t.text, 12) : t.accent) : (h ? t.hover : t.card);
    FillRR(dc, r, S(6), bg, accent ? CLR_INVALID : t.border);
    RECT tr = r;
    if (glyph) {
        RECT ir = {r.left + S(6), r.top, r.left + S(30), r.bottom};
        DrawIcon(dc, ir, glyph, accent ? t.accentText : t.text, L"•");
        tr.left += S(28);
    }
    Txt(dc, tr, label, g_d->fBody, accent ? t.accentText : t.text, DT_CENTER);
    AddHit(r, id, arg);
    return h;
}

static void Card(HDC dc, const RECT& r) { FillRR(dc, r, S(8), g_d->th.card, g_d->th.border); }

static void Metric(HDC dc, const RECT& r, const wchar_t* title, const wchar_t* value, const wchar_t* sub,
                   COLORREF accent) {
    const Theme& t = g_d->th;
    Card(dc, r);
    RECT bar = {r.left + S(1), r.top + S(14), r.left + S(4), r.top + S(34)};
    FillRR(dc, bar, S(1), accent);
    int x = r.left + S(14), w = r.right - S(10);
    Txt(dc, Rc(x, r.top + S(8), w, r.top + S(30)), title, g_d->fSmall, t.dim);
    Txt(dc, Rc(x, r.top + S(28), w, r.top + S(60)), value, g_d->fBig, t.text);
    if (sub && *sub && r.bottom - r.top > S(74))
        Txt(dc, Rc(x, r.top + S(58), w, r.top + S(78)), sub, g_d->fSmall, t.dim);
}

// ------------------------------ charts -----------------------------------------

struct Ser {
    const wchar_t* name; COLORREF col; int unit;
    std::vector<double> x, y;  // y NaN = missing data (rendered as a gap, never as zero)
};

static void DrawLineChart(HDC dc, const RECT& rc, std::vector<Ser>& ss, double x0, double x1,
                          double yMax, int unit, bool fill, double gapSec, bool axes = true) {
    const Theme& t = g_d->th;
    const int L = rc.left + (axes ? S(54) : S(4)), R = rc.right - S(8);
    const int T = rc.top + S(6), B = rc.bottom - (axes ? S(20) : S(4));
    if (R - L < 20 || B - T < 20 || !(x1 > x0)) return;
    if (!(yMax > 0)) yMax = 1;
    auto px = [&](double x) { return L + (int)((x - x0) / (x1 - x0) * (R - L)); };
    auto py = [&](double y) { y = std::clamp(y, 0.0, yMax); return B - (int)(y / yMax * (B - T)); };
    wchar_t buf[48];
    if (axes) {
        for (int i = 0; i <= 4; ++i) {
            int y = B - (B - T) * i / 4;
            SelectObject(dc, Pn(t.grid, 1)); MoveToEx(dc, L, y, nullptr); LineTo(dc, R, y);
            FmtVal(unit, yMax * i / 4, buf, 48);
            Txt(dc, Rc(rc.left + S(2), y - S(8), L - S(6), y + S(8)), buf, g_d->fMonoS, t.dim, DT_RIGHT);
        }
        const double span = x1 - x0;
        for (int i = 0; i <= 4; ++i) {
            int x = L + (R - L) * i / 4;
            FmtAxisTime((int64_t)(x0 + span * i / 4), span, buf, 48);
            UINT al = i == 0 ? DT_LEFT : i == 4 ? DT_RIGHT : DT_CENTER;
            Txt(dc, Rc(i == 0 ? x : x - S(50), B + S(3), i == 4 ? x : x + S(50), rc.bottom), buf, g_d->fMonoS,
                t.dim, al);
        }
    }
    // series
    for (int pass = 0; pass < 2; ++pass) {
        if (pass == 0 && !fill) continue;
        for (Ser& s : ss) {
            std::vector<POINT> seg;
            auto flush = [&]() {
                if (seg.empty()) return;
                if (pass == 0) {
                    if (seg.size() >= 2) {
                        std::vector<POINT> poly = seg;
                        poly.push_back({seg.back().x, B});
                        poly.push_back({seg.front().x, B});
                        HGDIOBJ ob = SelectObject(dc, Br(Mix(t.card, s.col, t.dark ? 22 : 16)));
                        HGDIOBJ op = SelectObject(dc, GetStockObject(NULL_PEN));
                        Polygon(dc, poly.data(), (int)poly.size());
                        SelectObject(dc, ob); SelectObject(dc, op);
                    }
                } else if (seg.size() == 1) {
                    RECT d = {seg[0].x - S(2), seg[0].y - S(2), seg[0].x + S(2), seg[0].y + S(2)};
                    FillRR(dc, d, 0, s.col);
                } else {
                    SelectObject(dc, Pn(s.col, std::max(1, S(2))));
                    Polyline(dc, seg.data(), (int)seg.size());
                }
                seg.clear();
            };
            const size_t n = s.x.size();
            const bool decimate = n > (size_t)(R - L) * 2;
            int colX = INT_MIN, y0 = 0, yMin = 0, yMx = 0, yL = 0;
            auto emitCol = [&]() {
                if (colX == INT_MIN) return;
                seg.push_back({colX, y0});
                if (yMin != y0 || yMx != y0) {  // min/max preserving decimation
                    seg.push_back({colX, yMin}); seg.push_back({colX, yMx});
                }
                if (yL != yMx && yL != y0) seg.push_back({colX, yL});
                colX = INT_MIN;
            };
            double lastX = NAN;
            for (size_t i = 0; i < n; ++i) {
                const bool miss = std::isnan(s.y[i]) || s.x[i] < x0 - 1 || s.x[i] > x1 + 1;
                const bool broken = !std::isnan(lastX) && s.x[i] - lastX > gapSec;
                if (miss || broken) { emitCol(); flush(); }
                if (miss) { lastX = NAN; continue; }
                lastX = s.x[i];
                const int X = px(s.x[i]), Y = py(s.y[i]);
                if (!decimate) { seg.push_back({X, Y}); continue; }
                if (X != colX) { emitCol(); colX = X; y0 = yMin = yMx = yL = Y; }
                else { yMin = std::min(yMin, Y); yMx = std::max(yMx, Y); yL = Y; }
            }
            emitCol(); flush();
        }
    }
    // hover crosshair + tooltip (drawn last by Dash paint)
    RECT plot = {L, T, R, B};
    if (!ss.empty() && !ss[0].x.empty() && PtInRect(&plot, g_d->mouse)) {
        g_d->overChart = true;
        const double mx = x0 + (double)(g_d->mouse.x - L) / (R - L) * (x1 - x0);
        const auto& xs = ss[0].x;
        size_t k = std::lower_bound(xs.begin(), xs.end(), mx) - xs.begin();
        if (k >= xs.size()) k = xs.size() - 1;
        if (k > 0 && std::fabs(xs[k - 1] - mx) < std::fabs(xs[k] - mx)) --k;
        if (xs[k] >= x0 && xs[k] <= x1) {
            const int X = px(xs[k]);
            SelectObject(dc, Pn(t.dim, 1)); MoveToEx(dc, X, T, nullptr); LineTo(dc, X, B);
            g_d->tip.clear();
            wchar_t tb[64];
            FmtDate((int64_t)xs[k], tb, 64, (x1 - x0) <= 1200 ? 4 : 2);
            g_d->tip.push_back(tb);
            for (Ser& s : ss) {
                if (k < s.y.size() && !std::isnan(s.y[k])) {
                    RECT d = {X - S(4), py(s.y[k]) - S(4), X + S(4), py(s.y[k]) + S(4)};
                    FillRR(dc, d, S(4), s.col, t.card);
                    wchar_t vb[48]; FmtVal(s.unit, s.y[k], vb, 48);
                    g_d->tip.push_back(std::wstring(s.name) + L": " + vb);
                } else g_d->tip.push_back(std::wstring(s.name) + L": no data");
            }
            g_d->tipOn = true;
            g_d->tipAt = g_d->mouse;
        }
    }
    // current value indicator: dot on the newest valid point
    for (Ser& s : ss)
        for (size_t i = s.x.size(); i-- > 0;)
            if (!std::isnan(s.y[i])) {
                if (s.x[i] >= x0 && s.x[i] <= x1) {
                    RECT d = {px(s.x[i]) - S(3), py(s.y[i]) - S(3), px(s.x[i]) + S(3), py(s.y[i]) + S(3)};
                    FillRR(dc, d, S(3), s.col);
                }
                break;
            }
}

struct BarD { int64_t t0, t1; double a, b; bool has; };

static void DrawStackedBars(HDC dc, const RECT& rc, const std::vector<BarD>& bars, double x0, double x1,
                            int group) {
    const Theme& t = g_d->th;
    const int L = rc.left + S(54), R = rc.right - S(8), T = rc.top + S(6), B = rc.bottom - S(20);
    if (R - L < 20 || B - T < 20 || !(x1 > x0)) return;
    double mx = 0;
    for (const BarD& b : bars) if (b.has) mx = std::max(mx, b.a + b.b);
    const double yMax = NiceCeil(mx);
    wchar_t buf[48];
    for (int i = 0; i <= 4; ++i) {
        int y = B - (B - T) * i / 4;
        SelectObject(dc, Pn(t.grid, 1)); MoveToEx(dc, L, y, nullptr); LineTo(dc, R, y);
        FmtBytes(yMax * i / 4, buf, 48);
        Txt(dc, Rc(rc.left + S(2), y - S(8), L - S(6), y + S(8)), buf, g_d->fMonoS, t.dim, DT_RIGHT);
    }
    const double span = x1 - x0;
    for (int i = 0; i <= 4; ++i) {
        int x = L + (R - L) * i / 4;
        FmtAxisTime((int64_t)(x0 + span * i / 4), span, buf, 48);
        UINT al = i == 0 ? DT_LEFT : i == 4 ? DT_RIGHT : DT_CENTER;
        Txt(dc, Rc(i == 0 ? x : x - S(50), B + S(3), i == 4 ? x : x + S(50), rc.bottom), buf, g_d->fMonoS, t.dim, al);
    }
    int hover = -1;
    for (size_t i = 0; i < bars.size(); ++i) {
        const BarD& b = bars[i];
        if (!b.has) continue;
        int xa = L + (int)((b.t0 - x0) / span * (R - L));
        int xb = L + (int)((b.t1 - x0) / span * (R - L)) - 1;
        if (xb <= xa) xb = xa + 1;
        xa = std::max(xa, L); xb = std::min(xb, R);
        if (xb <= xa) continue;
        int yd = B - (int)(b.b / yMax * (B - T));
        int yu = B - (int)((b.a + b.b) / yMax * (B - T));
        FillRR(dc, Rc(xa, yd, xb, B), 0, t.down);
        FillRR(dc, Rc(xa, yu, xb, yd), 0, t.up);
        RECT full = {xa, T, xb, B};
        if (group != G_NONE && group != G_HOUR) {
            g_d->bars.push_back({b.t0, b.t1, group});
            AddHit(full, H_BAR, (int)g_d->bars.size() - 1);
        }
        if (PtInRect(&full, g_d->mouse)) hover = (int)i;
    }
    if (hover >= 0) {
        g_d->overChart = true;
        const BarD& b = bars[hover];
        wchar_t tb[64], u[40], d[40], tt[40];
        FmtDate(b.t0, tb, 64, group == G_MONTH ? 3 : group == G_DAY ? 0 : 2);
        FmtBytes(b.a, u, 40); FmtBytes(b.b, d, 40); FmtBytes(b.a + b.b, tt, 40);
        g_d->tip = {tb, std::wstring(L"Uploaded: ") + u, std::wstring(L"Downloaded: ") + d,
                    std::wstring(L"Total: ") + tt};
        g_d->tipOn = true; g_d->tipAt = g_d->mouse;
    }
}

static void DrawColumns(HDC dc, const RECT& rc, const double* v, const bool* ok, int n, double yMax, int unit,
                        COLORREF col, const wchar_t* const* labels, int labelEvery) {
    const Theme& t = g_d->th;
    const int L = rc.left + S(54), R = rc.right - S(8), T = rc.top + S(6), B = rc.bottom - S(20);
    if (R - L < 20 || B - T < 20) return;
    wchar_t buf[48];
    for (int i = 0; i <= 4; ++i) {
        int y = B - (B - T) * i / 4;
        SelectObject(dc, Pn(t.grid, 1)); MoveToEx(dc, L, y, nullptr); LineTo(dc, R, y);
        FmtVal(unit, yMax * i / 4, buf, 48);
        Txt(dc, Rc(rc.left + S(2), y - S(8), L - S(6), y + S(8)), buf, g_d->fMonoS, t.dim, DT_RIGHT);
    }
    const double w = double(R - L) / n;
    int hover = -1;
    for (int i = 0; i < n; ++i) {
        int xa = L + (int)(w * i) + 1, xb = L + (int)(w * (i + 1)) - 1;
        if (labels && (i % labelEvery) == 0)
            Txt(dc, Rc(xa - S(10), B + S(3), xb + S(10), rc.bottom), labels[i], g_d->fMonoS, t.dim, DT_CENTER);
        if (!ok[i]) continue;
        int y = B - (int)(std::clamp(v[i] / yMax, 0.0, 1.0) * (B - T));
        FillRR(dc, Rc(xa, y, xb, B), S(2), col);
        RECT full = {xa, T, xb, B};
        if (PtInRect(&full, g_d->mouse)) hover = i;
    }
    if (hover >= 0) {
        g_d->overChart = true;
        wchar_t vb[48]; FmtVal(unit, v[hover], vb, 48);
        wchar_t hb[32]; swprintf(hb, 32, L"%02d:00 – %02d:59", hover, hover);
        g_d->tip = {hb, std::wstring(L"Average: ") + vb};
        g_d->tipOn = true; g_d->tipAt = g_d->mouse;
    }
}

// ------------------------------ range logic -------------------------------------

struct RangeSel { int64_t from, to, pfrom, pto; bool all, hasPrev; };

struct DayRange { int64_t d0, d1; bool all; };
static DayRange DayRangeFor(int preset, int shift, int64_t cf, int64_t ct) {
    const int64_t today = hist::LocalDayOfUnix(hist::UnixNow());
    const int64_t wd = (today + 3) % 7, mon = today - wd;
    const int64_t m0 = hist::MonthStartDay(today);
    int y, m, d; hist::CivilFromDays(today, y, m, d);
    DayRange r = {0, 0, false};
    switch (preset) {
        case R_TODAY: r.d0 = today + shift; r.d1 = r.d0 + 1; break;
        case R_YESTERDAY: r.d0 = today - 1 + shift; r.d1 = r.d0 + 1; break;
        case R_THISWEEK: r.d0 = mon + 7 * shift; r.d1 = r.d0 + 7; break;
        case R_LASTWEEK: r.d0 = mon - 7 + 7 * shift; r.d1 = r.d0 + 7; break;
        case R_L7: r.d1 = today + 1 + 7 * shift; r.d0 = r.d1 - 7; break;
        case R_THISMONTH: r.d0 = hist::AddMonthsDay(m0, shift); r.d1 = hist::AddMonthsDay(r.d0, 1); break;
        case R_LASTMONTH: r.d0 = hist::AddMonthsDay(m0, -1 + shift); r.d1 = hist::AddMonthsDay(r.d0, 1); break;
        case R_L30: r.d1 = today + 1 + 30 * shift; r.d0 = r.d1 - 30; break;
        case R_THISYEAR: r.d0 = hist::DaysFromCivil(y + shift, 1, 1); r.d1 = hist::DaysFromCivil(y + shift + 1, 1, 1); break;
        case R_LASTYEAR: r.d0 = hist::DaysFromCivil(y - 1 + shift, 1, 1); r.d1 = hist::DaysFromCivil(y + shift, 1, 1); break;
        case R_ALL: r.d0 = 0; r.d1 = today + 1; r.all = true; break;
        default: { int64_t len = ct - cf + 1; r.d0 = cf + len * shift; r.d1 = r.d0 + len; }
    }
    return r;
}

static RangeSel CurrentRange() {
    const Dash& D = *g_d;
    RangeSel s = {};
    DayRange a = DayRangeFor(D.preset, D.shift, D.customFrom, D.customTo);
    s.all = a.all;
    s.from = a.all ? 0 : hist::LocalDayToUnix(a.d0);
    s.to = hist::LocalDayToUnix(a.d1);
    if (!a.all) {
        DayRange p = DayRangeFor(D.preset, D.shift - 1, D.customFrom, D.customTo);
        s.pfrom = hist::LocalDayToUnix(p.d0);
        const int64_t now = hist::UnixNow();
        const int64_t curEnd = std::min(s.to, now);
        s.pto = std::min(hist::LocalDayToUnix(p.d1), s.pfrom + std::max<int64_t>(0, curEnd - s.from));
        s.hasPrev = s.pto > s.pfrom;
    }
    return s;
}

static int ChooseTable(int64_t from, int64_t to) {
    const int64_t now = hist::UnixNow();
    const int64_t span = to - from;
    const bool minOk = from >= now - int64_t(g_set.minuteRetentionDays) * 86400;
    const bool hourOk = from >= now - int64_t(g_set.hourRetentionDays) * 86400;
    if (span <= 90000 && minOk) return hist::T_MIN;
    if (span <= 62 * 86400LL && hourOk) return hist::T_HOUR;
    return hist::T_DAY;
}

static int64_t GroupKey(int64_t start, int g) {
    switch (g) {
        case G_HOUR: return start - start % 3600;
        case G_DAY: return hist::LocalDayStart(start);
        case G_MONTH: return hist::LocalDayToUnix(hist::MonthStartDay(hist::LocalDayOfUnix(start)));
        default: return start;
    }
}
static int64_t GroupEnd(int64_t key, int g) {
    switch (g) {
        case G_HOUR: return key + 3600;
        case G_DAY: return hist::LocalDayToUnix(hist::LocalDayOfUnix(key) + 1);
        case G_MONTH: return hist::LocalDayToUnix(hist::AddMonthsDay(hist::LocalDayOfUnix(key), 1));
        default: return key + 60;
    }
}

static void MergePending(std::vector<Bucket>& rows, const std::vector<Bucket>& pend, int table, int64_t from,
                         int64_t to) {
    for (const Bucket& p : pend) {
        const int64_t key = table == hist::T_MIN ? p.start : table == hist::T_HOUR ? p.start - p.start % 3600 : p.dayStart;
        if (key < from || key >= to) continue;
        auto it = std::lower_bound(rows.begin(), rows.end(), key,
                                   [](const Bucket& b, int64_t k) { return b.start < k; });
        if (it != rows.end() && it->start == key) hist::Merge(*it, p);
        else { Bucket b; b.start = key; b.dayStart = p.dayStart; hist::Merge(b, p); it = rows.insert(it, b); }
    }
}

static void BuildView(hist::QueryRes& r, const RangeSel& rs) {
    View v;
    std::vector<Bucket> rows = std::move(r.cur);
    MergePending(rows, r.pending, r.table, r.from, r.to);
    const int64_t now = hist::UnixNow();
    v.t0 = rs.all ? (rows.empty() ? now - 86400 : rows.front().start) : rs.from;
    v.t1 = std::min(rs.to, now + 60);
    if (v.t1 <= v.t0) v.t1 = v.t0 + 60;
    const double span = double(v.t1 - v.t0);
    int g = span <= 90000 ? (r.table == hist::T_MIN ? G_NONE : G_HOUR) : span <= 8 * 86400.0 ? G_HOUR
            : span <= 400 * 86400.0 ? G_DAY : G_MONTH;
    const int nat = r.table == hist::T_MIN ? G_NONE : r.table == hist::T_HOUR ? G_HOUR : G_DAY;
    v.group = std::max(g, nat);
    for (const Bucket& b : rows) {
        hist::Merge(v.sum, b);
        if (r.table != hist::T_DAY) {
            SYSTEMTIME st; hist::UnixToLocal(b.start, st);
            hist::Merge(v.hod[st.wHour], b);
            v.hodOk = true;
        }
    }
    if (v.group == G_NONE) v.g = std::move(rows);
    else {
        int64_t lastKey = INT64_MIN;
        for (const Bucket& b : rows) {
            const int64_t k = GroupKey(b.start, v.group);
            if (k != lastKey || v.g.empty()) { Bucket nb; nb.start = k; v.g.push_back(nb); lastKey = k; }
            hist::Merge(v.g.back(), b);
        }
    }
    for (const Bucket& b : r.prev) hist::Merge(v.prevSum, b);
    v.havePrev = rs.hasPrev && (v.prevSum.netDur || v.prevSum.cpuDur || v.prevSum.ramDur);
    if (r.haveToday) v.today = r.today;
    v.haveToday = r.haveToday;
    // today also includes whatever is still pending in memory
    const int64_t ts = hist::LocalDayStart(now);
    for (const Bucket& p : r.pending) if (p.dayStart == ts) { hist::Merge(v.today, p); v.haveToday = true; }
    // coverage: observed time vs. wall time since the first recorded data in range
    const int64_t first = rows.empty() ? v.t0 : std::max(v.t0, v.g.empty() ? v.t0 : v.g.front().start);
    const double wall = double(std::min(v.t1, now) - first) * 1000.0;
    v.coverage = (v.sum.durMs > 0 && wall > 0) ? std::min(100.0, v.sum.durMs * 100.0 / wall) : -1;
    g_d->view = std::move(v);
    g_d->haveView = true;
}

// ------------------------------ queries -----------------------------------------

static void Dash_Requery() {
    using namespace hist;
    if (!g_d || !g_store || !g_histOn) { if (g_d) { g_d->loading = false; g_d->haveView = false; } return; }
    if (g_d->page == P_LIVE) return;
    if (g_d->page == P_SETTINGS) {
        Job j; j.type = J_QUERY; j.q.kind = Q_INFO; g_store->Push(std::move(j));
        return;
    }
    History_Flush(true);  // push what we have so the DB is as fresh as possible
    const RangeSel rs = CurrentRange();
    Job j; j.type = J_QUERY;
    QueryReq& q = j.q;
    q.id = InterlockedIncrement(&g_latestQuery);  // cancels any older, still queued query
    g_d->queryId = q.id;
    q.pending = PendingSnapshot();
    if (g_d->page == P_HISTORY) {
        q.kind = Q_TABLE;
        q.from = rs.from; q.to = rs.to;
        q.sortCol = g_d->sortCol; q.desc = g_d->sortDesc;
        q.limit = g_d->pageSize; q.offset = g_d->tablePage * g_d->pageSize;
    } else {
        q.kind = Q_RANGE;
        q.from = rs.from; q.to = rs.to;
        q.table = (g_d->page == P_CPU || g_d->page == P_MEM) && rs.to - rs.from <= 62 * 86400LL &&
                          rs.from >= UnixNow() - int64_t(g_set.hourRetentionDays) * 86400
                      ? (rs.to - rs.from <= 90000 ? ChooseTable(rs.from, rs.to) : T_HOUR)
                      : ChooseTable(rs.from, rs.to);
        if (rs.hasPrev) { q.pfrom = rs.pfrom; q.pto = rs.pto; }
        q.todayStart = LocalDayStart(UnixNow());
    }
    g_d->loading = true;
    g_d->error.clear();
    if (!g_store->Push(std::move(j))) g_d->loading = false;
}

static void Dash_Toast(const wchar_t* m) {
    g_d->toast = m;
    g_d->toastUntil = GetTickCount64() + 5000;
}

static void Dash_OnResultMsg(LPARAM lp) {
    std::unique_ptr<hist::QueryRes> r(reinterpret_cast<hist::QueryRes*>(lp));
    if (!g_d) return;
    switch (r->kind) {
        case hist::Q_INFO: g_d->info = r->info; g_d->haveInfo = true; break;
        case hist::Q_EXPORT:
        case hist::Q_ACTION:
            Dash_Toast(r->msg.c_str());
            if (r->kind == hist::Q_ACTION) Dash_Requery();
            break;
        default:
            if (r->id != g_d->queryId) break;  // stale
            g_d->loading = false;
            if (!r->ok) { g_d->error = r->msg.empty() ? L"History query failed" : r->msg; g_d->haveView = false; break; }
            if (r->kind == hist::Q_TABLE) {
                g_d->rows = std::move(r->cur);
                g_d->totalRows = r->totalRows;
                g_d->tableSum = r->sum;
                for (const Bucket& p : r->pending)  // rows are SQL-sorted: merge by linear match only
                    for (Bucket& row : g_d->rows)
                        if (row.start == p.dayStart) { hist::Merge(row, p); break; }
                for (const Bucket& p : r->pending)
                    if (p.dayStart >= r->from && p.dayStart < r->to) hist::Merge(g_d->tableSum, p);
                g_d->haveView = true;
            } else BuildView(*r, CurrentRange());
    }
    if (g_dash) InvalidateRect(g_dash, nullptr, FALSE);
}

static void Dash_OnSample() {
    if (!g_d || !g_dash || IsIconic(g_dash)) return;
    const ULONGLONG now = GetTickCount64();
    if (now - g_d->lastLiveDraw < (ULONGLONG)g_set.dashboardRefresh * 8 / 10) return;
    g_d->lastLiveDraw = now;
    if (g_d->page == P_SETTINGS || g_d->page == P_HISTORY) return;
    InvalidateRect(g_dash, nullptr, FALSE);
}

// ------------------------------ live data ---------------------------------------

static const Snapshot* LastSnap() {
    using namespace hist;
    return g_ringCount ? &RingAt(g_ringCount - 1) : nullptr;
}

static void LiveSeries(std::vector<Ser>& out, int which, int64_t windowSec, double& x0, double& x1,
                       double& avg, double& peak, double& cur) {
    using namespace hist;
    const double now = double(UnixNowMs()) / 1000.0;
    x1 = now; x0 = now - windowSec;
    Ser a, b;
    a.unit = b.unit = which == 3 ? U_BPS : U_PCT;
    double sum = 0; int n = 0;
    peak = 0; cur = NAN; avg = NAN;
    for (size_t i = 0; i < g_ringCount; ++i) {
        const Snapshot& s = RingAt(i);
        const double t = s.utcMs / 1000.0;
        if (t < x0) continue;
        double v = NAN;
        switch (which) {
            case 0: v = s.cpuOk ? s.cpu : NAN; break;
            case 1: v = s.ramOk ? s.ram : NAN; break;
            case 2: v = s.netOk ? s.upBps : NAN; break;
            case 3: v = s.netOk ? s.downBps : NAN; break;
        }
        a.x.push_back(t); a.y.push_back(v);
        if (!std::isnan(v)) { sum += v; ++n; peak = std::max(peak, v); cur = v; }
    }
    if (n) avg = sum / n;
    out.push_back(std::move(a));
}

// ------------------------------ page painters -----------------------------------

static void NoDataNote(HDC dc, const RECT& r) {
    const Theme& t = g_d->th;
    std::wstring m;
    const LONG st = g_dbState;
    if (!g_set.enableHistory) m = L"History recording is turned off in the mod settings.";
    else if (st == 2) m = L"SQLite (winsqlite3.dll) is not available - only live data can be shown.";
    else if (st == 3) m = L"History database error: " + (g_d->error.empty() ? std::wstring(L"see log") : g_d->error);
    else if (g_d->loading) m = L"Loading history...";
    else if (!g_d->error.empty()) m = g_d->error;
    else m = L"No recorded data for this period.";
    Txt(dc, r, m.c_str(), g_d->fBody, t.dim, DT_CENTER);
}

static void SeriesFromView(std::vector<Ser>& ss, int what) {
    const View& v = g_d->view;
    const Theme& t = g_d->th;
    Ser a, b;
    for (const Bucket& k : v.g) {
        const double x = double(k.start) + (v.group == G_NONE ? 0 : (GroupEnd(k.start, v.group) - k.start) / 2.0);
        a.x.push_back(x); b.x.push_back(x);
        switch (what) {
            case 0: a.y.push_back(k.CpuAvg()); b.y.push_back(k.cpuDur ? k.cpuMax : NAN); break;
            case 1: a.y.push_back(k.RamAvg()); b.y.push_back(k.ramDur ? k.ramMax : NAN); break;
            case 2: a.y.push_back(k.RamUsedAvg()); b.y.push_back(NAN); break;
            case 3: a.y.push_back(k.UpAvg()); b.y.push_back(k.DownAvg()); break;
        }
    }
    if (what == 0) { a.name = L"Average"; a.col = t.cpu; a.unit = U_PCT; b.name = L"Maximum"; b.col = Mix(t.cpu, t.bg, 55); b.unit = U_PCT; }
    else if (what == 1) { a.name = L"Average"; a.col = t.ram; a.unit = U_PCT; b.name = L"Maximum"; b.col = Mix(t.ram, t.bg, 55); b.unit = U_PCT; }
    else if (what == 2) { a.name = L"Used"; a.col = t.ram; a.unit = U_GIB; }
    else { a.name = L"Upload"; a.col = t.up; a.unit = U_BPS; b.name = L"Download"; b.col = t.down; b.unit = U_BPS; }
    ss.push_back(std::move(a));
    if (what != 2) ss.push_back(std::move(b));
}

static double GapFor(const View& v) {
    switch (v.group) {
        case G_NONE: return 60 * 2.5;
        case G_HOUR: return 3600 * 2.5;
        case G_DAY: return 86400 * 2.5;
        default: return 31 * 86400 * 2.5;
    }
}

static void ChartCard(HDC dc, const RECT& r, const wchar_t* title, const wchar_t* right) {
    const Theme& t = g_d->th;
    Card(dc, r);
    Txt(dc, Rc(r.left + S(14), r.top + S(8), r.right - S(14), r.top + S(30)), title, g_d->fBold, t.text);
    if (right && *right)
        Txt(dc, Rc(r.left + S(14), r.top + S(8), r.right - S(14), r.top + S(30)), right, g_d->fSmall, t.dim, DT_RIGHT);
}
static RECT Inner(const RECT& r) { return Rc(r.left + S(8), r.top + S(34), r.right - S(4), r.bottom - S(6)); }

static void DrawLegend(HDC dc, const RECT& card, const wchar_t* const* names, const COLORREF* cols, int n) {
    int x = card.right - S(14);
    for (int i = n - 1; i >= 0; --i) {
        int w = TxtW(dc, names[i], g_d->fSmall);
        x -= w;
        Txt(dc, Rc(x, card.top + S(34), x + w + S(2), card.top + S(52)), names[i], g_d->fSmall, g_d->th.dim);
        x -= S(14);
        FillRR(dc, Rc(x + S(2), card.top + S(39), x + S(10), card.top + S(47)), S(4), cols[i]);
        x -= S(8);
    }
}

static void Grid(const RECT& area, int cols, int gap, int idx, int total, int rowH, RECT& out) {
    int w = (area.right - area.left - gap * (cols - 1)) / cols;
    int c = idx % cols, r = idx / cols;
    out = Rc(area.left + c * (w + gap), area.top + r * (rowH + gap), area.left + c * (w + gap) + w,
             area.top + r * (rowH + gap) + rowH);
    (void)total;
}

static void PageOverview(HDC dc, const RECT& a) {
    const Theme& t = g_d->th;
    const View& v = g_d->view;
    const Snapshot* s = LastSnap();
    wchar_t b1[64], b2[64], b3[64];
    const int gap = S(10);
    const bool ready = g_d->haveView;
    struct M { const wchar_t* title; std::wstring val, sub; COLORREF c; };
    std::vector<M> m;
    swprintf(b1, 64, L"%.0f%%", s && s->cpuOk ? s->cpu : NAN);
    m.push_back({L"CPU", s && s->cpuOk ? b1 : L"—", L"now", t.cpu});
    if (s && s->ramOk) { FmtGiB((double)s->ramUsed, b1, 64); FmtGiB((double)s->ramTotal, b2, 64); swprintf(b3, 64, L"%.0f%% of %s", s->ram, b2); }
    else { Cpy(b1, L"—"); b3[0] = 0; }
    m.push_back({L"Memory", b1, b3, t.ram});
    FmtBps(s && s->netOk ? s->upBps : NAN, b1, 64);
    m.push_back({L"Upload", b1, L"now", t.up});
    FmtBps(s && s->netOk ? s->downBps : NAN, b1, 64);
    m.push_back({L"Download", b1, L"now", t.down});
    const double tu = ready && v.haveToday ? double(v.today.up) : NAN, td = ready && v.haveToday ? double(v.today.down) : NAN;
    FmtBytes(tu, b1, 64); m.push_back({L"Uploaded today", b1, L"", t.up});
    FmtBytes(td, b1, 64); m.push_back({L"Downloaded today", b1, L"", t.down});
    FmtBytes(ready && v.haveToday ? tu + td : NAN, b1, 64); m.push_back({L"Total today", b1, L"", t.accent});
    const int cw = S(190);
    const int cols = std::max(2, std::min(7, (int)((a.right - a.left + gap) / (cw + gap))));
    const int rowsN = (int)((m.size() + cols - 1) / cols);
    const int mh = S(80);
    for (size_t i = 0; i < m.size(); ++i) {
        RECT r; Grid(a, cols, gap, (int)i, (int)m.size(), mh, r);
        Metric(dc, r, m[i].title, m[i].val.c_str(), m[i].sub.c_str(), m[i].c);
    }
    int y = a.top + rowsN * (mh + gap);
    int rest = a.bottom - y;
    if (rest < S(150)) return;
    const int h1 = rest * 5 / 9;
    RECT net = {a.left, y, a.right, y + h1 - gap / 2};
    wchar_t ttl[96];
    RangeSel rs = CurrentRange();
    wchar_t d0[40], d1[40];
    FmtDate(rs.all ? v.t0 : rs.from, d0, 40, 0); FmtDate(rs.to - 1, d1, 40, 0);
    swprintf(ttl, 96, L"Network traffic  -  %s", g_d->preset == R_ALL ? L"All time" : kRangeNames[g_d->preset]);
    wchar_t rng[96]; swprintf(rng, 96, L"%s – %s", d0, d1);
    ChartCard(dc, net, ttl, rng);
    if (ready && !v.g.empty()) {
        std::vector<BarD> bars;
        for (const Bucket& k : v.g) bars.push_back({k.start, GroupEnd(k.start, v.group), double(k.up), double(k.down), k.netDur > 0});
        if (v.group == G_NONE) for (auto& b : bars) b.t1 = b.t0 + 60;
        const wchar_t* nm[2] = {L"Upload", L"Download"}; COLORREF cl[2] = {t.up, t.down};
        RECT in = Inner(net); in.top += S(16);
        DrawLegend(dc, net, nm, cl, 2);
        DrawStackedBars(dc, in, bars, (double)v.t0, (double)v.t1, v.group);
    } else NoDataNote(dc, net);
    y += h1 + gap / 2;
    int h2 = a.bottom - y;
    const int w3 = (a.right - a.left - 2 * gap) / 3;
    RECT c1 = {a.left, y, a.left + w3, a.bottom}, c2 = {c1.right + gap, y, c1.right + gap + w3, a.bottom};
    RECT c3 = {c2.right + gap, y, a.right, a.bottom};
    (void)h2;
    for (int k = 0; k < 2; ++k) {
        RECT c = k == 0 ? c1 : c2;
        ChartCard(dc, c, k == 0 ? L"CPU utilization" : L"Memory utilization", L"");
        std::vector<Ser> ss; SeriesFromView(ss, k);
        if (ready && !v.g.empty()) {
            ss.pop_back();
            DrawLineChart(dc, Inner(c), ss, (double)v.t0, (double)v.t1, 100, U_PCT, true, GapFor(v), false);
        } else NoDataNote(dc, c);
    }
    Card(dc, c3);
    Txt(dc, Rc(c3.left + S(14), c3.top + S(8), c3.right - S(14), c3.top + S(30)), L"Peaks & coverage", g_d->fBold, t.text);
    struct L2 { const wchar_t* k; std::wstring v; };
    std::vector<L2> ls;
    auto pk = [&](const wchar_t* k, double val, int unit) { wchar_t o[48]; FmtVal(unit, val, o, 48); ls.push_back({k, o}); };
    pk(L"Peak CPU today", v.haveToday && v.today.cpuDur ? v.today.cpuMax : NAN, U_PCT);
    pk(L"Peak RAM today", v.haveToday && v.today.ramDur ? v.today.ramMax : NAN, U_PCT);
    pk(L"Peak download", ready && v.sum.netDur ? v.sum.downPeak : NAN, U_BPS);
    pk(L"Peak upload", ready && v.sum.netDur ? v.sum.upPeak : NAN, U_BPS);
    if (v.coverage >= 0) swprintf(b1, 64, L"%.1f%%", v.coverage); else Cpy(b1, L"—");
    ls.push_back({L"Monitoring coverage", b1});
    if (v.havePrev && v.prevSum.up + v.prevSum.down > 0) {
        double cur = double(v.sum.up + v.sum.down), prv = double(v.prevSum.up + v.prevSum.down);
        swprintf(b1, 64, L"%+.0f%%", (cur - prv) * 100.0 / prv);
    } else Cpy(b1, L"—");
    ls.push_back({L"Traffic vs previous", b1});
    int ly = c3.top + S(34);
    const int lh = std::min(S(24), (int)((c3.bottom - ly - S(4)) / (int)ls.size()));
    for (auto& l : ls) {
        Txt(dc, Rc(c3.left + S(14), ly, c3.right - S(14), ly + lh), l.k, g_d->fSmall, t.dim);
        Txt(dc, Rc(c3.left + S(14), ly, c3.right - S(14), ly + lh), l.v.c_str(), g_d->fMonoB, t.text, DT_RIGHT);
        ly += lh;
    }
}

static void PageLive(HDC dc, const RECT& a) {
    const Theme& t = g_d->th;
    static const int64_t wins[3] = {60, 300, 900};
    static const wchar_t* wn[3] = {L"60 seconds", L"5 minutes", L"15 minutes"};
    const int maxMin = g_set.liveBufferMinutes;
    int bx = a.left;
    for (int i = 0; i < 3; ++i) {
        if (wins[i] > maxMin * 60) continue;
        RECT b = {bx, a.top, bx + S(100), a.top + S(30)};
        Button(dc, b, wn[i], H_LIVE, i, g_d->liveRange == i);
        bx += S(108);
    }
    const int64_t win = std::min<int64_t>(wins[g_d->liveRange], maxMin * 60);
    RECT area = {a.left, a.top + S(40), a.right, a.bottom};
    const int gap = S(10);
    const int cw = (area.right - area.left - gap) / 2, ch = (area.bottom - area.top - gap) / 2;
    static const wchar_t* ttl[4] = {L"CPU utilization", L"Memory utilization", L"Upload speed", L"Download speed"};
    for (int i = 0; i < 4; ++i) {
        RECT c = {area.left + (i % 2) * (cw + gap), area.top + (i / 2) * (ch + gap), 0, 0};
        c.right = c.left + cw; c.bottom = c.top + ch;
        std::vector<Ser> ss; double x0, x1, avg, peak, cur;
        LiveSeries(ss, i, win, x0, x1, avg, peak, cur);
        const int unit = i >= 2 ? U_BPS : U_PCT;
        ss[0].name = ttl[i]; ss[0].unit = unit;
        ss[0].col = i == 0 ? t.cpu : i == 1 ? t.ram : i == 2 ? t.up : t.down;
        wchar_t cb[48], ab[48], pb[48], hdr[160];
        FmtVal(unit, cur, cb, 48); FmtVal(unit, avg, ab, 48); FmtVal(unit, peak, pb, 48);
        ChartCard(dc, c, ttl[i], L"");
        swprintf(hdr, 160, L"Now %s   Avg %s   Peak %s", cb, ab, pb);
        Txt(dc, Rc(c.left + S(14), c.top + S(8), c.right - S(14), c.top + S(30)), hdr, g_d->fSmall, t.dim, DT_RIGHT);
        double ym = 100;
        if (unit == U_BPS) ym = NiceCeil(std::max(peak, 1024.0) * 1.1);
        DrawLineChart(dc, Inner(c), ss, x0, x1, ym, unit, true, std::max(3.0, g_set.refreshInterval * 3 / 1000.0));
    }
}

static void StatCards(HDC dc, const RECT& a, const wchar_t* const* t1, const std::wstring* v1,
                      const COLORREF* cc, int n, int& usedH) {
    const int gap = S(10), cw = S(150);
    const int cols = std::max(2, std::min(n, (int)((a.right - a.left + gap) / (cw + gap))));
    const int mh = S(66);
    for (int i = 0; i < n; ++i) {
        RECT r; Grid(a, cols, gap, i, n, mh, r);
        Metric(dc, r, t1[i], v1[i].c_str(), L"", cc[i]);
    }
    usedH = ((n + cols - 1) / cols) * (mh + gap);
}

static void HourOfDay(HDC dc, const RECT& card, int what, COLORREF col) {
    const View& v = g_d->view;
    ChartCard(dc, card, L"Hourly breakdown (average by hour of day)", L"");
    if (!g_d->haveView || !v.hodOk) {
        Txt(dc, card, L"Choose a period of up to 62 days to see the hourly breakdown.", g_d->fSmall, g_d->th.dim, DT_CENTER);
        return;
    }
    double val[24]; bool ok[24];
    static wchar_t lb[24][4]; static const wchar_t* lp[24];
    for (int h = 0; h < 24; ++h) {
        const Bucket& b = v.hod[h];
        double x = what == 0 ? b.CpuAvg() : b.RamAvg();
        ok[h] = !std::isnan(x); val[h] = ok[h] ? x : 0;
        swprintf(lb[h], 4, L"%d", h); lp[h] = lb[h];
    }
    DrawColumns(dc, Inner(card), val, ok, 24, 100, U_PCT, col, lp, 3);
}

static void PageCpuMem(HDC dc, const RECT& a, bool mem) {
    const Theme& t = g_d->th;
    const View& v = g_d->view;
    const Snapshot* s = LastSnap();
    wchar_t b[64];
    std::vector<std::wstring> vals; std::vector<const wchar_t*> ttl; std::vector<COLORREF> cc;
    const COLORREF col = mem ? t.ram : t.cpu;
    const bool ok = g_d->haveView;
    auto add = [&](const wchar_t* tt, const std::wstring& val) { ttl.push_back(tt); vals.push_back(val); cc.push_back(col); };
    if (!mem) {
        swprintf(b, 64, L"%.0f%%", s && s->cpuOk ? s->cpu : NAN); add(L"Current", s && s->cpuOk ? b : L"—");
        FmtPct(ok ? v.sum.CpuAvg() : NAN, b, 64); add(L"Average", b);
        FmtPct(ok && v.sum.cpuDur ? v.sum.cpuMin : NAN, b, 64); add(L"Minimum", b);
        FmtPct(ok && v.sum.cpuDur ? v.sum.cpuMax : NAN, b, 64); add(L"Maximum", b);
        double pk = NAN; if (ok) for (const Bucket& k : v.g) if (k.cpuDur) pk = std::isnan(pk) ? k.CpuAvg() : std::max(pk, k.CpuAvg());
        FmtPct(pk, b, 64); add(L"Peak (bucket avg)", b);
    } else {
        FmtGiB(s && s->ramOk ? (double)s->ramUsed : NAN, b, 64); add(L"Used now", b);
        FmtGiB(s && s->ramOk ? double(s->ramTotal - s->ramUsed) : NAN, b, 64); add(L"Available now", b);
        FmtGiB(s && s->ramOk ? (double)s->ramTotal : NAN, b, 64); add(L"Installed", b);
        swprintf(b, 64, L"%.0f%%", s && s->ramOk ? s->ram : NAN); add(L"Utilization now", s && s->ramOk ? b : L"—");
        FmtPct(ok ? v.sum.RamAvg() : NAN, b, 64); add(L"Average", b);
        FmtPct(ok && v.sum.ramDur ? v.sum.ramMin : NAN, b, 64); add(L"Minimum", b);
        FmtPct(ok && v.sum.ramDur ? v.sum.ramMax : NAN, b, 64); add(L"Maximum", b);
        double pk = NAN; if (ok) for (const Bucket& k : v.g) if (k.ramDur) pk = std::isnan(pk) ? k.RamAvg() : std::max(pk, k.RamAvg());
        FmtPct(pk, b, 64); add(L"Peak (bucket avg)", b);
    }
    int used = 0;
    StatCards(dc, a, ttl.data(), vals.data(), cc.data(), (int)vals.size(), used);
    const int gap = S(10);
    RECT rest = {a.left, a.top + used, a.right, a.bottom};
    if (rest.bottom - rest.top < S(180)) return;
    const int h1 = (rest.bottom - rest.top) * 3 / 5;
    RECT c1 = {rest.left, rest.top, rest.right, rest.top + h1 - gap / 2};
    ChartCard(dc, c1, mem ? L"Memory usage over time" : L"CPU utilization over time", L"");
    if (ok && !v.g.empty()) {
        std::vector<Ser> ss;
        if (mem) {
            SeriesFromView(ss, 1);
            ss.erase(ss.begin() + 1, ss.end());
            const wchar_t* nm[1] = {L"Average %"}; COLORREF cl[1] = {col};
            DrawLegend(dc, c1, nm, cl, 1);
            RECT in = Inner(c1); in.top += S(16);
            DrawLineChart(dc, in, ss, (double)v.t0, (double)v.t1, 100, U_PCT, true, GapFor(v));
        } else {
            SeriesFromView(ss, 0);
            const wchar_t* nm[2] = {L"Average", L"Maximum"}; COLORREF cl[2] = {ss[0].col, ss[1].col};
            DrawLegend(dc, c1, nm, cl, 2);
            RECT in = Inner(c1); in.top += S(16);
            DrawLineChart(dc, in, ss, (double)v.t0, (double)v.t1, 100, U_PCT, true, GapFor(v));
        }
    } else NoDataNote(dc, c1);
    RECT c2 = {rest.left, c1.bottom + gap, rest.right, rest.bottom};
    if (mem && ok && !v.g.empty()) {  // second chart: GB used
        const int w2 = (c2.right - c2.left - gap) / 2;
        RECT l = {c2.left, c2.top, c2.left + w2, c2.bottom}, r = {l.right + gap, c2.top, c2.right, c2.bottom};
        ChartCard(dc, l, L"Used physical memory (GB)", L"");
        std::vector<Ser> ss; SeriesFromView(ss, 2);
        double mx = 0; for (double y : ss[0].y) if (!std::isnan(y)) mx = std::max(mx, y);
        double tot = v.sum.ramTotal > 0 ? double(v.sum.ramTotal) : mx;
        DrawLineChart(dc, Inner(l), ss, (double)v.t0, (double)v.t1, std::max(tot, 1.0), U_GIB, true, GapFor(v));
        HourOfDay(dc, r, 1, col);
    } else HourOfDay(dc, c2, mem ? 1 : 0, col);
}

static void PageNet(HDC dc, const RECT& a) {
    const Theme& t = g_d->th;
    const View& v = g_d->view;
    const Snapshot* s = LastSnap();
    const bool ok = g_d->haveView;
    wchar_t b[64];
    std::vector<std::wstring> vals; std::vector<const wchar_t*> ttl; std::vector<COLORREF> cc;
    auto add = [&](const wchar_t* tt, const wchar_t* val, COLORREF c) { ttl.push_back(tt); vals.push_back(val); cc.push_back(c); };
    FmtBps(s && s->netOk ? s->upBps : NAN, b, 64); add(L"Upload now", b, t.up);
    FmtBps(s && s->netOk ? s->downBps : NAN, b, 64); add(L"Download now", b, t.down);
    FmtBytes(ok ? (double)v.sum.up : NAN, b, 64); add(L"Total uploaded", b, t.up);
    FmtBytes(ok ? (double)v.sum.down : NAN, b, 64); add(L"Total downloaded", b, t.down);
    FmtBytes(ok ? double(v.sum.up + v.sum.down) : NAN, b, 64); add(L"Combined", b, t.accent);
    FmtBps(ok ? v.sum.UpAvg() : NAN, b, 64); add(L"Avg upload", b, t.up);
    FmtBps(ok ? v.sum.DownAvg() : NAN, b, 64); add(L"Avg download", b, t.down);
    FmtBps(ok && v.sum.netDur ? v.sum.upPeak : NAN, b, 64); add(L"Peak upload", b, t.up);
    FmtBps(ok && v.sum.netDur ? v.sum.downPeak : NAN, b, 64); add(L"Peak download", b, t.down);
    int used = 0;
    StatCards(dc, a, ttl.data(), vals.data(), cc.data(), (int)vals.size(), used);
    const int gap = S(10);
    RECT rest = {a.left, a.top + used, a.right, a.bottom};
    if (rest.bottom - rest.top < S(200)) return;
    const int hh = rest.bottom - rest.top;
    const int h1 = hh * 4 / 10, h2 = hh * 4 / 10;
    RECT c1 = {rest.left, rest.top, rest.right, rest.top + h1 - gap / 2};
    RECT c2 = {rest.left, c1.bottom + gap, rest.right, c1.bottom + gap + h2 - gap / 2};
    RECT c3 = {rest.left, c2.bottom + gap, rest.right, rest.bottom};
    const wchar_t* nm[2] = {L"Upload", L"Download"}; COLORREF cl[2] = {t.up, t.down};
    ChartCard(dc, c1, L"Traffic volume (click a bar to drill down)", L"");
    ChartCard(dc, c2, L"Network speed (average per interval)", L"");
    if (ok && !v.g.empty()) {
        std::vector<BarD> bars;
        for (const Bucket& k : v.g) bars.push_back({k.start, GroupEnd(k.start, v.group), double(k.up), double(k.down), k.netDur > 0});
        DrawLegend(dc, c1, nm, cl, 2);
        RECT in = Inner(c1); in.top += S(16);
        DrawStackedBars(dc, in, bars, (double)v.t0, (double)v.t1, v.group);
        std::vector<Ser> ss; SeriesFromView(ss, 3);
        double mx = 0; for (auto& sr : ss) for (double y : sr.y) if (!std::isnan(y)) mx = std::max(mx, y);
        DrawLegend(dc, c2, nm, cl, 2);
        RECT in2 = Inner(c2); in2.top += S(16);
        DrawLineChart(dc, in2, ss, (double)v.t0, (double)v.t1, NiceCeil(std::max(mx, 1024.0)), U_BPS, false, GapFor(v));
    } else { NoDataNote(dc, c1); NoDataNote(dc, c2); }
    // distribution + comparison
    Card(dc, c3);
    Txt(dc, Rc(c3.left + S(14), c3.top + S(8), c3.right - S(14), c3.top + S(30)), L"Distribution & comparison with the previous period", g_d->fBold, t.text);
    if (ok && v.sum.up + v.sum.down > 0) {
        const double tot = double(v.sum.up + v.sum.down);
        const int bx0 = c3.left + S(14), bx1 = c3.right - S(14), by = c3.top + S(38);
        const int bw = bx1 - bx0, bh = S(14);
        const int upW = (int)(bw * (v.sum.up / tot));
        FillRR(dc, Rc(bx0, by, bx0 + upW, by + bh), 0, t.up);
        FillRR(dc, Rc(bx0 + upW, by, bx1, by + bh), 0, t.down);
        wchar_t u[48], d[48], line[200];
        FmtBytes((double)v.sum.up, u, 48); FmtBytes((double)v.sum.down, d, 48);
        swprintf(line, 200, L"Upload %.1f%% (%s)    Download %.1f%% (%s)", v.sum.up * 100.0 / tot, u, v.sum.down * 100.0 / tot, d);
        Txt(dc, Rc(bx0, by + bh + S(4), bx1, by + bh + S(24)), line, g_d->fMonoS, t.dim);
        if (v.havePrev && v.prevSum.up + v.prevSum.down > 0) {
            const double p = double(v.prevSum.up + v.prevSum.down);
            wchar_t pc[48]; FmtBytes(p, pc, 48);
            swprintf(line, 200, L"Previous equivalent period: %s    Change: %+.1f%%", pc, (tot - p) * 100.0 / p);
        } else Cpy(line, L"Previous equivalent period: no data to compare");
        Txt(dc, Rc(bx0, by + bh + S(26), bx1, by + bh + S(46)), line, g_d->fMonoS, t.dim);
    }
}

static void PageHistory(HDC dc, const RECT& a) {
    const Theme& t = g_d->th;
    Card(dc, a);
    static const wchar_t* cols[9] = {L"Date / Period", L"Avg CPU", L"Peak CPU", L"Avg RAM", L"Peak RAM",
                                     L"Uploaded", L"Downloaded", L"Total traffic", L"Monitored"};
    static const double wf[9] = {1.5, 1, 1, 1, 1, 1.2, 1.2, 1.2, 1.2};
    double ws = 0; for (double w : wf) ws += w;
    const int x0 = a.left + S(12), tw = a.right - a.left - S(24);
    int xs[10]; xs[0] = x0; double acc = 0;
    for (int i = 0; i < 9; ++i) { acc += wf[i]; xs[i + 1] = x0 + (int)(tw * acc / ws); }
    const int hh = S(32), rh = S(30);
    int y = a.top + S(6);
    for (int i = 0; i < 9; ++i) {
        RECT h = {xs[i], y, xs[i + 1], y + hh};
        wchar_t lb[64]; swprintf(lb, 64, L"%s%s", cols[i], g_d->sortCol == i ? (g_d->sortDesc ? L" ▼" : L" ▲") : L"");
        Txt(dc, Rc(h.left + S(4), h.top, h.right - S(4), h.bottom), lb, g_d->fBold, t.text, i == 0 ? DT_LEFT : DT_RIGHT);
        AddHit(h, H_SORT, i);
    }
    y += hh;
    SelectObject(dc, Pn(t.border, 1)); MoveToEx(dc, a.left + S(8), y, nullptr); LineTo(dc, a.right - S(8), y);
    const int footerH = S(104);
    int avail = a.bottom - y - footerH;
    int ps = std::max(3, avail / rh);
    if (ps != g_d->pageSize) { g_d->pageSize = ps; g_d->tablePage = 0; Dash_Requery(); }
    if (!g_d->haveView) { NoDataNote(dc, Rc(a.left, y, a.right, a.bottom - footerH)); }
    wchar_t b[64];
    for (size_t i = 0; g_d->haveView && i < g_d->rows.size() && (int)i < ps; ++i) {
        const Bucket& k = g_d->rows[i];
        RECT row = {a.left + S(6), y + (int)i * rh, a.right - S(6), y + (int)(i + 1) * rh};
        if ((int)i == g_d->selRow) FillRR(dc, row, S(4), Mix(t.card, t.accent, 22));
        else if (Hovered(row)) FillRR(dc, row, S(4), t.hover);
        AddHit(row, H_ROW, (int)i);
        auto cell = [&](int c, const wchar_t* s) {
            Txt(dc, Rc(xs[c] + S(4), row.top, xs[c + 1] - S(4), row.bottom), s, (c == 0 ? g_d->fBody : g_d->fMono), t.text, c == 0 ? DT_LEFT : DT_RIGHT);
        };
        FmtDate(k.start, b, 64, 0); cell(0, b);
        FmtPct(k.CpuAvg(), b, 64); cell(1, b);
        FmtPct(k.cpuDur ? k.cpuMax : NAN, b, 64); cell(2, b);
        FmtPct(k.RamAvg(), b, 64); cell(3, b);
        FmtPct(k.ramDur ? k.ramMax : NAN, b, 64); cell(4, b);
        FmtBytes(k.netDur ? (double)k.up : NAN, b, 64); cell(5, b);
        FmtBytes(k.netDur ? (double)k.down : NAN, b, 64); cell(6, b);
        FmtBytes(k.netDur ? double(k.up + k.down) : NAN, b, 64); cell(7, b);
        FmtDur(k.durMs, b, 64); cell(8, b);
    }
    // footer: pager + period summary + selected row details
    const int fy = a.bottom - footerH;
    SelectObject(dc, Pn(t.border, 1)); MoveToEx(dc, a.left + S(8), fy, nullptr); LineTo(dc, a.right - S(8), fy);
    const int pages = std::max<int64_t>(1, (g_d->totalRows + ps - 1) / ps);
    wchar_t pg[64]; swprintf(pg, 64, L"Page %d / %d   (%lld periods)", g_d->tablePage + 1, pages, (long long)g_d->totalRows);
    Txt(dc, Rc(a.left + S(14), fy + S(6), a.left + S(300), fy + S(28)), pg, g_d->fSmall, t.dim);
    Button(dc, Rc(a.right - S(180), fy + S(4), a.right - S(96), fy + S(30)), L"Previous", H_TPREV);
    Button(dc, Rc(a.right - S(90), fy + S(4), a.right - S(14), fy + S(30)), L"Next", H_TNEXT);
    const Bucket& sm = g_d->tableSum;
    wchar_t sa[64], sb[64], sc[64], sd[64], line[300];
    FmtPct(sm.CpuAvg(), sa, 64); FmtPct(sm.ramDur ? sm.RamAvg() : NAN, sb, 64);
    FmtBytes((double)sm.up, sc, 64); FmtBytes((double)sm.down, sd, 64);
    wchar_t du[40]; FmtDur(sm.durMs, du, 40);
    swprintf(line, 300, L"Period summary:  avg CPU %s  |  avg RAM %s  |  uploaded %s  |  downloaded %s  |  monitored %s", sa, sb, sc, sd, du);
    Txt(dc, Rc(a.left + S(14), fy + S(34), a.right - S(14), fy + S(56)), line, g_d->fBold, t.text);
    if (g_d->selRow >= 0 && g_d->selRow < (int)g_d->rows.size()) {
        const Bucket& k = g_d->rows[g_d->selRow];
        wchar_t d0[40], mn[48], mx2[48], rn[48], rx[48], pu[48], pd[48];
        FmtDate(k.start, d0, 40, 0);
        FmtPct(k.cpuDur ? k.cpuMin : NAN, mn, 48); FmtPct(k.cpuDur ? k.cpuMax : NAN, mx2, 48);
        FmtPct(k.ramDur ? k.ramMin : NAN, rn, 48); FmtPct(k.ramDur ? k.ramMax : NAN, rx, 48);
        FmtBps(k.netDur ? k.upPeak : NAN, pu, 48); FmtBps(k.netDur ? k.downPeak : NAN, pd, 48);
        swprintf(line, 300, L"%s:  CPU min %s / max %s  |  RAM min %s / max %s  |  peak up %s / down %s  |  %lld samples", d0, mn, mx2, rn, rx, pu, pd, (long long)k.samples);
        Txt(dc, Rc(a.left + S(14), fy + S(58), a.right - S(14), fy + S(80)), line, g_d->fSmall, t.dim);
    } else Txt(dc, Rc(a.left + S(14), fy + S(58), a.right - S(14), fy + S(80)), L"Select a row to see details for that period.", g_d->fSmall, t.dim);
}

static void PageSettings(HDC dc, const RECT& a) {
    const Theme& t = g_d->th;
    const int gap = S(10);
    RECT c1 = {a.left, a.top, a.right, a.top + S(250)};
    Card(dc, c1);
    Txt(dc, Rc(c1.left + S(14), c1.top + S(8), c1.right - S(14), c1.top + S(30)), L"History", g_d->fBold, t.text);
    const hist::DbInfo& i = g_d->info;
    wchar_t b[96], b2[96];
    std::vector<std::pair<std::wstring, std::wstring>> kv;
    const LONG st = g_dbState;
    kv.push_back({L"Status", !g_set.enableHistory ? L"Off (database is kept)" : st == 1 ? L"Recording" : st == 2 ? L"SQLite unavailable" : st == 3 ? L"Error" : L"Starting"});
    kv.push_back({L"Database", i.path.empty() ? hist::DbDirectory() + L"\\resource-history.sqlite3" : i.path});
    FmtBytes((double)i.dbBytes, b, 96); FmtBytes((double)i.walBytes, b2, 96);
    kv.push_back({L"Size (database + WAL)", std::wstring(b) + L" + " + b2});
    if (i.oldest) { FmtDate(i.oldest, b, 96, 2); kv.push_back({L"Oldest recorded data", b}); } else kv.push_back({L"Oldest recorded data", L"—"});
    if (i.latest) { FmtDate(i.latest, b, 96, 2); kv.push_back({L"Latest recorded data", b}); } else kv.push_back({L"Latest recorded data", L"—"});
    swprintf(b, 96, L"minute %dd  |  hour %dd  |  day %dd", g_set.minuteRetentionDays, g_set.hourRetentionDays, g_set.dailyRetentionDays);
    kv.push_back({L"Retention", b});
    swprintf(b, 96, L"sample %.1fs  |  DB flush %ds  |  live buffer %dmin  |  dashboard %dms", g_set.refreshInterval / 1000.0, g_set.historyFlushInterval, g_set.liveBufferMinutes, g_set.dashboardRefresh);
    kv.push_back({L"Sampling", b});
    swprintf(b, 96, L"%lld minute / %lld hour / %lld day rows   |   gaps: %lld", (long long)i.minuteRows, (long long)i.hourRows, (long long)i.dayRows, (long long)(i.dropped + hist::g_droppedLocal));
    kv.push_back({L"Stored rows", b});
    if (!i.error.empty()) kv.push_back({L"Last error", i.error});
    int y = c1.top + S(34);
    for (auto& p : kv) {
        Txt(dc, Rc(c1.left + S(14), y, c1.left + S(210), y + S(22)), p.first.c_str(), g_d->fSmall, t.dim);
        Txt(dc, Rc(c1.left + S(214), y, c1.right - S(14), y + S(22)), p.second.c_str(), g_d->fMono, t.text);
        y += S(24);
    }
    RECT c2 = {a.left, c1.bottom + gap, a.right, c1.bottom + gap + S(120)};
    Card(dc, c2);
    Txt(dc, Rc(c2.left + S(14), c2.top + S(8), c2.right - S(14), c2.top + S(30)), L"Data", g_d->fBold, t.text);
    int x = c2.left + S(14), by = c2.top + S(40);
    auto btn = [&](const wchar_t* l, int id, int w, const wchar_t* g) { Button(dc, Rc(x, by, x + w, by + S(34)), l, id, 0, false, g); x += w + S(8); if (x + S(150) > c2.right - S(14)) { x = c2.left + S(14); by += S(42); } };
    btn(L"Open folder", H_OPENDIR, S(140), LI(LU_FOLDER));
    btn(L"Export CSV...", H_EXPCSV, S(150), LI(LU_DOWNLOAD));
    btn(L"Backup database...", H_BACKUP, S(180), LI(LU_DATABASE));
    btn(L"Optimize database", H_OPT, S(180), LI(LU_ZAP));
    btn(L"Clear history...", H_CLEAR, S(150), LI(LU_TRASH));
    Txt(dc, Rc(a.left, c2.bottom + gap, a.right, c2.bottom + gap + S(40)),
        L"Change retention, flush interval and what is recorded in the Windhawk mod settings.", g_d->fSmall, t.dim);
}

// ------------------------------ whole window ------------------------------------

static void PositionDtp(const RECT& r) {
    if (!g_d->dtpFrom || !g_d->dtpTo) return;
    SetWindowPos(g_d->dtpFrom, nullptr, r.left + S(50), r.top + S(3), S(140), S(28), SWP_NOZORDER | SWP_NOACTIVATE);
    SetWindowPos(g_d->dtpTo, nullptr, r.left + S(230), r.top + S(3), S(140), S(28), SWP_NOZORDER | SWP_NOACTIVATE);
}

static void PaintAll(HDC dc, int W, int H) {
    Dash& D = *g_d;
    const Theme& t = D.th;
    D.hits.clear(); D.bars.clear(); D.tipOn = false; D.overChart = false;
    FillRR(dc, Rc(0, 0, W, H), 0, t.bg);
    // sidebar
    const int sw = D.collapsed ? S(56) : S(220);
    FillRR(dc, Rc(0, 0, sw, H), 0, t.side);
    {
        RECT ham = {S(8), S(10), S(48), S(46)};
        if (Hovered(ham)) FillRR(dc, ham, S(6), t.hover);
        DrawIcon(dc, ham, LI(LU_MENU), t.text, L"≡");
        AddHit(ham, H_COLLAPSE);
        if (!D.collapsed) Txt(dc, Rc(S(54), S(10), sw - S(8), S(46)), L"Resource Analytics", D.fBold, t.text);
    }
    static const wchar_t* glyphs[P_COUNT] = {LI(LU_DESKTOPS), LI(LU_ACTIVITY), LI(LU_CPU), LI(LU_RAM), LI(LU_GLOBE), LI(LU_HISTORY), LI(LU_GEAR)};
    static const wchar_t* fb[P_COUNT] = {L"O", L"L", L"C", L"M", L"N", L"H", L"S"};
    int ny = S(60);
    for (int i = 0; i < P_COUNT; ++i) {
        if (i == P_SETTINGS) { ny = H - S(56); SelectObject(dc, Pn(t.border, 1)); MoveToEx(dc, S(10), ny - S(8), nullptr); LineTo(dc, sw - S(10), ny - S(8)); }
        RECT r = {S(6), ny, sw - S(6), ny + S(40)};
        const bool sel = D.page == i;
        if (sel) { FillRR(dc, r, S(6), Mix(t.side, t.text, 8)); FillRR(dc, Rc(r.left, r.top + S(9), r.left + S(3), r.bottom - S(9)), S(1), t.accent); }
        else if (Hovered(r)) FillRR(dc, r, S(6), t.hover);
        DrawIcon(dc, Rc(r.left + S(6), r.top, r.left + S(40), r.bottom), glyphs[i], sel ? t.accent : t.text, fb[i]);
        if (!D.collapsed) Txt(dc, Rc(r.left + S(46), r.top, r.right - S(6), r.bottom), kPageNames[i], sel ? D.fBold : D.fBody, t.text);
        AddHit(r, H_NAV, i);
        ny += S(42);
    }
    // header
    const int cx0 = sw + S(20), cx1 = W - S(20);
    Txt(dc, Rc(cx0, S(10), cx0 + S(360), S(54)), kPageNames[D.page], D.fTitle, t.text);
    // status chip
    {
        const LONG st = g_dbState;
        const wchar_t* label = !g_set.enableHistory ? L"History off" : st == 1 ? L"Recording" : st == 2 ? L"SQLite missing" : st == 3 ? L"DB error" : L"Starting";
        COLORREF c = st == 1 && g_set.enableHistory ? t.good : st == 3 || st == 2 ? t.bad : t.dim;
        int tw = TxtW(dc, label, D.fSmall);
        RECT chip = {cx0 + S(200) + TxtW(dc, kPageNames[D.page], D.fTitle) - S(200), S(20), 0, S(40)};
        chip.left = cx0 + TxtW(dc, kPageNames[D.page], D.fTitle) + S(14);
        chip.right = chip.left + tw + S(26);
        FillRR(dc, chip, S(10), Mix(t.bg, c, 14), CLR_INVALID);
        FillRR(dc, Rc(chip.left + S(8), chip.top + S(6), chip.left + S(16), chip.top + S(14)), S(4), c);
        Txt(dc, Rc(chip.left + S(20), chip.top, chip.right, chip.bottom), label, D.fSmall, t.text);
    }
    int contentTop = S(66);
    const bool showRange = D.page != P_LIVE && D.page != P_SETTINGS;
    int rx = cx1;
    if (showRange) {
        RECT ex = {rx - S(110), S(14), rx, S(46)}; rx = ex.left - S(8);
        Button(dc, ex, L"Export", H_EXPORT, 0, false, LI(LU_DOWNLOAD));
        RECT rf = {rx - S(36), S(14), rx, S(46)}; rx = rf.left - S(8);
        Button(dc, rf, L"", H_REFRESH, 0, false, nullptr);
        DrawIcon(dc, rf, LI(LU_REFRESH), t.text, L"R");
        RECT nx = {rx - S(32), S(14), rx, S(46)}; rx = nx.left - S(4);
        {
            const DayRange nr = DayRangeFor(D.preset, D.shift + 1, D.customFrom, D.customTo);
            const bool can = D.preset != R_ALL && nr.d0 <= hist::LocalDayOfUnix(hist::UnixNow());
            if (can) { Button(dc, nx, L"", H_NEXT); DrawIcon(dc, nx, LI(LU_CHEV_R), t.text, L">"); }
        }
        RECT rg = {rx - S(190), S(14), rx, S(46)}; rx = rg.left - S(4);
        RangeSel rs = CurrentRange();
        wchar_t lab[96], d0[40], d1[40];
        if (D.preset == R_ALL) Cpy(lab, L"All Time");
        else {
            FmtDate(rs.from, d0, 40, 0); FmtDate(rs.to - 1, d1, 40, 0);
            if (rs.to - rs.from <= 86400 + 3600) Cpy(lab, d0); else swprintf(lab, 96, L"%s – %s", d0, d1);
        }
        Button(dc, rg, lab, H_RANGE);
        RECT pv = {rx - S(32), S(14), rx, S(46)};
        if (D.preset != R_ALL) { Button(dc, pv, L"", H_PREV); DrawIcon(dc, pv, LI(LU_CHEV_L), t.text, L"<"); }
        if (D.preset == R_CUSTOM) {
            contentTop += S(44);
            RECT bar = {cx0, S(62), cx1, S(98)};
            Txt(dc, Rc(bar.left, bar.top, bar.left + S(48), bar.bottom), L"From", D.fSmall, t.dim);
            Txt(dc, Rc(bar.left + S(196), bar.top, bar.left + S(226), bar.bottom), L"To", D.fSmall, t.dim);
            PositionDtp(bar);
            ShowWindow(D.dtpFrom, SW_SHOWNA); ShowWindow(D.dtpTo, SW_SHOWNA);
        }
    }
    if (D.preset != R_CUSTOM || !showRange) { if (D.dtpFrom) ShowWindow(D.dtpFrom, SW_HIDE); if (D.dtpTo) ShowWindow(D.dtpTo, SW_HIDE); }
    RECT a = {cx0, contentTop, cx1, H - S(20)};
    if (a.right - a.left < S(300) || a.bottom - a.top < S(200)) return;
    switch (D.page) {
        case P_OVERVIEW: PageOverview(dc, a); break;
        case P_LIVE: PageLive(dc, a); break;
        case P_CPU: PageCpuMem(dc, a, false); break;
        case P_MEM: PageCpuMem(dc, a, true); break;
        case P_NET: PageNet(dc, a); break;
        case P_HISTORY: PageHistory(dc, a); break;
        case P_SETTINGS: PageSettings(dc, a); break;
    }
    // toast
    if (!D.toast.empty() && GetTickCount64() < D.toastUntil) {
        int w = TxtW(dc, D.toast.c_str(), D.fBody) + S(32);
        RECT r = {W - w - S(20), H - S(56), W - S(20), H - S(16)};
        FillRR(dc, r, S(8), t.accent);
        Txt(dc, r, D.toast.c_str(), D.fBody, t.accentText, DT_CENTER);
    }
    // tooltip last, so it is never covered by a later card
    if (D.tipOn && !D.tip.empty()) {
        int w = 0;
        for (auto& l : D.tip) w = std::max(w, TxtW(dc, l.c_str(), D.fSmall));
        w += S(20);
        int h = (int)D.tip.size() * S(18) + S(12);
        int x = D.tipAt.x + S(16), y = D.tipAt.y + S(16);
        if (x + w > W - S(4)) x = D.tipAt.x - w - S(12);
        if (y + h > H - S(4)) y = D.tipAt.y - h - S(12);
        RECT r = {x, y, x + w, y + h};
        FillRR(dc, r, S(6), t.dark ? RGB(60, 60, 60) : RGB(250, 250, 250), t.border);
        for (size_t i = 0; i < D.tip.size(); ++i)
            Txt(dc, Rc(x + S(10), y + S(6) + (int)i * S(18), x + w, y + S(24) + (int)i * S(18)), D.tip[i].c_str(), D.fSmall, i == 0 ? t.dim : t.text);
    }
}

// --------------------------- modal helpers & actions ----------------------------

static void ModalBegin() { g_inModal = true; if (g_dash) SetTimer(g_dash, DT_MODAL, 250, nullptr); }
static void ModalEnd() {
    g_inModal = false;
    if (g_dash) KillTimer(g_dash, DT_MODAL);
    if (g_stopping && g_monitor) DestroyWindow(g_monitor);  // unload requested while modal
}

static UINT_PTR CALLBACK SaveHook(HWND dlg, UINT msg, WPARAM, LPARAM) {
    if (msg == WM_INITDIALOG) SetTimer(dlg, 1, 250, nullptr);
    else if (msg == WM_TIMER) { if (g_stopping) EndDialog(dlg, IDCANCEL); }
    else if (msg == WM_DESTROY) KillTimer(dlg, 1);
    return 0;
}

static bool SaveDialog(const wchar_t* title, const wchar_t* filter, const wchar_t* ext, const wchar_t* name,
                       std::wstring& out) {
    wchar_t path[MAX_PATH] = {};
    lstrcpynW(path, name, MAX_PATH);
    OPENFILENAMEW o = {};
    o.lStructSize = sizeof(o); o.hwndOwner = g_dash; o.lpstrFilter = filter; o.lpstrFile = path;
    o.nMaxFile = MAX_PATH; o.lpstrDefExt = ext; o.lpstrTitle = title;
    o.Flags = OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR | OFN_EXPLORER | OFN_ENABLEHOOK;
    o.lpfnHook = SaveHook;
    ModalBegin();
    const BOOL ok = GetSaveFileNameW(&o);
    ModalEnd();
    if (ok && !g_stopping) { out = path; return true; }
    return false;
}

static void DoExport(int mask, bool backup) {
    using namespace hist;
    if (!g_store || !g_histOn) { Dash_Toast(L"History is not available"); return; }
    std::wstring path;
    const RangeSel rs = CurrentRange();
    if (backup) {
        if (!SaveDialog(L"Backup history database", L"SQLite database (*.sqlite3)\0*.sqlite3\0\0", L"sqlite3",
                        L"resource-history-backup.sqlite3", path)) return;
    } else {
        const wchar_t* nm = mask == 1 ? L"cpu-history.csv" : mask == 2 ? L"memory-history.csv" : mask == 4 ? L"network-history.csv" : L"resource-history.csv";
        if (!SaveDialog(L"Export history (CSV)", L"CSV (*.csv)\0*.csv\0\0", L"csv", nm, path)) return;
    }
    History_Flush(true);  // queue order guarantees the export sees everything recorded so far
    Job j; j.type = J_EXPORT;
    j.ex.path = path; j.ex.backup = backup; j.ex.mask = mask;
    j.ex.from = rs.from; j.ex.to = rs.to; j.ex.table = ChooseTable(rs.from, rs.to);
    if (g_store->Push(std::move(j))) Dash_Toast(backup ? L"Creating backup..." : L"Exporting...");
}

static void ExportMenu(const RECT& anchor, bool settingsPage) {
    HMENU m = CreatePopupMenu();
    AppendMenuW(m, MF_STRING, 1, L"Export CSV - all metrics");
    AppendMenuW(m, MF_STRING, 2, L"Export CSV - CPU");
    AppendMenuW(m, MF_STRING, 3, L"Export CSV - Memory");
    AppendMenuW(m, MF_STRING, 4, L"Export CSV - Network");
    AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(m, MF_STRING, 5, L"Backup SQLite database...");
    POINT p = {anchor.left, anchor.bottom};
    ClientToScreen(g_dash, &p);
    ModalBegin();
    int c = TrackPopupMenu(m, TPM_RETURNCMD | TPM_RIGHTBUTTON, p.x, p.y, 0, g_dash, nullptr);
    ModalEnd();
    DestroyMenu(m);
    (void)settingsPage;
    if (c == 1) DoExport(7, false);
    else if (c == 2) DoExport(1, false);
    else if (c == 3) DoExport(2, false);
    else if (c == 4) DoExport(4, false);
    else if (c == 5) DoExport(0, true);
}

static void SetPreset(int p) {
    g_d->preset = p; g_d->shift = 0; g_d->tablePage = 0; g_d->selRow = -1;
    if (p == R_CUSTOM) {
        const int64_t today = hist::LocalDayOfUnix(hist::UnixNow());
        if (!g_d->customTo) { g_d->customTo = today; g_d->customFrom = today - 6; }
        if (!g_d->dtpFrom) {
            g_d->dtpFrom = CreateWindowExW(0, DATETIMEPICK_CLASSW, L"", WS_CHILD | DTS_SHORTDATEFORMAT, 0, 0, 10, 10, g_dash, (HMENU)101, g_instance, nullptr);
            g_d->dtpTo = CreateWindowExW(0, DATETIMEPICK_CLASSW, L"", WS_CHILD | DTS_SHORTDATEFORMAT, 0, 0, 10, 10, g_dash, (HMENU)102, g_instance, nullptr);
        }
        auto setd = [](HWND h, int64_t day) {
            int y, m, d; hist::CivilFromDays(day, y, m, d);
            SYSTEMTIME st = {}; st.wYear = (WORD)y; st.wMonth = (WORD)m; st.wDay = (WORD)d;
            DateTime_SetSystemtime(h, GDT_VALID, &st);
        };
        setd(g_d->dtpFrom, g_d->customFrom); setd(g_d->dtpTo, g_d->customTo);
    }
    Dash_Requery();
    InvalidateRect(g_dash, nullptr, FALSE);
}

static void SetCustomDays(int64_t f, int64_t t) {  // drill-down target
    g_d->customFrom = f; g_d->customTo = t;
    SetPreset(R_CUSTOM);
}

static void RangeMenu(const RECT& anchor) {
    HMENU m = CreatePopupMenu();
    for (int i = 0; i < R_COUNT; ++i) {
        if (i == R_CUSTOM) AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
        AppendMenuW(m, MF_STRING | (g_d->preset == i ? MF_CHECKED : 0), i + 1, kRangeNames[i]);
    }
    POINT p = {anchor.left, anchor.bottom};
    ClientToScreen(g_dash, &p);
    ModalBegin();
    int c = TrackPopupMenu(m, TPM_RETURNCMD | TPM_RIGHTBUTTON, p.x, p.y, 0, g_dash, nullptr);
    ModalEnd();
    DestroyMenu(m);
    if (c > 0) SetPreset(c - 1);
}

static void Dash_Click(int x, int y) {
    POINT pt = {x, y};
    for (size_t i = g_d->hits.size(); i-- > 0;) {
        const Hit h = g_d->hits[i];
        if (!PtInRect(&h.rc, pt)) continue;
        switch (h.id) {
            case H_NAV:
                g_d->page = h.arg; g_d->selRow = -1; g_d->haveView = false; g_d->tablePage = 0;
                Dash_Requery(); break;
            case H_COLLAPSE: g_d->collapsed = !g_d->collapsed; break;
            case H_RANGE: RangeMenu(h.rc); break;
            case H_PREV: g_d->shift--; g_d->tablePage = 0; Dash_Requery(); break;
            case H_NEXT: g_d->shift++; g_d->tablePage = 0; Dash_Requery(); break;
            case H_REFRESH: Dash_Requery(); break;
            case H_EXPORT: ExportMenu(h.rc, false); break;
            case H_EXPCSV: ExportMenu(h.rc, true); break;
            case H_LIVE: g_d->liveRange = h.arg; break;
            case H_SORT:
                if (g_d->sortCol == h.arg) g_d->sortDesc = !g_d->sortDesc; else { g_d->sortCol = h.arg; g_d->sortDesc = h.arg != 0 ? true : true; }
                g_d->tablePage = 0; Dash_Requery(); break;
            case H_ROW: g_d->selRow = h.arg; break;
            case H_TPREV: if (g_d->tablePage > 0) { g_d->tablePage--; Dash_Requery(); } break;
            case H_TNEXT:
                if ((int64_t)(g_d->tablePage + 1) * g_d->pageSize < g_d->totalRows) { g_d->tablePage++; Dash_Requery(); }
                break;
            case H_OPENDIR: {
                std::wstring d = hist::DbDirectory();
                ShellExecuteW(nullptr, L"open", d.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
                break;
            }
            case H_BACKUP: DoExport(0, true); break;
            case H_OPT: if (g_store && g_histOn) { hist::Job j; j.type = hist::J_OPTIMIZE; History_Flush(true); g_store->Push(std::move(j)); Dash_Toast(L"Optimizing..."); } break;
            case H_CLEAR: {
                ModalBegin();
                int r = MessageBoxW(g_dash, L"Delete ALL recorded history (minute, hour and day data)?\n\nThis cannot be undone.",
                                    L"Clear history", MB_YESNO | MB_ICONWARNING | MB_DEFBUTTON2);
                ModalEnd();
                if (r == IDYES && g_store && g_histOn && !g_stopping) {
                    hist::g_pending.clear(); hist::ResetCur(hist::g_curStart);
                    hist::Job j; j.type = hist::J_CLEAR; g_store->Push(std::move(j));
                }
                break;
            }
            case H_BAR: {  // drill-down: year -> month -> day -> (hours)
                const BarRange& b = g_d->bars[h.arg];
                const int64_t d0 = hist::LocalDayOfUnix(b.from);
                const int64_t d1 = hist::LocalDayOfUnix(b.to - 1);
                SetCustomDays(d0, std::max(d0, d1));
                break;
            }
        }
        InvalidateRect(g_dash, nullptr, FALSE);
        return;
    }
}

static LRESULT CALLBACK DashProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (!g_d) return DefWindowProcW(hwnd, msg, wp, lp);
    switch (msg) {
        case WM_ERASEBKGND: return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            RECT c; GetClientRect(hwnd, &c);
            const int W = c.right, H = c.bottom;
            if (W > 0 && H > 0) {
                if (!g_d->mdc || g_d->mw != W || g_d->mh != H) {
                    if (g_d->mdc) { SelectObject(g_d->mdc, g_d->mold); DeleteObject(g_d->mbmp); DeleteDC(g_d->mdc); }
                    g_d->mdc = CreateCompatibleDC(hdc);
                    g_d->mbmp = CreateCompatibleBitmap(hdc, W, H);
                    g_d->mold = SelectObject(g_d->mdc, g_d->mbmp);
                    g_d->mw = W; g_d->mh = H;
                }
                SetBkMode(g_d->mdc, TRANSPARENT);
                GxBegin(g_d->mdc);
                PaintAll(g_d->mdc, W, H);
                GxEnd();
                BitBlt(hdc, 0, 0, W, H, g_d->mdc, 0, 0, SRCCOPY);
            }
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_SIZE: InvalidateRect(hwnd, nullptr, FALSE); return 0;
        case WM_GETMINMAXINFO: {
            MINMAXINFO* mm = reinterpret_cast<MINMAXINFO*>(lp);
            mm->ptMinTrackSize.x = S(820); mm->ptMinTrackSize.y = S(560);
            return 0;
        }
        case WM_MOUSEMOVE: {
            const POINT p = {(short)LOWORD(lp), (short)HIWORD(lp)};
            if (!g_d->tracking) { TRACKMOUSEEVENT te = {sizeof(te), TME_LEAVE, hwnd, 0}; TrackMouseEvent(&te); g_d->tracking = true; }
            int h = -1;
            for (size_t i = g_d->hits.size(); i-- > 0;) if (PtInRect(&g_d->hits[i].rc, p)) { h = (int)i; break; }
            const bool changed = h != g_d->hoverHit;
            g_d->hoverHit = h; g_d->mouse = p;
            if (changed || g_d->overChart) InvalidateRect(hwnd, nullptr, FALSE);
            return 0;
        }
        case WM_MOUSELEAVE:
            g_d->tracking = false; g_d->mouse = {-1, -1}; g_d->hoverHit = -1;
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;
        case WM_SETCURSOR:
            if (LOWORD(lp) == HTCLIENT && g_d->hoverHit >= 0) { SetCursor(LoadCursorW(nullptr, IDC_HAND)); return TRUE; }
            break;
        case WM_LBUTTONUP: Dash_Click((short)LOWORD(lp), (short)HIWORD(lp)); return 0;
        case WM_MOUSEWHEEL:
            if (g_d->page == P_HISTORY) {
                const int d = GET_WHEEL_DELTA_WPARAM(wp) > 0 ? -1 : 1;
                const int np = g_d->tablePage + d;
                if (np >= 0 && (int64_t)np * g_d->pageSize < g_d->totalRows) { g_d->tablePage = np; Dash_Requery(); InvalidateRect(hwnd, nullptr, FALSE); }
            }
            return 0;
        case WM_NOTIFY: {
            NMHDR* h = reinterpret_cast<NMHDR*>(lp);
            if (h->code == DTN_DATETIMECHANGE) SetTimer(hwnd, DT_DEBOUNCE, 350, nullptr);  // debounce
            return 0;
        }
        case WM_TIMER:
            if (wp == DT_DEBOUNCE) {
                KillTimer(hwnd, DT_DEBOUNCE);
                SYSTEMTIME a, b;
                if (g_d->dtpFrom && DateTime_GetSystemtime(g_d->dtpFrom, &a) == GDT_VALID &&
                    DateTime_GetSystemtime(g_d->dtpTo, &b) == GDT_VALID) {
                    int64_t f = hist::DaysFromCivil(a.wYear, a.wMonth, a.wDay), t = hist::DaysFromCivil(b.wYear, b.wMonth, b.wDay);
                    if (t < f) std::swap(f, t);
                    g_d->customFrom = f; g_d->customTo = t; g_d->shift = 0;
                    Dash_Requery();
                    InvalidateRect(hwnd, nullptr, FALSE);
                }
            } else if (wp == DT_MODAL && g_stopping) {  // unload requested while a modal UI is open
                EndMenu();
                HWND p = GetLastActivePopup(hwnd);
                if (p && p != hwnd) EndDialog(p, IDNO);
            }
            return 0;
        case WM_DPICHANGED: {
            g_d->dpi = HIWORD(wp);
            Dash_MakeFonts();
            RECT* r = reinterpret_cast<RECT*>(lp);
            SetWindowPos(hwnd, nullptr, r->left, r->top, r->right - r->left, r->bottom - r->top, SWP_NOZORDER | SWP_NOACTIVATE);
            return 0;
        }
        case WM_SETTINGCHANGE:
        case WM_THEMECHANGED:
        case WM_DWMCOLORIZATIONCOLORCHANGED:
            Dash_LoadTheme();
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;
        case WM_CLOSE:
            DestroyWindow(hwnd);
            return 0;
        case WM_DESTROY: {
            InterlockedIncrement(&hist::g_latestQuery);  // cancels every query still queued
            KillTimer(hwnd, DT_DEBOUNCE); KillTimer(hwnd, DT_MODAL);
            Dash* d = g_d;
            g_d = nullptr; g_dash = nullptr;
            if (d->mdc) { SelectObject(d->mdc, d->mold); DeleteObject(d->mbmp); DeleteDC(d->mdc); }
            for (auto& k : d->pens) DeleteObject(k.p);
            for (auto& k : d->brushes) DeleteObject(k.b);
            HFONT* fs[9] = {&d->fTitle, &d->fBig, &d->fBody, &d->fSmall, &d->fBold, &d->fIcon, &d->fMono, &d->fMonoB, &d->fMonoS};
            for (HFONT* f : fs) if (*f) DeleteObject(*f);
            delete d;  // all graphics resources are released with the window
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

static void Dash_Destroy() {
    if (g_dash) DestroyWindow(g_dash);
    UnregisterClassW(DASH_CLASS, g_instance);
}

static void Dash_Show(int page) {
    if (g_dash && g_d) {  // single instance: focus the existing window
        if (IsIconic(g_dash)) ShowWindow(g_dash, SW_RESTORE);
        if (page >= 0 && page != g_d->page) { g_d->page = page; g_d->haveView = false; Dash_Requery(); InvalidateRect(g_dash, nullptr, FALSE); }
        SetForegroundWindow(g_dash);
        return;
    }
    INITCOMMONCONTROLSEX ic = {sizeof(ic), ICC_DATE_CLASSES};
    InitCommonControlsEx(&ic);
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = DashProc;
    wc.hInstance = g_instance;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = DASH_CLASS;
    if (!RegisterClassExW(&wc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) return;
    g_d = new (std::nothrow) Dash();
    if (!g_d) return;
    const UINT dpi0 = g_dpi ? g_dpi : 96;
    g_d->dpi = dpi0;
    g_d->page = page >= 0 ? page : P_OVERVIEW;
    g_dash = CreateWindowExW(0, DASH_CLASS, L"Resource Analytics", WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
                             CW_USEDEFAULT, CW_USEDEFAULT, MulDiv(1000, dpi0, 96), MulDiv(680, dpi0, 96),
                             nullptr, nullptr, g_instance, nullptr);
    if (!g_dash) { delete g_d; g_d = nullptr; return; }
    g_d->hwnd = g_dash;
    g_d->dpi = GetDpiForWindow(g_dash);
    Dash_LoadTheme();
    Dash_MakeFonts();
    // the window was created with the taskbar's DPI guess; fit it to its real monitor
    SetWindowPos(g_dash, nullptr, 0, 0, S(1000), S(680), SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    ShowWindow(g_dash, SW_SHOW);
    SetForegroundWindow(g_dash);
    Dash_Requery();
    if (g_store && g_histOn) { hist::Job j; j.type = hist::J_QUERY; j.q.kind = hist::Q_INFO; g_store->Push(std::move(j)); }
}
}  // namespace v4

// ======================================================================
// Popover lifecycle + actions
// ======================================================================
static void ClosePop(bool restoreFocus) {
    if (!g_pop) { g_popKind = P_NONE; return; }
    HWND h = g_pop;
    g_popClosedKind = g_popKind; g_popClosedTick = GetTickCount64();
    g_pop = nullptr; g_popKind = P_NONE; g_drag = -1; g_hotPh = -1; g_note.clear();
    DestroyWindow(h);
    if (restoreFocus && g_prevFg && IsWindow(g_prevFg)) SetForegroundWindow(g_prevFg);
    if (g_bar) BarInvalidate();
}
static int PopWidthFor(int kind) { return S(kind == P_CC ? 380 : kind == P_WIFI || kind == P_BT || kind == P_SOUND || kind == P_NOTIF ? 344 : (kind == P_NET || kind == P_NETCFG) ? 372 : kind == P_PREFS ? 352 : 324); }

static void OpenPop(int kind, RECT anchorScreen) {
    if (g_pop) ClosePop(false);
    HideTip();
    HWND fg = GetForegroundWindow();
    wchar_t cls[48] = {}; if (fg) GetClassNameW(fg, cls, 48);
    g_prevFg = (fg && wcscmp(cls, POP_CLASS) && wcscmp(cls, BAR_CLASS)) ? fg : nullptr;
    g_popFromCC = false; g_popBackTo = 0;
    g_popKind = kind; g_popAnchor = anchorScreen; g_popW = PopWidthFor(kind); g_popH = S(300); g_note.clear();
    if (kind == P_NOTIF) g_calY = 0;
    if (kind == P_CC) { ReadDarkMode(); SampleBluetooth(); SampleBrightness(); SampleWifi(); SampleAudio(true, g_c.media); SamplePower(); SampleDnd(); }
    if (kind == P_WIFI) { SampleWifi(); RefreshWifiList(true); }
    if (kind == P_BT) SampleBluetooth();
    if (kind == P_BT || kind == P_CC) BtQuerySoon();
    if (kind == P_DISK) SampleDrives();
    if (kind == P_NOTIF) { ReadNotifs(); if (GetTickCount64() - g_icsTick > 5ull * 60 * 1000) IcsKick(false); }
    if (kind == P_BATT) { SamplePower(); ReadBatteryClass(); }
    if (kind == P_CC) { g_mediaIdle = GetTickCount64(); MediaStart(); }
    const bool fade = g_c.profile == 2 && !g_c.reduceMotion;
    g_pop = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST | (fade ? WS_EX_LAYERED : 0), POP_CLASS, L"MacDock", WS_POPUP, 0, 0, g_popW, g_popH, nullptr, nullptr, g_inst, nullptr);
    if (!g_pop) { g_popKind = P_NONE; return; }
    g_popDwm = SetAttr(g_pop, 33, 2 /*DWMWCP_ROUND*/);   // Win11: anti-aliased rounded corners + shadow
    if (g_popDwm) { SetAttr(g_pop, 34, (DWORD)g_t.border); SetAttr(g_pop, 20, (DWORD)(g_t.dark ? 1 : 0)); }
    if (fade) SetLayeredWindowAttributes(g_pop, 0, 0, LWA_ALPHA);
    PopRender();
    PopPlace();
    ShowWindow(g_pop, SW_SHOW);
    SetForegroundWindow(g_pop);
    if (fade) SetTimer(g_pop, T_FADE, 16, nullptr);
    BarInvalidate();
}
static void TogglePop(int kind, RECT anchorScreen) {
    if (g_popKind == kind) { ClosePop(true); return; }
    if (g_popClosedKind == kind && g_popClosedTick + 400 >= g_barDownTick && GetTickCount64() - g_popClosedTick < 1500) return;  // the press that deactivated the panel is the same click that would reopen it
    OpenPop(kind, anchorScreen);
}

static void ReloadPrefs() {
    LoadCfg();
    LoadTheme();
    if (g_bar) BarInvalidate();
    PopRender();
}
static void SwitchDesktop(int target) {
    SampleDesktops();
    const int d = target - g_s.deskCur;
    for (int i = 0; i < std::abs(d); ++i) SendKeys({VK_CONTROL, VK_LWIN, (WORD)(d > 0 ? VK_RIGHT : VK_LEFT)});
}

static void GoPage(int kind) {
    if (!g_pop) return;
    if (kind != g_popKind && (g_popKind == P_CC || g_popKind == P_NET)) g_popBackTo = g_popKind;
    if (kind == P_CC || kind == P_NET) g_popBackTo = 0;
    g_popFromCC = g_popBackTo != 0;
    g_popKind = kind; g_popW = PopWidthFor(kind); g_note.clear(); g_hotPh = -1;
    if (kind == P_WIFI) { SampleWifi(); RefreshWifiList(true); }
    if (kind == P_BT) { SampleBluetooth(); BtQuerySoon(); }
    if (kind == P_NOTIF) ReadNotifs();
    if (kind == P_SOUND) { SampleAudio(true, false); RefreshAudioDevices(); }
    if (kind == P_CC) { SampleWifi(); SampleBluetooth(); g_mediaIdle = GetTickCount64(); MediaStart(); }
    PopRender(); PopPlace();
    BarInvalidate();
}
// ======================================================================
// Volume Mixer: a window of its own. Master volume + one slider per application (WASAPI audio sessions), live level meters.
// ======================================================================
// IAudioMeterInformation, declared locally (some toolchain headers only forward-declare it): peak level of an endpoint or session.
struct MdMeter : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetPeakValue(float* peak) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetMeteringChannelCount(UINT* n) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetChannelsPeakValues(UINT32 n, float* peaks) = 0;
    virtual HRESULT STDMETHODCALLTYPE QueryHardwareSupport(DWORD* mask) = 0;
};
static const GUID kIidMeter = {0xC02216F6, 0x8C67, 0x4B5B, {0x9D, 0x00, 0xD0, 0x08, 0xE7, 0x3E, 0x00, 0x64}};
struct MixRow {
    std::wstring key, name, exe;
    std::vector<ISimpleAudioVolume*> vol; std::vector<MdMeter*> met;
    float v = 0, peak = 0; bool mute = false, active = false, system = false;
};
struct MixHit { RECT r; int kind; int row; };   // kind 0 = slider, 1 = mute button, 2 = row card (wheel); row -1 = master
static HWND g_mix;
static std::vector<MixRow> g_mixRows;
static std::vector<MixHit> g_mixHits;
static std::map<std::wstring, HICON> g_mixIcons;   // per exe path, destroyed with the window
static IAudioEndpointVolume* g_mixEv; static MdMeter* g_mixMeter;
static std::wstring g_mixDev;
static float g_mixMaster, g_mixMasterPeak; static bool g_mixMasterMute;
static int g_mixDrag = -1, g_mixHot = -1, g_mixTicks;
static constexpr UINT_PTR T_MIX = 71;
static constexpr int kMixW = 440, kMixMaxRows = 8;

static void MixRelease() {
    for (MixRow& r : g_mixRows) { for (auto* v : r.vol) if (v) v->Release(); for (auto* m : r.met) if (m) m->Release(); }
    g_mixRows.clear();
    if (g_mixEv) { g_mixEv->Release(); g_mixEv = nullptr; }
    if (g_mixMeter) { g_mixMeter->Release(); g_mixMeter = nullptr; }
}
static HICON MixIcon(const std::wstring& exe) {
    if (exe.empty()) return nullptr;
    auto it = g_mixIcons.find(exe);
    if (it != g_mixIcons.end()) return it->second;
    HICON small = nullptr;
    if (ExtractIconExW(exe.c_str(), 0, nullptr, &small, 1) < 1) small = nullptr;
    g_mixIcons[exe] = small;
    return small;
}
static void MixRefresh() {
    MixRelease();
    g_mixHot = -1;
    IMMDeviceEnumerator* en = nullptr;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, __uuidof(IMMDeviceEnumerator), (void**)&en)) || !en) return;
    IMMDevice* dev = nullptr;
    if (SUCCEEDED(en->GetDefaultAudioEndpoint(eRender, eConsole, &dev)) && dev) {
        IPropertyStore* ps = nullptr;
        if (SUCCEEDED(dev->OpenPropertyStore(STGM_READ, &ps)) && ps) {
            PROPVARIANT pv; PropVariantInit(&pv);
            if (SUCCEEDED(ps->GetValue(kPkeyFriendlyName, &pv)) && pv.vt == VT_LPWSTR && pv.pwszVal) g_mixDev = pv.pwszVal;
            PropVariantClear(&pv); ps->Release();
        }
        dev->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr, (void**)&g_mixEv);
        dev->Activate(kIidMeter, CLSCTX_ALL, nullptr, (void**)&g_mixMeter);
        IAudioSessionManager2* mgr = nullptr;
        if (SUCCEEDED(dev->Activate(__uuidof(IAudioSessionManager2), CLSCTX_ALL, nullptr, (void**)&mgr)) && mgr) {
            IAudioSessionEnumerator* se = nullptr;
            if (SUCCEEDED(mgr->GetSessionEnumerator(&se)) && se) {
                int cnt = 0; se->GetCount(&cnt);
                for (int i = 0; i < cnt; ++i) {
                    IAudioSessionControl* ctl = nullptr;
                    if (FAILED(se->GetSession(i, &ctl)) || !ctl) continue;
                    IAudioSessionControl2* c2 = nullptr; ISimpleAudioVolume* sv = nullptr; MdMeter* mt = nullptr;
                    ctl->QueryInterface(__uuidof(IAudioSessionControl2), (void**)&c2);
                    ctl->QueryInterface(__uuidof(ISimpleAudioVolume), (void**)&sv);
                    ctl->QueryInterface(kIidMeter, (void**)&mt);
                    AudioSessionState st = AudioSessionStateInactive; ctl->GetState(&st);
                    bool taken = false;
                    if (c2 && sv && st != AudioSessionStateExpired) {
                        DWORD pid = 0; c2->GetProcessId(&pid);
                        const bool sys = c2->IsSystemSoundsSession() == S_OK;
                        std::wstring exe, key, name;
                        if (sys) { key = L"*system"; name = L"System sounds"; }
                        else {
                            HANDLE ph = pid ? OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid) : nullptr;
                            if (ph) { wchar_t b[MAX_PATH]; DWORD n = MAX_PATH; if (QueryFullProcessImageNameW(ph, 0, b, &n)) exe = b; CloseHandle(ph); }
                            if (!exe.empty()) { key = exe; for (auto& ch : key) ch = (wchar_t)towlower(ch); name = FileDesc(exe.c_str()); }
                            else { key = L"pid" + std::to_wstring(pid); name = L"Application"; }
                        }
                        MixRow* row = nullptr;
                        for (MixRow& r : g_mixRows) if (r.key == key) { row = &r; break; }
                        if (!row) { g_mixRows.push_back(MixRow()); row = &g_mixRows.back(); row->key = key; row->name = name; row->exe = exe; row->system = sys; }
                        row->vol.push_back(sv); row->met.push_back(mt); taken = true;
                        if (st == AudioSessionStateActive) row->active = true;
                    }
                    if (c2) c2->Release();
                    if (!taken) { if (sv) sv->Release(); if (mt) mt->Release(); }
                    ctl->Release();
                }
                se->Release();
            }
            mgr->Release();
        }
        dev->Release();
    }
    en->Release();
    for (MixRow& r : g_mixRows) {
        float mx = 0; bool mu = false;
        for (size_t i = 0; i < r.vol.size(); ++i) { float f = 0; BOOL m = FALSE; if (SUCCEEDED(r.vol[i]->GetMasterVolume(&f))) mx = std::max(mx, f); if (SUCCEEDED(r.vol[i]->GetMute(&m)) && m) mu = true; }
        r.v = mx; r.mute = mu;
    }
    std::sort(g_mixRows.begin(), g_mixRows.end(), [](const MixRow& a, const MixRow& b) { if (a.system != b.system) return !a.system; return _wcsicmp(a.name.c_str(), b.name.c_str()) < 0; });
    if (g_mixEv) { float f = 0; BOOL m = FALSE; if (SUCCEEDED(g_mixEv->GetMasterVolumeLevelScalar(&f))) g_mixMaster = f; if (SUCCEEDED(g_mixEv->GetMute(&m))) g_mixMasterMute = m != FALSE; }
}
static void MixPeaks() {
    for (MixRow& r : g_mixRows) { float mx = 0; for (auto* m : r.met) { float p = 0; if (m && SUCCEEDED(m->GetPeakValue(&p))) mx = std::max(mx, p); } r.peak = mx; }
    float p = 0; g_mixMasterPeak = (g_mixMeter && SUCCEEDED(g_mixMeter->GetPeakValue(&p))) ? p : 0;
}
static int MixShownRows() { return std::min((int)g_mixRows.size(), kMixMaxRows); }
static int MixWantedClientH() {
    const int rows = MixShownRows();
    int h = S(16) + S(92) + S(14) + S(22);
    h += rows ? rows * S(72) : S(64);
    if ((int)g_mixRows.size() > kMixMaxRows) h += S(22);
    return h + S(8);
}
static void MixFit(HWND h) {
    RECT cr; GetClientRect(h, &cr);
    const int want = MixWantedClientH();
    if (cr.bottom == want) return;
    RECT wr = {0, 0, S(kMixW), want};
    AdjustWindowRectEx(&wr, (DWORD)GetWindowLongPtrW(h, GWL_STYLE), FALSE, (DWORD)GetWindowLongPtrW(h, GWL_EXSTYLE));
    SetWindowPos(h, nullptr, 0, 0, wr.right - wr.left, wr.bottom - wr.top, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
}
static void MixSetVolume(int row, float f) {
    f = std::clamp(f, 0.f, 1.f);
    if (row < 0) {
        if (!g_mixEv) return;
        g_mixEv->SetMasterVolumeLevelScalar(f, nullptr);
        if (g_mixMasterMute && f > 0) { g_mixEv->SetMute(FALSE, nullptr); g_mixMasterMute = false; }
        g_mixMaster = f; g_s.vol = f; if (f > 0) g_s.mute = false;
        BarInvalidate();
    } else if (row < (int)g_mixRows.size()) {
        MixRow& r = g_mixRows[row];
        for (auto* v : r.vol) { v->SetMasterVolume(f, nullptr); if (r.mute && f > 0) v->SetMute(FALSE, nullptr); }
        if (r.mute && f > 0) r.mute = false;
        r.v = f;
    }
}
static void MixToggleMute(int row) {
    if (row < 0) {
        if (!g_mixEv) return;
        g_mixMasterMute = !g_mixMasterMute; g_mixEv->SetMute(g_mixMasterMute, nullptr); g_s.mute = g_mixMasterMute; BarInvalidate();
    } else if (row < (int)g_mixRows.size()) {
        MixRow& r = g_mixRows[row]; r.mute = !r.mute;
        for (auto* v : r.vol) v->SetMute(r.mute, nullptr);
    }
}
static void MixPaint(HDC dc, int W, int H) {
    Fill(dc, MkR(0, 0, W, H), g_t.surface);
    g_mixHits.clear();
    const int pad = S(16), cw = W - 2 * pad;
    int y = pad;
    auto control = [&](RECT card, int ctrlTop, int row, float v, float peak, bool muted) {
        // mute button (right), percentage, slider with level meter underneath
        const int bs = S(30);
        RECT mb = MkR(card.right - S(14) - bs, ctrlTop, bs, bs);
        g_mixHits.push_back({mb, 1, row});
        if ((int)g_mixHits.size() - 1 == g_mixHot) RRect(dc, mb, S(8), g_t.cardHi);
        DrawVecIcon(dc, muted ? LU_SPK_X : (v < 0.34f ? LU_SPK_LOW : LU_SPK), mb, muted ? g_t.dim : g_t.text, S(18));
        wchar_t pc[16]; swprintf(pc, 16, L"%d%%", (int)std::lround(v * 100));
        RECT pr = MkR(mb.left - S(8) - S(44), mb.top, S(44), bs);
        DT(dc, g_fmono, g_t.dim, pc, pr, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
        RECT tr = {card.left + S(14), mb.top + bs / 2 - S(3), pr.left - S(10), mb.top + bs / 2 + S(3)};
        const int tw = tr.right - tr.left;
        g_mixHits.push_back({RECT{tr.left - S(8), tr.top - S(12), tr.right + S(8), tr.bottom + S(12)}, 0, row});
        RRect(dc, tr, S(3), g_t.cardHi);
        const int fw = std::max(S(6), (int)(tw * std::clamp(v, 0.f, 1.f)));
        RECT fr = {tr.left, tr.top, tr.left + fw, tr.bottom};
        RRect(dc, fr, S(3), muted ? g_t.dim : g_t.accent);
        if (peak > 0.01f && !muted) {   // live level: a thin line under the track, scaled by the slider position
            const int pw = std::max(S(2), (int)(tw * std::clamp(v, 0.f, 1.f) * std::clamp(peak, 0.f, 1.f)));
            RRect(dc, MkR(tr.left, tr.bottom + S(5), pw, S(2)), S(1), g_t.good);
        }
        const int cx = std::min(tr.right, tr.left + fw), cy = (tr.top + tr.bottom) / 2;
        Circle(dc, cx, cy, S(9), g_t.border); Circle(dc, cx, cy, S(8), RGB(255, 255, 255));
    };
    {   // master
        RECT card = MkR(pad, y, cw, S(92));
        RRect(dc, card, S(tok::kRadiusCard), g_t.card);
        g_mixHits.push_back({card, 2, -1});
        RECT t0 = {card.left + S(14), card.top + S(8), card.right - S(14), card.top + S(26)};
        DT(dc, g_fs, g_t.dim, L"Output", t0, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
        RECT t1 = {card.left + S(14), card.top + S(24), card.right - S(14), card.top + S(44)};
        DT(dc, g_fb, g_t.text, g_mixDev.empty() ? L"Default output device" : g_mixDev.c_str(), t1, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
        control(card, card.top + S(48), -1, g_mixMaster, g_mixMasterPeak, g_mixMasterMute);
        y += S(92) + S(14);
    }
    {
        wchar_t lb[48]; swprintf(lb, 48, L"Applications  -  %d", (int)g_mixRows.size());
        RECT lr = {pad + S(4), y, W - pad, y + S(20)};
        DT(dc, g_fs, g_t.dim, lb, lr, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
        y += S(22);
    }
    if (g_mixRows.empty()) {
        RECT er = {pad, y, W - pad, y + S(56)};
        DT(dc, g_f, g_t.dim, L"No application is using audio right now.", er, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        return;
    }
    const int rows = MixShownRows();
    for (int i = 0; i < rows; ++i) {
        const MixRow& r = g_mixRows[i];
        RECT card = MkR(pad, y, cw, S(64));
        RRect(dc, card, S(tok::kRadiusCard), g_t.card);
        g_mixHits.push_back({card, 2, i});
        const int is = S(26);
        RECT ir = MkR(card.left + S(14), card.top + S(6), is, is);
        HICON ic = MixIcon(r.exe);
        if (ic) DrawIconEx(dc, ir.left + (is - S(16)) / 2, ir.top + (is - S(16)) / 2, ic, S(16), S(16), 0, nullptr, DI_NORMAL);
        else {
            Circle(dc, (ir.left + ir.right) / 2, (ir.top + ir.bottom) / 2, is / 2, r.system ? g_t.dim : g_t.accent);
            wchar_t ini[2] = {r.name.empty() ? L'?' : (wchar_t)towupper(r.name[0]), 0};
            DT(dc, g_fb, g_t.accentText, ini, ir, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        }
        RECT nr = {ir.right + S(10), card.top + S(6), card.right - S(110), card.top + S(26)};
        DT(dc, g_fb, g_t.text, r.name.c_str(), nr, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
        RECT sr = {card.right - S(110), card.top + S(6), card.right - S(14), card.top + S(26)};
        DT(dc, g_fs, r.peak > 0.02f && !r.mute ? g_t.good : g_t.dim, r.mute ? L"Muted" : r.active ? (r.peak > 0.02f ? L"Playing" : L"Active") : L"Idle", sr, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
        control(card, card.top + S(28), i, r.v, r.peak, r.mute);
        y += S(72);
    }
    if ((int)g_mixRows.size() > rows) {
        wchar_t mr[64]; swprintf(mr, 64, L"+ %d more - close an app or lower its volume in Windows settings", (int)g_mixRows.size() - rows);
        RECT lr = {pad + S(4), y - S(4), W - pad, y + S(18)};
        DT(dc, g_fs, g_t.dim, mr, lr, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    }
}
static int MixHitAt(int x, int y, int kindMin) {   // topmost hit of at least this kind (sliders/buttons before cards)
    for (int i = (int)g_mixHits.size() - 1; i >= 0; --i) if (g_mixHits[i].kind >= kindMin && g_mixHits[i].kind < kindMin + 1 && x >= g_mixHits[i].r.left && x < g_mixHits[i].r.right && y >= g_mixHits[i].r.top && y < g_mixHits[i].r.bottom) return i;
    return -1;
}
static void MixSliderFromX(int hit, int x) {
    if (hit < 0 || hit >= (int)g_mixHits.size()) return;
    const MixHit& h = g_mixHits[hit];
    const int l = h.r.left + S(8), r = h.r.right - S(8);
    MixSetVolume(h.row, (float)(x - l) / (float)std::max(1, r - l));
}
static LRESULT CALLBACK MixProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
    case WM_CREATE: SetTimer(h, T_MIX, 60, nullptr); return 0;
    case WM_TIMER:
        if (w == T_MIX) {
            if (IsIconic(h)) return 0;
            if (g_mixDrag < 0 && ++g_mixTicks >= 16) { g_mixTicks = 0; MixRefresh(); MixFit(h); }
            MixPeaks();
            InvalidateRect(h, nullptr, FALSE);
        }
        return 0;
    case WM_PAINT: {
        PAINTSTRUCT ps; HDC sdc = BeginPaint(h, &ps);
        RECT r; GetClientRect(h, &r);
        HDC dc = CreateCompatibleDC(sdc);
        HBITMAP bm = CreateCompatibleBitmap(sdc, r.right, r.bottom);
        HGDIOBJ ob = SelectObject(dc, bm);
        GxBegin(dc);
        MixPaint(dc, r.right, r.bottom);
        GxEnd();
        BitBlt(sdc, 0, 0, r.right, r.bottom, dc, 0, 0, SRCCOPY);
        SelectObject(dc, ob); DeleteObject(bm); DeleteDC(dc);
        EndPaint(h, &ps);
        return 0;
    }
    case WM_ERASEBKGND: return 1;
    case WM_LBUTTONDOWN: {
        const int x = (short)LOWORD(l), y = (short)HIWORD(l);
        const int btn = MixHitAt(x, y, 1);
        if (btn >= 0) { MixToggleMute(g_mixHits[btn].row); InvalidateRect(h, nullptr, FALSE); return 0; }
        const int sl = MixHitAt(x, y, 0);
        if (sl >= 0) { g_mixDrag = sl; SetCapture(h); MixSliderFromX(sl, x); InvalidateRect(h, nullptr, FALSE); }
        return 0;
    }
    case WM_MOUSEMOVE: {
        const int x = (short)LOWORD(l), y = (short)HIWORD(l);
        if (g_mixDrag >= 0) { MixSliderFromX(g_mixDrag, x); InvalidateRect(h, nullptr, FALSE); return 0; }
        const int hot = MixHitAt(x, y, 1);
        if (hot != g_mixHot) { g_mixHot = hot; InvalidateRect(h, nullptr, FALSE); }
        return 0;
    }
    case WM_LBUTTONUP: if (g_mixDrag >= 0) { g_mixDrag = -1; ReleaseCapture(); } return 0;
    case WM_CAPTURECHANGED: g_mixDrag = -1; return 0;
    case WM_MOUSEWHEEL: {
        POINT pt = {(short)LOWORD(l), (short)HIWORD(l)}; ScreenToClient(h, &pt);
        const int steps = GET_WHEEL_DELTA_WPARAM(w) / WHEEL_DELTA;
        const int c = MixHitAt(pt.x, pt.y, 2);
        if (steps && c >= 0) {
            const int row = g_mixHits[c].row;
            const float cur = row < 0 ? g_mixMaster : row < (int)g_mixRows.size() ? g_mixRows[row].v : 0.f;
            MixSetVolume(row, cur + steps * 0.03f);
            InvalidateRect(h, nullptr, FALSE);
        }
        return 0;
    }
    case WM_KEYDOWN: if (w == VK_ESCAPE) { DestroyWindow(h); return 0; } break;
    case WM_CLOSE: DestroyWindow(h); return 0;
    case WM_DESTROY:
        KillTimer(h, T_MIX);
        g_mix = nullptr; g_mixDrag = -1;
        MixRelease();
        for (auto& kv : g_mixIcons) if (kv.second) DestroyIcon(kv.second);
        g_mixIcons.clear();
        return 0;
    }
    return DefWindowProcW(h, m, w, l);
}
static void MixerClose() { if (g_mix) DestroyWindow(g_mix); }
static void MixerShow() {
    if (g_mix) { if (IsIconic(g_mix)) ShowWindow(g_mix, SW_RESTORE); SetForegroundWindow(g_mix); return; }
    static bool reg = false;
    if (!reg) {
        WNDCLASSW wc = {}; wc.lpfnWndProc = MixProc; wc.hInstance = g_inst; wc.hCursor = LoadCursorW(nullptr, IDC_ARROW); wc.lpszClassName = MIX_CLASS;
        RegisterClassW(&wc); reg = true;
    }
    MixRefresh(); MixPeaks();
    const DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    RECT wr = {0, 0, S(kMixW), MixWantedClientH()};
    AdjustWindowRectEx(&wr, style, FALSE, 0);
    const int ww = wr.right - wr.left, wh = wr.bottom - wr.top;
    MONITORINFO mi = {sizeof(mi)}; GetMonitorInfoW(MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY), &mi);
    g_mix = CreateWindowExW(0, MIX_CLASS, L"Volume Mixer", style, mi.rcWork.right - ww - S(12), mi.rcWork.top + S(12), ww, wh, nullptr, nullptr, g_inst, nullptr);
    if (!g_mix) return;
    HMODULE dm = LoadLibraryExW(L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (dm) {
        typedef HRESULT(WINAPI * SetAttr)(HWND, DWORD, LPCVOID, DWORD);
        auto f = reinterpret_cast<SetAttr>(GetProcAddress(dm, "DwmSetWindowAttribute"));
        if (f) { BOOL d = g_t.dark; f(g_mix, 20, &d, sizeof(d)); COLORREF cap = g_t.surface; f(g_mix, 35, &cap, sizeof(cap)); }
        FreeLibrary(dm);
    }
    ShowWindow(g_mix, SW_SHOWNORMAL);
    SetForegroundWindow(g_mix);
}

static void PopAction(int id, int v) {
    switch (id) {
    case A_NET_RESET: g_s.sessRx = g_s.sessTx = 0; g_s.peakDown = g_s.peakUp = 0; break;
    case A_NET_HW: PrefSet(L"hwOnly", g_c.hwOnly ? 0 : 1); ReloadPrefs(); break;
    case A_NET_AUTO: Wh_SetStringValue(L"netAdapterName", L""); ReloadPrefs(); break;
    case A_NET_ADAPTER: if (v >= 0 && v < (int)g_s.adapters.size()) { Wh_SetStringValue(L"netAdapterName", g_s.adapters[v].name.c_str()); ReloadPrefs(); } break;
    case A_NET_FORMAT: PrefSet(L"netFormat", v); ReloadPrefs(); break;
    case A_NETSET: ClosePop(false); OpenUri(L"ms-settings:network"); return;
    case A_NETCFG_PAGE: GoPage(P_NETCFG); return;
    case A_ICONMODE: PrefSet(L"iconMode", v); ReloadPrefs(); return;
    case A_ICONRELOAD: ie::ClearAll(); break;
    case A_ICONDIR: { const std::wstring d = ie::AppDataDir(L"icons"); if (!d.empty()) ShellExecuteW(nullptr, L"open", d.c_str(), nullptr, nullptr, SW_SHOWNORMAL); return; }
    case A_DARK: ReadDarkMode(); SetDarkMode(g_darkMode != 1); break;
    case A_OPENPOP: GoPage(v); return;
    case A_WIFI:
        {
            const bool turnOn = !g_s.wifiRadio;
            if (WifiSetRadio(turnOn)) {
                g_s.wifiRadio = turnOn;   // the switch moves at once; the real state is confirmed by the follow-up refresh
                if (!turnOn) { g_s.wifiOn = false; g_s.ssid[0] = 0; g_wnets.clear(); }
                g_note.clear();
                WifiRefreshLater(turnOn ? 900 : 500, 2);
            } else { ClosePop(false); OpenUri(L"ms-settings:network-wifi"); return; }
        }
        break;
    case A_DASH: ClosePop(false); v4::Dash_Show(v); return;
    case A_WIFI_PAGE: GoPage(P_WIFI); return;
    case A_BT:
        if (g_btBusy) break;
        if (g_s.btRadio == 0 || g_s.btRadio == 1) {
            const bool turnOn = g_s.btRadio == 0;
            BtRadioJob(turnOn ? L"on" : L"off");
            g_s.btRadio = turnOn ? 1 : 0;   // optimistic: the switch moves at once, the helper confirms (or corrects) it
            g_btQueryTick = GetTickCount64(); g_note.clear();
        }
        else if (g_s.btRadio == -2) { ClosePop(false); OpenUri(L"ms-settings:bluetooth"); return; }
        else BtRadioJob(L"query");
        break;
    case A_BT_PAGE: GoPage(P_BT); return;
    case A_BACK: GoPage(g_popBackTo ? g_popBackTo : P_CC); return;
    case A_SOUNDPAGE: GoPage(P_SOUND); return;
    case A_ADEV:
        if (v >= 0 && v < (int)g_adev.size() && !g_adev[v].def) {
            const std::wstring id = g_adev[v].id;
            if (SetDefaultAudio(id)) { ReleaseAudio(); g_audRetry = 0; SampleAudio(true, false); g_note.clear(); }
            else g_note = L"Could not switch the output device.";
            RefreshAudioDevices();
        }
        break;
    case A_PMODE: SetPowerOverlay(v); SamplePower(); break;
    case A_CLIP: ClosePop(false); SendKeys({VK_LWIN, 'V'}); return;
    case A_WIFI_SCAN: RefreshWifiList(true); break;
    case A_WIFISET: ClosePop(false); OpenUri(L"ms-settings:network-wifi"); return;
    case A_BTSET: ClosePop(false); OpenUri(L"ms-settings:bluetooth"); return;
    case A_BTDEV:   // Windows behaviour: not connected -> connect right away; connected -> expand (Disconnect / info)
        if (v >= 0 && v < (int)g_s.btAll.size()) {
            if (!g_s.btAll[v].connected) BtConnect(g_s.btAll[v].addr, true); else g_btSel = (g_btSel == v) ? -1 : v;
        }
        break;
    case A_BTDISC: if (v >= 0 && v < (int)g_s.btAll.size()) { BtConnect(g_s.btAll[v].addr, false); g_btSel = -1; } break;
    case A_WNET: g_wSel = (g_wSel == v) ? -1 : v; break;
    case A_WPROPS: ShowWifiProps(); return;
    case A_WCONN:
        if (v >= 0 && v < (int)g_wnets.size()) {
            const WNet n = g_wnets[v];
            if (n.connected) { WifiDisconnect(); g_note.clear(); g_s.wifiOn = false; g_s.ssid[0] = 0; for (WNet& x : g_wnets) x.connected = false; }
            else if (n.profile && WifiConnect(n.ssid)) g_note = L"Connecting to " + n.ssid + L"...";
            else { ClosePop(false); OpenUri(L"ms-settings:network-wifi"); return; }
            g_wSel = -1; WifiRefreshLater(700, 3);
        }
        break;
    case A_DND: SetDnd(!g_s.dnd); break;
    case A_NIGHT: { const int nl = NightLightState(); if (nl < 0 || !NightLightSet(nl == 0)) { ClosePop(false); OpenUri(L"ms-settings:nightlight"); return; } break; }
    case A_MUTE: if (g_vol) { g_vol->SetMute(!g_s.mute, nullptr); g_s.mute = !g_s.mute; } break;
    case A_PREV: if (g_mediaIn) MediaSend("PV"); else SendKeys({VK_MEDIA_PREV_TRACK}); break;
    case A_PLAY: if (g_mediaIn) MediaSend("PP"); else SendKeys({VK_MEDIA_PLAY_PAUSE}); break;
    case A_NEXT: if (g_mediaIn) MediaSend("NX"); else SendKeys({VK_MEDIA_NEXT_TRACK}); break;
    case A_MSESS: MediaSend("SS"); break;
    case A_LOCK: ClosePop(false); LockWorkStation(); return;
    case A_SLEEP: ClosePop(false); if (Confirm(g_bar, L"Put the computer to sleep")) DoSleep(); return;
    case A_LOGOUT: ClosePop(false); if (Confirm(g_bar, L"Sign out of Windows")) ExitWindowsEx(EWX_LOGOFF, 0); return;
    case A_RESTART: ClosePop(false); if (Confirm(g_bar, L"Restart the computer") && EnableShutdownPriv()) ExitWindowsEx(EWX_REBOOT, SHTDN_REASON_FLAG_PLANNED); return;
    case A_SHUT: ClosePop(false); if (Confirm(g_bar, L"Shut down the computer") && EnableShutdownPriv()) ExitWindowsEx(EWX_SHUTDOWN, SHTDN_REASON_FLAG_PLANNED); return;
    case A_SHOT: ClosePop(false); Sleep(150); SendKeys({VK_LWIN, VK_SHIFT, 'S'}); return;
    case A_TASKMGR: ClosePop(false); ShellExecuteW(nullptr, L"open", L"taskmgr.exe", nullptr, nullptr, SW_SHOWNORMAL); return;
    case A_SETTINGS: ClosePop(false); OpenUri(L"ms-settings:"); return;
    case A_DESKTOPS: ClosePop(false); SendKeys({VK_LWIN, VK_TAB}); return;
    case A_PREFS: { RECT a = g_popAnchor; OpenPop(P_PREFS, a); return; }
    case A_POWERSET: ClosePop(false); OpenUri(L"ms-settings:powersleep"); return;
    case A_SOUNDSET: ClosePop(false); OpenUri(L"ms-settings:sound"); return;
    case A_MIXER: ClosePop(false); MixerShow(); return;
    case A_NOTIFWIN: ClosePop(false); SendKeys({VK_LWIN, 'N'}); return;
    case A_CAL_PREV: if (--g_calM < 1) { g_calM = 12; --g_calY; } break;
    case A_CAL_NEXT: if (++g_calM > 12) { g_calM = 1; ++g_calY; } break;
    case A_CAL_TODAY: g_calY = 0; break;
    case A_CALSET: g_calSet = !g_calSet; break;
    case A_PREFTAB: g_prefTab = v; break;
    case A_PREFB: { const wchar_t* k = v == 0 ? L"island" : v == 1 ? L"reduceMotion" : L"chgWarn"; const int def = v == 1 ? 0 : 1; PrefSet(k, PrefGet(k, def) ? 0 : 1); ReloadPrefs(); return; }
    case A_CALOPT: { const wchar_t* k = v == 0 ? L"calMon" : v == 1 ? L"calWk" : L"calSec"; const int def = v == 0 ? 1 : v == 1 ? 0 : 1; PrefSet(k, PrefGet(k, def) ? 0 : 1); break; }
    case A_NCLEAR: DismissAllNotifs(); break;
    case A_CALDAY: g_selDate = (g_selDate == v) ? 0 : v; break;
    case A_ICSREFRESH: IcsKick(true); break;
    case A_CALSRC: if (v >= 0 && v < (int)g_srcs.size()) { PrefSet((L"calOn" + std::to_wstring(v)).c_str(), g_srcs[v].enabled ? 0 : 1); IcsKick(false); } break;
    case A_NDISMISS: { const int i = NotifFind(v); if (i >= 0) DismissNotif((size_t)i); break; }
    case A_NOPEN: {
        const int i = NotifFind(v);
        if (i >= 0) { const NotifItem n = g_notifs[i]; DismissNotif((size_t)i); ClosePop(false); OpenNotifTarget(n); }
        return;
    }
    case A_NACT: {
        const int i = NotifFind(v / 4), ai = v % 4;
        if (i >= 0 && ai < (int)g_notifs[i].acts.size()) {
            const NotifAct a = g_notifs[i].acts[ai];
            ClosePop(false);
            AllowSetForegroundWindow(ASFW_ANY);
            OpenLink(a.target);
        }
        return;
    }
    case A_TOG: {
        const TogDef& t = kTogs[v];
        if (t.kind == 0) { PrefSet(t.key, *CfgBool(t.key) ? 0 : 1); }
        else { PrefSet(!wcscmp(t.key, L"net") ? L"netw" : t.key, WidgetListed(t.key) ? 0 : 1); ReloadPrefs(); return; }
        ApplyConfig();
        return;
    }
    case A_PROFILE: PrefSet(L"profile", v); ApplyConfig(); return;
    case A_PREFV: PrefSet(L"chgW", v); break;
    case A_PREFR: PrefSet(L"refresh", v); ReloadPrefs(); return;
    case A_PREFT: PrefSet(L"theme", v); ReloadPrefs(); return;
    case A_RESETPREFS: PrefClearAll(); Wh_SetStringValue(L"netAdapterName", L""); ApplyConfig(); return;
    default: break;
    }
    BarInvalidate();
    PopRender();
}
static void WheelVolume(int steps) {
    if (!g_vol) return;
    float v = 0; if (FAILED(g_vol->GetMasterVolumeLevelScalar(&v))) return;
    v = std::clamp(v + steps * 0.02f, 0.f, 1.f);
    g_vol->SetMasterVolumeLevelScalar(v, nullptr);
    if (steps > 0 && g_s.mute) { g_vol->SetMute(FALSE, nullptr); g_s.mute = false; }
    g_s.vol = v;
}
static void WheelBright(int steps) {
    SampleBrightness();
    if (g_s.bright < 0) return;
    SetBrightness(std::clamp(g_s.bright + steps * 5, 5, 100));
}
static void SliderSet(int hit, int x) {
    if (hit < 0 || hit >= (int)g_ph.size()) return;
    const PHit& h = g_ph[hit];
    const double f = std::clamp(double(x - h.r.left) / std::max<LONG>(1, h.r.right - h.r.left), 0.0, 1.0);
    if (h.id == A_VOL && g_vol) {
        const bool unmute = g_s.mute && f > 0;
        if (!unmute && std::fabs(f - g_s.vol) < 0.004) return;   // nothing changed: no COM call, no repaint
        g_vol->SetMasterVolumeLevelScalar((float)f, nullptr);
        if (unmute) { g_vol->SetMute(FALSE, nullptr); g_s.mute = false; }
        g_s.vol = (float)f;
    } else if (h.id == A_BRIGHT) {
        const int b = std::max(5, (int)(f * 100 + 0.5));
        if (b == g_s.bright) return;
        SetBrightness(b);
    }
    PopRenderThrottled();
}
static int PopHit(int x, int y) {
    for (int i = (int)g_ph.size() - 1; i >= 0; --i) if (InR(g_ph[i].r, x, y)) return i;
    return -1;
}
static int g_pressPh = -1;
static LRESULT CALLBACK PopProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
    case WM_PAINT: { PAINTSTRUCT ps; BeginPaint(h, &ps); EndPaint(h, &ps); PopRender(); return 0; }
    case WM_ERASEBKGND: return 1;
    case WM_MOUSEMOVE: {
        const int x = (short)LOWORD(l), y = (short)HIWORD(l);
        if (g_drag >= 0) { SliderSet(g_drag, x); return 0; }
        const int hit = PopHit(x, y);
        if (hit != g_hotPh) { g_hotPh = hit; PopRender(); }
        TRACKMOUSEEVENT t = {sizeof(t), TME_LEAVE, h, 0}; TrackMouseEvent(&t);
        return 0;
    }
    case WM_MOUSELEAVE: if (g_hotPh != -1 && g_drag < 0) { g_hotPh = -1; PopRender(); } return 0;
    case WM_MOUSEWHEEL: {   // scroll over the Sound / Display card to change volume / brightness
        POINT pt = {(short)LOWORD(l), (short)HIWORD(l)}; ScreenToClient(h, &pt);
        const int steps = GET_WHEEL_DELTA_WPARAM(w) / WHEEL_DELTA;
        if (!steps) return 0;
        int which = 0;   // 1 = brightness, 2 = volume: first matching region under the cursor (header buttons sit on top of the card region)
        for (int i = (int)g_ph.size() - 1; i >= 0 && !which; --i) if (InR(g_ph[i].r, pt.x, pt.y)) {
            const int id = g_ph[i].id, tag = g_ph[i].v;
            if (id == A_VOL || (id == A_NONE && tag == 2)) which = 2; else if (id == A_BRIGHT || (id == A_NONE && tag == 1)) which = 1;
        }
        if (which == 2) WheelVolume(steps); else if (which == 1) WheelBright(steps); else return 0;
        PopRenderThrottled();
        return 0;
    }
    case WM_LBUTTONDOWN: {
        const int hit = PopHit((short)LOWORD(l), (short)HIWORD(l));
        g_pressPh = hit;
        if (hit >= 0 && (g_ph[hit].id == A_VOL || g_ph[hit].id == A_BRIGHT)) { g_drag = hit; SetCapture(h); SliderSet(hit, (short)LOWORD(l)); }
        return 0;
    }
    case WM_LBUTTONUP: {
        const int hit = PopHit((short)LOWORD(l), (short)HIWORD(l));
        if (g_drag >= 0) { g_drag = -1; ReleaseCapture(); g_pressPh = -1; return 0; }
        if (hit >= 0 && hit == g_pressPh) { const PHit ph = g_ph[hit]; PopAction(ph.id, ph.v); }
        g_pressPh = -1;
        return 0;
    }
    case WM_KEYDOWN: if (w == VK_ESCAPE) { ClosePop(true); return 0; } break;
    case WM_ACTIVATE: if (LOWORD(w) == WA_INACTIVE && h == g_pop && IsWindowEnabled(h) && g_drag < 0) ClosePop(false); return 0;
    case WM_TIMER:
        if (w == T_SLIDER) { KillTimer(h, T_SLIDER); g_popLastRender = GetTickCount64(); PopRender(); return 0; }
        if (w == T_WIFI) {
            KillTimer(h, T_WIFI);
            SampleWifi(); RefreshWifiList(g_s.wifiRadio && g_wifiSettle == 2);
            if (g_s.wifiOn && g_note.compare(0, 10, L"Connecting") == 0) g_note.clear();
            if (g_popKind == P_WIFI || g_popKind == P_CC) PopRender();
            if (g_bar) BarInvalidate();
            if (--g_wifiSettle > 0) SetTimer(h, T_WIFI, 1500, nullptr);
            return 0;
        }
        if (w == T_FADE) {
            BYTE a = 0; DWORD fl = 0;
            COLORREF k; GetLayeredWindowAttributes(h, &k, &a, &fl);
            const int na = std::min(255, (int)a + 50);
            SetLayeredWindowAttributes(h, 0, (BYTE)na, LWA_ALPHA);
            if (na >= 255) KillTimer(h, T_FADE);
        }
        return 0;
    case WM_MOUSEACTIVATE: return MA_ACTIVATE;
    default: break;
    }
    return DefWindowProcW(h, m, w, l);
}

// ======================================================================
// Bar interaction
// ======================================================================
static RECT ItemScreenRect(const Item& it) {
    POINT tl = {it.r.left, it.r.top}, br = {it.r.right, it.r.bottom};
    ClientToScreen(g_bar, &tl); ClientToScreen(g_bar, &br);
    return {tl.x, tl.y, br.x, br.y};
}
static int RunMenu(HMENU m, POINT pt) {
    HWND prev = GetForegroundWindow();
    SetForegroundWindow(g_bar);
    const int cmd = TrackPopupMenu(m, TPM_RETURNCMD | TPM_NONOTIFY | TPM_LEFTALIGN | TPM_TOPALIGN, pt.x, pt.y, 0, g_bar, nullptr);
    PostMessageW(g_bar, WM_NULL, 0, 0);
    DestroyMenu(m);
    if (prev && IsWindow(prev) && prev != g_bar) SetForegroundWindow(prev);
    return cmd;
}
static void MainMenu(RECT a) {
    HMENU m = CreatePopupMenu();
    AppendMenuW(m, MF_STRING, 1, L"About This PC");
    AppendMenuW(m, MF_STRING, 2, L"MacDock Preferences...");
    AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(m, MF_STRING, 12, L"Usage History & Analytics...");
    AppendMenuW(m, MF_STRING, 3, L"System Settings");
    AppendMenuW(m, MF_STRING, 4, L"Task Manager");
    AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(m, MF_STRING, 5, L"Lock Screen");
    AppendMenuW(m, MF_STRING, 6, L"Sleep...");
    AppendMenuW(m, MF_STRING, 7, L"Restart...");
    AppendMenuW(m, MF_STRING, 8, L"Shut Down...");
    AppendMenuW(m, MF_STRING, 9, L"Sign Out...");
    AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(m, MF_STRING, 10, L"Restore Windows taskbar now");
    AppendMenuW(m, MF_STRING, 11, L"Turn MacDock off (until re-enabled)");
    POINT pt = {a.left, a.bottom};
    switch (RunMenu(m, pt)) {
    case 1: ShowAbout(); break;
    case 2: OpenPop(P_PREFS, a); break;
    case 12: v4::Dash_Show(-1); break;
    case 3: OpenUri(L"ms-settings:"); break;
    case 4: ShellExecuteW(nullptr, L"open", L"taskmgr.exe", nullptr, nullptr, SW_SHOWNORMAL); break;
    case 5: LockWorkStation(); break;
    case 6: if (Confirm(g_bar, L"Put the computer to sleep")) DoSleep(); break;
    case 7: if (Confirm(g_bar, L"Restart the computer") && EnableShutdownPriv()) ExitWindowsEx(EWX_REBOOT, SHTDN_REASON_FLAG_PLANNED); break;
    case 8: if (Confirm(g_bar, L"Shut down the computer") && EnableShutdownPriv()) ExitWindowsEx(EWX_SHUTDOWN, SHTDN_REASON_FLAG_PLANNED); break;
    case 9: if (Confirm(g_bar, L"Sign out of Windows")) ExitWindowsEx(EWX_LOGOFF, 0); break;
    case 10: RestoreTaskbar(); break;
    case 11: g_userOff = true; PostMessageW(g_ctl, WM_MD_RELOAD, 0, 0); break;
    default: break;
    }
}
static void AppMenu(RECT a) {
    HMENU m = CreatePopupMenu();
    const bool has = g_fgWnd && IsWindow(g_fgWnd);
    UINT en = has ? MF_STRING : MF_STRING | MF_GRAYED;
    AppendMenuW(m, en, 1, L"Minimize");
    AppendMenuW(m, en, 2, has && IsZoomed(g_fgWnd) ? L"Restore" : L"Maximize");
    AppendMenuW(m, en, 3, L"Close window");
    AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(m, MF_STRING, 4, L"Show desktop");
    AppendMenuW(m, MF_STRING, 5, L"Task view");
    POINT pt = {a.left, a.bottom};
    const int c = RunMenu(m, pt);
    if (has) {
        if (c == 1) PostMessageW(g_fgWnd, WM_SYSCOMMAND, SC_MINIMIZE, 0);
        else if (c == 2) PostMessageW(g_fgWnd, WM_SYSCOMMAND, IsZoomed(g_fgWnd) ? SC_RESTORE : SC_MAXIMIZE, 0);
        else if (c == 3) PostMessageW(g_fgWnd, WM_SYSCOMMAND, SC_CLOSE, 0);
    }
    if (c == 4) SendKeys({VK_LWIN, 'D'});
    if (c == 5) SendKeys({VK_LWIN, VK_TAB});
}
static bool NativeFallback(const std::wstring& n, int pop) {
    if (pop == P_NOTIF && !g_c.notif) { SendKeys({VK_LWIN, 'N'}); return true; }
    if ((pop == P_CC || pop == P_WIFI || pop == P_BT) && !g_c.cc) {
        if (n == L"wifi") OpenUri(L"ms-settings:network-wifi");
        else if (n == L"bluetooth") OpenUri(L"ms-settings:bluetooth");
        else if (n == L"sound") OpenUri(L"ms-settings:sound");
        else SendKeys({VK_LWIN, 'A'});
        return true;
    }
    return false;
}
static void ItemClick(int idx) {
    if (idx < 0 || idx >= (int)g_items.size()) return;
    const Item it = g_items[idx];
    const RECT a = ItemScreenRect(it);
    HideTip();
    switch (it.kind) {
    case IT_MENU: ClosePop(false); MainMenu(a); break;
    case IT_LAUNCH: ClosePop(false); SendKeys({VK_LWIN}); break;
    case IT_APP: ClosePop(false); AppMenu(a); break;
    case IT_DESK: ClosePop(false); SwitchDesktop(it.arg); break;
    case IT_CENTER: case IT_WIDGET:
        if (NativeFallback(it.name, it.pop)) break;
        TogglePop(it.pop, a);
        break;
    default: break;
    }
}
static const wchar_t* DetailName(int pop) {
    switch (pop) { case P_NET: return L"Open NetMonitor"; case P_CPU: return L"Open CPU details"; case P_MEM: return L"Open memory details"; case P_GPU: return L"Open GPU details"; case P_DISK: return L"Open storage details"; case P_BATT: return L"Open battery details"; case P_NOTIF: return L"Open Notification Center"; default: return L"Open Control Center"; }
}
static void ItemContext(int idx) {
    if (idx < 0 || idx >= (int)g_items.size() || g_items[idx].kind != IT_WIDGET) return;
    const Item it = g_items[idx];
    const RECT a = ItemScreenRect(it);
    HideTip();
    HMENU m = CreatePopupMenu();
    AppendMenuW(m, MF_STRING, 1, DetailName(it.pop));
    if (it.name == L"net") {
        HMENU f = CreatePopupMenu();
        static const wchar_t* fn[] = {L"Icon only", L"Download only", L"Upload + download", L"Compact graph", L"Full"};
        for (int i = 0; i < 5; ++i) AppendMenuW(f, MF_STRING | (g_c.netFormat == i ? MF_CHECKED : 0), 10 + i, fn[i]);
        AppendMenuW(m, MF_POPUP, (UINT_PTR)f, L"Indicator format");
        AppendMenuW(m, MF_STRING | (g_c.hwOnly ? MF_CHECKED : 0), 20, L"Hardware adapters only");
        AppendMenuW(m, MF_STRING, 21, L"Reset session counters");
        AppendMenuW(m, MF_STRING, 23, L"Network settings");
    }
    if (it.name == L"clock") AppendMenuW(m, MF_STRING | (g_c.use24h ? MF_CHECKED : 0), 30, L"24-hour clock");
    if (it.name == L"battery") AppendMenuW(m, MF_STRING, 24, L"Power & battery settings");
    if (it.name == L"wifi") AppendMenuW(m, MF_STRING, 25, L"Wi-Fi settings");
    if (it.name == L"bluetooth") AppendMenuW(m, MF_STRING, 26, L"Bluetooth settings");
    if (it.name == L"quick") { AppendMenuW(m, MF_STRING, 25, L"Wi-Fi settings"); AppendMenuW(m, MF_STRING, 26, L"Bluetooth settings"); AppendMenuW(m, MF_STRING, 27, L"Sound settings"); AppendMenuW(m, MF_STRING, 36, L"Open Volume Mixer"); }
    if (it.name == L"cpu" || it.name == L"ram" || it.name == L"gpu") AppendMenuW(m, MF_STRING, 28, L"Task Manager");
    const bool hideable = it.name != L"clock" && it.name != L"control" && it.name != L"notif" && it.name != L"quick";
    if (hideable) AppendMenuW(m, MF_STRING, 22, L"Hide this indicator");
    AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(m, MF_STRING, 29, L"MacDock Preferences...");
    POINT pt = {a.left, a.bottom};
    const int c = RunMenu(m, pt);
    if (c == 1) { if (!NativeFallback(it.name, it.pop)) OpenPop(it.pop, a); }
    else if (c >= 10 && c <= 14) { PrefSet(L"netFormat", c - 10); ReloadPrefs(); }
    else if (c == 20) { PrefSet(L"hwOnly", g_c.hwOnly ? 0 : 1); ReloadPrefs(); }
    else if (c == 21) { g_s.sessRx = g_s.sessTx = 0; g_s.peakDown = g_s.peakUp = 0; }
    else if (c == 22) { PrefSet(PrefKeyFor(it.name), 0); ApplyConfig(); }
    else if (c == 23) OpenUri(L"ms-settings:network");
    else if (c == 24) OpenUri(L"ms-settings:powersleep");
    else if (c == 25) OpenUri(L"ms-settings:network-wifi");
    else if (c == 26) OpenUri(L"ms-settings:bluetooth");
    else if (c == 27) OpenUri(L"ms-settings:sound");
    else if (c == 36) MixerShow();
    else if (c == 28) ShellExecuteW(nullptr, L"open", L"taskmgr.exe", nullptr, nullptr, SW_SHOWNORMAL);
    else if (c == 29) OpenPop(P_PREFS, a);
    else if (c == 30) { PrefSet(L"use24h", g_c.use24h ? 0 : 1); ReloadPrefs(); }
    if (g_bar) BarInvalidate();
}

// ======================================================================
// Sampling driver (adaptive; collectors run only when somebody needs them)
// ======================================================================
static UINT g_curInterval;
static UINT WantedInterval() {
    int base = g_c.refreshMs > 0 ? std::clamp(g_c.refreshMs, 500, 10000) : g_c.profile == 0 ? 2000 : g_c.profile == 2 ? 500 : 1000;
    if (g_popOpen() && base > 1000) base = 1000;
    if (g_fullscreen) base = std::max(base, 5000);
    return (UINT)base;
}
// ---- v4 history glue
static void V4_Load() {
    v4::Settings& c = v4::g_set;
    c.enableHistory = Wh_GetIntSetting(L"enableHistory") != 0;
    c.historyFlushInterval = std::clamp(Wh_GetIntSetting(L"historyFlushInterval"), 5, 600);
    c.liveBufferMinutes = std::clamp(Wh_GetIntSetting(L"liveBufferMinutes"), 1, 60);
    c.minuteRetentionDays = std::clamp(Wh_GetIntSetting(L"minuteRetentionDays"), 1, 365);
    c.hourRetentionDays = std::clamp(Wh_GetIntSetting(L"hourRetentionDays"), 1, 3650);
    c.dailyRetentionDays = std::clamp(Wh_GetIntSetting(L"dailyRetentionDays"), 1, 36500);
    c.dashboardRefresh = std::clamp(Wh_GetIntSetting(L"dashboardRefresh"), 250, 5000);
    c.continueHidden = true;
}
static void V4_Feed() {
    static ULONGLONG last = 0;
    const ULONGLONG now = GetTickCount64();
    const int dt = last ? (int)(now - last) : 0;
    const bool gap = last && now - last > std::max<ULONGLONG>(5ull * g_curInterval, 10000);
    last = now;
    v4::g_set.refreshInterval = (int)g_curInterval;
    if (gap || dt <= 0 || !v4::hist::g_ring) return;
    v4::hist::Snapshot s;
    s.utcMs = v4::hist::UnixNowMs(); s.dtMs = dt;
    s.cpuOk = g_c.sys && g_s.cpuValid; s.cpu = (float)g_s.cpu;
    s.ramOk = g_c.sys && g_s.ramTotal > 0; s.ram = (float)g_s.ramPct;
    s.ramUsed = (uint64_t)g_s.ramUsed; s.ramTotal = (uint64_t)g_s.ramTotal;
    s.netOk = g_c.net && g_s.netValid; s.rx = g_s.dRx; s.tx = g_s.dTx;
    s.upBps = (float)g_s.up; s.downBps = (float)g_s.down;
    v4::hist::RingPush(s);
    if (v4::g_histOn) v4::hist::Accumulate(s);
    v4::Dash_OnSample();
}
static void DoSample() {
    const ULONGLONG now = GetTickCount64();
    if (g_pop && g_popKind == P_NOTIF) { if (now - g_notifTick > 5000) ReadNotifs(); PopRender(); }
    else if (g_c.notif && now - g_notifTick > 20000) ReadNotifs();   // keeps the badge dot on the calendar icon current
    if (g_icsTick && now - g_icsTick > 30ull * 60 * 1000) IcsKick(false);
    if (g_pop && g_popKind == P_BATT && now - g_biTick > 5000) ReadBatteryClass();
    if (g_mediaProc) {
        if (g_popKind == P_CC || g_s.audioActive) g_mediaIdle = now;
        else if (now - g_mediaIdle > 60000) MediaStop();
    }
    static ULONGLONG lastSlow, lastBt, lastDrives;
    if (g_c.sys) {
        SampleCpu(g_popKind == P_CPU); SampleMem();
        hCpu.Push((float)g_s.cpu); hRam.Push((float)g_s.ramPct);
    }
    const bool needGpu = g_c.sys && !g_fullscreen && (WidgetListed(L"gpu") || g_popKind == P_GPU);
    SamplePdh(g_popKind == P_DISK, needGpu);
    if (g_s.gpuOk) hGpu.Push((float)g_s.gpu);
    if (g_c.net) { SampleNet(g_popKind == P_NET && now - lastSlow > 4000); hDown.Push((float)g_s.down); hUp.Push((float)g_s.up); }
    if (now - lastSlow >= (g_popKind == P_CC ? 2000u : 5000u)) {
        lastSlow = now;
        SamplePower(); SampleDnd(); SampleDesktops();
        if (WidgetListed(L"wifi") || g_popKind == P_CC || g_popKind == P_WIFI) SampleWifi();
        if (g_popKind == P_CC) SampleBrightness();
        if (g_popKind == P_BATT) SamplePower();
    }
    if (!g_s.btPresent && lastBt == 0) { lastBt = now; SampleBluetooth(); }                   // one probe so the icon can appear
    else if ((g_popKind == P_CC || g_popKind == P_BT) && now - lastBt >= 10000) { lastBt = now; SampleBluetooth(); }  // refresh only while Control Center is open
    if (g_c.media || WidgetListed(L"sound") || g_popKind == P_CC) SampleAudio(g_popKind == P_CC, g_c.media);
    if (g_popKind == P_WIFI) RefreshWifiList(false);
    if (g_popKind == P_CPU) SampleProcesses();
    if ((g_popKind == P_DISK || WidgetListed(L"disk")) && now - lastDrives >= (g_popKind == P_DISK ? 10000u : 30000u)) { lastDrives = now; SampleDrives(); }
    if (g_c.sys || g_c.net) V4_Feed();
    if (g_bar && !g_fullscreen) { BarInvalidate(); UpdateWindow(g_bar); }
    if (g_pop) { PopRender(); PopPlace(); }
    const UINT want = WantedInterval();
    if (want != g_curInterval && g_bar) { g_curInterval = want; SetTimer(g_bar, T_SAMPLE, want, nullptr); }
}

// ======================================================================
// Bar window
// ======================================================================
static void CALLBACK WinEvt(HWINEVENTHOOK, DWORD ev, HWND hwnd, LONG idObj, LONG, DWORD, DWORD) {
    if (ev == EVENT_OBJECT_NAMECHANGE && (idObj != OBJID_WINDOW || hwnd != g_fgWnd)) return;
    if (g_bar) PostMessageW(g_bar, WM_MD_FG, 0, 0);
}
static void PlaceBar() {
    if (!g_bar) return;
    HMONITOR hm = MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi = {sizeof(mi)}; GetMonitorInfoW(hm, &mi);
    const int h = S(g_c.height), w = mi.rcMonitor.right - mi.rcMonitor.left;
    RECT rc = {mi.rcMonitor.left, mi.rcMonitor.top, mi.rcMonitor.right, mi.rcMonitor.top + h};
    if (!g_c.autoHide && g_abReg) {
        APPBARDATA a = {sizeof(a)}; a.hWnd = g_bar; a.uEdge = ABE_TOP; a.rc = rc;
        SHAppBarMessage(ABM_QUERYPOS, &a);
        a.rc.bottom = a.rc.top + h;
        SHAppBarMessage(ABM_SETPOS, &a);
        rc = a.rc;
    }
    const int y = (g_c.autoHide && g_barHidden) ? rc.top - h + 2 : rc.top;
    SetWindowPos(g_bar, g_fullscreen ? HWND_BOTTOM : HWND_TOPMOST, rc.left, y, w, h, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    BarRender();
}
static void RegisterBar() {
    if (g_abReg || g_c.autoHide) return;
    APPBARDATA a = {sizeof(a)}; a.hWnd = g_bar; a.uCallbackMessage = g_cbMsg;
    if (SHAppBarMessage(ABM_NEW, &a)) g_abReg = true;
}
static void UnregisterBar() {
    if (!g_abReg) return;
    APPBARDATA a = {sizeof(a)}; a.hWnd = g_bar;
    SHAppBarMessage(ABM_REMOVE, &a);
    g_abReg = false;
}
static int HitItem(int x, int y) {
    for (int i = (int)g_items.size() - 1; i >= 0; --i) if (InR(g_items[i].r, x, y)) return i;
    return -1;
}
static LRESULT CALLBACK BarProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == g_taskbarCreated && m) {  // Explorer restarted its shell: re-attach
        g_abReg = false;
        if (!g_c.autoHide) RegisterBar();
        PlaceBar();
        if (g_c.replaceTaskbar) HideTaskbar();
        return 0;
    }
    if (m == g_cbMsg && m) {
        if (w == ABN_FULLSCREENAPP) { g_fullscreen = l != 0; if (g_fullscreen) ClosePop(false); PlaceBar(); }
        else if (w == ABN_POSCHANGED) PlaceBar();
        return 0;
    }
    switch (m) {
    case WM_MOUSEWHEEL: {   // scroll over the speaker icon: volume
        POINT pt = {(short)LOWORD(l), (short)HIWORD(l)}; ScreenToClient(h, &pt);
        for (const Item& it : g_items) if (it.kind == IT_WIDGET && it.name == L"quick" && PtInRect(&it.r, pt)) {
            const int steps = GET_WHEEL_DELTA_WPARAM(w) / WHEEL_DELTA;
            if (steps) { WheelVolume(steps); SampleAudio(false, false); if (g_pop) PopRender(); BarInvalidate(); }
            return 0;
        }
        break;
    }
    case WM_PAINT: { PAINTSTRUCT ps; BeginPaint(h, &ps); EndPaint(h, &ps); BarRender(); return 0; }
    case WM_MD_BARDRAW: InterlockedExchange(&g_barDirty, 0); BarRender(); return 0;
    case WM_ERASEBKGND: return 1;
    case WM_MOUSEACTIVATE: return MA_NOACTIVATE;
    case WM_MOUSEMOVE: {
        const int hit = HitItem((short)LOWORD(l), (short)HIWORD(l));
        if (hit != g_hot) {
            g_hot = hit; BarInvalidate();
            HideTip();
            if (hit >= 0) SetTimer(h, T_TIP, tok::kHoverTipMs, nullptr);
        }
        TRACKMOUSEEVENT t = {sizeof(t), TME_LEAVE, h, 0}; TrackMouseEvent(&t);
        return 0;
    }
    case WM_MOUSELEAVE: g_hot = -1; HideTip(); BarInvalidate(); return 0;
    case WM_LBUTTONDOWN: g_barDownTick = GetTickCount64(); g_down = HitItem((short)LOWORD(l), (short)HIWORD(l)); HideTip(); BarInvalidate(); return 0;
    case WM_LBUTTONUP: { const int hit = HitItem((short)LOWORD(l), (short)HIWORD(l)); const bool same = hit == g_down; g_down = -1; if (same) ItemClick(hit); BarInvalidate(); return 0; }
    case WM_RBUTTONUP: ItemContext(HitItem((short)LOWORD(l), (short)HIWORD(l))); return 0;
    case WM_TIMER:
        if (w == T_SAMPLE) DoSample();
        else if (w == T_BD) { KillTimer(h, T_BD); g_bdTick = 0; BarInvalidate(); }
        else if (w == T_TIP) {
            KillTimer(h, T_TIP);
            if (g_hot >= 0 && g_hot < (int)g_items.size() && !g_pop && !g_items[g_hot].tip.empty()) ShowTip(g_items[g_hot].tip.c_str(), ItemScreenRect(g_items[g_hot]));
        } else if (w == T_AUTOHIDE && g_c.autoHide) {
            POINT pt; GetCursorPos(&pt);
            HMONITOR hm = MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
            MONITORINFO mi = {sizeof(mi)}; GetMonitorInfoW(hm, &mi);
            const bool zone = pt.y <= mi.rcMonitor.top + 1 || (g_hot >= 0) || g_pop;
            RECT wr; GetWindowRect(h, &wr);
            const bool inBar = pt.y < wr.bottom && pt.y >= wr.top && pt.x >= wr.left && pt.x < wr.right;
            if ((zone || inBar) && g_barHidden) { g_barHidden = false; PlaceBar(); }
            else if (!zone && !inBar && !g_barHidden) { g_barHidden = true; PlaceBar(); }
        }
        return 0;
    case WM_DISPLAYCHANGE: g_bdTick = 0; PlaceBar(); return 0;
    case WM_POWERBROADCAST:   // charger plugged / unplugged, battery status change, resume from sleep: re-evaluate once (no polling)
        if (w == PBT_APMPOWERSTATUSCHANGE || w == PBT_APMRESUMEAUTOMATIC || w == PBT_APMRESUMESUSPEND) { SamplePower(); ReadBatteryClass(); BarInvalidate(); if (g_pop && g_popKind == P_BATT) PopRender(); }
        return TRUE;
    case WM_SETTINGCHANGE: LoadTheme(); if (w == SPI_SETDESKWALLPAPER) SetTimer(h, T_BD, 900, nullptr); BarInvalidate(); return 0;
    case WM_MD_FG: UpdateForeground(); BarInvalidate(); return 0;
    default: break;
    }
    return DefWindowProcW(h, m, w, l);
}

static void ApplyBarAlpha() { BarInvalidate(); }   // the opacity is applied per pixel in BarRender
static void CreateBar() {
    if (g_bar) return;
    HDC sd = GetDC(nullptr); g_dpiMain = GetDeviceCaps(sd, LOGPIXELSX); ReleaseDC(nullptr, sd);
    MakeFonts();
    g_bar = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE | WS_EX_LAYERED, BAR_CLASS, L"MacDock", WS_POPUP, 0, 0, 100, S(g_c.height), nullptr, nullptr, g_inst, nullptr);
    if (!g_bar) { Wh_Log(L"[MacDock] CreateWindow failed, error %lu", GetLastError()); return; }
    ApplyBarAlpha();
    g_barHidden = false; g_fullscreen = false;
    RegisterBar();
    PlaceBar();
    g_hookFg = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr, WinEvt, 0, 0, WINEVENT_OUTOFCONTEXT);
    g_hookName = SetWinEventHook(EVENT_OBJECT_NAMECHANGE, EVENT_OBJECT_NAMECHANGE, nullptr, WinEvt, 0, 0, WINEVENT_OUTOFCONTEXT);
    UpdateForeground();
    DoSample();
    BtRadioJob(L"query");
    g_curInterval = WantedInterval();
    SetTimer(g_bar, T_SAMPLE, g_curInterval, nullptr);
    if (g_c.autoHide) SetTimer(g_bar, T_AUTOHIDE, 100, nullptr);
    ShowWindow(g_bar, SW_SHOWNOACTIVATE);
    RECT wr; GetWindowRect(g_bar, &wr);
    Wh_Log(L"[MacDock] bar created at (%ld,%ld)-(%ld,%ld) visible=%d appbar=%d fullscreen=%d dpi=%d", wr.left, wr.top, wr.right, wr.bottom, (int)IsWindowVisible(g_bar), (int)g_abReg, (int)g_fullscreen, g_dpiMain);
}
static void DestroyBar() {
    MixerClose();
    ClosePop(false);
    HideTip();
    if (!g_bar) return;
    HWND h = g_bar;
    if (g_hookFg) { UnhookWinEvent(g_hookFg); g_hookFg = nullptr; }
    if (g_hookName) { UnhookWinEvent(g_hookName); g_hookName = nullptr; }
    KillTimer(h, T_SAMPLE); KillTimer(h, T_AUTOHIDE); KillTimer(h, T_TIP);
    UnregisterBar();
    g_bar = nullptr;
    DestroyWindow(h);
    if (g_appIcon) { DestroyIcon(g_appIcon); g_appIcon = nullptr; }
    SamplePdh(false, false); PdhStop();
}

static void ApplyConfig() {
    ClosePop(false);
    LoadCfg(); LoadTheme();
    IcsKick(false);
    V4_Load(); v4::History_Reconfigure();
    const bool want = g_c.enabled && !g_userOff;
    if (want && !g_bar) CreateBar();
    else if (!want && g_bar) DestroyBar();
    else if (g_bar) {
        UnregisterBar(); if (!g_c.autoHide) RegisterBar();
        MakeFonts(); ApplyBarAlpha(); PlaceBar();
        KillTimer(g_bar, T_AUTOHIDE); if (g_c.autoHide) SetTimer(g_bar, T_AUTOHIDE, 100, nullptr);
        g_curInterval = WantedInterval(); SetTimer(g_bar, T_SAMPLE, g_curInterval, nullptr);
        BarInvalidate();
    }
    if (g_bar && g_c.replaceTaskbar) HideTaskbar(); else RestoreTaskbar();
}

static const wchar_t* CTL_CLASS = L"WindhawkMacDockCtl";
static LRESULT CALLBACK CtlProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
    case WM_MD_ENABLE: g_userOff = false; ApplyConfig(); return 0;
    case WM_MD_DISABLE: g_userOff = true; ApplyConfig(); return 0;
    case WM_MD_TOGGLE: g_userOff = !g_userOff; ApplyConfig(); return 0;
    case WM_MD_RELOAD: IcsKick(true); ApplyConfig(); return 0;
    case WM_TIMER:
        if (w == v4::TIMER_FLUSH) { v4::History_Flush(false); if (v4::g_d && v4::g_d->page != v4::P_LIVE) v4::Dash_Requery(); }
        return 0;
    case WM_APP + 3: v4::Dash_OnResultMsg(l); return 0;
    case WM_MD_ABOUT: {
        AboutInfo* ai = reinterpret_cast<AboutInfo*>(l);
        if (ai) { g_about = *ai; delete ai; }
        if (g_aboutWnd) InvalidateRect(g_aboutWnd, nullptr, FALSE);
        return 0;
    }
    case WM_MD_ICON: { ie::Result* ir = reinterpret_cast<ie::Result*>(l); if (ir) ie::Accept(ir); if (g_pop && (g_popKind == P_NOTIF || g_popKind == P_PREFS)) PopRender(); return 0; }
    case WM_MD_NOTIF: {
        NotifResult* nr = reinterpret_cast<NotifResult*>(l);
        if (nr) {
            std::vector<NotifItem> keep;
            for (auto& it : nr->items) { bool gone = false; for (const auto& d : g_dismissed) if (d == it.key || d == it.oldKey) { gone = true; break; } if (!gone) keep.push_back(std::move(it)); }
            g_notifs.swap(keep); g_notifErr = nr->err; g_notifLoaded = true; delete nr;
        }
        BarInvalidate();
        if (g_pop && g_popKind == P_NOTIF) PopRender();
        return 0;
    }
    case WM_MD_ICS: {
        IcsResult* res = reinterpret_cast<IcsResult*>(l);
        if (res) {
            int okc = 0, bad = 0;
            for (auto& sr : res->res) {
                if (sr.idx < 0 || sr.idx >= (int)g_srcs.size()) continue;
                CalSrc& c = g_srcs[sr.idx];
                if (sr.ok) { c.ev.swap(sr.ev); c.ok = true; c.loaded = true; c.count = (int)c.ev.size(); c.status = sr.status; ++okc; }
                else { c.ok = false; c.status = sr.status + (c.loaded ? L" (showing last known events)" : L""); ++bad; }
            }
            MergeCal();
            wchar_t b[96]; swprintf(b, 96, L"%d events from %d calendar%ls%ls", (int)g_events.size(), okc, okc == 1 ? L"" : L"s", bad ? L" (some failed)" : L"");
            g_icsStatus = okc ? b : L"Could not load any calendar";
            delete res;
        }
        if (g_pop && (g_popKind == P_NOTIF || g_popKind == P_PREFS)) PopRender();
        return 0;
    }
    case WM_MD_MEDIA: {
        std::wstring* w = reinterpret_cast<std::wstring*>(l);
        if (w) { MediaApply(*w); delete w; }
        if (g_pop && g_popKind == P_CC) PopRender();
        return 0;
    }
    case WM_MD_BTCONN: g_btConnecting = 0; SampleBluetooth(); if (g_pop && (g_popKind == P_BT || g_popKind == P_CC)) PopRender(); BarInvalidate(); return 0;
    case WM_MD_BT:
        g_btBusy = false;
        g_s.btRadio = (int)(LONG_PTR)w;
        if (g_s.btRadio == -1 && g_s.btPresent) g_s.btRadio = 1;
        g_note.clear();
        SampleBluetooth();
        if (g_bar) BarInvalidate();
        if (g_pop) PopRender();
        return 0;
    default: return DefWindowProcW(h, m, w, l);
    }
}

// ======================================================================
// Lifecycle (thread, entry points)
// ======================================================================
static DWORD g_tid;
static DWORD WINAPI Worker(LPVOID) {
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);  // create the thread queue
    SetEvent(g_ready);
    // Only the real shell process (the one owning the taskbar) hosts the bar; other explorer.exe instances exit quietly.
    bool shell = false;
    for (int i = 0; i < 240 && !g_stopping; ++i) {
        HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
        DWORD pid = 0;
        if (tray) GetWindowThreadProcessId(tray, &pid);
        if (pid == GetCurrentProcessId()) { shell = true; break; }
        if (tray && pid != GetCurrentProcessId() && i > 10) break;  // taskbar belongs to another process
        Sleep(250);
    }
    Wh_Log(L"[MacDock] shell process found=%d stopping=%d", (int)shell, (int)g_stopping);
    if (!shell || g_stopping) return 0;
    g_mutex = CreateMutexW(nullptr, TRUE, L"Local\\WindhawkMacDock");
    if (!g_mutex || GetLastError() == ERROR_ALREADY_EXISTS) { Wh_Log(L"[MacDock] another instance owns the mutex (err %lu)", GetLastError()); if (g_mutex) { CloseHandle(g_mutex); g_mutex = nullptr; } return 0; }
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    GxInit();
    WNDCLASSW wc = {};
    wc.hInstance = g_inst; wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = BAR_CLASS; wc.lpfnWndProc = BarProc; RegisterClassW(&wc);
    wc.style = CS_DROPSHADOW; wc.lpszClassName = POP_CLASS; wc.lpfnWndProc = PopProc; RegisterClassW(&wc); wc.style = 0;
    wc.style = 0; wc.lpszClassName = ABOUT_CLASS; wc.lpfnWndProc = AboutProc; RegisterClassW(&wc); wc.lpszClassName = WIFIP_CLASS; wc.lpfnWndProc = WifiPropsProc; RegisterClassW(&wc); wc.style = 0;
    wc.lpszClassName = TIP_CLASS; wc.lpfnWndProc = TipProc; RegisterClassW(&wc);
    wc.lpszClassName = CTL_CLASS; wc.lpfnWndProc = CtlProc; wc.hCursor = nullptr; RegisterClassW(&wc);
    g_ctl = CreateWindowExW(0, CTL_CLASS, L"MacDockCtl", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, g_inst, nullptr);
    LoadCfg(); LoadTheme();
    RestoreTaskbar();  // crash recovery: if a previous run left the taskbar modified, start from the saved original
    Wh_Log(L"[MacDock] config: enabled=%d userOff=%d replaceTaskbar=%d", (int)g_c.enabled, (int)g_userOff, (int)g_c.replaceTaskbar);
    V4_Load();
    v4::History_Start();
    ApplyConfig();
    while (!g_stopping && GetMessageW(&msg, nullptr, 0, 0) > 0) { TranslateMessage(&msg); DispatchMessageW(&msg); }
    if (g_aboutWnd) { DestroyWindow(g_aboutWnd); g_aboutWnd = nullptr; }
    if (g_wpWnd) { DestroyWindow(g_wpWnd); g_wpWnd = nullptr; }
    DestroyBar();
    v4::Dash_Destroy();
    v4::History_Shutdown();
    RestoreTaskbar();
    for (int i = 0; i < 60 && g_btJobs > 0; ++i) Sleep(100);
    MediaStop();
    for (int i = 0; i < 40 && g_mediaThreads > 0; ++i) Sleep(50);
    for (int i = 0; i < 120 && g_icsThreads > 0; ++i) Sleep(50);
    for (int i = 0; i < 120 && g_notifThreads > 0; ++i) Sleep(50);
    for (int i = 0; i < 120 && g_aboutThreads > 0; ++i) Sleep(50);
    if (g_s.mediaCover) { DeleteObject(g_s.mediaCover); g_s.mediaCover = nullptr; }
    if (g_ctl) { DestroyWindow(g_ctl); g_ctl = nullptr; }
    ReleaseAudio();
    if (g_wlan && pwClose) { pwClose(g_wlan, nullptr); g_wlan = nullptr; }
    if (g_lcd != INVALID_HANDLE_VALUE) { CloseHandle(g_lcd); g_lcd = INVALID_HANDLE_VALUE; }
    for (HFONT* f : {&g_f, &g_fb, &g_fs, &g_fbig, &g_ficon, &g_ficonL, &g_fmono, &g_fmonoB, &g_fmonoBig}) if (*f) { DeleteObject(*f); *f = nullptr; }
    UnregisterClassW(MIX_CLASS, g_inst); UnregisterClassW(BAR_CLASS, g_inst); UnregisterClassW(POP_CLASS, g_inst); UnregisterClassW(TIP_CLASS, g_inst); UnregisterClassW(ABOUT_CLASS, g_inst); UnregisterClassW(WIFIP_CLASS, g_inst); UnregisterClassW(CTL_CLASS, g_inst);
    ie::Shutdown();
    GxExit();
    CoUninitialize();
    if (g_mutex) { ReleaseMutex(g_mutex); CloseHandle(g_mutex); g_mutex = nullptr; }
    return 0;
}

BOOL Wh_ModInit() {
    g_inst = GetModuleHandleW(nullptr);
    g_cbMsg = RegisterWindowMessageW(L"WindhawkMacDockAppBar");
    g_taskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    g_stopping = 0;
    g_ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_thread = CreateThread(nullptr, 0, Worker, nullptr, 0, &g_tid);
    if (!g_thread) return FALSE;
    WaitForSingleObject(g_ready, 3000);
    return TRUE;
}
void Wh_ModUninit() {
    InterlockedExchange(&g_stopping, 1);
    if (g_thread) {
        PostThreadMessageW(g_tid, WM_NULL, 0, 0);
        if (g_ctl) PostMessageW(g_ctl, WM_QUIT, 0, 0);
        PostThreadMessageW(g_tid, WM_QUIT, 0, 0);
        if (WaitForSingleObject(g_thread, 8000) == WAIT_TIMEOUT) RestoreTaskbar();  // never leave the taskbar hidden
        CloseHandle(g_thread); g_thread = nullptr;
    }
    if (g_ready) { CloseHandle(g_ready); g_ready = nullptr; }
}
void Wh_ModSettingsChanged() {
    if (g_ctl) PostMessageW(g_ctl, WM_MD_RELOAD, 0, 0);
}
