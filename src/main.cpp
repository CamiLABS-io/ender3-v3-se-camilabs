#define UNICODE
#define _UNICODE
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX

#include <windows.h>
#include <commctrl.h>
#include <commdlg.h>
#include <shlobj.h>
#include <setupapi.h>
#include <devguid.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iomanip>
#include <mutex>
#include <regex>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

#pragma comment(lib, "comctl32.lib")
#pragma comment(lib, "comdlg32.lib")
#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "setupapi.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "advapi32.lib")

#pragma comment(linker, \
    "\"/manifestdependency:type='win32' " \
    "name='Microsoft.Windows.Common-Controls' version='6.0.0.0' " \
    "processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")

// ============================================================================
// Constants & IDs
// ============================================================================
#define IDI_APP_ICON 101
static const wchar_t* APP_TITLE       = L"Ender 3 V3 SE — Camilabs.io";
static const wchar_t* WND_CLASS       = L"Ender3V3SEControlCenterClass";
static const wchar_t* MESH_CLASS      = L"Ender3MeshHeatmapClass";
static const wchar_t* CARTESIAN_CLASS = L"Ender3CartesianPrintViewClass";

enum ControlId {
    // Top connection & telemetry bar
    ID_COMBO_PORT = 200,
    ID_BTN_DETECT_COM,
    ID_BTN_CONNECT,
    ID_CHK_LIVE_POLL,
    ID_BTN_SETTINGS,

    ID_LBL_PRINT_STATE,
    ID_PROG_PRINT,
    ID_BTN_PAUSE,
    ID_BTN_RESUME,
    ID_BTN_STOP_PRINT,

    ID_LBL_TEMP_NOZZLE,
    ID_PROG_NOZZLE,
    ID_LBL_TEMP_BED,
    ID_PROG_BED,
    ID_LBL_FAN_PWM,

    // Left Navigation Sidebar (no numbers, short names)
    ID_NAV_PREPARAR = 250,
    ID_NAV_CONTROL,
    ID_NAV_NIVELACION,
    ID_NAV_SENSORES,
    ID_NAV_IMPRIMIR,
    ID_LBL_SECTION_TITLE,

    // Tab 0: Preparar
    ID_CMB_STEP = 300,
    ID_BTN_YP, ID_BTN_YM, ID_BTN_XM, ID_BTN_XP,
    ID_BTN_ZP, ID_BTN_ZM,
    ID_BTN_HOME_ALL, ID_BTN_HOME_XY, ID_BTN_HOME_Z, ID_BTN_MOTORS_OFF,
    ID_BTN_PRE_PLA, ID_BTN_PRE_ABS248, ID_BTN_PRE_ABS236, ID_BTN_COOLDOWN,
    ID_EDIT_SET_NOZ, ID_BTN_SET_NOZ,
    ID_EDIT_SET_BED, ID_BTN_SET_BED,
    ID_EDIT_SET_FAN, ID_BTN_SET_FAN,
    ID_BTN_EXT_10, ID_BTN_EXT_50, ID_BTN_RET_10, ID_BTN_RET_50,
    ID_BTN_SERVICE_POS,

    // Tab 1: Control
    ID_EDIT_SPEED = 400, ID_BTN_SET_SPEED,
    ID_BTN_SPD_50, ID_BTN_SPD_100, ID_BTN_SPD_125, ID_BTN_SPD_150,
    ID_EDIT_FLOW, ID_BTN_SET_FLOW,
    ID_BTN_FLW_90, ID_BTN_FLW_95, ID_BTN_FLW_100, ID_BTN_FLW_105,
    ID_LBL_ZOFFSET_VAL,
    ID_BTN_Z_UP05, ID_BTN_Z_UP01, ID_BTN_Z_DN01, ID_BTN_Z_DN05, ID_BTN_READ_ZOFF,
    ID_BTN_ZOFF_LOAD_PLA, ID_BTN_ZOFF_SAVE_PLA, ID_BTN_ZOFF_LOAD_ABS, ID_BTN_ZOFF_SAVE_ABS,
    ID_EDIT_LA_K, ID_BTN_SET_LA,
    ID_EDIT_IS_X, ID_EDIT_IS_Y, ID_BTN_SET_IS,
    ID_BTN_PID_NOZ, ID_BTN_PID_BED,
    ID_BTN_EEPROM_SAVE, ID_BTN_EEPROM_LOAD, ID_BTN_EEPROM_RESET,

    // Tab 2: Nivelacion 6x6
    ID_MESH_CANVAS = 500,
    ID_LBL_MESH_STATS,
    ID_LBL_MESH_SEL,
    ID_BTN_MESH_UP05,
    ID_BTN_MESH_UP01,
    ID_BTN_MESH_DN01,
    ID_BTN_MESH_DN05,
    ID_BTN_MESH_LIFTZ,
    ID_BTN_MESH_SAVE,
    ID_BTN_MESH_READ,
    ID_BTN_MESH_ON,
    ID_BTN_MESH_OFF,
    ID_BTN_LEVEL_6X6,
    ID_BTN_AUTO_ZOFF,
    ID_BTN_CR_DEPLOY,
    ID_BTN_CR_STOW,
    ID_BTN_CR_TEST,

    // Tab 3: Sensores y Encoders
    ID_LBL_POS_X = 600,
    ID_LBL_POS_Y,
    ID_LBL_POS_Z,
    ID_LBL_POS_E,
    ID_LBL_END_X,
    ID_LBL_END_Y,
    ID_LBL_END_Z,
    ID_LBL_END_FIL,
    ID_LBL_HX711_VAL,
    ID_PROG_HX711,
    ID_BTN_HX711_TARE,
    ID_BTN_HX711_READ,
    ID_LBL_FW_INFO,
    ID_BTN_REFRESH_SENSORS,

    // Tab 4: Imprimir (SD Files + Live Print Tuning)
    ID_LIST_SD_FILES = 650,
    ID_LBL_SD_INFO,
    ID_BTN_SD_PROCESS,
    ID_BTN_SD_PRINT,
    ID_BTN_SD_DELETE,
    ID_EDIT_LIVE_NOZ, ID_BTN_LIVE_NOZ, ID_BTN_LIVE_NOZ_200, ID_BTN_LIVE_NOZ_236, ID_BTN_LIVE_NOZ_248,
    ID_EDIT_LIVE_BED, ID_BTN_LIVE_BED, ID_BTN_LIVE_BED_60,  ID_BTN_LIVE_BED_95,  ID_BTN_LIVE_BED_100,
    ID_EDIT_LIVE_FAN, ID_BTN_LIVE_FAN, ID_BTN_LIVE_FAN_0,   ID_BTN_LIVE_FAN_50,  ID_BTN_LIVE_FAN_100,
    ID_EDIT_LIVE_SPD, ID_BTN_LIVE_SPD, ID_BTN_LIVE_SPD_50,  ID_BTN_LIVE_SPD_100, ID_BTN_LIVE_SPD_125,
    ID_EDIT_LIVE_FLW, ID_BTN_LIVE_FLW, ID_BTN_LIVE_FLW_95,  ID_BTN_LIVE_FLW_100, ID_BTN_LIVE_FLW_105,
    ID_LBL_LIVE_ZOFF,
    ID_BTN_LIVE_Z_UP05, ID_BTN_LIVE_Z_UP01, ID_BTN_LIVE_Z_DN01, ID_BTN_LIVE_Z_DN05,
    ID_PRINT_CANVAS_FRONT,
    ID_PRINT_CANVAS_TOP,
    ID_BTN_LOAD_GCODE,
    ID_BTN_TOGGLE_PRINT_VIEW,

    // Bottom Console
    ID_EDIT_CONSOLE = 700,
    ID_EDIT_GCODE_IN,
    ID_BTN_SEND_GCODE,
    ID_STATUSBAR
};

enum CustomMsg {
    WM_APP_LOG = WM_APP + 10,
    WM_APP_TELEMETRY,
    WM_APP_CONN_CHANGED,
    WM_APP_MESH_UPDATED,
    WM_APP_STATUS_TEXT,
    WM_APP_MESH_CELL_CLICKED,
    WM_APP_SD_UPDATED,
    WM_APP_SWITCH_TAB,
    WM_APP_GCODE_LOADED,
    WM_APP_UPLOAD_PROGRESS,
    WM_APP_UPLOAD_DONE,
    WM_APP_FWCFG_UPDATED
};

// ============================================================================
// Data Structures
// ============================================================================
struct PortInfo {
    std::wstring comName;
    std::wstring friendly;
    bool isLikelyPrinter = false;
};

struct TelemetrySnapshot {
    // Temps
    double nozCur = 0.0, nozTar = 0.0;
    double bedCur = 0.0, bedTar = 0.0;
    int nozPwm = 0, bedPwm = 0, fanPwm = 0;
    bool hasTemps = false;

    // Print state
    bool printing = false;
    uint64_t sdByteCur = 0, sdByteTot = 0;
    std::string currentFile;
    std::string printTime;

    // Position & Stepper counts (encoders)
    double posX = 0, posY = 0, posZ = 0, posE = 0;
    long cntX = 0, cntY = 0, cntZ = 0;
    bool hasPos = false;

    // Endstops
    std::string endX = "—", endY = "—", endZ = "—", endFil = "—";
    bool hasEndstops = false;

    // HX711 Pressure Sensor (Strain Gauge)
    long hxRaw = 0;
    long hxTare = 0;
    bool hasHx = false;
    bool hasHxTare = false;
    bool hxUnsupported = false;

    // Z-Offset & Firmware
    double zOffset = 0.0;
    bool hasZOffset = false;
    bool hasRealtimeM114 = false;
    std::string fwInfo;
};

struct MeshData {
    int cols = 6, rows = 6;
    double values[8][8] = {};
    bool valid = false;
    bool active = false;
};

struct SdFileEntry {
    std::string shortName;
    std::string displayName;
    uint64_t sizeBytes = 0;
};

struct PrintSeg {
    float x0 = 0, y0 = 0, z0 = 0;
    float x1 = 0, y1 = 0, z1 = 0;
    uint64_t bytePos = 0;    // raw byte offset in local .gcode file
    uint64_t sdBytePos = 0;  // comment-stripped byte offset matching Marlin M28 SD file
    int layer = 0;
};

struct TrailSeg {
    float x0 = 0, y0 = 0, z0 = 0;
    float x1 = 0, y1 = 0, z1 = 0;
};

struct LayerSpan {
    int layer = 0;
    float z = 0.0f;
    size_t startIdx = 0;
    size_t endIdx = 0; // exclusive
};

struct PrintVisData {
    std::string activeKey;
    std::wstring gcodePath;
    uint64_t localFileSize = 0;
    uint64_t totalStrippedBytes = 0;
    int totalLayers = 0;
    std::vector<PrintSeg> gcodeSegs;
    std::vector<LayerSpan> layerSpans;

    std::string trailKey;
    std::vector<TrailSeg> liveTrail;
    bool hasLastPos = false;
    float lastX = 0, lastY = 0, lastZ = 0;
    double lastE = 0.0;

    bool gcodeSearchStarted = false;
    bool gcodeNotFound = false;
};

struct QueuedCmd {
    std::string cmd;
    bool echoToLog = true;
    int timeoutMs = 4000;
};

struct UploadProgressMsg {
    double percent = 0.0;
    size_t doneLines = 0;
    size_t totalLines = 0;
    double kbPerSec = 0.0;
    int etaSec = 0;
    int resends = 0;
    std::wstring sdName;
};

// ============================================================================
// String Helpers
// ============================================================================
static std::wstring utf8ToWide(const std::string& s) {
    if (s.empty()) return L"";
    int n = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), nullptr, 0);
    if (n <= 0) {
        n = MultiByteToWideChar(CP_ACP, 0, s.c_str(), (int)s.size(), nullptr, 0);
        std::wstring w(n, 0);
        MultiByteToWideChar(CP_ACP, 0, s.c_str(), (int)s.size(), &w[0], n);
        return w;
    }
    std::wstring w(n, 0);
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), &w[0], n);
    return w;
}

static std::string wideToUtf8(const std::wstring& w) {
    if (w.empty()) return "";
    int n = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), nullptr, 0, nullptr, nullptr);
    std::string s(n, 0);
    WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), &s[0], n, nullptr, nullptr);
    return s;
}

static std::string toLowerAscii(std::string s) {
    for (char& c : s) if (c >= 'A' && c <= 'Z') c = (char)(c - 'A' + 'a');
    return s;
}

static std::string toUpperAscii(std::string s) {
    for (char& c : s) if (c >= 'a' && c <= 'z') c = (char)(c - 'a' + 'A');
    return s;
}

static std::string make83Filename(const std::wstring& filepath) {
    size_t slash = filepath.find_last_of(L"\\/");
    std::wstring base = (slash == std::wstring::npos) ? filepath : filepath.substr(slash + 1);
    size_t dot = base.find_last_of(L'.');
    if (dot != std::wstring::npos) base = base.substr(0, dot);

    std::string clean;
    for (wchar_t ch : base) {
        if ((ch >= L'A' && ch <= L'Z') || (ch >= L'a' && ch <= L'z') || (ch >= L'0' && ch <= L'9')) {
            char c = (char)ch;
            if (c >= 'a' && c <= 'z') c = (char)(c - 'a' + 'A');
            clean.push_back(c);
        }
    }
    if (clean.empty()) clean = "PRINT";
    if (clean.size() > 8) {
        clean = clean.substr(0, 5) + clean.substr(clean.size() - 3);
    }
    return clean + ".GCO";
}

static uint8_t marlinChecksum(const std::string& payload) {
    uint8_t chk = 0;
    for (unsigned char c : payload) chk ^= c;
    return chk;
}

static std::string trimAscii(const std::string& s) {
    size_t a = 0;
    while (a < s.size() && (s[a] == ' ' || s[a] == '\t' || s[a] == '\r' || s[a] == '\n')) ++a;
    size_t b = s.size();
    while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t' || s[b - 1] == '\r' || s[b - 1] == '\n')) --b;
    return s.substr(a, b - a);
}

static std::wstring getEditText(HWND h) {
    int len = GetWindowTextLengthW(h);
    if (len <= 0) return L"";
    std::wstring w(len + 1, 0);
    GetWindowTextW(h, &w[0], len + 1);
    w.resize(len);
    return w;
}

static std::wstring formatBytes(uint64_t b) {
    wchar_t buf[64];
    if (b >= 1024ULL * 1024ULL)
        swprintf_s(buf, L"%.2f MB", (double)b / (1024.0 * 1024.0));
    else if (b >= 1024ULL)
        swprintf_s(buf, L"%.1f KB", (double)b / 1024.0);
    else
        swprintf_s(buf, L"%llu B", (unsigned long long)b);
    return buf;
}

static bool hasGcodeExt(const std::string& name) {
    std::string low = toLowerAscii(name);
    if (low.size() >= 6 && low.compare(low.size() - 6, 6, ".gcode") == 0) return true;
    if (low.size() >= 4 && low.compare(low.size() - 4, 4, ".gco") == 0) return true;
    return false;
}

// ============================================================================
// COM Auto-Detection (SetupAPI)
// ============================================================================
static std::vector<PortInfo> enumerateSerialPorts() {
    std::vector<PortInfo> result;
    HDEVINFO hDevInfo = SetupDiGetClassDevsW(&GUID_DEVCLASS_PORTS, nullptr, nullptr, DIGCF_PRESENT);
    if (hDevInfo != INVALID_HANDLE_VALUE) {
        SP_DEVINFO_DATA devInfoData = {};
        devInfoData.cbSize = sizeof(SP_DEVINFO_DATA);
        for (DWORD idx = 0; SetupDiEnumDeviceInfo(hDevInfo, idx, &devInfoData); ++idx) {
            wchar_t friendlyBuf[512] = {};
            DWORD regType = 0;
            if (!SetupDiGetDeviceRegistryPropertyW(hDevInfo, &devInfoData, SPDRP_FRIENDLYNAME,
                                                   &regType, (PBYTE)friendlyBuf, sizeof(friendlyBuf), nullptr))
                continue;
            std::wstring friendly = friendlyBuf;
            std::wregex re(L"\\((COM\\d+)\\)");
            std::wsmatch m;
            if (!std::regex_search(friendly, m, re)) continue;

            wchar_t hwBuf[512] = {};
            SetupDiGetDeviceRegistryPropertyW(hDevInfo, &devInfoData, SPDRP_HARDWAREID,
                                              &regType, (PBYTE)hwBuf, sizeof(hwBuf), nullptr);
            std::wstring uf = friendly, uh = hwBuf;
            for (auto& c : uf) c = towupper(c);
            for (auto& c : uh) c = towupper(c);

            bool likely = (uf.find(L"CH340") != std::wstring::npos ||
                           uf.find(L"USB-SERIAL") != std::wstring::npos ||
                           uf.find(L"CP210") != std::wstring::npos ||
                           uf.find(L"FTDI") != std::wstring::npos ||
                           uh.find(L"VID_1A86") != std::wstring::npos);

            result.push_back({m[1].str(), friendly, likely});
        }
        SetupDiDestroyDeviceInfoList(hDevInfo);
    }
    std::sort(result.begin(), result.end(), [](const PortInfo& a, const PortInfo& b) {
        if (a.isLikelyPrinter != b.isLikelyPrinter) return a.isLikelyPrinter > b.isLikelyPrinter;
        return a.comName < b.comName;
    });
    return result;
}

// ============================================================================
// Native Win32 Serial Port
// ============================================================================
class SerialPort {
public:
    ~SerialPort() { close(); }

    bool open(const std::wstring& comName, DWORD baud = 115200, DWORD* outErr = nullptr) {
        close();
        std::wstring path = L"\\\\.\\" + comName;
        hComm_ = CreateFileW(path.c_str(), GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, 0, nullptr);
        if (hComm_ == INVALID_HANDLE_VALUE) {
            if (outErr) *outErr = GetLastError();
            return false;
        }
        SetupComm(hComm_, 4096, 4096);
        DCB dcb = {};
        dcb.DCBlength = sizeof(DCB);
        if (!GetCommState(hComm_, &dcb)) {
            if (outErr) *outErr = GetLastError();
            close();
            return false;
        }
        dcb.BaudRate = baud;
        dcb.ByteSize = 8;
        dcb.Parity = NOPARITY;
        dcb.StopBits = ONESTOPBIT;
        dcb.fBinary = TRUE;
        dcb.fDtrControl = DTR_CONTROL_DISABLE;
        dcb.fRtsControl = RTS_CONTROL_DISABLE;
        dcb.fOutxCtsFlow = FALSE;
        dcb.fOutxDsrFlow = FALSE;
        dcb.fOutX = FALSE;
        dcb.fInX = FALSE;
        if (!SetCommState(hComm_, &dcb)) {
            if (outErr) *outErr = GetLastError();
            close();
            return false;
        }
        COMMTIMEOUTS to = {};
        to.ReadIntervalTimeout = MAXDWORD;
        to.ReadTotalTimeoutMultiplier = MAXDWORD;
        to.ReadTotalTimeoutConstant = 15;
        to.WriteTotalTimeoutMultiplier = 0;
        to.WriteTotalTimeoutConstant = 3000;
        SetCommTimeouts(hComm_, &to);
        PurgeComm(hComm_, PURGE_RXCLEAR | PURGE_TXCLEAR);
        rxBuf_.clear();
        portName_ = comName;
        return true;
    }

    void close() {
        if (hComm_ != INVALID_HANDLE_VALUE) {
            CloseHandle(hComm_);
            hComm_ = INVALID_HANDLE_VALUE;
        }
        rxBuf_.clear();
        portName_.clear();
    }

    bool isOpen() const { return hComm_ != INVALID_HANDLE_VALUE; }
    std::wstring portName() const { return portName_; }

    bool writeRaw(const std::string& data) {
        if (!isOpen()) return false;
        DWORD total = 0;
        while (total < data.size()) {
            DWORD written = 0;
            if (!WriteFile(hComm_, data.data() + total, (DWORD)(data.size() - total), &written, nullptr) || written == 0)
                return false;
            total += written;
        }
        return true;
    }

    bool readLine(std::string& outLine, int timeoutMs, bool* outDisconn = nullptr) {
        outLine.clear();
        if (outDisconn) *outDisconn = false;
        auto deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(timeoutMs);
        while (std::chrono::steady_clock::now() < deadline) {
            size_t nl = rxBuf_.find('\n');
            if (nl != std::string::npos) {
                outLine = rxBuf_.substr(0, nl);
                rxBuf_.erase(0, nl + 1);
                if (!outLine.empty() && outLine.back() == '\r') outLine.pop_back();
                return true;
            }
            char tmp[256];
            DWORD got = 0;
            if (!ReadFile(hComm_, tmp, sizeof(tmp), &got, nullptr)) {
                DWORD err = GetLastError();
                if (err == ERROR_GEN_FAILURE || err == ERROR_BAD_COMMAND ||
                    err == ERROR_ACCESS_DENIED || err == ERROR_OPERATION_ABORTED ||
                    err == ERROR_DEVICE_NOT_CONNECTED) {
                    if (outDisconn) *outDisconn = true;
                    return false;
                }
            } else if (got > 0) {
                rxBuf_.append(tmp, got);
            }
        }
        return false;
    }

    void drain(int ms = 250) {
        auto end = std::chrono::steady_clock::now() + std::chrono::milliseconds(ms);
        std::string dummy;
        while (std::chrono::steady_clock::now() < end) readLine(dummy, 40);
    }

    bool sendCommand(const std::string& cmd, std::vector<std::string>& outLines, int timeoutMs,
                     bool* outDisconn = nullptr,
                     const std::function<void(const std::string&)>& onLine = nullptr,
                     const std::function<void()>& onTick = nullptr) {
        outLines.clear();
        if (outDisconn) *outDisconn = false;
        if (!writeRaw(cmd + "\n")) {
            if (outDisconn) *outDisconn = true;
            return false;
        }
        auto deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(timeoutMs);
        while (std::chrono::steady_clock::now() < deadline) {
            if (onTick) onTick();
            std::string line;
            bool disc = false;
            if (readLine(line, 120, &disc)) {
                std::string t = trimAscii(line);
                if (!t.empty()) {
                    outLines.push_back(t);
                    if (onLine) onLine(t);
                    std::string low = toLowerAscii(t);
                    if (low == "ok" || low.rfind("ok ", 0) == 0) return true;
                }
            } else if (disc) {
                if (outDisconn) *outDisconn = true;
                return false;
            }
        }
        return false;
    }

private:
    HANDLE hComm_ = INVALID_HANDLE_VALUE;
    std::string rxBuf_;
    std::wstring portName_;
};

// ============================================================================
// Global App State
// ============================================================================
struct AppState {
    HWND hwnd = nullptr;
    HFONT hFont = nullptr, hFontBold = nullptr, hFontBig = nullptr, hFontMono = nullptr;
    HBRUSH hBgBrush = nullptr;

    // Top bar
    HWND hComboPort = nullptr, hBtnDetectCom = nullptr, hBtnConnect = nullptr, hChkLive = nullptr, hBtnSettings = nullptr;
    HWND hLblPrintState = nullptr, hProgPrint = nullptr;
    HWND hBtnPause = nullptr, hBtnResume = nullptr, hBtnStopPrint = nullptr;
    HWND hLblTempNoz = nullptr, hProgNoz = nullptr, hLblTempBed = nullptr, hProgBed = nullptr, hLblFanPwm = nullptr;

    // Left Navigation Sidebar
    HWND hNavBtns[5] = {};
    HWND hLblSectionTitle = nullptr;
    std::vector<HWND> tabControls[5];
    int activeTab = 0;
    int lastPressedBtnId = 0;

    // Tab 0: Preparar
    HWND hCmbStep = nullptr;
    HWND hEditSetNoz = nullptr, hEditSetBed = nullptr, hEditSetFan = nullptr;

    // Tab 1: Control
    HWND hEditSpeed = nullptr, hEditFlow = nullptr;
    HWND hLblZOff = nullptr;
    HWND hBtnZOffPla = nullptr, hBtnZOffAbs = nullptr;
    HWND hEditLaK = nullptr, hEditIsX = nullptr, hEditIsY = nullptr;
    double savedZOffPla = 0.0, savedZOffAbs = 0.0;
    bool hasSavedZOffPla = false, hasSavedZOffAbs = false;

    // Tab 2: Nivelacion
    HWND hMeshCanvas = nullptr, hLblMeshStats = nullptr, hLblMeshSel = nullptr, hBtnLevel6x6 = nullptr;
    int selMeshCol = -1, selMeshRow = -1;
    std::atomic<bool> reqLevel6x6{false};
    std::atomic<bool> levelingInProgress{false};
    std::atomic<bool> cancelLeveling{false};
    bool meshProbedMask[8][8] = {};
    int levelingPtCur = 0, levelingPtTot = 36;
    int levelingActiveCol = -1, levelingActiveRow = -1;

    // Tab 3: Sensores
    HWND hLblPosX = nullptr, hLblPosY = nullptr, hLblPosZ = nullptr, hLblPosE = nullptr;
    HWND hLblEndX = nullptr, hLblEndY = nullptr, hLblEndZ = nullptr, hLblEndFil = nullptr;
    HWND hLblHxVal = nullptr, hProgHx = nullptr;
    HWND hLblFwInfo = nullptr;

    // Tab 4: Imprimir (SD + Live Tuning + 2D Cartesian Print Views)
    HWND hListSdFiles = nullptr, hLblSdInfo = nullptr, hBtnSdProcess = nullptr;
    HWND hEditLiveNoz = nullptr, hEditLiveBed = nullptr, hEditLiveFan = nullptr;
    HWND hEditLiveSpd = nullptr, hEditLiveFlw = nullptr, hLblLiveZOff = nullptr;
    HWND hPrintFrontCanvas = nullptr, hPrintTopCanvas = nullptr;
    HWND hBtnLoadGcode = nullptr, hBtnTogglePrintView = nullptr;
    std::vector<HWND> tab4NormalControls;
    bool showLiveTuningInPrint = false;
    bool prevPrintingUi = false;
    bool userStoppedPrint = false;
    double lastPrintPct = 0.0;
    bool printEtaArmed = false;
    uint64_t printEtaStartByte = 0;
    std::chrono::steady_clock::time_point printEtaStartTime;
    bool nozReachedTarget = false;
    bool thermalAlertFired = false;

    // 2D Cartesian 220x220 offscreen pixel buffers (1.0 px = 1.0 mm, UI thread only)
    HBITMAP hDibFront = nullptr, hDibTop = nullptr;
    uint32_t* pxFront = nullptr;
    uint32_t* pxTop = nullptr;
    size_t drawnGcodeCount = 0;
    size_t liveVisIdx = 0;
    size_t drawnTrailCount = 0;
    size_t lastLoggedSegIdx = 0;
    int lastLoggedLayer = -1;
    int currentVisLayer = 0;
    int frontScaleIdx = 3; // {5, 10, 15, 22} cm -> default 22 cm
    std::string drawnKey;

    // Console
    HWND hEditConsole = nullptr, hEditGcodeIn = nullptr, hBtnSendGcode = nullptr, hStatusBar = nullptr;
    WNDPROC origGcodeEditProc = nullptr;

    // State
    std::vector<PortInfo> ports;
    TelemetrySnapshot telemetry;
    MeshData mesh;
    std::vector<SdFileEntry> sdFiles;
    bool sdNoMedia = false;
    PrintVisData vis;
    std::atomic<bool> gcodeLoaderBusy{false};
    std::thread gcodeLoaderThread;
    std::mutex dataMutex;

    // Dedicated Serial Worker
    SerialPort serial;
    std::atomic<bool> connected{false};
    std::atomic<bool> homed{false};
    std::atomic<bool> livePoll{true};
    std::atomic<bool> stopWorker{false};
    std::atomic<bool> reqDisconnect{false};
    std::atomic<int> currentTabAtomic{0};
    std::wstring targetComPort;
    std::atomic<bool> reqConnect{false};
    std::atomic<bool> uploading{false};
    std::atomic<bool> cancelUpload{false};
    std::atomic<bool> reqUpload{false};
    std::wstring uploadLocalPath;
    std::string uploadSdName;

    std::mutex queueMutex;
    std::condition_variable queueCv;
    std::deque<QueuedCmd> cmdQueue;
    std::thread serialThread;
};

static AppState g_app;

// ============================================================================
// Distinct Non-Blocking Event Sound Alerts & Taskbar Flash
// ============================================================================
enum AlertEvent {
    ALERT_PRINT_DONE = 0,
    ALERT_UPLOAD_DONE,
    ALERT_PAUSE_STOP,
    ALERT_ERROR_TEMP
};

static std::filesystem::path getAppDataRoot() {
    wchar_t* appData = nullptr;
    std::filesystem::path base;
    if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, nullptr, &appData)) && appData) {
        base = std::filesystem::path(appData) / L"Ender3ControlCenter";
        CoTaskMemFree(appData);
    } else {
        base = std::filesystem::temp_directory_path() / L"Ender3ControlCenter";
    }
    std::error_code ec;
    std::filesystem::create_directories(base / L"cache", ec);
    std::filesystem::create_directories(base / L"trails", ec);
    return base;
}

#include "app_config.h"

static void applyAppConfigToMainUI();
static void refreshSettingsFirmwareUI();
static void refreshSettingsSensorDiagUI();
static void drawGearButton(const DRAWITEMSTRUCT* dis);
static void openSettingsWindow(HWND hParent);
static void registerSettingsWindowClass(HINSTANCE hInst);

static void playEventSound(AlertEvent ev, bool flashWindow = false) {
    if (flashWindow && g_cfg.flashTaskbar && g_app.hwnd && !g_app.stopWorker) {
        FLASHWINFO fi = {};
        fi.cbSize = sizeof(fi);
        fi.hwnd = g_app.hwnd;
        fi.dwFlags = FLASHW_TRAY | FLASHW_TIMERNOFG;
        fi.uCount = 4;
        FlashWindowEx(&fi);
    }
    bool enabled = true;
    switch (ev) {
    case ALERT_PRINT_DONE:  enabled = g_cfg.sndPrintDone; break;
    case ALERT_UPLOAD_DONE: enabled = g_cfg.sndUploadLevelDone; break;
    case ALERT_PAUSE_STOP:  enabled = g_cfg.sndPauseStop; break;
    case ALERT_ERROR_TEMP:  enabled = g_cfg.sndThermalDisc; break;
    }
    if (!enabled) return;

    std::thread([ev]() {
        switch (ev) {
        case ALERT_PRINT_DONE:
            // Cheerful 4-note ascending chime (C5 -> E5 -> G5 -> C6)
            Beep(523, 110);
            Beep(659, 110);
            Beep(784, 130);
            Beep(1046, 260);
            break;
        case ALERT_UPLOAD_DONE:
            // Crisp 2-note ready ping
            Beep(660, 95);
            Beep(880, 150);
            break;
        case ALERT_PAUSE_STOP:
            // Gentle 2-note descending tone
            Beep(587, 110);
            Beep(440, 180);
            break;
        case ALERT_ERROR_TEMP:
            // Urgent 3-pulse warning
            Beep(920, 150);
            Sleep(60);
            Beep(620, 150);
            Sleep(60);
            Beep(920, 220);
            break;
        }
    }).detach();
}

// ============================================================================
// Thread-Safe UI Posters
// ============================================================================
static void postLog(const std::wstring& s) {
    if (!g_app.hwnd || g_app.stopWorker) return;
    PostMessageW(g_app.hwnd, WM_APP_LOG, 0, (LPARAM)new std::wstring(s));
}

static void postStatus(const std::wstring& s) {
    if (!g_app.hwnd || g_app.stopWorker) return;
    PostMessageW(g_app.hwnd, WM_APP_STATUS_TEXT, 0, (LPARAM)new std::wstring(s));
}

static void enqueueCmd(const std::string& cmd, bool echo = true, int timeoutMs = 4000) {
    if (!g_app.connected) return;
    {
        std::lock_guard<std::mutex> lk(g_app.queueMutex);
        g_app.cmdQueue.push_back({cmd, echo, timeoutMs});
    }
    g_app.queueCv.notify_one();
}

// ============================================================================
// Persistent Print Layer Cache & Live M114 Trail Storage (Local PC only)
// ============================================================================
static std::string makePrintKey(const std::string& fileName, uint64_t totalBytes) {
    std::string fn = fileName.empty() ? "unknown" : fileName;
    return fn + "|" + std::to_string(totalBytes);
}

static std::string sanitizeKeyForFile(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (unsigned char c : s) {
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '-' || c == '_')
            out.push_back((char)c);
        else
            out.push_back('_');
    }
    if (out.empty()) out = "print";
    if (out.size() > 80) out.resize(80);
    return out;
}

static std::filesystem::path getTrailFilePath(const std::string& key) {
    return getAppDataRoot() / L"trails" / utf8ToWide(sanitizeKeyForFile(key) + ".bin");
}

static bool isBedCoordValid(float x, float y) {
    return (x >= -15.0f && x <= 235.0f && y >= -15.0f && y <= 235.0f);
}

static void loadTrailFromDisk(const std::string& key, std::vector<TrailSeg>& out) {
    out.clear();
    std::ifstream in(getTrailFilePath(key), std::ios::binary);
    if (!in) return;
    in.seekg(0, std::ios::end);
    std::streamoff sz = in.tellg();
    if (sz <= 0) return;
    size_t count = (size_t)sz / sizeof(TrailSeg);
    if (count > 300000) count = 300000;
    in.seekg(0, std::ios::beg);
    std::vector<TrailSeg> raw(count);
    in.read((char*)raw.data(), (std::streamsize)(count * sizeof(TrailSeg)));
    out.reserve(count);
    for (const auto& s : raw) {
        if (isBedCoordValid(s.x0, s.y0) && isBedCoordValid(s.x1, s.y1) && s.z1 >= 0.0f && s.z1 <= 260.0f) {
            out.push_back(s);
        }
    }
}

static void appendTrailToDisk(const std::string& key, const TrailSeg& seg) {
    std::ofstream out(getTrailFilePath(key), std::ios::binary | std::ios::app);
    if (out) out.write((const char*)&seg, sizeof(TrailSeg));
}

static void recordLivePrintPosLocked(const TelemetrySnapshot& t) {
    if (!t.printing || !t.hasPos || t.sdByteTot == 0) return;
    float nx = (float)t.posX;
    float ny = (float)t.posY;
    float nz = (float)t.posZ;
    // Reject corrupted out-of-bed coordinates (e.g. from stepper count drift)
    if (!isBedCoordValid(nx, ny) || nz < 0.0f || nz > 260.0f) return;

    std::string key = makePrintKey(t.currentFile, t.sdByteTot);
    auto& v = g_app.vis;
    if (v.trailKey != key) {
        v.trailKey = key;
        v.hasLastPos = false;
        loadTrailFromDisk(key, v.liveTrail);
    }
    if (v.hasLastPos) {
        float dx = nx - v.lastX;
        float dy = ny - v.lastY;
        float dist = std::sqrt(dx * dx + dy * dy);
        double dE = t.posE - v.lastE;
        if (nz >= 0.02f && dist >= 0.25f && dist <= 180.0f &&
            (dE > 0.0005 || std::fabs(nz - v.lastZ) < 0.05f)) {
            TrailSeg seg = {v.lastX, v.lastY, v.lastZ, nx, ny, nz};
            v.liveTrail.push_back(seg);
            appendTrailToDisk(key, seg);
        }
    }
    v.lastX = nx;
    v.lastY = ny;
    v.lastZ = nz;
    v.lastE = t.posE;
    v.hasLastPos = true;
}

static std::string lookupSdRealName(const std::string& shortName) {
    std::string target = toUpperAscii(trimAscii(shortName));
    if (target.empty()) return "";
    std::filesystem::path f = getAppDataRoot() / L"cache" / L"sd_names.txt";
    std::ifstream in(f);
    if (!in) return "";
    std::string line, found;
    while (std::getline(in, line)) {
        size_t tab = line.find('\t');
        if (tab == std::string::npos) continue;
        if (toUpperAscii(trimAscii(line.substr(0, tab))) == target) {
            found = trimAscii(line.substr(tab + 1));
        }
    }
    return found;
}

static void saveSdRealName(const std::string& shortName, const std::string& realName) {
    std::string target = toUpperAscii(trimAscii(shortName));
    std::string cleanReal = trimAscii(realName);
    if (target.empty() || cleanReal.empty()) return;
    std::filesystem::path f = getAppDataRoot() / L"cache" / L"sd_names.txt";
    std::vector<std::string> lines;
    {
        std::ifstream in(f);
        std::string line;
        while (std::getline(in, line)) {
            size_t tab = line.find('\t');
            if (tab != std::string::npos && toUpperAscii(trimAscii(line.substr(0, tab))) == target) continue;
            if (!trimAscii(line).empty()) lines.push_back(line);
        }
    }
    if (lines.size() > 200) lines.erase(lines.begin(), lines.begin() + (lines.size() - 200));
    lines.push_back(target + "\t" + cleanReal);
    std::ofstream out(f, std::ios::trunc);
    for (const auto& l : lines) out << l << "\n";
}

// ============================================================================
// Marlin Response Parsers
// ============================================================================
static void parseResponseLines(const std::string& cmd, const std::vector<std::string>& lines) {
    bool meshChanged = false;
    bool sdChanged = false;
    bool fwCfgChanged = false;
    {
        std::lock_guard<std::mutex> lk(g_app.dataMutex);
        if (parseFirmwareConfigLines(cmd, lines, g_fwCfg)) fwCfgChanged = true;
        auto& t = g_app.telemetry;

        bool inMeshGrid = false;
        int meshRow = 0;
        MeshData tmpMesh = g_app.mesh;

        bool isM20 = (cmd.rfind("M20", 0) == 0);
        bool inSdList = false;
        std::vector<SdFileEntry> tmpSd;
        bool sawSdEnd = false;
        bool sawNoMedia = false;

        for (const auto& line : lines) {
            std::string low = toLowerAscii(line);

            // 0. M20 / M20 L SD file list
            if (isM20) {
                if (low.find("no media") != std::string::npos || low.find("no sd card") != std::string::npos) {
                    sawNoMedia = true;
                } else if (low.find("begin file list") != std::string::npos) {
                    inSdList = true;
                    continue;
                } else if (low.find("end file list") != std::string::npos) {
                    inSdList = false;
                    sawSdEnd = true;
                    continue;
                } else if (inSdList) {
                    std::string trimmed = trimAscii(line);
                    if (!trimmed.empty()) {
                        SdFileEntry entry;
                        size_t sp1 = trimmed.find(' ');
                        if (sp1 == std::string::npos) {
                            entry.shortName = trimmed;
                            entry.displayName = trimmed;
                        } else {
                            entry.shortName = trimAscii(trimmed.substr(0, sp1));
                            std::string rest = trimAscii(trimmed.substr(sp1 + 1));
                            size_t sp2 = rest.find(' ');
                            std::string tok2 = (sp2 == std::string::npos) ? rest : rest.substr(0, sp2);
                            bool allDigits = !tok2.empty() && std::all_of(tok2.begin(), tok2.end(),
                                [](unsigned char ch) { return ch >= '0' && ch <= '9'; });
                            if (allDigits) {
                                try { entry.sizeBytes = std::stoull(tok2); } catch (...) { entry.sizeBytes = 0; }
                                if (sp2 != std::string::npos) {
                                    std::string tail = trimAscii(rest.substr(sp2 + 1));
                                    entry.displayName = tail.empty() ? entry.shortName : tail;
                                } else {
                                    entry.displayName = entry.shortName;
                                }
                            } else {
                                size_t spLast = trimmed.find_last_of(' ');
                                entry.shortName = trimAscii(trimmed.substr(0, spLast));
                                entry.displayName = entry.shortName;
                                try { entry.sizeBytes = std::stoull(trimAscii(trimmed.substr(spLast + 1))); } catch (...) { entry.sizeBytes = 0; }
                            }
                        }
                        if (!entry.shortName.empty() && (hasGcodeExt(entry.shortName) || hasGcodeExt(entry.displayName))) {
                            tmpSd.push_back(std::move(entry));
                        }
                    }
                    continue;
                }
            }

            // 1. M105 temperatures & PWM
            if (line.find("T:") != std::string::npos && line.find("B:") != std::string::npos) {
                std::regex re("T:([0-9.]+)\\s*/([0-9.]+).*B:([0-9.]+)\\s*/([0-9.]+)");
                std::smatch m;
                if (std::regex_search(line, m, re)) {
                    t.nozCur = std::stod(m[1].str());
                    t.nozTar = std::stod(m[2].str());
                    t.bedCur = std::stod(m[3].str());
                    t.bedTar = std::stod(m[4].str());
                    t.hasTemps = true;
                }
                std::regex reP("@:(\\d+)\\s+B@:(\\d+)");
                if (std::regex_search(line, m, reP)) {
                    t.nozPwm = std::stoi(m[1].str());
                    t.bedPwm = std::stoi(m[2].str());
                }
                std::regex reF("FAN0@:(\\d+)");
                if (std::regex_search(line, m, reF)) {
                    t.fanPwm = std::stoi(m[1].str());
                }
            }

            // 2. M27 SD Printing Progress
            if (low.find("sd printing byte") != std::string::npos) {
                std::regex re("byte\\s+(\\d+)/(\\d+)");
                std::smatch m;
                if (std::regex_search(low, m, re)) {
                    t.printing = true;
                    t.sdByteCur = std::stoull(m[1].str());
                    t.sdByteTot = std::stoull(m[2].str());
                }
            } else if (low.find("not sd printing") != std::string::npos) {
                t.printing = false;
                t.sdByteCur = 0;
                t.sdByteTot = 0;
                t.currentFile.clear();
                t.printTime.clear();
            } else if (low.rfind("current file:", 0) == 0) {
                t.currentFile = trimAscii(line.substr(13));
            } else if (low.find("print time:") != std::string::npos) {
                size_t pos = low.find("print time:");
                t.printTime = trimAscii(line.substr(pos + 11));
            }

            // 3. M114 Position & Stepper Counts (Encoders)
            if (line.find("X:") != std::string::npos && line.find("Y:") != std::string::npos &&
                line.find("Z:") != std::string::npos && line.find("E:") != std::string::npos) {
                std::regex re("X:(-?[0-9.]+)\\s+Y:(-?[0-9.]+)\\s+Z:(-?[0-9.]+)\\s+E:(-?[0-9.]+)");
                std::smatch m;
                if (std::regex_search(line, m, re)) {
                    t.posX = std::stod(m[1].str());
                    t.posY = std::stod(m[2].str());
                    t.posZ = std::stod(m[3].str());
                    t.posE = std::stod(m[4].str());
                    t.hasPos = true;
                    if (t.printing) recordLivePrintPosLocked(t);
                }
                std::regex reC("Count\\s+X:(-?\\d+)\\s+Y:(-?\\d+)\\s+Z:(-?\\d+)");
                if (std::regex_search(line, m, reC)) {
                    t.cntX = std::stol(m[1].str());
                    t.cntY = std::stol(m[2].str());
                    t.cntZ = std::stol(m[3].str());
                }
            }

            // 4. M119 Endstops
            if (low.rfind("x_min:", 0) == 0) { t.endX = trimAscii(line.substr(6)); t.hasEndstops = true; }
            if (low.rfind("y_min:", 0) == 0) { t.endY = trimAscii(line.substr(6)); t.hasEndstops = true; }
            if (low.rfind("z_min:", 0) == 0) { t.endZ = trimAscii(line.substr(6)); t.hasEndstops = true; }
            if (low.rfind("z_probe:", 0) == 0) { t.endZ = trimAscii(line.substr(8)); t.hasEndstops = true; }
            if (low.rfind("filament:", 0) == 0) { t.endFil = trimAscii(line.substr(9)); t.hasEndstops = true; }

            // 4b. M8016 HX711 Strain Gauge
            if (low.find("hx711:") != std::string::npos) {
                size_t p = low.find("hx711:");
                std::string numStr = trimAscii(line.substr(p + 6));
                t.hxRaw = strtol(numStr.c_str(), nullptr, 10);
                t.hasHx = true;
                t.hxUnsupported = false;
                if (!t.hasHxTare) {
                    t.hxTare = t.hxRaw;
                    t.hasHxTare = true;
                }
            } else if (cmd == "M8016" && low.find("unknown command") != std::string::npos) {
                t.hxUnsupported = true;
            }

            // 5. M851 Z-Offset
            if (line.find("M851") != std::string::npos && line.find("Z") != std::string::npos) {
                std::regex re("Z(-?[0-9.]+)");
                std::smatch m;
                if (std::regex_search(line, m, re)) {
                    t.zOffset = std::stod(m[1].str());
                    t.hasZOffset = true;
                }
            }

            // 6. M115 Firmware info (extract clean Firmware Name + Machine Type so it never wraps/clips)
            if (line.find("FIRMWARE_NAME:") != std::string::npos) {
                auto extractField = [&](const std::string& key) -> std::string {
                    size_t p = line.find(key);
                    if (p == std::string::npos) return "";
                    p += key.size();
                    const char* stops[] = {" SOURCE_CODE_URL:", " PROTOCOL_VERSION:", " MACHINE_TYPE:",
                                           " EXTRUDER_COUNT:", " UUID:"};
                    size_t end = line.size();
                    for (const char* st : stops) {
                        size_t q = line.find(st, p);
                        if (q != std::string::npos && q < end) end = q;
                    }
                    return trimAscii(line.substr(p, end - p));
                };
                std::string fwName = extractField("FIRMWARE_NAME:");
                std::string mach   = extractField("MACHINE_TYPE:");
                if (fwName.find("IA4") != std::string::npos || fwName.find("IA5") != std::string::npos) {
                    t.hasRealtimeM114 = true;
                }
                if (!fwName.empty()) {
                    t.fwInfo = mach.empty() ? fwName : (fwName + "  |  " + mach);
                } else {
                    t.fwInfo = line;
                }
            }

            // 7. M420 V Bed Leveling Mesh 6x6
            if (low.find("bed leveling on") != std::string::npos) {
                tmpMesh.active = true;
                meshChanged = true;
            } else if (low.find("bed leveling off") != std::string::npos) {
                tmpMesh.active = false;
                meshChanged = true;
            }
            if (low.find("bilinear leveling grid:") != std::string::npos) {
                inMeshGrid = true;
                meshRow = 0;
                continue;
            }
            if (inMeshGrid) {
                // Row lines look like: " 0 -0.120 -0.050 +0.010 ..."
                std::istringstream iss(line);
                int rowIdx = -1;
                if (iss >> rowIdx && rowIdx >= 0 && rowIdx < 8) {
                    std::vector<double> vals;
                    double v = 0;
                    while (iss >> v) vals.push_back(v);
                    if (vals.size() >= 4 && vals.size() <= 8) {
                        tmpMesh.cols = (int)vals.size();
                        for (int c = 0; c < tmpMesh.cols; ++c) tmpMesh.values[rowIdx][c] = vals[c];
                        meshRow = std::max(meshRow, rowIdx + 1);
                        tmpMesh.rows = meshRow;
                        tmpMesh.valid = true;
                        meshChanged = true;
                    }
                }
            }
        }

        if (meshChanged) g_app.mesh = tmpMesh;
        if (isM20 && (sawSdEnd || sawNoMedia)) {
            std::reverse(tmpSd.begin(), tmpSd.end());
            // Apply any remembered real PC names from cache\sd_names.txt first
            for (auto& f : tmpSd) {
                std::string cached = lookupSdRealName(f.shortName);
                if (!cached.empty()) f.displayName = cached;
            }
            g_app.sdFiles = std::move(tmpSd);
            g_app.sdNoMedia = sawNoMedia;
            sdChanged = true;
        }

        // 8. M33 <shortName> Long Filename resolution (LONG_FILENAME_HOST_SUPPORT)
        if (cmd.rfind("M33 ", 0) == 0) {
            std::string reqShort = toUpperAscii(trimAscii(cmd.substr(4)));
            std::string resolvedLong;
            for (const auto& l : lines) {
                std::string tr = trimAscii(l);
                std::string lw = toLowerAscii(tr);
                if (tr.empty() || lw == "ok" || lw.rfind("ok ", 0) == 0 ||
                    lw.rfind("echo:", 0) == 0 || lw.find("error") != std::string::npos ||
                    lw.find("open failed") != std::string::npos || lw.find("unknown command") != std::string::npos) {
                    continue;
                }
                if (tr[0] == '/') tr = tr.substr(1);
                size_t sl = tr.find_last_of('/');
                if (sl != std::string::npos) tr = tr.substr(sl + 1);
                if (!tr.empty()) {
                    resolvedLong = tr;
                    break;
                }
            }
            if (!resolvedLong.empty()) {
                for (auto& f : g_app.sdFiles) {
                    if (toUpperAscii(f.shortName) == reqShort) {
                        if (f.displayName != resolvedLong) {
                            f.displayName = resolvedLong;
                            sdChanged = true;
                        }
                        break;
                    }
                }
            }
        }
    }

    // Queue silent M33 long-filename queries for any SD files not yet resolved
    if (cmd.rfind("M20", 0) == 0 && sdChanged && !g_app.uploading.load()) {
        std::vector<std::string> toResolve;
        {
            std::lock_guard<std::mutex> lk(g_app.dataMutex);
            if (!g_app.telemetry.printing) {
                for (const auto& f : g_app.sdFiles) {
                    if (f.displayName == f.shortName) {
                        toResolve.push_back(f.shortName);
                        if (toResolve.size() >= 40) break;
                    }
                }
            }
        }
        for (const auto& sn : toResolve) {
            enqueueCmd("M33 " + sn, false, 2000);
        }
    }

    if (g_app.hwnd && !g_app.stopWorker) {
        PostMessageW(g_app.hwnd, WM_APP_TELEMETRY, 0, 0);
        if (meshChanged) PostMessageW(g_app.hwnd, WM_APP_MESH_UPDATED, 0, 0);
        if (sdChanged) PostMessageW(g_app.hwnd, WM_APP_SD_UPDATED, 0, 0);
        if (fwCfgChanged) PostMessageW(g_app.hwnd, WM_APP_FWCFG_UPDATED, 0, 0);
    }
}

// Forward declarations for G-code cache map persistence
static void saveGcodeMap(const std::string& key, const std::wstring& path);
static void saveLastGcodeDir(const std::wstring& dir);

static void postUploadProgress(const UploadProgressMsg& up) {
    if (!g_app.hwnd || g_app.stopWorker) return;
    PostMessageW(g_app.hwnd, WM_APP_UPLOAD_PROGRESS, 0, (LPARAM)new UploadProgressMsg(up));
}

// Fast Marlin M28 3-line pipelined upload WITHOUT modifying any G-code command,
// followed by verification and automatic M23+M24 print start!
static void runFastSdUploadInWorker(const std::wstring& localPath, const std::string& sdName) {
    struct UploadGuard {
        UploadGuard() {
            if (g_cfg.keepAwake) SetThreadExecutionState(ES_CONTINUOUS | ES_SYSTEM_REQUIRED);
        }
        ~UploadGuard() {
            SetThreadExecutionState(ES_CONTINUOUS);
            g_app.uploading = false;
            g_app.cancelUpload = false;
            if (g_app.hwnd && !g_app.stopWorker)
                PostMessageW(g_app.hwnd, WM_APP_UPLOAD_DONE, 0, 0);
        }
    } guard;

    postLog(L"[Procesar] Preparando subida sin modificar G-code: " + localPath + L" -> SD:/" + utf8ToWide(sdName));
    postStatus(L"Leyendo archivo G-code...");

    std::vector<std::string> commands;
    commands.reserve(120000);
    uint64_t rawBytes = 0;
    {
        std::ifstream ifs(localPath, std::ios::binary);
        if (!ifs) {
            postLog(L"[Error] No se pudo abrir el archivo local.");
            return;
        }
        ifs.seekg(0, std::ios::end);
        rawBytes = (uint64_t)ifs.tellg();
        ifs.seekg(0, std::ios::beg);

        std::string rawLine;
        while (std::getline(ifs, rawLine)) {
            if (!rawLine.empty() && rawLine.back() == '\r') rawLine.pop_back();
            // Strip only ';...' comments (ignored by Marlin and long thumbnails overflow Marlin's 96-byte MAX_CMD_SIZE).
            // Every G-code command itself is preserved 100% verbatim without modifying any coordinate or value!
            size_t semi = rawLine.find(';');
            if (semi != std::string::npos) rawLine.resize(semi);
            std::string clean = trimAscii(rawLine);
            if (clean.empty()) continue;

            std::string up = toUpperAscii(clean);
            if (up.rfind("M28", 0) == 0 || up.rfind("M29", 0) == 0) continue;
            // Respect Marlin MAX_CMD_SIZE=96 (reserve room for "N9999999 *255\n")
            if (clean.size() > 78) {
                if (up.rfind("M486", 0) == 0 || up.rfind("M117", 0) == 0) continue;
            }
            commands.push_back(std::move(clean));
        }
    }

    if (commands.empty()) {
        postLog(L"[Error] El archivo no contiene comandos G-code validos.");
        return;
    }

    if (!g_app.connected || g_app.cancelUpload || g_app.stopWorker) return;

    // Clear any pending idle telemetry commands so nothing leaks into M28
    {
        std::lock_guard<std::mutex> lk(g_app.queueMutex);
        g_app.cmdQueue.clear();
    }

    std::vector<std::string> respLines;
    bool disc = false;
    g_app.serial.sendCommand("M21", respLines, 4000, &disc);
    if (disc) return;
    if (!g_app.serial.sendCommand("M110 N0", respLines, 4000, &disc)) {
        postLog(L"[Error] Fallo al sincronizar protocolo M110 N0.");
        return;
    }

    g_app.serial.writeRaw("M28 " + sdName + "\n");
    bool opened = false;
    auto openDeadline = std::chrono::steady_clock::now() + std::chrono::seconds(8);
    while (std::chrono::steady_clock::now() < openDeadline) {
        std::string l;
        bool disconn = false;
        if (g_app.serial.readLine(l, 200, &disconn)) {
            std::string low = toLowerAscii(trimAscii(l));
            if (low.find("open failed") != std::string::npos) {
                postLog(L"[Error] La impresora no pudo crear el archivo en la SD: " + utf8ToWide(l));
                return;
            }
            if (low.find("writing to file") != std::string::npos) opened = true;
            if (opened && (low == "ok" || low.rfind("ok ", 0) == 0)) break;
        } else if (disconn) {
            postLog(L"[Error] Cable USB desconectado durante M28.");
            g_app.serial.close();
            g_app.connected = false;
            PostMessageW(g_app.hwnd, WM_APP_CONN_CHANGED, 0, 0);
            return;
        }
    }
    if (!opened) {
        postLog(L"[Error] La impresora no confirmo 'Writing to file'. Revisa la tarjeta SD.");
        return;
    }

    wchar_t startMsg[256];
    swprintf_s(startMsg, L"[Procesar] Subiendo %zu lineas intactas (%s) via pipeline rapido -> SD:/%S...",
               commands.size(), formatBytes(rawBytes).c_str(), sdName.c_str());
    postLog(startMsg);
    postStatus(L"Subiendo a SD (pipeline rapido, sin modificar G-code): " + utf8ToWide(sdName));

    auto tStart = std::chrono::steady_clock::now();
    auto tLastUi = tStart;
    auto tLastResp = tStart;
    uint64_t bytesSent = 0;
    int resends = 0;
    int consecutiveResends = 0;
    size_t totalLines = commands.size();
    size_t nextToSend = 0;
    size_t acked = 0;
    std::vector<std::pair<size_t, size_t>> inFlight;
    size_t maxWindow = 3;
    size_t maxBytesInFlight = 112;
    bool aborted = false;
    bool usbLost = false;
    std::wstring abortReason;

    while (acked < totalLines) {
        if (g_app.cancelUpload || g_app.stopWorker) {
            aborted = true;
            break;
        }

        while (nextToSend < totalLines && inFlight.size() < maxWindow) {
            size_t lineNum = nextToSend + 1;
            std::string payload = "N" + std::to_string(lineNum) + " " + commands[nextToSend];
            uint8_t chk = marlinChecksum(payload);
            std::string pkt = payload + "*" + std::to_string((int)chk) + "\n";

            size_t curBytes = 0;
            for (const auto& p : inFlight) curBytes += p.second;
            if (!inFlight.empty() && curBytes + pkt.size() > maxBytesInFlight) break;

            if (!g_app.serial.writeRaw(pkt)) {
                abortReason = L"Cable USB desconectado o fallo de escritura serial.";
                usbLost = true;
                aborted = true;
                break;
            }
            bytesSent += pkt.size();
            inFlight.push_back({lineNum, pkt.size()});
            nextToSend++;
        }
        if (aborted) break;

        std::string resp;
        bool disconn = false;
        if (!g_app.serial.readLine(resp, 50, &disconn)) {
            if (disconn) {
                abortReason = L"Se desconecto el cable USB de la impresora.";
                usbLost = true;
                aborted = true;
                break;
            }
            auto now = std::chrono::steady_clock::now();
            if (std::chrono::duration_cast<std::chrono::seconds>(now - tLastResp).count() > 15) {
                abortReason = L"Tiempo de espera agotado (15s) esperando respuesta.";
                aborted = true;
                break;
            }
            continue;
        }

        tLastResp = std::chrono::steady_clock::now();
        std::string t = trimAscii(resp);
        if (t.empty()) continue;
        std::string low = toLowerAscii(t);

        if (low.find("error writing") != std::string::npos ||
            low.find("sd write") != std::string::npos ||
            low.find("media removed") != std::string::npos ||
            low.find("no media") != std::string::npos) {
            abortReason = L"Error de escritura en SD (llena o desconectada): " + utf8ToWide(t);
            aborted = true;
            break;
        }

        if (low.rfind("resend:", 0) == 0 || low.find("rs:") != std::string::npos) {
            size_t pos = low.find("resend:");
            if (pos != std::string::npos) pos += 7;
            else {
                pos = low.find("rs:");
                if (pos != std::string::npos) pos += 3;
            }
            if (pos != std::string::npos) {
                while (pos < low.size() && low[pos] == ' ') ++pos;
                size_t target = (size_t)strtoull(low.c_str() + pos, nullptr, 10);
                resends++;
                consecutiveResends++;
                if (consecutiveResends > 15) {
                    abortReason = L"Demasiados reenvios consecutivos en linea " + std::to_wstring(target) + L".";
                    aborted = true;
                    break;
                }
                if (resends >= 5) { maxWindow = 1; maxBytesInFlight = 64; }
                else if (resends >= 2) { maxWindow = 2; maxBytesInFlight = 84; }
                g_app.serial.drain(120);
                inFlight.clear();
                size_t idx = (target > 0) ? (target - 1) : 0;
                if (idx >= totalLines) idx = totalLines - 1;
                nextToSend = idx;
                acked = idx;
            }
            continue;
        }

        if (low.rfind("error:", 0) == 0) continue;

        if (low == "ok" || low.rfind("ok ", 0) == 0) {
            if (!inFlight.empty()) inFlight.erase(inFlight.begin());
            acked++;
            consecutiveResends = 0;
        }

        auto now = std::chrono::steady_clock::now();
        if (std::chrono::duration_cast<std::chrono::milliseconds>(now - tLastUi).count() >= 300 ||
            acked == totalLines) {
            double elapsed = std::max(0.01, std::chrono::duration<double>(now - tStart).count());
            UploadProgressMsg up;
            up.percent = (double)acked * 100.0 / (double)totalLines;
            up.doneLines = acked;
            up.totalLines = totalLines;
            up.kbPerSec = ((double)bytesSent / 1024.0) / elapsed;
            up.etaSec = (acked > 0) ? (int)((elapsed / (double)acked) * (double)(totalLines - acked)) : 0;
            up.resends = resends;
            up.sdName = utf8ToWide(sdName);
            postUploadProgress(up);
            tLastUi = now;
        }
    }

    if (usbLost) {
        playEventSound(ALERT_ERROR_TEMP, true);
        postLog(L"[ERROR] " + abortReason);
        postStatus(L"Conexion USB perdida");
        g_app.serial.close();
        g_app.connected = false;
        PostMessageW(g_app.hwnd, WM_APP_CONN_CHANGED, 0, 0);
        return;
    }

    if (aborted) {
        if (!abortReason.empty()) postLog(L"[ERROR] " + abortReason);
        g_app.serial.drain(220);
    }

    bool closedOk = false;
    for (int attempt = 0; attempt < 2 && !closedOk; ++attempt) {
        g_app.serial.writeRaw("M29\n");
        auto m29Deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(1800);
        while (std::chrono::steady_clock::now() < m29Deadline) {
            std::string l;
            if (g_app.serial.readLine(l, 100)) {
                std::string low = toLowerAscii(trimAscii(l));
                if (low.find("done saving file") != std::string::npos) {
                    closedOk = true;
                    break;
                }
            }
        }
    }
    g_app.serial.drain(150);

    if (aborted) {
        std::vector<std::string> delLines;
        g_app.serial.sendCommand("M30 " + sdName, delLines, 5000);
        postLog(L"[Cancelado] Subida cancelada y archivo residual eliminado de la SD (" + utf8ToWide(sdName) + L").");
        postStatus(L"Subida cancelada");
        std::vector<std::string> m20Lines;
        if (g_app.serial.sendCommand("M20 L", m20Lines, 10000)) parseResponseLines("M20 L", m20Lines);
        return;
    }

    // Refresh SD list and verify written size
    std::vector<std::string> m20Lines;
    if (g_app.serial.sendCommand("M20 L", m20Lines, 10000)) {
        parseResponseLines("M20 L", m20Lines);
    }

    uint64_t writtenSize = 0;
    bool foundOnSd = false;
    {
        std::lock_guard<std::mutex> lk(g_app.dataMutex);
        std::string upSd = toUpperAscii(sdName);
        for (const auto& f : g_app.sdFiles) {
            if (toUpperAscii(f.shortName) == upSd) {
                foundOnSd = true;
                writtenSize = f.sizeBytes;
                break;
            }
        }
    }

    double totalSec = std::chrono::duration<double>(std::chrono::steady_clock::now() - tStart).count();
    if (!foundOnSd || writtenSize == 0) {
        postLog(L"[ALERTA] El archivo no aparece o quedo en 0 bytes en la SD. Revisa espacio libre.");
        postStatus(L"Error de verificacion en SD");
        return;
    }

    wchar_t doneMsg[256];
    swprintf_s(doneMsg, L"[Procesar] COMPLETADO y VERIFICADO: %S (%s en SD) en %dm %02ds (Reenvios: %d).",
               sdName.c_str(), formatBytes(writtenSize).c_str(),
               (int)totalSec / 60, (int)totalSec % 60, resends);
    postLog(doneMsg);

    // Pre-link local G-code file in cache & remember real filename for the SD list!
    std::filesystem::path lp(localPath);
    if (lp.has_parent_path()) saveLastGcodeDir(lp.parent_path().wstring());
    saveSdRealName(sdName, wideToUtf8(lp.filename().wstring()));
    saveGcodeMap(makePrintKey(sdName, writtenSize), localPath);
    saveGcodeMap(makePrintKey("/" + sdName, writtenSize), localPath);

    // Auto-start printing by default!
    playEventSound(ALERT_UPLOAD_DONE);
    postLog(L"[Procesar] Iniciando impresion automaticamente desde SD: " + utf8ToWide(sdName) + L"...");
    postStatus(L"Iniciando impresion: " + utf8ToWide(sdName));
    std::vector<std::string> pLines;
    g_app.serial.sendCommand("M23 " + sdName, pLines, 5000);
    g_app.serial.sendCommand("M24", pLines, 5000);
    enqueueCmd("M27", false, 3000);
    enqueueCmd("M27 C", false, 3000);
    enqueueCmd("M105", false, 3000);
    enqueueCmd("M114", false, 2500);
}

// Point-by-point live 6x6 leveling using Marlin G30 + M421:
// - Lights up every single colored square live as the CR-Touch probes it (1/36..36/36)
// - Stops cleanly in <2s on 1 click (ZERO M410 hang, ZERO echo:busy: processing lockup!)
// - Only writes to EEPROM (M500) if all 36/36 points finish cleanly
static void runLiveLevel6x6InWorker() {
    struct LevelGuard {
        ~LevelGuard() {
            g_app.levelingInProgress = false;
            g_app.cancelLeveling = false;
            if (g_app.hwnd && !g_app.stopWorker) {
                PostMessageW(g_app.hwnd, WM_APP_MESH_UPDATED, 0, 0);
                PostMessageW(g_app.hwnd, WM_APP_TELEMETRY, 0, 0);
            }
        }
    } guard;

    {
        std::lock_guard<std::mutex> lk(g_app.queueMutex);
        g_app.cmdQueue.clear();
    }

    auto checkDisc = [&](bool disc) -> bool {
        if (!disc) return false;
        g_app.serial.close();
        g_app.connected = false;
        g_app.homed = false;
        playEventSound(ALERT_ERROR_TEMP, true);
        postLog(L"[Desconexion] Se perdio la conexion USB durante la nivelacion.");
        postStatus(L"Cable USB desconectado");
        PostMessageW(g_app.hwnd, WM_APP_CONN_CHANGED, 0, 0);
        return true;
    };

    std::vector<std::string> resp;
    bool disc = false;

    postLog(L"[Nivelacion] Iniciando Home (G28) antes del sondeo 6x6 en vivo...");
    postStatus(L"Nivelando 6x6: haciendo Home (G28)...");
    if (!g_app.serial.sendCommand("G28", resp, 35000, &disc)) {
        if (checkDisc(disc)) return;
        postLog(L"[Error] G28 no respondio a tiempo.");
        return;
    }
    g_app.homed = true;

    if (g_app.cancelLeveling.load() || g_app.stopWorker) {
        postLog(L"[Nivelacion] Detenida por el usuario tras Home.");
        postStatus(L"Nivelacion detenida");
        return;
    }

    g_app.serial.sendCommand("M420 S0", resp, 3000, &disc);
    if (checkDisc(disc)) return;

    // Query real M851 X/Y probe offsets so our 6x6 grid matches Marlin G29's exact reachable bounds
    double offX = -24.25, offY = -15.0;
    if (g_app.serial.sendCommand("M851", resp, 3000, &disc)) {
        std::regex reOff("X\\s*(-?[0-9.]+)\\s+Y\\s*(-?[0-9.]+)");
        for (const auto& l : resp) {
            std::smatch m;
            if (std::regex_search(l, m, reOff)) {
                try {
                    offX = std::stod(m[1].str());
                    offY = std::stod(m[2].str());
                } catch (...) {}
                break;
            }
        }
    }
    if (checkDisc(disc)) return;

    // Exact Marlin probe bounds (auto via M851 or user-configured custom limits)
    double xMin = std::max(3.0, -13.0 + offX);
    double xMax = std::min(207.0, 220.0 + offX);
    double yMin = std::max(3.0, -15.0 + offY);
    double yMax = std::min(207.0, 227.0 + offY);
    if (!g_cfg.levelBoundsAuto) {
        xMin = g_cfg.levelMinX;
        xMax = g_cfg.levelMaxX;
        yMin = g_cfg.levelMinY;
        yMax = g_cfg.levelMaxY;
    }

    g_app.serial.sendCommand("G90", resp, 3000, &disc);
    if (checkDisc(disc)) return;
    g_app.serial.sendCommand("G0 Z10 F600", resp, 8000, &disc);
    if (checkDisc(disc)) return;

    double measured[6][6] = {};
    bool allOk = true;
    int ptNum = 0;

    for (int r = 0; r < 6 && allOk; ++r) {
        bool leftToRight = (r % 2 == 0);
        for (int step = 0; step < 6; ++step) {
            if (g_app.cancelLeveling.load() || g_app.stopWorker) {
                allOk = false;
                break;
            }
            int c = leftToRight ? step : (5 - step);
            ptNum++;

            {
                std::lock_guard<std::mutex> lk(g_app.dataMutex);
                g_app.levelingPtCur = ptNum;
                g_app.levelingPtTot = 36;
                g_app.levelingActiveCol = c;
                g_app.levelingActiveRow = r;
            }
            wchar_t sb[128];
            swprintf_s(sb, L"Nivelando 6x6 en vivo: midiendo punto %d / 36 (Col %d, Fila %d)...", ptNum, c, r);
            postStatus(sb);
            if (g_app.hwnd && !g_app.stopWorker) PostMessageW(g_app.hwnd, WM_APP_MESH_UPDATED, 0, 0);

            double px = xMin + (double)c * ((xMax - xMin) / 5.0);
            double py = yMin + (double)r * ((yMax - yMin) / 5.0);
            char cmd[64];
            snprintf(cmd, sizeof(cmd), "G30 X%.2f Y%.2f E1", px, py);

            if (!g_app.serial.sendCommand(cmd, resp, 25000, &disc)) {
                if (checkDisc(disc)) return;
                postLog(L"[Error] Tiempo de espera agotado midiendo el punto con CR-Touch.");
                allOk = false;
                break;
            }

            bool gotZ = false;
            double bz = 0.0;
            std::regex re("Bed\\s+X:\\s*(-?[0-9.]+)\\s+Y:\\s*(-?[0-9.]+)\\s+Z:\\s*(-?[0-9.]+)");
            for (const auto& l : resp) {
                std::smatch m;
                if (std::regex_search(l, m, re)) {
                    bz = std::stod(m[3].str());
                    gotZ = true;
                    break;
                }
            }
            if (!gotZ) {
                postLog(L"[Error] El CR-Touch no devolvio lectura Z en este punto.");
                allOk = false;
                break;
            }

            measured[r][c] = bz;
            {
                std::lock_guard<std::mutex> lk(g_app.dataMutex);
                g_app.mesh.cols = 6;
                g_app.mesh.rows = 6;
                g_app.mesh.values[r][c] = bz;
                g_app.mesh.valid = true;
                g_app.meshProbedMask[r][c] = true;
                g_app.levelingActiveCol = c;
                g_app.levelingActiveRow = r;
            }
            wchar_t logLine[128];
            swprintf_s(logLine, L"  [Nivel %d/36] Col %d, Fila %d (X=%.1f, Y=%.1f) -> Z = %+.3f mm",
                       ptNum, c, r, px, py, bz);
            postLog(logLine);
            if (g_app.hwnd && !g_app.stopWorker) PostMessageW(g_app.hwnd, WM_APP_MESH_UPDATED, 0, 0);
        }
    }

    if (!allOk) {
        postLog(L"[Nivelacion] Detenida limpiamente. Subiendo Z y restaurando malla guardada (M501)...");
        postStatus(L"Nivelacion detenida (malla anterior conservada)");
        g_app.serial.sendCommand("G90", resp, 3000, &disc);
        if (!disc) {
            char liftCmd[48];
            snprintf(liftCmd, sizeof(liftCmd), "G0 Z%.1f F%d", g_cfg.meshAbortLiftZ, g_cfg.jogFeedZ);
            g_app.serial.sendCommand(liftCmd, resp, 8000, &disc);
        }
        if (!disc) g_app.serial.sendCommand("M501", resp, 4000, &disc);
        if (!disc && g_app.serial.sendCommand("M420 V", resp, 6000, &disc)) parseResponseLines("M420 V", resp);
        return;
    }

    // All 36 points measured! Write complete mesh into Marlin (M421), enable (M420 S1) and save (M500)
    postStatus(L"Guardando malla 6x6 en EEPROM (M500)...");
    for (int r = 0; r < 6; ++r) {
        for (int c = 0; c < 6; ++c) {
            char m421[64];
            snprintf(m421, sizeof(m421), "M421 I%d J%d Z%.3f", c, r, measured[r][c]);
            g_app.serial.sendCommand(m421, resp, 3000, &disc);
            if (checkDisc(disc)) return;
        }
    }
    g_app.serial.sendCommand("M420 S1", resp, 3000, &disc);
    if (checkDisc(disc)) return;
    bool invalidMesh = false;
    for (const auto& l : resp) {
        if (l.find("Invalid mesh") != std::string::npos) { invalidMesh = true; break; }
    }
    if (invalidMesh) {
        postLog(L"[Aviso] La EEPROM estaba vacia sin grilla base. Ejecuta G29 una sola vez en consola tras M502.");
    }
    g_app.serial.sendCommand("M500", resp, 5000, &disc);
    if (checkDisc(disc)) return;
    g_app.serial.sendCommand("G90", resp, 3000, &disc);
    g_app.serial.sendCommand("G0 Z10 F600", resp, 8000, &disc);
    if (g_app.serial.sendCommand("M420 V", resp, 6000, &disc)) parseResponseLines("M420 V", resp);

    playEventSound(ALERT_UPLOAD_DONE);
    postLog(L"[Nivelacion] 36/36 puntos completados, activados (M420 S1) y guardados en EEPROM (M500)!");
    postStatus(L"Nivelacion 6x6 completada y guardada!");
}

// ============================================================================
// Dedicated Serial Worker Loop
// ============================================================================
static void serialWorkerMain() {
    auto lastPoll = std::chrono::steady_clock::now() - std::chrono::seconds(10);
    int pollCycle = 0;

    while (!g_app.stopWorker) {
        // Handle live 6x6 point-by-point leveling ("Nivelar 6x6")
        if (g_app.reqLevel6x6.exchange(false)) {
            if (g_app.connected) {
                runLiveLevel6x6InWorker();
                lastPoll = std::chrono::steady_clock::now() - std::chrono::seconds(10);
            } else {
                g_app.levelingInProgress = false;
                g_app.cancelLeveling = false;
                PostMessageW(g_app.hwnd, WM_APP_MESH_UPDATED, 0, 0);
            }
            continue;
        }

        // Handle fast SD upload ("Procesar") — pauses polling so zero telemetry leaks into M28!
        if (g_app.reqUpload.exchange(false)) {
            std::wstring lp;
            std::string sn;
            {
                std::lock_guard<std::mutex> lk(g_app.dataMutex);
                lp = g_app.uploadLocalPath;
                sn = g_app.uploadSdName;
            }
            if (g_app.connected && !lp.empty() && !sn.empty()) {
                runFastSdUploadInWorker(lp, sn);
                lastPoll = std::chrono::steady_clock::now() - std::chrono::seconds(10);
            } else {
                g_app.uploading = false;
                PostMessageW(g_app.hwnd, WM_APP_UPLOAD_DONE, 0, 0);
            }
            continue;
        }

        // Handle disconnect request
        if (g_app.reqDisconnect.exchange(false)) {
            g_app.serial.close();
            g_app.connected = false;
            g_app.homed = false;
            {
                std::lock_guard<std::mutex> lk(g_app.queueMutex);
                g_app.cmdQueue.clear();
            }
            postLog(L"Desconectado de la impresora.");
            postStatus(L"Desconectado");
            PostMessageW(g_app.hwnd, WM_APP_CONN_CHANGED, 0, 0);
        }

        // Handle connect request
        if (g_app.reqConnect.exchange(false)) {
            std::wstring port;
            {
                std::lock_guard<std::mutex> lk(g_app.dataMutex);
                port = g_app.targetComPort;
            }
            int baud = g_cfg.baudRate;
            wchar_t connSt[128];
            swprintf_s(connSt, L"Conectando a %s (%d baudios)...", port.c_str(), baud);
            postStatus(connSt);
            postLog(L"Conectando a " + port + L"...");

            DWORD err = 0;
            if (!g_app.serial.open(port, (DWORD)baud, &err)) {
                wchar_t buf[160];
                if (err == ERROR_ACCESS_DENIED)
                    swprintf_s(buf, L"[Error] %s esta ocupado (cierra Ender3_SD_Manager si esta abierto).", port.c_str());
                else
                    swprintf_s(buf, L"[Error] No se pudo abrir %s (codigo %lu).", port.c_str(), err);
                postLog(buf);
                postStatus(L"Error de conexion en " + port);
                PostMessageW(g_app.hwnd, WM_APP_CONN_CHANGED, 0, 0);
                continue;
            }

            Sleep(1600);
            g_app.serial.drain(400);

            std::vector<std::string> lines;
            bool disc = false;
            bool ok = g_app.serial.sendCommand("M105", lines, 3500, &disc);
            if (!ok && !disc) {
                Sleep(1000);
                ok = g_app.serial.sendCommand("M105", lines, 3500, &disc);
            }
            if (!ok) {
                g_app.serial.close();
                postLog(L"[Error] La impresora no respondio en " + port + L". Verifica que este encendida.");
                postStatus(L"Sin respuesta en " + port);
                PostMessageW(g_app.hwnd, WM_APP_CONN_CHANGED, 0, 0);
                continue;
            }

            g_app.connected = true;
            parseResponseLines("M105", lines);

            // Check immediately whether printer is currently printing before sending any idle queries
            std::vector<std::string> m27Lines;
            bool m27Disc = false;
            g_app.serial.sendCommand("M27", m27Lines, 3000, &m27Disc);
            parseResponseLines("M27", m27Lines);

            bool alreadyPrinting = false;
            {
                std::lock_guard<std::mutex> lk(g_app.dataMutex);
                alreadyPrinting = g_app.telemetry.printing;
            }

            postLog(L"Conectado correctamente a Ender 3 V3 SE en " + port + L" @ 115200.");
            postStatus(alreadyPrinting
                ? (L"Conectado (" + port + L") — IMPRIMIENDO (solo lectura + ajustes seguros en Imprimir)")
                : (L"Conectado: " + port + L" @ 115200"));
            PostMessageW(g_app.hwnd, WM_APP_CONN_CHANGED, 1, 0);

            if (alreadyPrinting) {
                postLog(L"[Seguridad] Impresion en curso detectada: modo solo lectura activado (solo pestana Imprimir habilitada).");
                enqueueCmd("M115", false, 3000);
                enqueueCmd("M27 C", false, 3000);
                enqueueCmd("M31", false, 3000);
                enqueueCmd("M114", false, 2500);
                PostMessageW(g_app.hwnd, WM_APP_SWITCH_TAB, 4, 0);
            } else {
                // Initial idle queries: Firmware info, Z-offset, Mesh, Position, Endstops, HX711, SD list
                enqueueCmd("M115", false, 3000);
                enqueueCmd("M851", false, 3000);
                enqueueCmd("M420 V", false, 5000);
                enqueueCmd("M114", false, 3000);
                enqueueCmd("M119", false, 3000);
                enqueueCmd("M8016", false, 2000);
                enqueueCmd("M21", false, 4000);
                enqueueCmd("M20 L", false, 10000);
            }
            lastPoll = std::chrono::steady_clock::now();
        }

        if (!g_app.connected) {
            std::unique_lock<std::mutex> lk(g_app.queueMutex);
            g_app.queueCv.wait_for(lk, std::chrono::milliseconds(150));
            continue;
        }

        // Pop next user/queued command
        QueuedCmd qcmd;
        bool hasCmd = false;
        {
            std::unique_lock<std::mutex> lk(g_app.queueMutex);
            if (g_app.cmdQueue.empty()) {
                g_app.queueCv.wait_for(lk, std::chrono::milliseconds(150));
            }
            if (!g_app.cmdQueue.empty()) {
                qcmd = std::move(g_app.cmdQueue.front());
                g_app.cmdQueue.pop_front();
                hasCmd = true;
            }
        }

        if (hasCmd) {
            if (qcmd.echoToLog) postLog(L">>> " + utf8ToWide(qcmd.cmd));
            std::vector<std::string> resp;
            bool disc = false;
            g_app.serial.sendCommand(qcmd.cmd, resp, qcmd.timeoutMs, &disc);
            if (disc) {
                bool wasPrn = false;
                {
                    std::lock_guard<std::mutex> lk(g_app.dataMutex);
                    wasPrn = g_app.telemetry.printing;
                }
                g_app.serial.close();
                g_app.connected = false;
                g_app.homed = false;
                g_app.levelingInProgress = false;
                g_app.cancelLeveling = false;
                if (wasPrn) playEventSound(ALERT_ERROR_TEMP, true);
                postLog(L"[Desconexion] Se perdio la conexion USB con la impresora.");
                postStatus(L"Cable USB desconectado");
                PostMessageW(g_app.hwnd, WM_APP_CONN_CHANGED, 0, 0);
                continue;
            }
            if (qcmd.echoToLog) {
                for (const auto& l : resp) postLog(L"  < " + utf8ToWide(l));
            }
            parseResponseLines(qcmd.cmd, resp);
            continue;
        }

        // Periodic live telemetry polling — uses configurable frequencies from Settings!
        auto now = std::chrono::steady_clock::now();
        bool prnNow = false;
        {
            std::lock_guard<std::mutex> lk(g_app.dataMutex);
            prnNow = g_app.telemetry.printing;
        }
        int pollMs = (g_app.currentTabAtomic.load() == 3 && !prnNow)
            ? g_cfg.pollSensorMs
            : (prnNow ? g_cfg.pollPrintMs : g_cfg.pollIdleMs);
        pollMs = std::clamp(pollMs, 200, 5000);
        if (std::chrono::duration_cast<std::chrono::milliseconds>(now - lastPoll).count() >= pollMs) {
            lastPoll = now;
            pollCycle++;

            bool isPrinting = false;
            bool hxUnsup = false;
            bool needFileName = false;
            {
                std::lock_guard<std::mutex> lk(g_app.dataMutex);
                isPrinting = g_app.telemetry.printing;
                hxUnsup = g_app.telemetry.hxUnsupported;
                needFileName = isPrinting && g_app.telemetry.currentFile.empty();
            }

            if (g_app.currentTabAtomic.load() == 3 && !isPrinting) {
                if (!hxUnsup) enqueueCmd("M8016", false, 2000);
                if (pollCycle % 3 == 0) {
                    enqueueCmd("M105", false, 2500);
                    enqueueCmd("M114", false, 2500);
                    enqueueCmd("M119", false, 2500);
                }
            } else if (isPrinting) {
                // Fast 1s live print sync: M27 (byte progress) + plain M114 (exact drift-free logical XYZ!
                // Never use M114 R here: Creality Marlin INPUT_SHAPING causes stepper count_position XY drift!)
                enqueueCmd("M27", false, 2500);
                enqueueCmd("M114", false, 2500);
                if (pollCycle % 2 == 0) {
                    enqueueCmd("M105", false, 2500);
                }
                if (needFileName || pollCycle % 4 == 0) {
                    enqueueCmd("M27 C", false, 2500);
                    enqueueCmd("M31", false, 2500);
                }
            } else {
                enqueueCmd("M105", false, 2500);
                enqueueCmd("M27", false, 2500);
                if (pollCycle % 4 == 0) {
                    enqueueCmd("M114", false, 2500);
                }
            }
        }
    }

    g_app.serial.close();
}

// ============================================================================
// Custom 6x6 Bed Mesh Heatmap Canvas (GDI)
// ============================================================================
// Exact Creality Ender-3 V3 SE leveling color table from dwin.h / dwin.cpp:
//   |Z| <= 0.50 mm -> Verde    (Flat_Color       0x7FE0 = RGB(123,255,0))
//   |Z| <= 1.00 mm -> Azul     (Relatively_Flat  0x1C9F = RGB(25,146,255))
//   |Z| <= 2.00 mm -> Amarillo (Slope_Small      0xFFE0 = RGB(255,255,0))
//   |Z| >  2.00 mm -> Rojo     (Slope_Big        0xF800 = RGB(255,40,40))
struct CrealityCellColors {
    COLORREF accent; // Border & text color (exact Creality DWIN color)
    COLORREF fill;   // Subtle dark-tinted interior for high readability & instant visual scan
};

static CrealityCellColors meshValueToCrealityColors(double v) {
    double a = std::fabs(v);
    if (a > g_cfg.meshThrBig)  return { g_cfg.colMeshSlopeBig,   darkenAccent(g_cfg.colMeshSlopeBig) };
    if (a > g_cfg.meshThrRel)  return { g_cfg.colMeshSlopeSmall, darkenAccent(g_cfg.colMeshSlopeSmall) };
    if (a > g_cfg.meshThrFlat) return { g_cfg.colMeshRelFlat,    darkenAccent(g_cfg.colMeshRelFlat) };
    return                            { g_cfg.colMeshFlat,       darkenAccent(g_cfg.colMeshFlat) };
}

static void getMeshGridLayout(const RECT& rc, const MeshData& m, int& startX, int& startY, int& cellW, int& cellH) {
    int pad = 20;
    int w = rc.right - rc.left - pad * 2;
    int h = rc.bottom - rc.top - pad * 2;
    cellW = std::max(36, w / std::max(1, m.cols));
    cellH = std::max(24, h / std::max(1, m.rows));
    startX = (rc.right - cellW * m.cols) / 2;
    startY = (rc.bottom - cellH * m.rows) / 2;
}

static void getMeshPhysicalXY(int col, int row, int cols, int rows, double& outX, double& outY) {
    double xMin = g_cfg.levelBoundsAuto ? 3.0    : g_cfg.levelMinX;
    double xMax = g_cfg.levelBoundsAuto ? 195.75 : g_cfg.levelMaxX;
    double yMin = g_cfg.levelBoundsAuto ? 3.0    : g_cfg.levelMinY;
    double yMax = g_cfg.levelBoundsAuto ? 207.0  : g_cfg.levelMaxY;
    double fx = (cols > 1) ? (double)col / (double)(cols - 1) : 0.5;
    double fy = (rows > 1) ? (double)row / (double)(rows - 1) : 0.5;
    outX = xMin + fx * (xMax - xMin);
    outY = yMin + fy * (yMax - yMin);
}

static bool hitTestMeshCell(HWND hwnd, int mx, int my, int& outCol, int& outRow) {
    MeshData m;
    {
        std::lock_guard<std::mutex> lk(g_app.dataMutex);
        m = g_app.mesh;
    }
    if (!m.valid || m.cols <= 0 || m.rows <= 0) return false;

    RECT rc;
    GetClientRect(hwnd, &rc);
    int startX = 0, startY = 0, cellW = 0, cellH = 0;
    getMeshGridLayout(rc, m, startX, startY, cellW, cellH);

    if (mx < startX || mx >= startX + cellW * m.cols) return false;
    if (my < startY || my >= startY + cellH * m.rows) return false;

    int c = (mx - startX) / cellW;
    int drawRow = (my - startY) / cellH;
    int r = (m.rows - 1) - drawRow;
    if (c < 0 || c >= m.cols || r < 0 || r >= m.rows) return false;

    outCol = c;
    outRow = r;
    return true;
}

static LRESULT CALLBACK MeshCanvasProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_SETCURSOR) {
        POINT pt;
        GetCursorPos(&pt);
        ScreenToClient(hwnd, &pt);
        int c = -1, r = -1;
        if (hitTestMeshCell(hwnd, pt.x, pt.y, c, r)) {
            SetCursor(LoadCursorW(nullptr, IDC_HAND));
            return TRUE;
        }
        SetCursor(LoadCursorW(nullptr, IDC_ARROW));
        return TRUE;
    }

    if (msg == WM_LBUTTONDOWN) {
        if (g_app.levelingInProgress.load()) return 0;
        int mx = (int)(short)LOWORD(lParam);
        int my = (int)(short)HIWORD(lParam);
        int c = -1, r = -1;
        if (hitTestMeshCell(hwnd, mx, my, c, r)) {
            PostMessageW(g_app.hwnd, WM_APP_MESH_CELL_CLICKED, (WPARAM)c, (LPARAM)r);
        }
        return 0;
    }

    if (msg == WM_PAINT) {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        RECT rc;
        GetClientRect(hwnd, &rc);

        // Background
        HBRUSH bg = CreateSolidBrush(g_cfg.colMeshBg);
        FillRect(hdc, &rc, bg);
        DeleteObject(bg);

        MeshData m;
        bool inLvl = g_app.levelingInProgress.load();
        bool probed[8][8] = {};
        int ptCur = 0, ptTot = 36, actC = -1, actR = -1;
        {
            std::lock_guard<std::mutex> lk(g_app.dataMutex);
            m = g_app.mesh;
            std::memcpy(probed, g_app.meshProbedMask, sizeof(probed));
            ptCur = g_app.levelingPtCur;
            ptTot = g_app.levelingPtTot;
            actC = g_app.levelingActiveCol;
            actR = g_app.levelingActiveRow;
        }

        SetBkMode(hdc, TRANSPARENT);
        HFONT oldFont = (HFONT)SelectObject(hdc, g_app.hFontBold);

        if (!m.valid) {
            SetTextColor(hdc, RGB(180, 195, 215));
            DrawTextW(hdc, L"Conecta la impresora y pulsa 'Leer Malla (M420 V)'\npara ver y tocar cualquier punto de la cama.",
                      -1, &rc, DT_CENTER | DT_VCENTER | DT_WORDBREAK);
        } else {
            int startX = 0, startY = 0, cellW = 0, cellH = 0;
            getMeshGridLayout(rc, m, startX, startY, cellW, cellH);

            // Axis hint labels
            SetTextColor(hdc, inLvl ? RGB(115, 225, 255) : RGB(145, 165, 190));
            SelectObject(hdc, g_app.hFont);
            RECT topLbl = {0, 1, rc.right, startY};
            if (inLvl) {
                wchar_t lvlHdr[128];
                swprintf_s(lvlHdr, tr(
                    L"NIVELANDO EN VIVO — Punto %d / %d (si ves mal una zona, pulsa Detener)",
                    L"LIVE LEVELING — Point %d / %d (click Stop anytime if a zone looks off)"), ptCur, ptTot);
                DrawTextW(hdc, lvlHdr, -1, &topLbl, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            } else {
                DrawTextW(hdc, tr(
                    L"ATRAS (Y+)  —  Haz clic en un cuadro para mover la boquilla ahi",
                    L"BACK (Y+)  —  Click any square to move the nozzle there"), -1, &topLbl, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            }
            // Bottom configurable color legend (exact thresholds & units)
            RECT botLbl = {0, startY + cellH * m.rows + 1, rc.right, rc.bottom};
            {
                wchar_t l0[40], l1[40], l2[40], l3[48];
                int lp = g_cfg.useInches ? 3 : 2;
                swprintf_s(l0, L"■ %s ≤%.*f", tr(L"Plano", L"Flat"), lp, dispLenMm(g_cfg.meshThrFlat));
                swprintf_s(l1, L"  ■ %s ≤%.*f", tr(L"Medio", L"Good"), lp, dispLenMm(g_cfg.meshThrRel));
                swprintf_s(l2, L"  ■ %s ≤%.*f", tr(L"Leve", L"Mild"), lp, dispLenMm(g_cfg.meshThrBig));
                swprintf_s(l3, L"  ■ %s >%.*f %s", tr(L"Alto", L"High"), lp, dispLenMm(g_cfg.meshThrBig), lenUnitMm());
                struct LegItem { COLORREF col; const wchar_t* text; };
                LegItem items[] = {
                    { g_cfg.colMeshFlat,       l0 },
                    { g_cfg.colMeshRelFlat,    l1 },
                    { g_cfg.colMeshSlopeSmall, l2 },
                    { g_cfg.colMeshSlopeBig,   l3 }
                };
                int totalW = 0;
                SIZE szs[4];
                for (int i = 0; i < 4; ++i) {
                    GetTextExtentPoint32W(hdc, items[i].text, (int)wcslen(items[i].text), &szs[i]);
                    totalW += szs[i].cx;
                }
                int lx = (rc.right - totalW) / 2;
                int ly = botLbl.top + std::max<int>(0, (int)((botLbl.bottom - botLbl.top) - szs[0].cy) / 2);
                for (int i = 0; i < 4; ++i) {
                    SetTextColor(hdc, items[i].col);
                    TextOutW(hdc, lx, ly, items[i].text, (int)wcslen(items[i].text));
                    lx += szs[i].cx;
                }
            }

            // Outer yellow Creality frame around the 6x6 grid (matches dwin.cpp Color_Yellow outline)
            {
                HPEN outerPen = CreatePen(PS_SOLID, 1, RGB(245, 196, 66));
                HPEN op = (HPEN)SelectObject(hdc, outerPen);
                HBRUSH ob = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
                Rectangle(hdc, startX - 2, startY - 1, startX + cellW * m.cols + 2, startY + cellH * m.rows + 1);
                SelectObject(hdc, ob);
                SelectObject(hdc, op);
                DeleteObject(outerPen);
            }

            SelectObject(hdc, g_app.hFontBold);
            HPEN pendPen  = CreatePen(PS_SOLID, 1, RGB(66, 74, 90));
            HPEN selPen   = CreatePen(PS_SOLID, 2, RGB(255, 255, 255));
            HPEN probePen = CreatePen(PS_SOLID, 3, RGB(255, 255, 255));
            HPEN oldPen   = (HPEN)SelectObject(hdc, pendPen);

            for (int r = 0; r < m.rows; ++r) {
                // Draw row Y=rows-1 at top, Y=0 at bottom
                int drawRow = (m.rows - 1) - r;
                for (int c = 0; c < m.cols; ++c) {
                    double val = m.values[r][c];
                    bool isPending = inLvl && !probed[r][c];
                    bool isActiveProbe = inLvl && (c == actC && r == actR);
                    bool isSel = !inLvl && (c == g_app.selMeshCol && r == g_app.selMeshRow);
                    RECT cell = {
                        startX + c * cellW + 2,
                        startY + drawRow * cellH + 2,
                        startX + (c + 1) * cellW - 2,
                        startY + (drawRow + 1) * cellH - 2
                    };

                    if (isPending) {
                        SelectObject(hdc, isActiveProbe ? probePen : pendPen);
                        HBRUSH cb = CreateSolidBrush(RGB(26, 30, 38));
                        HBRUSH oldB = (HBRUSH)SelectObject(hdc, cb);
                        RoundRect(hdc, cell.left, cell.top, cell.right, cell.bottom, 5, 5);
                        SelectObject(hdc, oldB);
                        DeleteObject(cb);
                        SetTextColor(hdc, isActiveProbe ? RGB(255, 255, 255) : RGB(105, 118, 138));
                        DrawTextW(hdc, L"...", -1, &cell, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                    } else {
                        CrealityCellColors cc = meshValueToCrealityColors(val);
                        COLORREF fillCol = isSel ? g_cfg.colMeshSel : cc.fill;
                        double selLum = 0.299 * GetRValue(g_cfg.colMeshSel) + 0.587 * GetGValue(g_cfg.colMeshSel) + 0.114 * GetBValue(g_cfg.colMeshSel);
                        COLORREF textCol = isSel ? (selLum > 130.0 ? RGB(12, 14, 18) : RGB(255, 255, 255)) : cc.accent;
                        HPEN cellPen = nullptr;
                        if (isActiveProbe) {
                            SelectObject(hdc, probePen);
                        } else if (isSel) {
                            SelectObject(hdc, selPen);
                        } else {
                            cellPen = CreatePen(PS_SOLID, 2, cc.accent);
                            SelectObject(hdc, cellPen);
                        }
                        HBRUSH cb = CreateSolidBrush(fillCol);
                        HBRUSH oldB = (HBRUSH)SelectObject(hdc, cb);
                        RoundRect(hdc, cell.left, cell.top, cell.right, cell.bottom, 5, 5);
                        SelectObject(hdc, oldB);
                        DeleteObject(cb);
                        if (cellPen) {
                            SelectObject(hdc, pendPen);
                            DeleteObject(cellPen);
                        }
                        wchar_t txt[32];
                        if (g_cfg.useInches) swprintf_s(txt, L"%+.3f", dispLenMm(val));
                        else                 swprintf_s(txt, L"%+.2f", val);
                        SetTextColor(hdc, textCol);
                        DrawTextW(hdc, txt, -1, &cell, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                    }
                }
            }
            SelectObject(hdc, oldPen);
            DeleteObject(pendPen);
            DeleteObject(selPen);
            DeleteObject(probePen);
        }

        SelectObject(hdc, oldFont);
        EndPaint(hwnd, &ps);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// ============================================================================
// 2D Cartesian Live Print Visualizer (22x22 cm Bed, Quadrants I & II, 1px=1mm)
// ============================================================================
static std::wstring loadLastGcodeDir() {
    HKEY hKey = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\Ender3ControlCenter", 0, KEY_READ, &hKey) != ERROR_SUCCESS)
        return L"";
    wchar_t buf[MAX_PATH * 2] = {};
    DWORD sz = sizeof(buf);
    DWORD type = 0;
    std::wstring res;
    if (RegQueryValueExW(hKey, L"LastGcodeDir", nullptr, &type, (LPBYTE)buf, &sz) == ERROR_SUCCESS && type == REG_SZ)
        res = buf;
    RegCloseKey(hKey);
    return res;
}

static void saveLastGcodeDir(const std::wstring& dir) {
    if (dir.empty()) return;
    HKEY hKey = nullptr;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, L"Software\\Ender3ControlCenter", 0, nullptr, 0,
                        KEY_WRITE, nullptr, &hKey, nullptr) == ERROR_SUCCESS) {
        RegSetValueExW(hKey, L"LastGcodeDir", 0, REG_SZ,
                       (const BYTE*)dir.c_str(), (DWORD)((dir.size() + 1) * sizeof(wchar_t)));
        RegCloseKey(hKey);
    }
}

static std::wstring lookupGcodeMap(const std::string& key) {
    std::filesystem::path mapFile = getAppDataRoot() / L"cache" / L"map.txt";
    std::ifstream in(mapFile);
    if (!in) return L"";
    std::string line;
    std::wstring found;
    while (std::getline(in, line)) {
        size_t tab = line.find('\t');
        if (tab == std::string::npos) continue;
        if (line.substr(0, tab) == key) {
            std::wstring p = utf8ToWide(trimAscii(line.substr(tab + 1)));
            std::error_code ec;
            if (!p.empty() && std::filesystem::exists(p, ec)) found = p;
        }
    }
    return found;
}

static void saveGcodeMap(const std::string& key, const std::wstring& path) {
    if (key.empty() || path.empty()) return;
    std::filesystem::path mapFile = getAppDataRoot() / L"cache" / L"map.txt";
    std::vector<std::string> lines;
    {
        std::ifstream in(mapFile);
        std::string line;
        while (std::getline(in, line)) {
            size_t tab = line.find('\t');
            if (tab != std::string::npos && line.substr(0, tab) == key) continue;
            if (!trimAscii(line).empty()) lines.push_back(line);
        }
    }
    if (lines.size() > 60) lines.erase(lines.begin(), lines.begin() + (lines.size() - 60));
    lines.push_back(key + "\t" + wideToUtf8(path));
    std::ofstream out(mapFile, std::ios::trunc);
    for (const auto& l : lines) out << l << "\n";
}

static std::string extractAlnumUpper(const std::string& s) {
    std::string out;
    for (unsigned char c : s) {
        if ((c >= 'a' && c <= 'z')) out.push_back((char)(c - 'a' + 'A'));
        else if ((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')) out.push_back((char)c);
    }
    return out;
}

static std::wstring findLocalMatchingGcode(const std::string& sdFileName, uint64_t sdTotalBytes) {
    namespace fs = std::filesystem;
    std::vector<fs::path> roots;
    auto lastDir = loadLastGcodeDir();
    if (!lastDir.empty()) roots.push_back(fs::path(lastDir));

    const KNOWNFOLDERID kFolders[3] = {FOLDERID_Desktop, FOLDERID_Downloads, FOLDERID_Documents};
    for (const auto& fid : kFolders) {
        wchar_t* p = nullptr;
        if (SUCCEEDED(SHGetKnownFolderPath(fid, 0, nullptr, &p)) && p) {
            roots.push_back(fs::path(p));
            CoTaskMemFree(p);
        }
    }

    // Prepare matching targets from sdFileName (could be "PIEZAS~1.GCO" or "piezas.gcode")
    std::string baseSd = sdFileName;
    size_t slash = baseSd.find_last_of("/\\");
    if (slash != std::string::npos) baseSd = baseSd.substr(slash + 1);
    std::string lowSd = toLowerAscii(baseSd);
    std::string stemSd = lowSd;
    size_t dot = stemSd.find_last_of('.');
    if (dot != std::string::npos) stemSd = stemSd.substr(0, dot);
    size_t tilde = stemSd.find('~');
    std::string shortPrefix = extractAlnumUpper((tilde != std::string::npos) ? stemSd.substr(0, tilde) : stemSd);

    std::wstring bestSizeMatch;
    std::wstring bestNameMatch;
    std::wstring bestPrefixMatch;
    int scanned = 0;

    auto checkFile = [&](const fs::path& p) {
        if (++scanned > 4500) return;
        std::string fname = wideToUtf8(p.filename().wstring());
        if (!hasGcodeExt(fname)) return;
        std::error_code ec;
        uint64_t fsz = fs::file_size(p, ec);
        if (ec || fsz == 0) return;

        if (sdTotalBytes > 0 && fsz == sdTotalBytes && bestSizeMatch.empty()) {
            bestSizeMatch = p.wstring();
            return;
        }
        std::string lowF = toLowerAscii(fname);
        if (!lowSd.empty() && lowF == lowSd && bestNameMatch.empty()) {
            bestNameMatch = p.wstring();
            return;
        }
        if (shortPrefix.size() >= 4 && bestPrefixMatch.empty()) {
            std::string fStem = extractAlnumUpper(wideToUtf8(p.stem().wstring()));
            if (fStem.rfind(shortPrefix, 0) == 0) {
                bestPrefixMatch = p.wstring();
            }
        }
    };

    for (const auto& root : roots) {
        std::error_code ec;
        if (!fs::exists(root, ec) || !fs::is_directory(root, ec)) continue;
        for (auto it = fs::directory_iterator(root, fs::directory_options::skip_permission_denied, ec);
             !ec && it != fs::directory_iterator(); it.increment(ec)) {
            if (!bestSizeMatch.empty() || scanned > 4500) break;
            if (it->is_regular_file(ec)) {
                checkFile(it->path());
            } else if (it->is_directory(ec)) {
                // 1 level of subfolder scan (e.g., Desktop\Impresiones\)
                std::error_code ec2;
                for (auto sub = fs::directory_iterator(it->path(), fs::directory_options::skip_permission_denied, ec2);
                     !ec2 && sub != fs::directory_iterator(); sub.increment(ec2)) {
                    if (!bestSizeMatch.empty() || scanned > 4500) break;
                    if (sub->is_regular_file(ec2)) checkFile(sub->path());
                }
            }
        }
        if (!bestSizeMatch.empty()) break;
    }

    if (!bestSizeMatch.empty()) return bestSizeMatch;
    if (!bestNameMatch.empty()) return bestNameMatch;
    return bestPrefixMatch;
}

static bool parseGcodeFileForVis(const std::wstring& path, std::vector<PrintSeg>& outSegs,
                                 std::vector<LayerSpan>& outSpans,
                                 int& outLayers, uint64_t& outFileSize, uint64_t& outStrippedBytes) {
    outSegs.clear();
    outSpans.clear();
    outLayers = 0;
    outFileSize = 0;
    outStrippedBytes = 0;

    std::ifstream in(path, std::ios::binary);
    if (!in) return false;
    in.seekg(0, std::ios::end);
    std::streamoff fsz = in.tellg();
    if (fsz <= 0) return false;
    outFileSize = (uint64_t)fsz;
    in.seekg(0, std::ios::beg);

    outSegs.reserve(std::min<size_t>((size_t)(outFileSize / 48), 800000));

    bool absXYZ = true;
    bool absE = true;
    bool hasLayerMarkers = false;
    double x = 0.0, y = 0.0, z = 0.0, e = 0.0;
    double lastExtrudeZ = -10.0;
    int layer = 0;
    uint64_t byteOffset = 0;
    uint64_t strippedOffset = 0;

    std::string line;
    line.reserve(256);
    while (std::getline(in, line)) {
        uint64_t lineStart = byteOffset;
        byteOffset += line.size() + 1;

        // Track exact comment-stripped SD byte offset (identical rule to Procesar M28 upload!)
        std::string noCr = line;
        if (!noCr.empty() && noCr.back() == '\r') noCr.pop_back();
        if (noCr.rfind(";LAYER_CHANGE", 0) == 0 || noCr.rfind(";LAYER:", 0) == 0) {
            if (!hasLayerMarkers) {
                hasLayerMarkers = true;
                // Any prior segments were start purge/prime moves -> mark them layer 0
                for (auto& ps : outSegs) ps.layer = 0;
                layer = 0;
            }
            ++layer;
        }
        size_t semi = noCr.find(';');
        if (semi != std::string::npos) noCr.resize(semi);
        std::string clean = trimAscii(noCr);
        if (clean.empty()) continue;

        uint64_t lineSdStart = strippedOffset;
        {
            std::string up = toUpperAscii(clean);
            bool skippedByM28 = (up.rfind("M28", 0) == 0 || up.rfind("M29", 0) == 0 ||
                                 (clean.size() > 78 && (up.rfind("M486", 0) == 0 || up.rfind("M117", 0) == 0)));
            if (!skippedByM28) {
                strippedOffset += clean.size() + 1; // Marlin writes <cmd>\n per line
            }
        }

        const char* p = clean.c_str();
        char codeChar = (char)toupper((unsigned char)*p);
        if (codeChar != 'G' && codeChar != 'M') continue;
        char* endPtr = nullptr;
        long codeNum = strtol(p + 1, &endPtr, 10);
        if (endPtr == p + 1) continue;
        p = endPtr;

        if (codeChar == 'G' && codeNum == 90) { absXYZ = true; continue; }
        if (codeChar == 'G' && codeNum == 91) { absXYZ = false; continue; }
        if (codeChar == 'M' && codeNum == 82) { absE = true; continue; }
        if (codeChar == 'M' && codeNum == 83) { absE = false; continue; }

        bool isMove = (codeChar == 'G' && (codeNum == 0 || codeNum == 1 || codeNum == 2 || codeNum == 3));
        bool isG92  = (codeChar == 'G' && codeNum == 92);
        if (!isMove && !isG92) continue;

        bool hasX = false, hasY = false, hasZ = false, hasE = false, hasI = false, hasJ = false;
        double vx = 0, vy = 0, vz = 0, ve = 0, vi = 0, vj = 0;

        while (*p && *p != ';' && *p != '\r' && *p != '\n') {
            while (*p == ' ' || *p == '\t') ++p;
            if (!*p || *p == ';' || *p == '\r' || *p == '\n') break;
            char ax = (char)toupper((unsigned char)*p);
            char* ep = nullptr;
            double val = strtod(p + 1, &ep);
            if (ep == p + 1) {
                while (*p && *p != ' ' && *p != '\t' && *p != ';') ++p;
                continue;
            }
            p = ep;
            switch (ax) {
                case 'X': hasX = true; vx = val; break;
                case 'Y': hasY = true; vy = val; break;
                case 'Z': hasZ = true; vz = val; break;
                case 'E': hasE = true; ve = val; break;
                case 'I': hasI = true; vi = val; break;
                case 'J': hasJ = true; vj = val; break;
            }
        }

        if (isG92) {
            if (hasX) x = vx;
            if (hasY) y = vy;
            if (hasZ) z = vz;
            if (hasE) e = ve;
            continue;
        }

        double nx = hasX ? (absXYZ ? vx : x + vx) : x;
        double ny = hasY ? (absXYZ ? vy : y + vy) : y;
        double nz = hasZ ? (absXYZ ? vz : z + vz) : z;
        double ne = hasE ? (absE ? ve : e + ve) : e;
        double dE = ne - e;

        if (dE > 0.0001 && nz > 0.0) {
            if (!hasLayerMarkers && std::fabs(nz - lastExtrudeZ) > 0.025) {
                ++layer;
                lastExtrudeZ = nz;
            }
            if ((codeNum == 2 || codeNum == 3) && (hasI || hasJ)) {
                double cx = x + vi;
                double cy = y + vj;
                double r = std::hypot(x - cx, y - cy);
                if (r > 0.05) {
                    double a0 = std::atan2(y - cy, x - cx);
                    double a1 = std::atan2(ny - cy, nx - cx);
                    double da = a1 - a0;
                    constexpr double kTwoPi = 6.283185307179586;
                    if (codeNum == 2) { // CW
                        if (da >= 0.0) da -= kTwoPi;
                    } else { // CCW
                        if (da <= 0.0) da += kTwoPi;
                    }
                    int steps = std::clamp((int)std::ceil(std::fabs(da) * r / 1.5), 4, 28);
                    double px0 = x, py0 = y, pz0 = z;
                    for (int s = 1; s <= steps; ++s) {
                        double frac = (double)s / (double)steps;
                        double ang = a0 + da * frac;
                        double px1 = (s == steps) ? nx : (cx + r * std::cos(ang));
                        double py1 = (s == steps) ? ny : (cy + r * std::sin(ang));
                        double pz1 = z + (nz - z) * frac;
                        outSegs.push_back({(float)px0, (float)py0, (float)pz0,
                                           (float)px1, (float)py1, (float)pz1,
                                           lineStart, lineSdStart, layer});
                        px0 = px1; py0 = py1; pz0 = pz1;
                    }
                }
            } else if (std::fabs(nx - x) > 0.01 || std::fabs(ny - y) > 0.01) {
                outSegs.push_back({(float)x, (float)y, (float)z,
                                   (float)nx, (float)ny, (float)nz,
                                   lineStart, lineSdStart, layer});
            }
        }

        x = nx; y = ny; z = nz; e = ne;
    }

    // Build fast layer index table (layer -> z, [startIdx, endIdx)) for instant Z-height locking
    outSpans.reserve((size_t)std::max(1, layer + 1));
    for (size_t i = 0; i < outSegs.size(); ++i) {
        int L = outSegs[i].layer;
        if (L <= 0) continue;
        if (outSpans.empty() || outSpans.back().layer != L) {
            outSpans.push_back({L, outSegs[i].z1, i, i + 1});
        } else {
            outSpans.back().endIdx = i + 1;
            outSpans.back().z = outSegs[i].z1;
        }
    }

    outLayers = layer;
    outStrippedBytes = strippedOffset;
    return !outSegs.empty();
}

static void startLoadGcodeAsync(const std::string& printKey, const std::string& sdFileName,
                                uint64_t sdTotalBytes, const std::wstring& manualPath = L"") {
    if (g_app.gcodeLoaderBusy.exchange(true)) return;
    if (g_app.gcodeLoaderThread.joinable()) g_app.gcodeLoaderThread.join();

    g_app.gcodeLoaderThread = std::thread([printKey, sdFileName, sdTotalBytes, manualPath]() {
        struct Guard { ~Guard() { g_app.gcodeLoaderBusy = false; } } guard;

        std::wstring targetPath = manualPath;
        if (targetPath.empty()) {
            targetPath = lookupGcodeMap(printKey);
        }
        if (targetPath.empty() && !sdFileName.empty()) {
            targetPath = findLocalMatchingGcode(sdFileName, sdTotalBytes);
        }

        if (targetPath.empty()) {
            std::vector<TrailSeg> savedTrail;
            loadTrailFromDisk(printKey, savedTrail);
            {
                std::lock_guard<std::mutex> lk(g_app.dataMutex);
                g_app.vis.activeKey = printKey;
                g_app.vis.gcodeSearchStarted = true;
                g_app.vis.gcodeNotFound = true;
                if (g_app.vis.trailKey != printKey) {
                    g_app.vis.trailKey = printKey;
                    g_app.vis.liveTrail = std::move(savedTrail);
                }
            }
            if (g_app.hwnd && !g_app.stopWorker) PostMessageW(g_app.hwnd, WM_APP_GCODE_LOADED, 0, 0);
            return;
        }

        std::vector<PrintSeg> segs;
        std::vector<LayerSpan> spans;
        int totalLayers = 0;
        uint64_t fileSz = 0;
        uint64_t strippedSz = 0;
        bool ok = parseGcodeFileForVis(targetPath, segs, spans, totalLayers, fileSz, strippedSz);
        if (ok) {
            saveGcodeMap(printKey, targetPath);
            std::filesystem::path p(targetPath);
            if (p.has_parent_path()) saveLastGcodeDir(p.parent_path().wstring());
            {
                std::lock_guard<std::mutex> lk(g_app.dataMutex);
                g_app.vis.activeKey = printKey;
                g_app.vis.gcodePath = targetPath;
                g_app.vis.localFileSize = fileSz;
                g_app.vis.totalStrippedBytes = strippedSz;
                g_app.vis.totalLayers = totalLayers;
                g_app.vis.gcodeSegs = std::move(segs);
                g_app.vis.layerSpans = std::move(spans);
                g_app.vis.gcodeSearchStarted = true;
                g_app.vis.gcodeNotFound = false;
            }
            wchar_t msg[256];
            swprintf_s(msg, L"[Vista 2D] Capas cargadas localmente (%d capas) desde: %s",
                       totalLayers, p.filename().wstring().c_str());
            postLog(msg);
        } else {
            std::lock_guard<std::mutex> lk(g_app.dataMutex);
            g_app.vis.activeKey = printKey;
            g_app.vis.gcodeSearchStarted = true;
            g_app.vis.gcodeNotFound = true;
        }
        if (g_app.hwnd && !g_app.stopWorker) PostMessageW(g_app.hwnd, WM_APP_GCODE_LOADED, ok ? 1 : 0, 0);
    });
}

// Fast 220x220 pixel-exact (1.0 px = 1.0 mm, 10 px = 1 cm) offscreen Cartesian DIBs
static constexpr int kBedPx = 220;

static void ensureCartesianDibs() {
    if (g_app.hDibFront && g_app.hDibTop) return;
    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = kBedPx;
    bmi.bmiHeader.biHeight = -kBedPx; // top-down
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    HDC hdc = GetDC(nullptr);
    if (!g_app.hDibFront) {
        g_app.hDibFront = CreateDIBSection(hdc, &bmi, DIB_RGB_COLORS, (void**)&g_app.pxFront, nullptr, 0);
    }
    if (!g_app.hDibTop) {
        g_app.hDibTop = CreateDIBSection(hdc, &bmi, DIB_RGB_COLORS, (void**)&g_app.pxTop, nullptr, 0);
    }
    ReleaseDC(nullptr, hdc);
}

static constexpr int kFrontScalesCm[4] = {5, 10, 15, 22};

static int getFrontScaleCm() {
    int idx = std::clamp(g_app.frontScaleIdx, 0, 3);
    return kFrontScalesCm[idx];
}

static void mapFrontMmToPx(double xMm, double zMm, int scaleCm, double& outPx, double& outPy) {
    double scaleMm = (double)scaleCm * 10.0;
    double xMinMm = 110.0 - scaleMm * 0.5;
    outPx = ((xMm - xMinMm) / scaleMm) * (double)(kBedPx - 1);
    outPy = (double)(kBedPx - 1) - (zMm / scaleMm) * (double)(kBedPx - 1);
}

static bool clipLineToBed(double& x0, double& y0, double& x1, double& y1) {
    constexpr double kMin = 0.0;
    constexpr double kMax = (double)(kBedPx - 1);
    auto code = [&](double x, double y) -> int {
        int c = 0;
        if (x < kMin) c |= 1; else if (x > kMax) c |= 2;
        if (y < kMin) c |= 4; else if (y > kMax) c |= 8;
        return c;
    };
    int c0 = code(x0, y0), c1 = code(x1, y1);
    for (int iter = 0; iter < 8; ++iter) {
        if (!(c0 | c1)) return true;
        if (c0 & c1) return false;
        int out = c0 ? c0 : c1;
        double x = 0, y = 0;
        if (out & 8) {
            x = x0 + (x1 - x0) * (kMax - y0) / (y1 - y0);
            y = kMax;
        } else if (out & 4) {
            x = x0 + (x1 - x0) * (kMin - y0) / (y1 - y0);
            y = kMin;
        } else if (out & 2) {
            y = y0 + (y1 - y0) * (kMax - x0) / (x1 - x0);
            x = kMax;
        } else {
            y = y0 + (y1 - y0) * (kMin - x0) / (x1 - x0);
            x = kMin;
        }
        if (out == c0) { x0 = x; y0 = y; c0 = code(x0, y0); }
        else           { x1 = x; y1 = y; c1 = code(x1, y1); }
    }
    return false;
}

static void initCartesianBgBuffer(uint32_t* buf, int scaleCm) {
    if (!buf) return;
    uint32_t bgPx = colorRefToDib(g_cfg.col2DBg);
    std::fill_n(buf, kBedPx * kBedPx, bgPx);

    double scaleMm = (double)scaleCm * 10.0;
    double stepCm = (scaleCm <= 5) ? 0.5 : 1.0;
    double majorStepCm = (scaleCm <= 5) ? 1.0 : ((scaleCm <= 10) ? 2.5 : 5.0);
    double halfCm = (double)scaleCm * 0.5;

    // Vertical gridlines symmetric around X=0 (center = 110 mm)
    for (double xCm = 0.0; xCm <= halfCm + 0.001; xCm += stepCm) {
        double rem = std::fmod(xCm + 0.0001, majorStepCm);
        bool isMajor = (rem < 0.01 || std::fabs(rem - majorStepCm) < 0.01);
        uint32_t col = isMajor ? 0x00D8DCE2u : 0x00ECEFF3u;
        for (int sign : {-1, 1}) {
            if (xCm == 0.0 && sign == 1) continue;
            double xMm = 110.0 + sign * xCm * 10.0;
            int px = (int)std::lround(((xMm - (110.0 - scaleMm * 0.5)) / scaleMm) * (double)(kBedPx - 1));
            if (px >= 0 && px < kBedPx) {
                for (int y = 0; y < kBedPx; ++y) buf[y * kBedPx + px] = col;
            }
        }
    }

    // Horizontal gridlines from 0 up to scaleCm
    for (double zCm = 0.0; zCm <= (double)scaleCm + 0.001; zCm += stepCm) {
        double rem = std::fmod(zCm + 0.0001, majorStepCm);
        bool isMajor = (rem < 0.01 || std::fabs(rem - majorStepCm) < 0.01);
        uint32_t col = isMajor ? 0x00D8DCE2u : 0x00ECEFF3u;
        int py = (kBedPx - 1) - (int)std::lround((zCm * 10.0 / scaleMm) * (double)(kBedPx - 1));
        if (py >= 0 && py < kBedPx) {
            for (int x = 0; x < kBedPx; ++x) buf[py * kBedPx + x] = col;
        }
    }

    // Center vertical axis X=0 separating Quadrant II (left) and Quadrant I (right)
    int xZero = (int)std::lround(0.5 * (double)(kBedPx - 1));
    for (int y = 0; y < kBedPx; ++y) buf[y * kBedPx + xZero] = 0x0078808Cu;
    // Bottom horizontal axis Y=0 / Z=0
    for (int x = 0; x < kBedPx; ++x) buf[(kBedPx - 1) * kBedPx + x] = 0x0058606Cu;
    // Subtle outer border
    for (int i = 0; i < kBedPx; ++i) {
        buf[0 * kBedPx + i] = 0x00B8C0CCu;
        buf[i * kBedPx + 0] = 0x00B8C0CCu;
        buf[i * kBedPx + (kBedPx - 1)] = 0x00B8C0CCu;
    }
}

static void appendConsoleUI(const std::wstring& line);

static double distPointToSeg2D(double px, double py, double ax, double ay, double bx, double by) {
    double dx = bx - ax, dy = by - ay;
    double d2 = dx * dx + dy * dy;
    if (d2 < 1e-9) return std::hypot(px - ax, py - ay);
    double t = ((px - ax) * dx + (py - ay) * dy) / d2;
    t = std::clamp(t, 0.0, 1.0);
    return std::hypot(px - (ax + t * dx), py - (ay + t * dy));
}

static void resetCartesianDibs() {
    ensureCartesianDibs();
    initCartesianBgBuffer(g_app.pxFront, getFrontScaleCm());
    initCartesianBgBuffer(g_app.pxTop, 22);
    g_app.drawnGcodeCount = 0;
    g_app.liveVisIdx = 0;
    g_app.drawnTrailCount = 0;
    g_app.lastLoggedSegIdx = 0;
    g_app.lastLoggedLayer = -1;
    g_app.currentVisLayer = 0;
}

static inline void drawBresenhamPx(uint32_t* buf, int x0, int y0, int x1, int y1, uint32_t color) {
    if (!buf) return;
    x0 = std::clamp(x0, 0, kBedPx - 1);
    y0 = std::clamp(y0, 0, kBedPx - 1);
    x1 = std::clamp(x1, 0, kBedPx - 1);
    y1 = std::clamp(y1, 0, kBedPx - 1);
    int dx = std::abs(x1 - x0), sx = (x0 < x1) ? 1 : -1;
    int dy = -std::abs(y1 - y0), sy = (y0 < y1) ? 1 : -1;
    int err = dx + dy;
    for (;;) {
        buf[y0 * kBedPx + x0] = color;
        if (x0 == x1 && y0 == y1) break;
        int e2 = err * 2;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}

static inline void drawFrontSegClipped(uint32_t* buf, double x0Mm, double z0Mm, double x1Mm, double z1Mm,
                                       int scaleCm, uint32_t color) {
    double px0 = 0, py0 = 0, px1 = 0, py1 = 0;
    mapFrontMmToPx(x0Mm, z0Mm, scaleCm, px0, py0);
    mapFrontMmToPx(x1Mm, z1Mm, scaleCm, px1, py1);
    if (clipLineToBed(px0, py0, px1, py1)) {
        drawBresenhamPx(buf, (int)std::lround(px0), (int)std::lround(py0),
                        (int)std::lround(px1), (int)std::lround(py1), color);
    }
}

static void redrawFrontDibOnly() {
    ensureCartesianDibs();
    int scaleCm = getFrontScaleCm();
    initCartesianBgBuffer(g_app.pxFront, scaleCm);

    std::lock_guard<std::mutex> lk(g_app.dataMutex);
    uint32_t frontGray = colorRefToDib(g_cfg.col2DFrontPrev);
    if (!g_app.vis.gcodeSegs.empty()) {
        size_t cnt = std::min(g_app.drawnGcodeCount, g_app.vis.gcodeSegs.size());
        for (size_t i = 0; i < cnt; ++i) {
            const auto& s = g_app.vis.gcodeSegs[i];
            if (s.layer <= 0) continue;
            drawFrontSegClipped(g_app.pxFront, s.x0, s.z0, s.x1, s.z1, scaleCm, frontGray);
        }
    } else {
        size_t cnt = std::min(g_app.drawnTrailCount, g_app.vis.liveTrail.size());
        for (size_t i = 0; i < cnt; ++i) {
            const auto& s = g_app.vis.liveTrail[i];
            drawFrontSegClipped(g_app.pxFront, s.x0, s.z0, s.x1, s.z1, scaleCm, frontGray);
        }
    }
}

static void syncCartesianDibsFromProgress() {
    ensureCartesianDibs();
    int frontCm = getFrontScaleCm();

    std::vector<std::wstring> consoleLinesToEmit;

    {
        std::lock_guard<std::mutex> lk(g_app.dataMutex);
        const auto& t = g_app.telemetry;
        uint64_t sdCur = t.sdByteCur;
        uint64_t sdTot = t.sdByteTot;
        std::string activeKey = g_app.vis.activeKey;
        bool hasGcode = !g_app.vis.gcodeSegs.empty();
        uint64_t localSize = g_app.vis.localFileSize;
        uint64_t strippedSize = g_app.vis.totalStrippedBytes;

        if (hasGcode) {
            const auto& segs = g_app.vis.gcodeSegs;
            const auto& spans = g_app.vis.layerSpans;
            size_t bufIdx = 0;

            bool exactRawMatch = (sdTot > 0 && localSize == sdTot);
            bool exactStrippedMatch = (sdTot > 0 && strippedSize > 0 &&
                std::fabs((double)sdTot - (double)strippedSize) <= std::max<double>(4096.0, (double)strippedSize * 0.03));

            if (exactRawMatch) {
                auto it = std::upper_bound(segs.begin(), segs.end(), sdCur,
                    [](uint64_t b, const PrintSeg& s) { return b < s.bytePos; });
                bufIdx = (size_t)(it - segs.begin());
            } else if (sdTot > 0 && strippedSize > 0) {
                double ratio = std::clamp((double)sdCur / (double)sdTot, 0.0, 1.0);
                uint64_t targetSdByte = (uint64_t)(ratio * (double)strippedSize);
                auto it = std::upper_bound(segs.begin(), segs.end(), targetSdByte,
                    [](uint64_t b, const PrintSeg& s) { return b < s.sdBytePos; });
                bufIdx = (size_t)(it - segs.begin());
            } else if (sdTot > 0 && localSize > 0) {
                double ratio = std::clamp((double)sdCur / (double)sdTot, 0.0, 1.0);
                uint64_t targetByte = (uint64_t)(ratio * (double)localSize);
                auto it = std::upper_bound(segs.begin(), segs.end(), targetByte,
                    [](uint64_t b, const PrintSeg& s) { return b < s.bytePos; });
                bufIdx = (size_t)(it - segs.begin());
            }

            // Z-Height + Drift-Free XY Lock using plain M114:
            // Works accurately EVEN when the SD file byte size differs from the local .gcode!
            size_t targetIdx = bufIdx;
            bool validXY = t.hasPos && isBedCoordValid((float)t.posX, (float)t.posY);
            if (t.hasPos && t.posZ > 0.05 && !segs.empty()) {
                double bufZ = (bufIdx > 0 && bufIdx <= segs.size()) ? (double)segs[bufIdx - 1].z1 : -99.0;
                bool bufOnSameLayer = (exactRawMatch || exactStrippedMatch) && (std::fabs(bufZ - t.posZ) <= 0.25);

                if (bufOnSameLayer && validXY) {
                    // Tight local search around exact M27 byte position
                    size_t lo = (bufIdx > 260) ? (bufIdx - 260) : 0;
                    size_t hi = std::min(segs.size(), bufIdx + 60);
                    double bestD = 1e9;
                    size_t bestI = 0;
                    bool found = false;
                    for (size_t i = lo; i < hi; ++i) {
                        const auto& s = segs[i];
                        if (std::fabs((double)s.z1 - t.posZ) > 0.25) continue;
                        double d = distPointToSeg2D(t.posX, t.posY, s.x0, s.y0, s.x1, s.y1);
                        if (d < bestD) { bestD = d; bestI = i; found = true; }
                    }
                    if (found && bestD <= 18.0) {
                        size_t adj = (bestI > 6 && segs[bestI - 6].layer == segs[bestI].layer) ? (bestI - 6) : bestI;
                        targetIdx = adj + 1;
                    } else if (bufIdx > 6) {
                        targetIdx = bufIdx - 6;
                    }
                } else if (!spans.empty()) {
                    // Lock directly onto the exact physical Z layer from M114!
                    const LayerSpan* bestSpan = nullptr;
                    double bestDz = 1e9;
                    for (const auto& sp : spans) {
                        double dz = std::fabs((double)sp.z - t.posZ);
                        if (dz < bestDz) { bestDz = dz; bestSpan = &sp; }
                    }
                    if (bestSpan && bestDz <= 0.45) {
                        size_t sLo = bestSpan->startIdx;
                        size_t sHi = bestSpan->endIdx;
                        size_t bestI = sLo;
                        bool found = false;
                        if (validXY) {
                            double bestScore = 1e9;
                            double bestDist = 1e9;
                            size_t prevRef = (g_app.liveVisIdx >= sLo && g_app.liveVisIdx <= sHi) ? g_app.liveVisIdx : sLo;
                            for (size_t i = sLo; i < sHi; ++i) {
                                const auto& s = segs[i];
                                double d = distPointToSeg2D(t.posX, t.posY, s.x0, s.y0, s.x1, s.y1);
                                // Small tie-breaker favoring smooth forward progress within the same layer
                                double progBias = (i >= prevRef) ? ((double)(i - prevRef) * 0.0004) : ((double)(prevRef - i) * 0.0012);
                                double score = d + progBias;
                                if (score < bestScore) {
                                    bestScore = score;
                                    bestDist = d;
                                    bestI = i;
                                    found = true;
                                }
                            }
                            if (!found || bestDist > 24.0) found = false;
                        }
                        if (found) {
                            size_t adj = (bestI > sLo + 5) ? (bestI - 5) : bestI;
                            targetIdx = adj + 1;
                        } else if (g_app.liveVisIdx >= sLo && g_app.liveVisIdx <= sHi) {
                            targetIdx = g_app.liveVisIdx; // hold steady during travel/wipe
                        } else {
                            targetIdx = sLo + 1;
                        }
                    }
                }
            }

            // Reset offscreen DIB on new file or layer rewind so stale upper layers are never left behind
            if (g_app.drawnKey != ("G:" + activeKey) || (targetIdx + 50 < g_app.drawnGcodeCount)) {
                resetCartesianDibs();
                g_app.drawnKey = "G:" + activeKey;
            }
            // Configurable lower layer colors so active layer stands out crystal-clear!
            uint32_t frontGray = colorRefToDib(g_cfg.col2DFrontPrev);
            uint32_t topGhost  = colorRefToDib(g_cfg.col2DTopPrev);
            for (size_t i = g_app.drawnGcodeCount; i < targetIdx; ++i) {
                const auto& s = segs[i];
                if (s.layer <= 0) continue; // skip start purge line outside model
                drawFrontSegClipped(g_app.pxFront, s.x0, s.z0, s.x1, s.z1, frontCm, frontGray);

                int tx0 = (int)std::lround(s.x0), ty0 = (kBedPx - 1) - (int)std::lround(s.y0);
                int tx1 = (int)std::lround(s.x1), ty1 = (kBedPx - 1) - (int)std::lround(s.y1);
                drawBresenhamPx(g_app.pxTop, tx0, ty0, tx1, ty1, topGhost);
            }
            if (targetIdx > g_app.drawnGcodeCount) g_app.drawnGcodeCount = targetIdx;
            g_app.liveVisIdx = targetIdx;

            int curLayer = (targetIdx > 0) ? segs[targetIdx - 1].layer : 0;
            g_app.currentVisLayer = curLayer;

            // Stream live current-layer G-code lines into the bottom console after [Vista 2D]
            if (g_cfg.streamLiveGcode && targetIdx > 0 && targetIdx != g_app.lastLoggedSegIdx && !g_app.vis.gcodePath.empty()) {
                if (curLayer > 0 && curLayer != g_app.lastLoggedLayer) {
                    wchar_t hdr[160];
                    swprintf_s(hdr, L"=== Capa %d / %d  (Z=%.2f mm) ===",
                               curLayer, g_app.vis.totalLayers, (double)segs[targetIdx - 1].z1);
                    consoleLinesToEmit.push_back(hdr);
                    g_app.lastLoggedLayer = curLayer;
                }
                if (targetIdx > g_app.lastLoggedSegIdx) {
                    size_t startLog = g_app.lastLoggedSegIdx;
                    if (targetIdx - startLog > 8) startLog = targetIdx - 8;

                    std::ifstream gin(g_app.vis.gcodePath, std::ios::binary);
                    if (gin) {
                        uint64_t prevOff = UINT64_MAX;
                        std::string rawL;
                        int emitted = 0;
                        for (size_t i = startLog; i < targetIdx && emitted < 6; ++i) {
                            uint64_t off = segs[i].bytePos;
                            if (off == prevOff) continue;
                            prevOff = off;
                            gin.clear();
                            gin.seekg((std::streamoff)off, std::ios::beg);
                            if (std::getline(gin, rawL)) {
                                if (!rawL.empty() && rawL.back() == '\r') rawL.pop_back();
                                size_t sc = rawL.find(';');
                                if (sc != std::string::npos) rawL.resize(sc);
                                std::string cl = trimAscii(rawL);
                                if (!cl.empty()) {
                                    wchar_t pref[32];
                                    swprintf_s(pref, L"[C%d] ", segs[i].layer);
                                    consoleLinesToEmit.push_back(std::wstring(pref) + utf8ToWide(cl));
                                    emitted++;
                                }
                            }
                        }
                    }
                }
                g_app.lastLoggedSegIdx = targetIdx;
            }
        } else {
            const auto& tr = g_app.vis.liveTrail;
            std::string tk = "T:" + g_app.vis.trailKey;
            if (g_app.drawnKey != tk || tr.size() < g_app.drawnTrailCount) {
                resetCartesianDibs();
                g_app.drawnKey = tk;
            }
            uint32_t frontGray = colorRefToDib(g_cfg.col2DFrontPrev);
            uint32_t topGhost  = colorRefToDib(g_cfg.col2DTopPrev);
            for (size_t i = g_app.drawnTrailCount; i < tr.size(); ++i) {
                const auto& s = tr[i];
                drawFrontSegClipped(g_app.pxFront, s.x0, s.z0, s.x1, s.z1, frontCm, frontGray);

                int tx0 = (int)std::lround(s.x0), ty0 = (kBedPx - 1) - (int)std::lround(s.y0);
                int tx1 = (int)std::lround(s.x1), ty1 = (kBedPx - 1) - (int)std::lround(s.y1);
                drawBresenhamPx(g_app.pxTop, tx0, ty0, tx1, ty1, topGhost);
            }
            g_app.drawnTrailCount = tr.size();
        }
    }

    for (const auto& line : consoleLinesToEmit) {
        appendConsoleUI(line);
    }
}

static void getFrontZoomRects(const RECT& rc, RECT& rcMinus, RECT& rcPlus) {
    // Compact 18x18 boxed '-' on left and '+' on right inside the white canvas
    rcMinus = {10, 5, 28, 23};
    rcPlus  = {rc.right - 28, 5, rc.right - 10, 23};
}

static bool ptInRectPadded(const RECT& r, int x, int y, int pad = 3) {
    return (x >= r.left - pad && x <= r.right + pad && y >= r.top - pad && y <= r.bottom + pad);
}

static LRESULT CALLBACK CartesianCanvasProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    bool isFront = (GetDlgCtrlID(hwnd) == ID_PRINT_CANVAS_FRONT);

    if (msg == WM_ERASEBKGND) return 1;

    if (isFront && msg == WM_SETCURSOR) {
        POINT pt;
        GetCursorPos(&pt);
        ScreenToClient(hwnd, &pt);
        RECT rc, rcM, rcP;
        GetClientRect(hwnd, &rc);
        getFrontZoomRects(rc, rcM, rcP);
        if ((ptInRectPadded(rcM, pt.x, pt.y) && g_app.frontScaleIdx < 3) ||
            (ptInRectPadded(rcP, pt.x, pt.y) && g_app.frontScaleIdx > 0)) {
            SetCursor(LoadCursorW(nullptr, IDC_HAND));
            return TRUE;
        }
        SetCursor(LoadCursorW(nullptr, IDC_ARROW));
        return TRUE;
    }

    if (isFront && msg == WM_LBUTTONDOWN) {
        int mx = (int)(short)LOWORD(lParam);
        int my = (int)(short)HIWORD(lParam);
        RECT rc, rcM, rcP;
        GetClientRect(hwnd, &rc);
        getFrontZoomRects(rc, rcM, rcP);
        int oldIdx = g_app.frontScaleIdx;
        if (ptInRectPadded(rcP, mx, my) && g_app.frontScaleIdx > 0) {
            // '+' zooms IN (22 -> 15 -> 10 -> 5 cm) so small parts look bigger
            g_app.frontScaleIdx--;
        } else if (ptInRectPadded(rcM, mx, my) && g_app.frontScaleIdx < 3) {
            // '-' zooms OUT (5 -> 10 -> 15 -> 22 cm)
            g_app.frontScaleIdx++;
        }
        if (g_app.frontScaleIdx != oldIdx) {
            redrawFrontDibOnly();
            InvalidateRect(hwnd, nullptr, FALSE);
        }
        return 0;
    }

    if (msg == WM_PAINT) {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        RECT rc;
        GetClientRect(hwnd, &rc);

        ensureCartesianDibs();
        int frontCm = getFrontScaleCm();
        int viewCm = isFront ? frontCm : 22;

        // Pure white double-buffered paint via memory DC
        HDC memDC = CreateCompatibleDC(hdc);
        HBITMAP memBmp = CreateCompatibleBitmap(hdc, rc.right, rc.bottom);
        HGDIOBJ oldMemBmp = SelectObject(memDC, memBmp);

        HBRUSH whiteBr = CreateSolidBrush(g_cfg.col2DBg);
        FillRect(memDC, &rc, whiteBr);
        DeleteObject(whiteBr);

        int plotX = (rc.right - kBedPx) / 2;
        int plotY = 26;

        // Blit 220x220 cached DIB
        HBITMAP srcDib = isFront ? g_app.hDibFront : g_app.hDibTop;
        if (srcDib) {
            HDC dibDC = CreateCompatibleDC(memDC);
            HGDIOBJ oldDib = SelectObject(dibDC, srcDib);
            BitBlt(memDC, plotX, plotY, kBedPx, kBedPx, dibDC, 0, 0, SRCCOPY);
            SelectObject(dibDC, oldDib);
            DeleteDC(dibDC);
        }

        // Draw active current layer highlight in crisp dark gray + live nozzle position
        TelemetrySnapshot t;
        bool hasGcode = false;
        int totalLayers = 0;
        std::wstring gcodeShort;
        float tipX = 0, tipY = 0, tipZ = 0;
        bool hasTip = false;
        {
            std::lock_guard<std::mutex> lk(g_app.dataMutex);
            t = g_app.telemetry;
            hasGcode = !g_app.vis.gcodeSegs.empty();
            totalLayers = g_app.vis.totalLayers;
            if (!g_app.vis.gcodePath.empty())
                gcodeShort = std::filesystem::path(g_app.vis.gcodePath).filename().wstring();

            if (hasGcode && g_app.liveVisIdx > 0 && g_app.currentVisLayer > 0) {
                const auto& segs = g_app.vis.gcodeSegs;
                size_t endIdx = std::min(g_app.liveVisIdx, segs.size());
                int curL = g_app.currentVisLayer;
                // Configurable active layer stroke color & width over lower layers
                HPEN activePen = CreatePen(PS_SOLID, std::clamp(g_cfg.activeLayerWidth, 1, 4), g_cfg.col2DActive);
                HGDIOBJ oldP = SelectObject(memDC, activePen);
                size_t startIdx = endIdx;
                while (startIdx > 0 && segs[startIdx - 1].layer == curL) --startIdx;
                for (size_t i = startIdx; i < endIdx; ++i) {
                    const auto& s = segs[i];
                    if (isFront) {
                        double px0 = 0, py0 = 0, px1 = 0, py1 = 0;
                        mapFrontMmToPx(s.x0, s.z0, frontCm, px0, py0);
                        mapFrontMmToPx(s.x1, s.z1, frontCm, px1, py1);
                        if (clipLineToBed(px0, py0, px1, py1)) {
                            MoveToEx(memDC, plotX + (int)std::lround(px0), plotY + (int)std::lround(py0), nullptr);
                            LineTo(memDC, plotX + (int)std::lround(px1), plotY + (int)std::lround(py1));
                        }
                    } else {
                        int x0 = plotX + std::clamp((int)std::lround(s.x0), 0, kBedPx - 1);
                        int x1 = plotX + std::clamp((int)std::lround(s.x1), 0, kBedPx - 1);
                        int y0 = plotY + (kBedPx - 1) - std::clamp((int)std::lround(s.y0), 0, kBedPx - 1);
                        int y1 = plotY + (kBedPx - 1) - std::clamp((int)std::lround(s.y1), 0, kBedPx - 1);
                        MoveToEx(memDC, x0, y0, nullptr);
                        LineTo(memDC, x1, y1);
                    }
                }
                SelectObject(memDC, oldP);
                DeleteObject(activePen);

                const auto& lastS = segs[endIdx - 1];
                tipX = lastS.x1; tipY = lastS.y1; tipZ = lastS.z1;
                hasTip = true;
            } else if (!hasGcode && !g_app.vis.liveTrail.empty() && t.hasPos) {
                // Fallback M114 trail mode: highlight current Z layer strokes in configured active color
                HPEN activePen = CreatePen(PS_SOLID, std::clamp(g_cfg.activeLayerWidth, 1, 4), g_cfg.col2DActive);
                HGDIOBJ oldP = SelectObject(memDC, activePen);
                for (const auto& s : g_app.vis.liveTrail) {
                    if (std::fabs((double)s.z1 - t.posZ) > 0.30) continue;
                    if (isFront) {
                        double px0 = 0, py0 = 0, px1 = 0, py1 = 0;
                        mapFrontMmToPx(s.x0, s.z0, frontCm, px0, py0);
                        mapFrontMmToPx(s.x1, s.z1, frontCm, px1, py1);
                        if (clipLineToBed(px0, py0, px1, py1)) {
                            MoveToEx(memDC, plotX + (int)std::lround(px0), plotY + (int)std::lround(py0), nullptr);
                            LineTo(memDC, plotX + (int)std::lround(px1), plotY + (int)std::lround(py1));
                        }
                    } else {
                        int x0 = plotX + std::clamp((int)std::lround(s.x0), 0, kBedPx - 1);
                        int x1 = plotX + std::clamp((int)std::lround(s.x1), 0, kBedPx - 1);
                        int y0 = plotY + (kBedPx - 1) - std::clamp((int)std::lround(s.y0), 0, kBedPx - 1);
                        int y1 = plotY + (kBedPx - 1) - std::clamp((int)std::lround(s.y1), 0, kBedPx - 1);
                        MoveToEx(memDC, x0, y0, nullptr);
                        LineTo(memDC, x1, y1);
                    }
                }
                SelectObject(memDC, oldP);
                DeleteObject(activePen);
            }
        }

        if (t.hasPos && isBedCoordValid((float)t.posX, (float)t.posY)) {
            tipX = (float)t.posX; tipY = (float)t.posY; tipZ = (float)t.posZ;
            hasTip = true;
        }

        // Nozzle indicator dot (white halo + bright red center)
        if (hasTip) {
            double nxd = 0, nyd = 0;
            bool visible = true;
            if (isFront) {
                mapFrontMmToPx(tipX, tipZ, frontCm, nxd, nyd);
                visible = (nxd >= 0.0 && nxd <= (double)(kBedPx - 1) && nyd >= 0.0 && nyd <= (double)(kBedPx - 1));
            } else {
                nxd = std::clamp((double)tipX, 0.0, (double)(kBedPx - 1));
                nyd = (double)(kBedPx - 1) - std::clamp((double)tipY, 0.0, (double)(kBedPx - 1));
            }
            if (visible) {
                int nx = plotX + (int)std::lround(nxd);
                int ny = plotY + (int)std::lround(nyd);
                HBRUSH redBr = CreateSolidBrush(g_cfg.col2DNozzle);
                HPEN haloPen = CreatePen(PS_SOLID, 2, RGB(255, 255, 255));
                HGDIOBJ oldB = SelectObject(memDC, redBr);
                HGDIOBJ oldP = SelectObject(memDC, haloPen);
                Ellipse(memDC, nx - 4, ny - 4, nx + 5, ny + 5);
                SelectObject(memDC, oldB);
                SelectObject(memDC, oldP);
                DeleteObject(redBr);
                DeleteObject(haloPen);
            }
        }

        // Titles, compact boxed '-' and '+' inside Front white box, Quadrant I / II labels, and cm ticks
        SetBkMode(memDC, TRANSPARENT);
        HGDIOBJ oldFont = SelectObject(memDC, g_app.hFontBold);
        SetTextColor(memDC, RGB(40, 46, 56));
        wchar_t titleBuf[96];
        if (isFront) {
            if (g_cfg.useInches)
                swprintf_s(titleBuf, L"%s  |  %.1f×%.1f in", tr(L"Vista de Frente (X - Z)", L"Front View (X - Z)"), dispLenCm((double)frontCm), dispLenCm((double)frontCm));
            else
                swprintf_s(titleBuf, L"%s  |  %d×%d cm", tr(L"Vista de Frente (X - Z)", L"Front View (X - Z)"), frontCm, frontCm);
        } else {
            if (g_cfg.useInches)
                swprintf_s(titleBuf, L"%s  |  %s %.1f×%.1f in", tr(L"Vista desde Arriba (X - Y)", L"Top View (X - Y)"), tr(L"Cama", L"Bed"), dispLenCm(g_cfg.bedSizeX / 10.0), dispLenCm(g_cfg.bedSizeY / 10.0));
            else
                swprintf_s(titleBuf, L"%s  |  %s %.0f×%.0f cm", tr(L"Vista desde Arriba (X - Y)", L"Top View (X - Y)"), tr(L"Cama", L"Bed"), g_cfg.bedSizeX / 10.0, g_cfg.bedSizeY / 10.0);
        }
        RECT topTitle = {32, 3, rc.right - 32, 23};
        DrawTextW(memDC, titleBuf, -1, &topTitle, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

        if (isFront) {
            RECT rcM, rcP;
            getFrontZoomRects(rc, rcM, rcP);
            auto drawBoxBtn = [&](const RECT& r, const wchar_t* sym, bool enabled) {
                HBRUSH bBr = CreateSolidBrush(enabled ? RGB(248, 250, 252) : RGB(252, 252, 253));
                HPEN bPen = CreatePen(PS_SOLID, 1, enabled ? RGB(90, 98, 112) : RGB(195, 200, 208));
                HGDIOBJ ob = SelectObject(memDC, bBr);
                HGDIOBJ op = SelectObject(memDC, bPen);
                Rectangle(memDC, r.left, r.top, r.right, r.bottom);
                SelectObject(memDC, ob);
                SelectObject(memDC, op);
                DeleteObject(bBr);
                DeleteObject(bPen);

                SetTextColor(memDC, enabled ? RGB(34, 40, 50) : RGB(180, 185, 194));
                RECT tr = r;
                DrawTextW(memDC, sym, -1, &tr, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            };
            drawBoxBtn(rcM, L"-", g_app.frontScaleIdx < 3);
            drawBoxBtn(rcP, L"+", g_app.frontScaleIdx > 0);
        }

        SelectObject(memDC, g_app.hFont);
        SetTextColor(memDC, RGB(115, 122, 134));
        // Quadrant II (left) and Quadrant I (right) indicators
        RECT q2 = {plotX + 5, plotY + 3, plotX + 46, plotY + 19};
        RECT q1 = {plotX + kBedPx - 46, plotY + 3, plotX + kBedPx - 5, plotY + 19};
        DrawTextW(memDC, L"Q II", -1, &q2, DT_LEFT | DT_SINGLELINE);
        DrawTextW(memDC, L"Q I",  -1, &q1, DT_RIGHT | DT_SINGLELINE);

        // Vertical axis cm ticks (left of plot)
        struct TickItem { double valCm; const wchar_t* txt; };
        std::vector<TickItem> vTicks;
        if (viewCm == 5) {
            vTicks = {{0, L"0"}, {1, L"1"}, {2, L"2"}, {3, L"3"}, {4, L"4"}, {5, L"5"}};
        } else if (viewCm == 10) {
            vTicks = {{0, L"0"}, {2.5, L"2.5"}, {5, L"5"}, {7.5, L"7.5"}, {10, L"10"}};
        } else if (viewCm == 15) {
            vTicks = {{0, L"0"}, {5, L"5"}, {10, L"10"}, {15, L"15"}};
        } else {
            vTicks = {{0, L"0"}, {5, L"5"}, {10, L"10"}, {15, L"15"}, {22, L"22"}};
        }
        for (const auto& vt : vTicks) {
            int py = plotY + (kBedPx - 1) - (int)std::lround((vt.valCm / (double)viewCm) * (double)(kBedPx - 1));
            RECT tr = {plotX - 38, py - 8, plotX - 5, py + 8};
            if (g_cfg.useInches) {
                wchar_t tb[16];
                swprintf_s(tb, L"%.1f", dispLenCm(vt.valCm));
                DrawTextW(memDC, tb, -1, &tr, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
            } else {
                DrawTextW(memDC, vt.txt, -1, &tr, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
            }
        }
        // Vertical axis name
        RECT vAxisLbl = {4, plotY + 95, plotX - 34, plotY + 125};
        wchar_t vAxisTxt[24];
        swprintf_s(vAxisTxt, L"%s\n%s", isFront ? L"+Z" : L"+Y", lenUnitCm());
        DrawTextW(memDC, vAxisTxt, -1, &vAxisLbl, DT_CENTER);

        // Horizontal X-axis ticks symmetric around 0 (Quadrant II negative, Quadrant I positive)
        std::vector<TickItem> xTicks;
        if (viewCm == 5) {
            xTicks = {{-2.5, L"-2.5"}, {-1.0, L"-1"}, {0.0, L"0"}, {1.0, L"+1"}, {2.5, L"+2.5"}};
        } else if (viewCm == 10) {
            xTicks = {{-5.0, L"-5"}, {-2.5, L"-2.5"}, {0.0, L"0"}, {2.5, L"+2.5"}, {5.0, L"+5"}};
        } else if (viewCm == 15) {
            xTicks = {{-7.5, L"-7.5"}, {-5.0, L"-5"}, {0.0, L"0"}, {5.0, L"+5"}, {7.5, L"+7.5"}};
        } else {
            xTicks = {{-11.0, L"-11"}, {-5.0, L"-5"}, {0.0, L"0"}, {5.0, L"+5"}, {11.0, L"+11"}};
        }
        double halfCm = (double)viewCm * 0.5;
        for (const auto& xt : xTicks) {
            int px = (int)std::lround(((xt.valCm + halfCm) / (double)viewCm) * (double)(kBedPx - 1));
            RECT tr = {plotX + px - 24, plotY + kBedPx + 1, plotX + px + 24, plotY + kBedPx + 17};
            if (g_cfg.useInches) {
                wchar_t tb[16];
                if (std::fabs(xt.valCm) < 0.01) wcscpy_s(tb, L"0");
                else swprintf_s(tb, L"%+.1f", dispLenCm(xt.valCm));
                DrawTextW(memDC, tb, -1, &tr, DT_CENTER | DT_SINGLELINE);
            } else {
                DrawTextW(memDC, xt.txt, -1, &tr, DT_CENTER | DT_SINGLELINE);
            }
        }

        // Bottom live telemetry line
        SetTextColor(memDC, RGB(58, 65, 76));
        wchar_t foot[200];
        int dp = g_cfg.useInches ? 2 : 1;
        if (isFront) {
            if (hasGcode) {
                swprintf_s(foot, L"%s %d / %d  |  Z: %.*f %s  |  %s",
                           tr(L"Capa", L"Layer"), g_app.currentVisLayer, totalLayers, dp, dispLenMm(tipZ), lenUnitMm(), gcodeShort.c_str());
            } else {
                swprintf_s(foot, L"Z: %.*f %s  |  %s (%zu seg)",
                           dp, dispLenMm(tipZ), lenUnitMm(), tr(L"Trazo M114", L"M114 Trail"), g_app.drawnTrailCount);
            }
        } else {
            double pct = (t.sdByteTot > 0) ? ((double)t.sdByteCur * 100.0 / (double)t.sdByteTot) : 0.0;
            swprintf_s(foot, L"X: %.*f %s   Y: %.*f %s  |  %s: %.1f%%",
                       dp, dispLenMm(tipX), lenUnitMm(), dp, dispLenMm(tipY), lenUnitMm(), tr(L"Avance", L"Progress"), pct);
        }
        RECT footRc = {6, rc.bottom - 19, rc.right - 6, rc.bottom - 2};
        DrawTextW(memDC, foot, -1, &footRc, DT_CENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

        SelectObject(memDC, oldFont);

        BitBlt(hdc, 0, 0, rc.right, rc.bottom, memDC, 0, 0, SRCCOPY);
        SelectObject(memDC, oldMemBmp);
        DeleteObject(memBmp);
        DeleteDC(memDC);

        EndPaint(hwnd, &ps);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// ============================================================================
// UI Helpers
// ============================================================================
static void appendConsoleUI(const std::wstring& line) {
    if (!g_app.hEditConsole) return;
    int len = GetWindowTextLengthW(g_app.hEditConsole);
    int lim = std::clamp(g_cfg.consoleTrimLimit, 8000, 180000);
    if (len > lim) {
        SendMessageW(g_app.hEditConsole, EM_SETSEL, 0, lim / 2);
        SendMessageW(g_app.hEditConsole, EM_REPLACESEL, FALSE, (LPARAM)L"");
        len = GetWindowTextLengthW(g_app.hEditConsole);
    }
    SendMessageW(g_app.hEditConsole, EM_SETSEL, len, len);
    std::wstring s = line + L"\r\n";
    SendMessageW(g_app.hEditConsole, EM_REPLACESEL, FALSE, (LPARAM)s.c_str());
    SendMessageW(g_app.hEditConsole, EM_SCROLLCARET, 0, 0);
}

static void refreshPortsUI() {
    g_app.ports = enumerateSerialPorts();
    SendMessageW(g_app.hComboPort, CB_RESETCONTENT, 0, 0);
    for (const auto& p : g_app.ports) {
        std::wstring lbl = (p.isLikelyPrinter ? L"[Ender 3] " : L"") + p.comName + L" — " + p.friendly;
        SendMessageW(g_app.hComboPort, CB_ADDSTRING, 0, (LPARAM)lbl.c_str());
    }
    if (!g_app.ports.empty()) {
        SendMessageW(g_app.hComboPort, CB_SETCURSEL, 0, 0);
    } else {
        SendMessageW(g_app.hComboPort, CB_ADDSTRING, 0, (LPARAM)L"(Sin puertos COM detectados)");
        SendMessageW(g_app.hComboPort, CB_SETCURSEL, 0, 0);
    }
}

static void syncTab4PrintModeUI() {
    bool printing = false;
    {
        std::lock_guard<std::mutex> lk(g_app.dataMutex);
        printing = g_app.telemetry.printing;
    }

    if (g_app.activeTab != 4) {
        for (HWND h : g_app.tab4NormalControls) ShowWindow(h, SW_HIDE);
        if (g_app.hPrintFrontCanvas) ShowWindow(g_app.hPrintFrontCanvas, SW_HIDE);
        if (g_app.hPrintTopCanvas) ShowWindow(g_app.hPrintTopCanvas, SW_HIDE);
        if (g_app.hBtnLoadGcode) ShowWindow(g_app.hBtnLoadGcode, SW_HIDE);
        if (g_app.hBtnTogglePrintView) ShowWindow(g_app.hBtnTogglePrintView, SW_HIDE);
        return;
    }

    bool show2D = printing && !g_app.showLiveTuningInPrint;
    for (HWND h : g_app.tab4NormalControls) ShowWindow(h, show2D ? SW_HIDE : SW_SHOW);
    if (g_app.hPrintFrontCanvas) ShowWindow(g_app.hPrintFrontCanvas, show2D ? SW_SHOW : SW_HIDE);
    if (g_app.hPrintTopCanvas) ShowWindow(g_app.hPrintTopCanvas, show2D ? SW_SHOW : SW_HIDE);
    if (g_app.hBtnLoadGcode) ShowWindow(g_app.hBtnLoadGcode, printing ? SW_SHOW : SW_HIDE);
    if (g_app.hBtnTogglePrintView) {
        ShowWindow(g_app.hBtnTogglePrintView, printing ? SW_SHOW : SW_HIDE);
        SetWindowTextW(g_app.hBtnTogglePrintView, show2D ? tr(L"Ajustes en Vivo", L"Live Tuning") : tr(L"Ver Planos 2D", L"2D Views"));
    }

    if (g_app.hLblSectionTitle) {
        if (show2D) {
            SetWindowTextW(g_app.hLblSectionTitle, tr(
                L"Imprimir  —  Planos Cartesianos 2D en Vivo (Cuadrantes I y II)",
                L"Print  —  Live 2D Cartesian Views (Quadrants I & II)"));
        } else if (printing) {
            SetWindowTextW(g_app.hLblSectionTitle, tr(
                L"Imprimir  —  Ajustes Seguros en Vivo (modo impresión activo)",
                L"Print  —  Safe Live Tuning (printing active)"));
        } else {
            SetWindowTextW(g_app.hLblSectionTitle, tr(
                L"Imprimir  —  Archivos de la Tarjeta SD y Ajustes Seguros en Vivo",
                L"Print  —  SD Card Files & Safe Live Tuning"));
        }
    }

    if (show2D) {
        if (g_app.hPrintFrontCanvas) InvalidateRect(g_app.hPrintFrontCanvas, nullptr, FALSE);
        if (g_app.hPrintTopCanvas) InvalidateRect(g_app.hPrintTopCanvas, nullptr, FALSE);
    }
}

static void switchTab(int idx) {
    if (idx < 0 || idx >= 5) return;

    bool printing = false;
    bool sdEmpty = false;
    {
        std::lock_guard<std::mutex> lk(g_app.dataMutex);
        printing = g_app.telemetry.printing;
        sdEmpty = g_app.sdFiles.empty() && !g_app.sdNoMedia;
    }
    // Strict print/upload lock: only Tab 4 (Imprimir) is accessible while printing or uploading!
    if ((printing || g_app.uploading.load()) && idx != 4) idx = 4;

    g_app.activeTab = idx;
    g_app.currentTabAtomic = idx;
    for (int t = 0; t < 5; ++t) {
        int cmd = (t == idx) ? SW_SHOW : SW_HIDE;
        for (HWND h : g_app.tabControls[t]) ShowWindow(h, cmd);
        if (g_app.hNavBtns[t]) InvalidateRect(g_app.hNavBtns[t], nullptr, TRUE);
    }
    static const wchar_t* kTitlesEs[5] = {
        L"Preparar  —  Movimiento de Ejes, Temperaturas y Extrusor",
        L"Control  —  Velocidad, Flujo, Z-Offset, Avanzado y EEPROM",
        L"Nivelación  —  Malla 6x6 Interactiva y Sensor CR-Touch",
        L"Sensores  —  Posición, Encoders, Finales de Carrera y HX711",
        L"Imprimir  —  Archivos de la Tarjeta SD y Ajustes Seguros en Vivo"
    };
    static const wchar_t* kTitlesEn[5] = {
        L"Prepare  —  Axis Jog, Temperatures & Extruder",
        L"Control  —  Speed, Flow, Z-Offset, Advanced & EEPROM",
        L"Leveling  —  Interactive 6x6 Bed Mesh & CR-Touch",
        L"Sensors  —  Position, Encoders, Endstops & HX711 Load Cell",
        L"Print  —  SD Card Files & Safe Live Tuning"
    };
    if (g_app.hLblSectionTitle) SetWindowTextW(g_app.hLblSectionTitle, g_cfg.useEnglish ? kTitlesEn[idx] : kTitlesEs[idx]);

    syncTab4PrintModeUI();

    if (idx == 2 && g_app.hMeshCanvas) InvalidateRect(g_app.hMeshCanvas, nullptr, TRUE);
    if (idx == 3 && g_app.connected && !printing) {
        enqueueCmd("M114", false, 2500);
        enqueueCmd("M119", false, 2500);
    }
    if (idx == 4 && g_app.connected && !printing && sdEmpty) {
        enqueueCmd("M21", false, 4000);
        enqueueCmd("M20 L", false, 10000);
    }
}

static bool isHx711Fault(const TelemetrySnapshot& t) {
    if (!g_cfg.hxGuardAutoZ || !t.hasHx) return false;
    return (t.hxRaw >= g_cfg.hxSatThr || t.hxRaw <= -g_cfg.hxSatThr || t.hxRaw == 0 || t.hxRaw == -1);
}

static void populateSdFilesUI() {
    if (!g_app.hListSdFiles) return;
    std::vector<SdFileEntry> files;
    bool noMedia = false;
    bool printing = false;
    {
        std::lock_guard<std::mutex> lk(g_app.dataMutex);
        files = g_app.sdFiles;
        noMedia = g_app.sdNoMedia;
        printing = g_app.telemetry.printing;
    }

    int prevSel = ListView_GetNextItem(g_app.hListSdFiles, -1, LVNI_SELECTED);
    ListView_DeleteAllItems(g_app.hListSdFiles);
    uint64_t totalBytes = 0;
    for (size_t i = 0; i < files.size(); ++i) {
        totalBytes += files[i].sizeBytes;
        std::wstring wname = utf8ToWide(files[i].displayName);
        std::wstring wsize = formatBytes(files[i].sizeBytes);
        LVITEMW item = {};
        item.mask = LVIF_TEXT;
        item.iItem = (int)i;
        item.pszText = &wname[0];
        ListView_InsertItem(g_app.hListSdFiles, &item);
        ListView_SetItemText(g_app.hListSdFiles, (int)i, 1, &wsize[0]);
    }
    if (prevSel >= 0 && prevSel < (int)files.size()) {
        ListView_SetItemState(g_app.hListSdFiles, prevSel, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
    }

    if (g_app.hLblSdInfo) {
        if (printing) {
            SetWindowTextW(g_app.hLblSdInfo, L"IMPRIMIENDO: lista SD en modo solo lectura (usa los ajustes en vivo a la derecha)");
        } else if (noMedia) {
            SetWindowTextW(g_app.hLblSdInfo, L"No hay tarjeta SD insertada en la impresora");
        } else if (!g_app.connected) {
            SetWindowTextW(g_app.hLblSdInfo, L"Conecta la impresora para ver los archivos de la SD");
        } else {
            wchar_t buf[160];
            swprintf_s(buf, L"SD: %zu archivo%s G-Code (%s)",
                       files.size(), files.size() == 1 ? L"" : L"s", formatBytes(totalBytes).c_str());
            SetWindowTextW(g_app.hLblSdInfo, buf);
        }
    }
}

static void loadZOffsetProfiles() {
    HKEY hKey = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\Ender3ControlCenter", 0, KEY_READ, &hKey) != ERROR_SUCCESS)
        return;
    wchar_t buf[64] = {};
    DWORD sz = sizeof(buf), type = 0;
    if (RegQueryValueExW(hKey, L"ZOffPLA", nullptr, &type, (LPBYTE)buf, &sz) == ERROR_SUCCESS && type == REG_SZ && buf[0]) {
        g_app.savedZOffPla = _wtof(buf);
        g_app.hasSavedZOffPla = true;
    }
    sz = sizeof(buf);
    if (RegQueryValueExW(hKey, L"ZOffABS", nullptr, &type, (LPBYTE)buf, &sz) == ERROR_SUCCESS && type == REG_SZ && buf[0]) {
        g_app.savedZOffAbs = _wtof(buf);
        g_app.hasSavedZOffAbs = true;
    }
    RegCloseKey(hKey);
}

static void saveZOffsetProfile(bool isAbs, double val) {
    HKEY hKey = nullptr;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, L"Software\\Ender3ControlCenter", 0, nullptr, 0,
                        KEY_WRITE, nullptr, &hKey, nullptr) == ERROR_SUCCESS) {
        wchar_t buf[32];
        swprintf_s(buf, L"%.2f", val);
        const wchar_t* name = isAbs ? L"ZOffABS" : L"ZOffPLA";
        RegSetValueExW(hKey, name, 0, REG_SZ, (const BYTE*)buf, (DWORD)((wcslen(buf) + 1) * sizeof(wchar_t)));
        RegCloseKey(hKey);
    }
    if (isAbs) { g_app.savedZOffAbs = val; g_app.hasSavedZOffAbs = true; }
    else       { g_app.savedZOffPla = val; g_app.hasSavedZOffPla = true; }
}

static void updateZOffsetProfileButtonsUI() {
    wchar_t buf[80];
    int p = g_cfg.useInches ? 3 : 2;
    if (g_app.hBtnZOffPla) {
        if (g_app.hasSavedZOffPla) swprintf_s(buf, L"%s (%.*f)", g_cfg.zProf1Name.c_str(), p, dispLenMm(g_app.savedZOffPla));
        else swprintf_s(buf, L"%s (vacío)", g_cfg.zProf1Name.c_str());
        SetWindowTextW(g_app.hBtnZOffPla, buf);
    }
    if (g_app.hBtnZOffAbs) {
        if (g_app.hasSavedZOffAbs) swprintf_s(buf, L"%s (%.*f)", g_cfg.zProf2Name.c_str(), p, dispLenMm(g_app.savedZOffAbs));
        else swprintf_s(buf, L"%s (vacío)", g_cfg.zProf2Name.c_str());
        SetWindowTextW(g_app.hBtnZOffAbs, buf);
    }
}

static std::wstring formatEtaWithFinishClock(int etaSec) {
    if (etaSec <= 0) return L"";
    int hrs = etaSec / 3600;
    int mins = (etaSec % 3600) / 60;
    if (hrs == 0 && mins == 0) mins = 1;

    SYSTEMTIME stNow = {};
    GetLocalTime(&stNow);
    FILETIME ftNow = {};
    SystemTimeToFileTime(&stNow, &ftNow);
    ULARGE_INTEGER ui = {};
    ui.LowPart = ftNow.dwLowDateTime;
    ui.HighPart = ftNow.dwHighDateTime;
    ui.QuadPart += (uint64_t)etaSec * 10000000ULL;
    FILETIME ftEnd = {ui.LowPart, ui.HighPart};
    SYSTEMTIME stEnd = {};
    FileTimeToSystemTime(&ftEnd, &stEnd);

    wchar_t buf[96];
    if (hrs > 0)
        swprintf_s(buf, L"  |  Restante: ~%dh %02dm (Fin ~%02d:%02d)", hrs, mins, stEnd.wHour, stEnd.wMinute);
    else
        swprintf_s(buf, L"  |  Restante: ~%d min (Fin ~%02d:%02d)", mins, stEnd.wHour, stEnd.wMinute);
    return buf;
}

static void updateControlsEnabled() {
    bool conn = g_app.connected.load();
    bool upl = g_app.uploading.load();
    bool lvl = g_app.levelingInProgress.load();
    bool printing = false;
    bool meshValid = false;
    bool hxFault = false;
    {
        std::lock_guard<std::mutex> lk(g_app.dataMutex);
        printing = g_app.telemetry.printing;
        meshValid = g_app.mesh.valid;
        hxFault = isHx711Fault(g_app.telemetry);
    }

    SetWindowTextW(g_app.hBtnConnect, conn ? tr(L"Desconectar", L"Disconnect") : tr(L"Conectar", L"Connect"));
    EnableWindow(g_app.hBtnConnect, !upl && !lvl);
    EnableWindow(g_app.hComboPort, !conn && !upl);
    EnableWindow(g_app.hBtnDetectCom, !conn && !upl);

    // Top print controls: ALWAYS allowed during print (Pause / Resume / Stop), locked during upload/leveling
    EnableWindow(g_app.hBtnPause, conn && printing && !upl && !lvl);
    EnableWindow(g_app.hBtnResume, conn && printing && !upl && !lvl);
    EnableWindow(g_app.hBtnStopPrint, conn && printing && !upl && !lvl);

    // Strictly LOCKED while printing, uploading, or leveling!
    bool idleOnly = conn && !printing && !upl && !lvl;
    int idleOnlyIds[] = {
        // Tab 0: Preparar (all locked during print/upload)
        ID_BTN_YP, ID_BTN_YM, ID_BTN_XM, ID_BTN_XP, ID_BTN_ZP, ID_BTN_ZM,
        ID_BTN_HOME_ALL, ID_BTN_HOME_XY, ID_BTN_HOME_Z, ID_BTN_MOTORS_OFF,
        ID_BTN_EXT_10, ID_BTN_EXT_50, ID_BTN_RET_10, ID_BTN_RET_50, ID_BTN_SERVICE_POS,
        ID_BTN_PRE_PLA, ID_BTN_PRE_ABS248, ID_BTN_PRE_ABS236, ID_BTN_COOLDOWN,
        ID_BTN_SET_NOZ, ID_BTN_SET_BED, ID_BTN_SET_FAN,
        // Tab 1: Control (all locked during print/upload)
        ID_BTN_SET_SPEED, ID_BTN_SPD_50, ID_BTN_SPD_100, ID_BTN_SPD_125, ID_BTN_SPD_150,
        ID_BTN_SET_FLOW, ID_BTN_FLW_90, ID_BTN_FLW_95, ID_BTN_FLW_100, ID_BTN_FLW_105,
        ID_BTN_Z_UP05, ID_BTN_Z_UP01, ID_BTN_Z_DN01, ID_BTN_Z_DN05, ID_BTN_READ_ZOFF,
        ID_BTN_ZOFF_LOAD_PLA, ID_BTN_ZOFF_SAVE_PLA, ID_BTN_ZOFF_LOAD_ABS, ID_BTN_ZOFF_SAVE_ABS,
        ID_BTN_SET_LA, ID_BTN_SET_IS, ID_BTN_PID_NOZ, ID_BTN_PID_BED,
        ID_BTN_EEPROM_SAVE, ID_BTN_EEPROM_LOAD, ID_BTN_EEPROM_RESET,
        // Tab 2: Nivelacion (all locked during print/upload/leveling)
        ID_BTN_MESH_READ, ID_BTN_MESH_ON, ID_BTN_MESH_OFF, ID_BTN_MESH_LIFTZ, ID_BTN_MESH_SAVE,
        ID_BTN_CR_DEPLOY, ID_BTN_CR_STOW, ID_BTN_CR_TEST,
        // Tab 3: Sensores (all locked during print/upload)
        ID_BTN_HX711_TARE, ID_BTN_HX711_READ, ID_BTN_REFRESH_SENSORS,
        // Tab 4: SD Print / Delete (locked during print/upload)
        ID_BTN_SD_PRINT, ID_BTN_SD_DELETE,
        // Bottom G-Code console (locked during print/upload for safety!)
        ID_EDIT_GCODE_IN, ID_BTN_SEND_GCODE
    };
    for (int id : idleOnlyIds) {
        HWND h = GetDlgItem(g_app.hwnd, id);
        if (h) EnableWindow(h, idleOnly);
    }

    // Procesar button: enabled when idle (to upload + auto-print) OR while uploading (acts as Cancelar!)
    if (g_app.hBtnSdProcess) {
        SetWindowTextW(g_app.hBtnSdProcess, upl ? tr(L"Cancelar", L"Cancel") : tr(L"Procesar", L"Process"));
        EnableWindow(g_app.hBtnSdProcess, conn && !printing && !lvl);
    }

    // Nivelar 6x6 button: enabled when idle OR while leveling (acts as Detener Nivelación!)
    if (g_app.hBtnLevel6x6) {
        bool cancellingLvl = lvl && g_app.cancelLeveling.load();
        SetWindowTextW(g_app.hBtnLevel6x6,
                       cancellingLvl ? tr(L"Deteniendo...", L"Stopping...")
                                     : (lvl ? tr(L"Detener Nivelación", L"Stop Leveling")
                                            : tr(L"Nivelar 6x6 en Vivo", L"Live 6x6 Leveling")));
        EnableWindow(g_app.hBtnLevel6x6, conn && !printing && !upl && !cancellingLvl);
    }

    // Auto Z-Offset safety guard: disabled during print/upload OR when HX711 is saturated (8388607)
    if (HWND hAutoZ = GetDlgItem(g_app.hwnd, ID_BTN_AUTO_ZOFF)) {
        EnableWindow(hAutoZ, idleOnly && !hxFault);
    }

    // Mesh point step buttons: only enabled when idle, mesh valid & a cell is selected
    bool canEditMeshPt = idleOnly && meshValid && (g_app.selMeshCol >= 0) && (g_app.selMeshRow >= 0);
    int meshStepIds[] = {
        ID_BTN_MESH_UP05, ID_BTN_MESH_UP01, ID_BTN_MESH_DN01, ID_BTN_MESH_DN05
    };
    for (int id : meshStepIds) {
        HWND h = GetDlgItem(g_app.hwnd, id);
        if (h) EnableWindow(h, canEditMeshPt);
    }

    // Safe live tuning parameters in Tab 4 (Imprimir): allowed while connected (except during M28 upload)
    int livePrintIds[] = {
        ID_EDIT_LIVE_NOZ, ID_BTN_LIVE_NOZ, ID_BTN_LIVE_NOZ_200, ID_BTN_LIVE_NOZ_236, ID_BTN_LIVE_NOZ_248,
        ID_EDIT_LIVE_BED, ID_BTN_LIVE_BED, ID_BTN_LIVE_BED_60,  ID_BTN_LIVE_BED_95,  ID_BTN_LIVE_BED_100,
        ID_EDIT_LIVE_FAN, ID_BTN_LIVE_FAN, ID_BTN_LIVE_FAN_0,   ID_BTN_LIVE_FAN_50,  ID_BTN_LIVE_FAN_100,
        ID_EDIT_LIVE_SPD, ID_BTN_LIVE_SPD, ID_BTN_LIVE_SPD_50,  ID_BTN_LIVE_SPD_100, ID_BTN_LIVE_SPD_125,
        ID_EDIT_LIVE_FLW, ID_BTN_LIVE_FLW, ID_BTN_LIVE_FLW_95,  ID_BTN_LIVE_FLW_100, ID_BTN_LIVE_FLW_105,
        ID_BTN_LIVE_Z_UP05, ID_BTN_LIVE_Z_UP01, ID_BTN_LIVE_Z_DN01, ID_BTN_LIVE_Z_DN05
    };
    for (int id : livePrintIds) {
        HWND h = GetDlgItem(g_app.hwnd, id);
        if (h) EnableWindow(h, conn && !upl);
    }

    // Lock navigation to ONLY 'Imprimir' while printing or uploading!
    bool lockNav = printing || upl;
    for (int i = 0; i < 4; ++i) {
        if (g_app.hNavBtns[i]) {
            EnableWindow(g_app.hNavBtns[i], !lockNav);
            InvalidateRect(g_app.hNavBtns[i], nullptr, TRUE);
        }
    }
    if (g_app.hNavBtns[4]) InvalidateRect(g_app.hNavBtns[4], nullptr, TRUE);
    syncTab4PrintModeUI();
}

static void updateTelemetryUI() {
    TelemetrySnapshot t;
    MeshData m;
    {
        std::lock_guard<std::mutex> lk(g_app.dataMutex);
        t = g_app.telemetry;
        m = g_app.mesh;
    }

    // Temps (°C or °F)
    wchar_t buf[256];
    int nozPct = (t.nozPwm * 100) / 127;
    int bedPct = (t.bedPwm * 100) / 127;
    int fanPct = (t.fanPwm * 100) / 255;
    swprintf_s(buf, L"%s: %.1f / %.0f %s  (PWM %d%%)", tr(L"Boquilla", L"Nozzle"), dispTemp(t.nozCur), dispTemp(t.nozTar), tempUnitStr(), std::min(100, nozPct));
    SetWindowTextW(g_app.hLblTempNoz, buf);
    SendMessageW(g_app.hProgNoz, PBM_SETRANGE32, 0, g_cfg.maxNozSafeC);
    SendMessageW(g_app.hProgNoz, PBM_SETPOS, (int)t.nozCur, 0);

    swprintf_s(buf, L"%s: %.1f / %.0f %s  (PWM %d%%)", tr(L"Cama", L"Bed"), dispTemp(t.bedCur), dispTemp(t.bedTar), tempUnitStr(), std::min(100, bedPct));
    SetWindowTextW(g_app.hLblTempBed, buf);
    SendMessageW(g_app.hProgBed, PBM_SETRANGE32, 0, g_cfg.maxBedSafeC);
    SendMessageW(g_app.hProgBed, PBM_SETPOS, (int)t.bedCur, 0);

    swprintf_s(buf, L"%s: %d%%", tr(L"Ventilador Capa", L"Part Fan"), std::min(100, fanPct));
    SetWindowTextW(g_app.hLblFanPwm, buf);

    // Print progress + real ETA & finish clock time (do not overwrite upload progress while uploading!)
    if (!g_app.uploading.load()) {
        if (t.printing && t.sdByteTot > 0) {
            double pct = (double)t.sdByteCur * 100.0 / (double)t.sdByteTot;
            g_app.lastPrintPct = pct;

            // Track live throughput for accurate ETA + finish clock time
            auto nowTp = std::chrono::steady_clock::now();
            if (!g_app.printEtaArmed || t.sdByteCur < g_app.printEtaStartByte) {
                g_app.printEtaArmed = true;
                g_app.printEtaStartByte = t.sdByteCur;
                g_app.printEtaStartTime = nowTp;
            }
            std::wstring etaTxt;
            double elapSec = std::chrono::duration<double>(nowTp - g_app.printEtaStartTime).count();
            if (elapSec >= 12.0 && t.sdByteCur > g_app.printEtaStartByte + 400 && t.sdByteTot > t.sdByteCur) {
                double bytesPerSec = (double)(t.sdByteCur - g_app.printEtaStartByte) / elapSec;
                if (bytesPerSec > 1.0) {
                    int etaSec = (int)((double)(t.sdByteTot - t.sdByteCur) / bytesPerSec);
                    if (etaSec > 0 && etaSec < 72 * 3600) etaTxt = formatEtaWithFinishClock(etaSec);
                }
            }

            // Thermal drop safety alert during printing (configurable drop threshold)
            if (t.nozTar >= 150.0) {
                if (t.nozCur >= t.nozTar - 5.0) {
                    g_app.nozReachedTarget = true;
                    g_app.thermalAlertFired = false;
                } else if (g_app.nozReachedTarget && !g_app.thermalAlertFired && t.nozCur < t.nozTar - g_cfg.thermalDropAlertC) {
                    g_app.thermalAlertFired = true;
                    playEventSound(ALERT_ERROR_TEMP, true);
                    wchar_t am[160];
                    swprintf_s(am, L"[ALERTA TERMICA] La temperatura de la boquilla cayo mas de %.1f %s durante la impresion!",
                               dispTempDelta(g_cfg.thermalDropAlertC), tempUnitStr());
                    appendConsoleUI(am);
                }
            }

            std::wstring fname = t.currentFile.empty() ? L"Archivo SD" : utf8ToWide(t.currentFile);
            std::wstring ptime = (!etaTxt.empty())
                ? etaTxt
                : (t.printTime.empty() ? L"" : (L"  |  Tiempo: " + utf8ToWide(t.printTime)));
            swprintf_s(buf, L"%s: %s  —  %.1f%%%s", tr(L"IMPRIMIENDO", L"PRINTING"), fname.c_str(), pct, ptime.c_str());
            SetWindowTextW(g_app.hLblPrintState, buf);
            SendMessageW(g_app.hProgPrint, PBM_SETRANGE32, 0, 1000);
            SendMessageW(g_app.hProgPrint, PBM_SETPOS, (int)(pct * 10.0), 0);
            if (g_app.hLblSdInfo) {
                SetWindowTextW(g_app.hLblSdInfo, tr(
                    L"IMPRIMIENDO: modo solo lectura (usa los ajustes seguros a la derecha)",
                    L"PRINTING: read-only SD list (use safe live tuning on the right)"));
            }
        } else if (g_app.connected) {
            SetWindowTextW(g_app.hLblPrintState, tr(L"Estado: En reposo (lista para recibir comandos)", L"Status: Idle (ready for commands)"));
            SendMessageW(g_app.hProgPrint, PBM_SETPOS, 0, 0);
        } else {
            SetWindowTextW(g_app.hLblPrintState, tr(L"Estado: Desconectada", L"Status: Disconnected"));
            SendMessageW(g_app.hProgPrint, PBM_SETPOS, 0, 0);
        }
    }

    // Z-Offset
    int lp = g_cfg.useInches ? 3 : 2;
    if (t.hasZOffset) {
        swprintf_s(buf, L"Z-Offset actual: %.*f %s", lp, dispLenMm(t.zOffset), lenUnitMm());
        SetWindowTextW(g_app.hLblZOff, buf);
        if (g_app.hLblLiveZOff) {
            swprintf_s(buf, L"Z-Offset en vivo (Babystep): %.*f %s", lp, dispLenMm(t.zOffset), lenUnitMm());
            SetWindowTextW(g_app.hLblLiveZOff, buf);
        }
    }

    // Sensors & Encoders tab
    if (t.hasPos) {
        swprintf_s(buf, L"Eje X: %7.*f %s   (Pasos / Encoder: %ld)", lp, dispLenMm(t.posX), lenUnitMm(), t.cntX);
        SetWindowTextW(g_app.hLblPosX, buf);
        swprintf_s(buf, L"Eje Y: %7.*f %s   (Pasos / Encoder: %ld)", lp, dispLenMm(t.posY), lenUnitMm(), t.cntY);
        SetWindowTextW(g_app.hLblPosY, buf);
        swprintf_s(buf, L"Eje Z: %7.*f %s   (Pasos / Encoder: %ld)", lp, dispLenMm(t.posZ), lenUnitMm(), t.cntZ);
        SetWindowTextW(g_app.hLblPosZ, buf);
        swprintf_s(buf, L"Extrusor E: %7.*f %s", lp, dispLenMm(t.posE), lenUnitMm());
        SetWindowTextW(g_app.hLblPosE, buf);
    }

    if (t.hasEndstops) {
        auto fmtEnd = [](const std::string& raw) -> std::wstring {
            std::string low = toLowerAscii(raw);
            if (low.find("trigger") != std::string::npos) return L"ACTIVADO (TRIGGERED)";
            if (low.find("open") != std::string::npos) return L"ABIERTO (open)";
            return utf8ToWide(raw);
        };
        SetWindowTextW(g_app.hLblEndX,   (L"Final de carrera X_MIN :  " + fmtEnd(t.endX)).c_str());
        SetWindowTextW(g_app.hLblEndY,   (L"Final de carrera Y_MIN :  " + fmtEnd(t.endY)).c_str());
        SetWindowTextW(g_app.hLblEndZ,   (L"Sensor Z / CR-Touch    :  " + fmtEnd(t.endZ)).c_str());
        SetWindowTextW(g_app.hLblEndFil, (L"Sensor Filamento       :  " + fmtEnd(t.endFil)).c_str());
    }

    if (!t.fwInfo.empty()) {
        SetWindowTextW(g_app.hLblFwInfo, (L"Firmware: " + utf8ToWide(t.fwInfo)).c_str());
    }

    // HX711 live readout
    if (t.hxUnsupported) {
        SetWindowTextW(g_app.hLblHxVal, L"HX711: Requiere firmware V1.1.0C_IA3 (ia3fix.bin)");
        SendMessageW(g_app.hProgHx, PBM_SETPOS, 0, 0);
    } else if (t.hasHx) {
        long delta = t.hxRaw - t.hxTare;
        long absD = std::labs(delta);
        bool saturated = (t.hxRaw >= g_cfg.hxSatThr || t.hxRaw <= -g_cfg.hxSatThr);
        wchar_t stateBuf[64] = L"REPOSO";
        if (t.hxRaw == 0 || t.hxRaw == -1) wcscpy_s(stateBuf, L"SIN SENAL (revisar cable)");
        else if (saturated) wcscpy_s(stateBuf, g_cfg.hxGuardAutoZ ? L"SATURADO (Auto Z-Off bloqueado)" : L"SATURADO");
        else if (absD >= g_cfg.hxOverloadThr) swprintf_s(stateBuf, L"SOBREPRESION (>= %ld)", g_cfg.hxOverloadThr);
        else if (absD >= g_cfg.hxContactThr)  swprintf_s(stateBuf, L"CONTACTO (>= %ld)", g_cfg.hxContactThr);
        swprintf_s(buf, L"HX711: %ld  |  Delta: %+ld  |  Estado: %s", t.hxRaw, delta, stateBuf);
        SetWindowTextW(g_app.hLblHxVal, buf);
        int progMax = (int)std::max<long>(1000L, g_cfg.hxOverloadThr);
        SendMessageW(g_app.hProgHx, PBM_SETRANGE32, 0, progMax);
        SendMessageW(g_app.hProgHx, PBM_SETPOS, saturated ? progMax : (int)std::min<long>(progMax, absD), 0);
    }

    // Handle print start / stop transitions & live 2D Cartesian layer sync
    if (t.printing && !g_app.prevPrintingUi) {
        g_app.prevPrintingUi = true;
        g_app.userStoppedPrint = false;
        g_app.printEtaArmed = false;
        g_app.nozReachedTarget = false;
        g_app.thermalAlertFired = false;
        g_app.lastPrintPct = 0.0;
        g_app.showLiveTuningInPrint = false;
        g_app.frontScaleIdx = 3; // Default 22 cm
        resetCartesianDibs();
        switchTab(4);
    } else if (!t.printing && g_app.prevPrintingUi) {
        g_app.prevPrintingUi = false;
        g_app.printEtaArmed = false;
        g_app.nozReachedTarget = false;
        g_app.thermalAlertFired = false;
        g_app.showLiveTuningInPrint = false;
        if (!g_app.userStoppedPrint && g_app.lastPrintPct >= 95.0) {
            playEventSound(ALERT_PRINT_DONE, true);
            appendConsoleUI(L"[Completado] Impresion finalizada al 100%!");
            SendMessageW(g_app.hStatusBar, SB_SETTEXTW, 0, (LPARAM)L"Impresion finalizada al 100%!");
        }
        g_app.userStoppedPrint = false;
        syncTab4PrintModeUI();
        populateSdFilesUI();
    }

    if (t.printing) {
        if (g_app.activeTab != 4) switchTab(4);
        // Trigger local PC G-code auto-match as soon as we know file/size (zero printer interruption!)
        if (t.sdByteTot > 0 && !g_app.gcodeLoaderBusy.load()) {
            std::string key = makePrintKey(t.currentFile, t.sdByteTot);
            bool needLoad = false;
            {
                std::lock_guard<std::mutex> lk(g_app.dataMutex);
                if (g_app.vis.activeKey != key && (!t.currentFile.empty() || !g_app.vis.gcodeSearchStarted)) {
                    needLoad = true;
                }
            }
            if (needLoad) {
                startLoadGcodeAsync(key, t.currentFile, t.sdByteTot);
            }
        }
        syncCartesianDibsFromProgress();
        if (g_app.hPrintFrontCanvas && IsWindowVisible(g_app.hPrintFrontCanvas))
            InvalidateRect(g_app.hPrintFrontCanvas, nullptr, FALSE);
        if (g_app.hPrintTopCanvas && IsWindowVisible(g_app.hPrintTopCanvas))
            InvalidateRect(g_app.hPrintTopCanvas, nullptr, FALSE);
    }

    updateControlsEnabled();
}

static void updateMeshSelectionUI() {
    if (!g_app.hLblMeshSel) return;
    MeshData m;
    {
        std::lock_guard<std::mutex> lk(g_app.dataMutex);
        m = g_app.mesh;
    }
    if (!m.valid || g_app.selMeshCol < 0 || g_app.selMeshRow < 0 ||
        g_app.selMeshCol >= m.cols || g_app.selMeshRow >= m.rows) {
        SetWindowTextW(g_app.hLblMeshSel, L"Punto seleccionado: ninguno (toca cualquier cuadro de color para mover la boquilla)");
        return;
    }
    double px = 0.0, py = 0.0;
    getMeshPhysicalXY(g_app.selMeshCol, g_app.selMeshRow, m.cols, m.rows, px, py);
    double val = m.values[g_app.selMeshRow][g_app.selMeshCol];
    wchar_t buf[200];
    int lp = g_cfg.useInches ? 3 : 2;
    swprintf_s(buf, L"Punto [Col %d, Fila %d] (X=%.*f, Y=%.*f %s)  |  Nivel actual: %+.*f %s",
               g_app.selMeshCol, g_app.selMeshRow,
               g_cfg.useInches ? 2 : 1, dispLenMm(px),
               g_cfg.useInches ? 2 : 1, dispLenMm(py), lenUnitMm(),
               lp, dispLenMm(val), lenUnitMm());
    SetWindowTextW(g_app.hLblMeshSel, buf);
}

static void updateMeshStatsUI() {
    MeshData m;
    bool inLvl = g_app.levelingInProgress.load();
    bool probed[8][8] = {};
    int ptCur = 0, ptTot = 36;
    {
        std::lock_guard<std::mutex> lk(g_app.dataMutex);
        m = g_app.mesh;
        std::memcpy(probed, g_app.meshProbedMask, sizeof(probed));
        ptCur = g_app.levelingPtCur;
        ptTot = g_app.levelingPtTot;
    }
    if (m.valid) {
        double mn = 1e9, mx = -1e9;
        int cnt = 0;
        for (int r = 0; r < m.rows; ++r)
            for (int c = 0; c < m.cols; ++c) {
                if (inLvl && !probed[r][c]) continue;
                mn = std::min(mn, m.values[r][c]);
                mx = std::max(mx, m.values[r][c]);
                cnt++;
            }
        wchar_t buf[200];
        int lp = g_cfg.useInches ? 3 : 2;
        if (inLvl) {
            if (cnt > 0)
                swprintf_s(buf, L"Nivelando en vivo: %d / %d  |  Min: %+.*f  |  Max: %+.*f  |  Desv: %.*f %s",
                           ptCur, ptTot, lp, dispLenMm(mn), lp, dispLenMm(mx), lp, dispLenMm(mx - mn), lenUnitMm());
            else
                swprintf_s(buf, L"Nivelando en vivo: haciendo Home (G28) y preparando punto 1 / %d...", ptTot);
        } else {
            swprintf_s(buf, L"Malla %dx%d (%s)  |  Min: %+.*f %s  |  Max: %+.*f %s  |  Desv: %.*f %s",
                       m.cols, m.rows, m.active ? L"ACTIVA" : L"APAGADA",
                       lp, dispLenMm(mn), lenUnitMm(),
                       lp, dispLenMm(mx), lenUnitMm(),
                       lp, dispLenMm(mx - mn), lenUnitMm());
        }
        SetWindowTextW(g_app.hLblMeshStats, buf);
    }
    updateMeshSelectionUI();
    updateControlsEnabled();
    if (g_app.hMeshCanvas) InvalidateRect(g_app.hMeshCanvas, nullptr, TRUE);
}

// ============================================================================
// Subclass G-Code input box so Enter sends immediately
// ============================================================================
static LRESULT CALLBACK GcodeEditProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_KEYDOWN && wParam == VK_RETURN) {
        SendMessageW(g_app.hwnd, WM_COMMAND, ID_BTN_SEND_GCODE, 0);
        return 0;
    }
    return CallWindowProcW(g_app.origGcodeEditProc, hwnd, msg, wParam, lParam);
}

// ============================================================================
// Create Controls
// ============================================================================
static HWND mkCtrl(const wchar_t* cls, const wchar_t* text, DWORD style, DWORD exStyle,
                   int x, int y, int w, int h, HWND parent, int id, HFONT font, int tabIdx = -1) {
    HWND ctrl = CreateWindowExW(exStyle, cls, text, WS_CHILD | WS_VISIBLE | style,
                                x, y, w, h, parent, (HMENU)(intptr_t)id, nullptr, nullptr);
    if (font) SendMessageW(ctrl, WM_SETFONT, (WPARAM)font, TRUE);
    if (tabIdx >= 0 && tabIdx < 5) g_app.tabControls[tabIdx].push_back(ctrl);
    return ctrl;
}

static void buildUI(HWND hwnd) {
    g_app.hFont = CreateFontW(-14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                              DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                              CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    g_app.hFontBold = CreateFontW(-14, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                                  DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                  CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    g_app.hFontBig = CreateFontW(-17, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                                 DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                 CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Consolas");
    g_app.hFontMono = CreateFontW(-13, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                                  DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                  CLEARTYPE_QUALITY, FIXED_PITCH | FF_MODERN, L"Consolas");

    // ---- ROW 1: Connection + Industrial CNC Gear Settings Button (directly above Detener!) ----
    g_app.hComboPort = mkCtrl(WC_COMBOBOXW, L"", CBS_DROPDOWNLIST | WS_VSCROLL, 0, 12, 10, 560, 220, hwnd, ID_COMBO_PORT, g_app.hFont);
    g_app.hBtnDetectCom = mkCtrl(L"BUTTON", L"Detectar COM", BS_PUSHBUTTON, 0, 580, 9, 130, 27, hwnd, ID_BTN_DETECT_COM, g_app.hFont);
    g_app.hBtnConnect = mkCtrl(L"BUTTON", L"Conectar", BS_DEFPUSHBUTTON, 0, 718, 9, 130, 27, hwnd, ID_BTN_CONNECT, g_app.hFontBold);
    g_app.hBtnSettings = mkCtrl(L"BUTTON", L"Ajustes", BS_OWNERDRAW | WS_TABSTOP, 0, 934, 8, 98, 29, hwnd, ID_BTN_SETTINGS, g_app.hFontBold);

    // ---- ROW 2: Live Print Progress ----
    g_app.hLblPrintState = mkCtrl(L"STATIC", L"Estado: Desconectada", SS_LEFT, 0, 12, 46, 710, 18, hwnd, ID_LBL_PRINT_STATE, g_app.hFontBold);
    g_app.hProgPrint = mkCtrl(PROGRESS_CLASSW, L"", PBS_SMOOTH, 0, 12, 66, 710, 16, hwnd, ID_PROG_PRINT, nullptr);
    g_app.hBtnPause = mkCtrl(L"BUTTON", L"Pausar", BS_PUSHBUTTON, 0, 734, 54, 92, 28, hwnd, ID_BTN_PAUSE, g_app.hFont);
    g_app.hBtnResume = mkCtrl(L"BUTTON", L"Reanudar", BS_PUSHBUTTON, 0, 832, 54, 96, 28, hwnd, ID_BTN_RESUME, g_app.hFont);
    g_app.hBtnStopPrint = mkCtrl(L"BUTTON", L"Detener", BS_PUSHBUTTON, 0, 934, 54, 98, 28, hwnd, ID_BTN_STOP_PRINT, g_app.hFontBold);

    // ---- ROW 3: Live Temps ----
    g_app.hLblTempNoz = mkCtrl(L"STATIC", L"Boquilla: 0.0 / 0 °C  (PWM 0%)", SS_LEFT, 0, 12, 92, 340, 18, hwnd, ID_LBL_TEMP_NOZZLE, g_app.hFontBold);
    g_app.hProgNoz = mkCtrl(PROGRESS_CLASSW, L"", PBS_SMOOTH, 0, 12, 112, 340, 12, hwnd, ID_PROG_NOZZLE, nullptr);
    g_app.hLblTempBed = mkCtrl(L"STATIC", L"Cama: 0.0 / 0 °C  (PWM 0%)", SS_LEFT, 0, 372, 92, 340, 18, hwnd, ID_LBL_TEMP_BED, g_app.hFontBold);
    g_app.hProgBed = mkCtrl(PROGRESS_CLASSW, L"", PBS_SMOOTH, 0, 372, 112, 340, 12, hwnd, ID_PROG_BED, nullptr);
    g_app.hLblFanPwm = mkCtrl(L"STATIC", L"Ventilador Capa: 0%", SS_LEFT, 0, 734, 102, 298, 20, hwnd, ID_LBL_FAN_PWM, g_app.hFontBold);

    // ---- LEFT NAVIGATION SIDEBAR (no numbers, short names) ----
    const wchar_t* navNames[5] = {L"Preparar", L"Control", L"Nivelación", L"Sensores", L"Imprimir"};
    const int navIds[5] = {ID_NAV_PREPARAR, ID_NAV_CONTROL, ID_NAV_NIVELACION, ID_NAV_SENSORES, ID_NAV_IMPRIMIR};
    for (int i = 0; i < 5; ++i) {
        g_app.hNavBtns[i] = mkCtrl(L"BUTTON", navNames[i], BS_OWNERDRAW | WS_TABSTOP, 0,
                                   12, 136 + i * 68, 124, 56, hwnd, navIds[i], g_app.hFontBold);
    }

    // ---- SECTION HEADER ----
    g_app.hLblSectionTitle = mkCtrl(L"STATIC", L"Preparar", SS_LEFT, 0, 148, 139, 540, 22, hwnd, ID_LBL_SECTION_TITLE, g_app.hFontBold);
    g_app.hBtnLoadGcode = mkCtrl(L"BUTTON", L"Cargar .gcode (PC)", BS_PUSHBUTTON, 0, 696, 135, 148, 25, hwnd, ID_BTN_LOAD_GCODE, g_app.hFont);
    g_app.hBtnTogglePrintView = mkCtrl(L"BUTTON", L"Ajustes en Vivo", BS_PUSHBUTTON, 0, 852, 135, 178, 25, hwnd, ID_BTN_TOGGLE_PRINT_VIEW, g_app.hFontBold);
    ShowWindow(g_app.hBtnLoadGcode, SW_HIDE);
    ShowWindow(g_app.hBtnTogglePrintView, SW_HIDE);

    int tx = 148, ty = 166;

    // ==================== TAB 0: PREPARAR ====================
    mkCtrl(L"BUTTON", L"Movimiento de Ejes (Jog)", BS_GROUPBOX, 0, tx, ty, 330, 286, hwnd, 0, g_app.hFontBold, 0);
    mkCtrl(L"STATIC", L"Paso:", SS_LEFT, 0, tx + 16, ty + 28, 42, 20, hwnd, 0, g_app.hFont, 0);
    g_app.hCmbStep = mkCtrl(WC_COMBOBOXW, L"", CBS_DROPDOWNLIST, 0, tx + 60, ty + 24, 88, 140, hwnd, ID_CMB_STEP, g_app.hFont, 0);
    const wchar_t* steps[] = {L"0.1 mm", L"1 mm", L"10 mm", L"50 mm"};
    for (auto s : steps) SendMessageW(g_app.hCmbStep, CB_ADDSTRING, 0, (LPARAM)s);
    SendMessageW(g_app.hCmbStep, CB_SETCURSEL, 2, 0); // 10mm default

    mkCtrl(L"BUTTON", L"Y +", BS_PUSHBUTTON, 0, tx + 80,  ty + 62, 60, 38, hwnd, ID_BTN_YP, g_app.hFontBold, 0);
    mkCtrl(L"BUTTON", L"X -", BS_PUSHBUTTON, 0, tx + 16,  ty + 104, 60, 38, hwnd, ID_BTN_XM, g_app.hFontBold, 0);
    mkCtrl(L"BUTTON", L"HOME", BS_PUSHBUTTON, 0, tx + 80, ty + 104, 60, 38, hwnd, ID_BTN_HOME_ALL, g_app.hFontBold, 0);
    mkCtrl(L"BUTTON", L"X +", BS_PUSHBUTTON, 0, tx + 144, ty + 104, 60, 38, hwnd, ID_BTN_XP, g_app.hFontBold, 0);
    mkCtrl(L"BUTTON", L"Y -", BS_PUSHBUTTON, 0, tx + 80,  ty + 146, 60, 38, hwnd, ID_BTN_YM, g_app.hFontBold, 0);

    mkCtrl(L"BUTTON", L"Z + (Subir)", BS_PUSHBUTTON, 0, tx + 224, ty + 62, 90, 42, hwnd, ID_BTN_ZP, g_app.hFontBold, 0);
    mkCtrl(L"BUTTON", L"Z - (Bajar)", BS_PUSHBUTTON, 0, tx + 224, ty + 142, 90, 42, hwnd, ID_BTN_ZM, g_app.hFontBold, 0);

    mkCtrl(L"BUTTON", L"Home XY", BS_PUSHBUTTON, 0, tx + 16, ty + 204, 92, 30, hwnd, ID_BTN_HOME_XY, g_app.hFont, 0);
    mkCtrl(L"BUTTON", L"Home Z", BS_PUSHBUTTON, 0, tx + 116, ty + 204, 92, 30, hwnd, ID_BTN_HOME_Z, g_app.hFont, 0);
    mkCtrl(L"BUTTON", L"Apagar Motores (M84)", BS_PUSHBUTTON, 0, tx + 16, ty + 242, 298, 30, hwnd, ID_BTN_MOTORS_OFF, g_app.hFont, 0);

    // Temps & Preheat group — 4 visually identical full-width buttons stacked cleanly downward
    int tx2 = tx + 344;
    mkCtrl(L"BUTTON", L"Precalentamiento y Temperaturas", BS_GROUPBOX, 0, tx2, ty, 330, 286, hwnd, 0, g_app.hFontBold, 0);
    mkCtrl(L"BUTTON", L"Precalentar PLA (200 / 60)",       BS_PUSHBUTTON, 0, tx2 + 16, ty + 24,  298, 28, hwnd, ID_BTN_PRE_PLA,    g_app.hFont, 0);
    mkCtrl(L"BUTTON", L"Precalentar ABS (248 / 95)",       BS_PUSHBUTTON, 0, tx2 + 16, ty + 58,  298, 28, hwnd, ID_BTN_PRE_ABS248, g_app.hFont, 0);
    mkCtrl(L"BUTTON", L"Precalentar ABS Suave (236 / 95)", BS_PUSHBUTTON, 0, tx2 + 16, ty + 92,  298, 28, hwnd, ID_BTN_PRE_ABS236, g_app.hFont, 0);
    mkCtrl(L"BUTTON", L"Enfriar Todo (0°C / Fan 0%)",      BS_PUSHBUTTON, 0, tx2 + 16, ty + 126, 298, 28, hwnd, ID_BTN_COOLDOWN,   g_app.hFont, 0);

    mkCtrl(L"STATIC", L"Boquilla (°C):", SS_LEFT, 0, tx2 + 16, ty + 170, 95, 20, hwnd, 0, g_app.hFont, 0);
    g_app.hEditSetNoz = mkCtrl(L"EDIT", L"248", ES_NUMBER, WS_EX_CLIENTEDGE, tx2 + 118, ty + 166, 70, 24, hwnd, ID_EDIT_SET_NOZ, g_app.hFont, 0);
    mkCtrl(L"BUTTON", L"Aplicar", BS_PUSHBUTTON, 0, tx2 + 196, ty + 165, 118, 26, hwnd, ID_BTN_SET_NOZ, g_app.hFont, 0);

    mkCtrl(L"STATIC", L"Cama (°C):", SS_LEFT, 0, tx2 + 16, ty + 206, 95, 20, hwnd, 0, g_app.hFont, 0);
    g_app.hEditSetBed = mkCtrl(L"EDIT", L"95", ES_NUMBER, WS_EX_CLIENTEDGE, tx2 + 118, ty + 202, 70, 24, hwnd, ID_EDIT_SET_BED, g_app.hFont, 0);
    mkCtrl(L"BUTTON", L"Aplicar", BS_PUSHBUTTON, 0, tx2 + 196, ty + 201, 118, 26, hwnd, ID_BTN_SET_BED, g_app.hFont, 0);

    mkCtrl(L"STATIC", L"Ventilador (%):", SS_LEFT, 0, tx2 + 16, ty + 242, 95, 20, hwnd, 0, g_app.hFont, 0);
    g_app.hEditSetFan = mkCtrl(L"EDIT", L"0", ES_NUMBER, WS_EX_CLIENTEDGE, tx2 + 118, ty + 238, 70, 24, hwnd, ID_EDIT_SET_FAN, g_app.hFont, 0);
    mkCtrl(L"BUTTON", L"Aplicar", BS_PUSHBUTTON, 0, tx2 + 196, ty + 237, 118, 26, hwnd, ID_BTN_SET_FAN, g_app.hFont, 0);

    // Extruder group + 1-click Filament Swap / Cleaning position
    int tx3 = tx2 + 344;
    mkCtrl(L"BUTTON", L"Extrusor (Filamento)", BS_GROUPBOX, 0, tx3, ty, 194, 286, hwnd, 0, g_app.hFontBold, 0);
    mkCtrl(L"STATIC", L"Requiere boquilla >= 180°C", SS_CENTER, 0, tx3 + 12, ty + 24, 170, 18, hwnd, 0, g_app.hFont, 0);
    mkCtrl(L"BUTTON", L"Extruir +10 mm",          BS_PUSHBUTTON, 0, tx3 + 18, ty + 48,  158, 32, hwnd, ID_BTN_EXT_10, g_app.hFontBold, 0);
    mkCtrl(L"BUTTON", L"Extruir +50 mm (Cargar)", BS_PUSHBUTTON, 0, tx3 + 18, ty + 86,  158, 32, hwnd, ID_BTN_EXT_50, g_app.hFont, 0);
    mkCtrl(L"BUTTON", L"Retraer -10 mm",          BS_PUSHBUTTON, 0, tx3 + 18, ty + 126, 158, 32, hwnd, ID_BTN_RET_10, g_app.hFont, 0);
    mkCtrl(L"BUTTON", L"Retraer -50 mm (Sacar)",  BS_PUSHBUTTON, 0, tx3 + 18, ty + 164, 158, 32, hwnd, ID_BTN_RET_50, g_app.hFont, 0);
    mkCtrl(L"BUTTON", L"Cambio / Limpieza",       BS_PUSHBUTTON, 0, tx3 + 18, ty + 220, 158, 44, hwnd, ID_BTN_SERVICE_POS, g_app.hFontBold, 0);

    // ==================== TAB 1: CONTROL ====================
    mkCtrl(L"BUTTON", L"Ajustes en Reposo (Velocidad / Flujo / Z-Offset)", BS_GROUPBOX, 0, tx, ty, 430, 286, hwnd, 0, g_app.hFontBold, 1);

    mkCtrl(L"STATIC", L"Velocidad (%):", SS_LEFT, 0, tx + 16, ty + 26, 95, 20, hwnd, 0, g_app.hFont, 1);
    g_app.hEditSpeed = mkCtrl(L"EDIT", L"100", ES_NUMBER, WS_EX_CLIENTEDGE, tx + 115, ty + 22, 60, 24, hwnd, ID_EDIT_SPEED, g_app.hFont, 1);
    mkCtrl(L"BUTTON", L"Aplicar", BS_PUSHBUTTON, 0, tx + 182, ty + 21, 75, 26, hwnd, ID_BTN_SET_SPEED, g_app.hFont, 1);
    mkCtrl(L"BUTTON", L"50%",  BS_PUSHBUTTON, 0, tx + 16,  ty + 52, 94, 24, hwnd, ID_BTN_SPD_50,  g_app.hFont, 1);
    mkCtrl(L"BUTTON", L"100%", BS_PUSHBUTTON, 0, tx + 116, ty + 52, 94, 24, hwnd, ID_BTN_SPD_100, g_app.hFontBold, 1);
    mkCtrl(L"BUTTON", L"125%", BS_PUSHBUTTON, 0, tx + 216, ty + 52, 94, 24, hwnd, ID_BTN_SPD_125, g_app.hFont, 1);
    mkCtrl(L"BUTTON", L"150%", BS_PUSHBUTTON, 0, tx + 316, ty + 52, 94, 24, hwnd, ID_BTN_SPD_150, g_app.hFont, 1);

    mkCtrl(L"STATIC", L"Flujo (%):", SS_LEFT, 0, tx + 16, ty + 90, 95, 20, hwnd, 0, g_app.hFont, 1);
    g_app.hEditFlow = mkCtrl(L"EDIT", L"100", ES_NUMBER, WS_EX_CLIENTEDGE, tx + 115, ty + 86, 60, 24, hwnd, ID_EDIT_FLOW, g_app.hFont, 1);
    mkCtrl(L"BUTTON", L"Aplicar", BS_PUSHBUTTON, 0, tx + 182, ty + 85, 75, 26, hwnd, ID_BTN_SET_FLOW, g_app.hFont, 1);
    mkCtrl(L"BUTTON", L"90%",  BS_PUSHBUTTON, 0, tx + 16,  ty + 116, 94, 24, hwnd, ID_BTN_FLW_90,  g_app.hFont, 1);
    mkCtrl(L"BUTTON", L"95%",  BS_PUSHBUTTON, 0, tx + 116, ty + 116, 94, 24, hwnd, ID_BTN_FLW_95,  g_app.hFont, 1);
    mkCtrl(L"BUTTON", L"100%", BS_PUSHBUTTON, 0, tx + 216, ty + 116, 94, 24, hwnd, ID_BTN_FLW_100, g_app.hFontBold, 1);
    mkCtrl(L"BUTTON", L"105%", BS_PUSHBUTTON, 0, tx + 316, ty + 116, 94, 24, hwnd, ID_BTN_FLW_105, g_app.hFont, 1);

    g_app.hLblZOff = mkCtrl(L"STATIC", L"Z-Offset actual: — mm", SS_LEFT, 0, tx + 16, ty + 154, 260, 22, hwnd, ID_LBL_ZOFFSET_VAL, g_app.hFontBold, 1);
    mkCtrl(L"BUTTON", L"Leer (M851)", BS_PUSHBUTTON, 0, tx + 310, ty + 151, 100, 26, hwnd, ID_BTN_READ_ZOFF, g_app.hFont, 1);
    mkCtrl(L"BUTTON", L"Subir +0.05", BS_PUSHBUTTON, 0, tx + 16,  ty + 184, 94, 30, hwnd, ID_BTN_Z_UP05, g_app.hFont, 1);
    mkCtrl(L"BUTTON", L"Subir +0.01", BS_PUSHBUTTON, 0, tx + 116, ty + 184, 94, 30, hwnd, ID_BTN_Z_UP01, g_app.hFontBold, 1);
    mkCtrl(L"BUTTON", L"Bajar -0.01", BS_PUSHBUTTON, 0, tx + 216, ty + 184, 94, 30, hwnd, ID_BTN_Z_DN01, g_app.hFontBold, 1);
    mkCtrl(L"BUTTON", L"Bajar -0.05", BS_PUSHBUTTON, 0, tx + 316, ty + 184, 94, 30, hwnd, ID_BTN_Z_DN05, g_app.hFont, 1);

    mkCtrl(L"STATIC", L"Perfiles guardados de Z-Offset (PLA 60°C vs ABS 95°C):", SS_LEFT, 0, tx + 16, ty + 222, 394, 18, hwnd, 0, g_app.hFont, 1);
    g_app.hBtnZOffPla = mkCtrl(L"BUTTON", L"PLA (sin guardar)", BS_PUSHBUTTON, 0, tx + 16,  ty + 244, 118, 28, hwnd, ID_BTN_ZOFF_LOAD_PLA, g_app.hFontBold, 1);
    mkCtrl(L"BUTTON", L"Guardar", BS_PUSHBUTTON, 0, tx + 138, ty + 244, 70,  28, hwnd, ID_BTN_ZOFF_SAVE_PLA, g_app.hFont, 1);
    g_app.hBtnZOffAbs = mkCtrl(L"BUTTON", L"ABS (sin guardar)", BS_PUSHBUTTON, 0, tx + 218, ty + 244, 118, 28, hwnd, ID_BTN_ZOFF_LOAD_ABS, g_app.hFontBold, 1);
    mkCtrl(L"BUTTON", L"Guardar", BS_PUSHBUTTON, 0, tx + 340, ty + 244, 70,  28, hwnd, ID_BTN_ZOFF_SAVE_ABS, g_app.hFont, 1);

    // Advanced & EEPROM
    int cx2 = tx + 446;
    mkCtrl(L"BUTTON", L"Avanzado (V1.1.0C_IA4) y Memoria EEPROM", BS_GROUPBOX, 0, cx2, ty, 436, 286, hwnd, 0, g_app.hFontBold, 1);

    mkCtrl(L"STATIC", L"Linear Advance K (M900):", SS_LEFT, 0, cx2 + 16, ty + 32, 175, 20, hwnd, 0, g_app.hFont, 1);
    g_app.hEditLaK = mkCtrl(L"EDIT", L"0.032", 0, WS_EX_CLIENTEDGE, cx2 + 195, ty + 28, 70, 24, hwnd, ID_EDIT_LA_K, g_app.hFont, 1);
    mkCtrl(L"BUTTON", L"Aplicar K", BS_PUSHBUTTON, 0, cx2 + 275, ty + 27, 140, 26, hwnd, ID_BTN_SET_LA, g_app.hFont, 1);

    mkCtrl(L"STATIC", L"Input Shaping X / Y (Hz):", SS_LEFT, 0, cx2 + 16, ty + 72, 175, 20, hwnd, 0, g_app.hFont, 1);
    g_app.hEditIsX = mkCtrl(L"EDIT", L"40", 0, WS_EX_CLIENTEDGE, cx2 + 195, ty + 68, 52, 24, hwnd, ID_EDIT_IS_X, g_app.hFont, 1);
    g_app.hEditIsY = mkCtrl(L"EDIT", L"40", 0, WS_EX_CLIENTEDGE, cx2 + 253, ty + 68, 52, 24, hwnd, ID_EDIT_IS_Y, g_app.hFont, 1);
    mkCtrl(L"BUTTON", L"Aplicar M593", BS_PUSHBUTTON, 0, cx2 + 312, ty + 67, 103, 26, hwnd, ID_BTN_SET_IS, g_app.hFont, 1);

    mkCtrl(L"STATIC", L"Calibracion PID termica (guarda automatico con U1):", SS_LEFT, 0, cx2 + 16, ty + 114, 400, 20, hwnd, 0, g_app.hFont, 1);
    mkCtrl(L"BUTTON", L"PID Boquilla 248°C (M303)", BS_PUSHBUTTON, 0, cx2 + 16, ty + 140, 195, 32, hwnd, ID_BTN_PID_NOZ, g_app.hFont, 1);
    mkCtrl(L"BUTTON", L"PID Cama 95°C (M303)", BS_PUSHBUTTON, 0, cx2 + 220, ty + 140, 195, 32, hwnd, ID_BTN_PID_BED, g_app.hFont, 1);

    mkCtrl(L"STATIC", L"Memoria permanente de la impresora (EEPROM):", SS_LEFT, 0, cx2 + 16, ty + 190, 400, 20, hwnd, 0, g_app.hFont, 1);
    mkCtrl(L"BUTTON", L"Guardar (M500)", BS_PUSHBUTTON, 0, cx2 + 16,  ty + 218, 128, 34, hwnd, ID_BTN_EEPROM_SAVE, g_app.hFontBold, 1);
    mkCtrl(L"BUTTON", L"Cargar (M501)",  BS_PUSHBUTTON, 0, cx2 + 152, ty + 218, 128, 34, hwnd, ID_BTN_EEPROM_LOAD, g_app.hFont, 1);
    mkCtrl(L"BUTTON", L"Reset Fabrica (M502)", BS_PUSHBUTTON, 0, cx2 + 288, ty + 218, 130, 34, hwnd, ID_BTN_EEPROM_RESET, g_app.hFont, 1);

    // ==================== TAB 2: NIVELACION 6x6 ====================
    g_app.hMeshCanvas = mkCtrl(MESH_CLASS, L"", WS_BORDER, 0, tx, ty, 510, 234, hwnd, ID_MESH_CANVAS, nullptr, 2);
    g_app.hLblMeshStats = mkCtrl(L"STATIC", L"Malla 6x6: Sin leer aun", SS_LEFT, 0, tx, ty + 239, 510, 18, hwnd, ID_LBL_MESH_STATS, g_app.hFontBold, 2);
    g_app.hLblMeshSel = mkCtrl(L"STATIC", L"Punto seleccionado: ninguno (toca cualquier cuadro de color para mover la boquilla)", SS_LEFT, 0, tx, ty + 259, 510, 18, hwnd, ID_LBL_MESH_SEL, g_app.hFont, 2);

    int mx2 = tx + 522;
    mkCtrl(L"BUTTON", L"Ajustar Punto Tocado (solo botones seguros)", BS_GROUPBOX, 0, mx2, ty, 360, 120, hwnd, 0, g_app.hFontBold, 2);
    mkCtrl(L"STATIC", L"Toca un color en la malla; la boquilla ira ahi para probar con papel:", SS_LEFT, 0, mx2 + 12, ty + 20, 336, 16, hwnd, 0, g_app.hFont, 2);
    mkCtrl(L"BUTTON", L"Subir +0.05", BS_PUSHBUTTON, 0, mx2 + 12,  ty + 40, 80, 34, hwnd, ID_BTN_MESH_UP05, g_app.hFont, 2);
    mkCtrl(L"BUTTON", L"Subir +0.01", BS_PUSHBUTTON, 0, mx2 + 97,  ty + 40, 80, 34, hwnd, ID_BTN_MESH_UP01, g_app.hFontBold, 2);
    mkCtrl(L"BUTTON", L"Bajar -0.01", BS_PUSHBUTTON, 0, mx2 + 182, ty + 40, 80, 34, hwnd, ID_BTN_MESH_DN01, g_app.hFontBold, 2);
    mkCtrl(L"BUTTON", L"Bajar -0.05", BS_PUSHBUTTON, 0, mx2 + 267, ty + 40, 80, 34, hwnd, ID_BTN_MESH_DN05, g_app.hFont, 2);
    mkCtrl(L"BUTTON", L"Subir Z (+10 mm)",     BS_PUSHBUTTON, 0, mx2 + 12,  ty + 80, 164, 30, hwnd, ID_BTN_MESH_LIFTZ, g_app.hFont, 2);
    mkCtrl(L"BUTTON", L"Guardar Malla (M500)", BS_PUSHBUTTON, 0, mx2 + 184, ty + 80, 164, 30, hwnd, ID_BTN_MESH_SAVE,  g_app.hFontBold, 2);

    mkCtrl(L"BUTTON", L"Malla 6x6 y Sensor CR-Touch", BS_GROUPBOX, 0, mx2, ty + 126, 360, 150, hwnd, 0, g_app.hFontBold, 2);
    mkCtrl(L"BUTTON", L"Leer Malla (M420 V)", BS_PUSHBUTTON, 0, mx2 + 12,  ty + 146, 152, 28, hwnd, ID_BTN_MESH_READ, g_app.hFontBold, 2);
    mkCtrl(L"BUTTON", L"Activar (S1)",        BS_PUSHBUTTON, 0, mx2 + 170, ty + 146, 86,  28, hwnd, ID_BTN_MESH_ON,   g_app.hFont, 2);
    mkCtrl(L"BUTTON", L"Apagar (S0)",         BS_PUSHBUTTON, 0, mx2 + 262, ty + 146, 86,  28, hwnd, ID_BTN_MESH_OFF,  g_app.hFont, 2);
    g_app.hBtnLevel6x6 = mkCtrl(L"BUTTON", L"Nivelar 6x6 en Vivo", BS_PUSHBUTTON, 0, mx2 + 12,  ty + 180, 164, 30, hwnd, ID_BTN_LEVEL_6X6, g_app.hFontBold, 2);
    mkCtrl(L"BUTTON", L"Auto Z-Offset",         BS_PUSHBUTTON, 0, mx2 + 184, ty + 180, 164, 30, hwnd, ID_BTN_AUTO_ZOFF, g_app.hFont, 2);
    mkCtrl(L"STATIC", L"Pruebas del sensor CR-Touch:", SS_LEFT, 0, mx2 + 12, ty + 216, 336, 16, hwnd, 0, g_app.hFont, 2);
    mkCtrl(L"BUTTON", L"Desplegar", BS_PUSHBUTTON, 0, mx2 + 12,  ty + 236, 108, 28, hwnd, ID_BTN_CR_DEPLOY, g_app.hFont, 2);
    mkCtrl(L"BUTTON", L"Guardar",   BS_PUSHBUTTON, 0, mx2 + 126, ty + 236, 108, 28, hwnd, ID_BTN_CR_STOW,   g_app.hFont, 2);
    mkCtrl(L"BUTTON", L"Autotest",  BS_PUSHBUTTON, 0, mx2 + 240, ty + 236, 108, 28, hwnd, ID_BTN_CR_TEST,   g_app.hFont, 2);

    // ==================== TAB 3: SENSORES Y ENCODERS ====================
    mkCtrl(L"BUTTON", L"Posicion Real y Contadores de Pasos / Encoders (M114)", BS_GROUPBOX, 0, tx, ty, 450, 152, hwnd, 0, g_app.hFontBold, 3);
    g_app.hLblPosX = mkCtrl(L"STATIC", L"Eje X:    0.00 mm   (Pasos: 0)", SS_LEFT, 0, tx + 16, ty + 26,  418, 24, hwnd, ID_LBL_POS_X, g_app.hFontBig, 3);
    g_app.hLblPosY = mkCtrl(L"STATIC", L"Eje Y:    0.00 mm   (Pasos: 0)", SS_LEFT, 0, tx + 16, ty + 56,  418, 24, hwnd, ID_LBL_POS_Y, g_app.hFontBig, 3);
    g_app.hLblPosZ = mkCtrl(L"STATIC", L"Eje Z:    0.00 mm   (Pasos: 0)", SS_LEFT, 0, tx + 16, ty + 86,  418, 24, hwnd, ID_LBL_POS_Z, g_app.hFontBig, 3);
    g_app.hLblPosE = mkCtrl(L"STATIC", L"Extrusor E:  0.00 mm",           SS_LEFT, 0, tx + 16, ty + 116, 418, 24, hwnd, ID_LBL_POS_E, g_app.hFontBig, 3);

    int sx2 = tx + 466;
    mkCtrl(L"BUTTON", L"Finales de Carrera y Sensores (M119)", BS_GROUPBOX, 0, sx2, ty, 416, 152, hwnd, 0, g_app.hFontBold, 3);
    g_app.hLblEndX   = mkCtrl(L"STATIC", L"Final de carrera X_MIN :  —", SS_LEFT, 0, sx2 + 16, ty + 28,  384, 24, hwnd, ID_LBL_END_X,   g_app.hFontBold, 3);
    g_app.hLblEndY   = mkCtrl(L"STATIC", L"Final de carrera Y_MIN :  —", SS_LEFT, 0, sx2 + 16, ty + 58,  384, 24, hwnd, ID_LBL_END_Y,   g_app.hFontBold, 3);
    g_app.hLblEndZ   = mkCtrl(L"STATIC", L"Sensor Z / CR-Touch    :  —", SS_LEFT, 0, sx2 + 16, ty + 88,  384, 24, hwnd, ID_LBL_END_Z,   g_app.hFontBold, 3);
    g_app.hLblEndFil = mkCtrl(L"STATIC", L"Sensor Filamento       :  —", SS_LEFT, 0, sx2 + 16, ty + 118, 384, 24, hwnd, ID_LBL_END_FIL, g_app.hFontBold, 3);

    // HX711 Strain Gauge Live Monitor Panel
    int hy = ty + 158;
    mkCtrl(L"BUTTON", L"Sensor de Presion HX711 — Celda de Carga de la Cama (M8016, presiona la esquina delantera izq. para probar)", BS_GROUPBOX, 0, tx, hy, 882, 76, hwnd, 0, g_app.hFontBold, 3);
    g_app.hLblHxVal = mkCtrl(L"STATIC", L"HX711: Esperando lectura... (pulsa la cama suavemente para comprobar reaccion)", SS_LEFT, 0, tx + 16, hy + 22, 620, 20, hwnd, ID_LBL_HX711_VAL, g_app.hFontBold, 3);
    g_app.hProgHx   = mkCtrl(PROGRESS_CLASSW, L"", PBS_SMOOTH, 0, tx + 16, hy + 46, 620, 18, hwnd, ID_PROG_HX711, nullptr, 3);
    mkCtrl(L"BUTTON", L"Tarar (Cero)", BS_PUSHBUTTON, 0, tx + 648, hy + 30, 108, 32, hwnd, ID_BTN_HX711_TARE, g_app.hFontBold, 3);
    mkCtrl(L"BUTTON", L"Leer HX711",   BS_PUSHBUTTON, 0, tx + 762, hy + 30, 106, 32, hwnd, ID_BTN_HX711_READ, g_app.hFont, 3);

    g_app.hLblFwInfo = mkCtrl(L"STATIC", L"Firmware: Conecta la impresora para leer version (M115)", SS_LEFT | SS_ENDELLIPSIS, 0, tx, ty + 246, 684, 22, hwnd, ID_LBL_FW_INFO, g_app.hFontBold, 3);
    mkCtrl(L"BUTTON", L"Actualizar Todo", BS_PUSHBUTTON, 0, tx + 695, ty + 240, 187, 30, hwnd, ID_BTN_REFRESH_SENSORS, g_app.hFontBold, 3);

    // ==================== TAB 4: IMPRIMIR (SD + AJUSTES EN VIVO) ====================
    mkCtrl(L"BUTTON", L"Archivos G-Code en la Tarjeta SD", BS_GROUPBOX, 0, tx, ty, 436, 286, hwnd, 0, g_app.hFontBold, 4);
    g_app.hListSdFiles = mkCtrl(WC_LISTVIEWW, L"", LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS | WS_BORDER,
                                WS_EX_CLIENTEDGE, tx + 12, ty + 24, 412, 198, hwnd, ID_LIST_SD_FILES, g_app.hFont, 4);
    ListView_SetExtendedListViewStyle(g_app.hListSdFiles, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
    {
        LVCOLUMNW col = {};
        col.mask = LVCF_TEXT | LVCF_WIDTH;
        col.pszText = (LPWSTR)L"Archivo G-Code";
        col.cx = 304;
        ListView_InsertColumn(g_app.hListSdFiles, 0, &col);
        col.pszText = (LPWSTR)L"Tamaño";
        col.cx = 86;
        ListView_InsertColumn(g_app.hListSdFiles, 1, &col);
    }
    g_app.hLblSdInfo = mkCtrl(L"STATIC", L"Conecta la impresora para ver los archivos de la SD", SS_LEFT | SS_ENDELLIPSIS, 0,
                              tx + 12, ty + 226, 412, 16, hwnd, ID_LBL_SD_INFO, g_app.hFont, 4);
    g_app.hBtnSdProcess = mkCtrl(L"BUTTON", L"Procesar", BS_PUSHBUTTON, 0, tx + 12,  ty + 246, 126, 30, hwnd, ID_BTN_SD_PROCESS, g_app.hFontBold, 4);
    mkCtrl(L"BUTTON", L"Imprimir", BS_PUSHBUTTON, 0, tx + 146, ty + 246, 146, 30, hwnd, ID_BTN_SD_PRINT,  g_app.hFontBold, 4);
    mkCtrl(L"BUTTON", L"Borrar",   BS_PUSHBUTTON, 0, tx + 300, ty + 246, 124, 30, hwnd, ID_BTN_SD_DELETE, g_app.hFont, 4);

    // Right panel: Safe Live Tuning during Print
    int px2 = tx + 448;
    mkCtrl(L"BUTTON", L"Ajustes en Vivo (permitidos mientras imprime)", BS_GROUPBOX, 0, px2, ty, 434, 286, hwnd, 0, g_app.hFontBold, 4);

    mkCtrl(L"STATIC", L"Boquilla (°C):", SS_LEFT, 0, px2 + 14, ty + 30, 96, 20, hwnd, 0, g_app.hFont, 4);
    g_app.hEditLiveNoz = mkCtrl(L"EDIT", L"248", ES_NUMBER, WS_EX_CLIENTEDGE, px2 + 114, ty + 26, 56, 24, hwnd, ID_EDIT_LIVE_NOZ, g_app.hFont, 4);
    mkCtrl(L"BUTTON", L"Aplicar", BS_PUSHBUTTON, 0, px2 + 176, ty + 25, 68, 26, hwnd, ID_BTN_LIVE_NOZ,     g_app.hFont, 4);
    mkCtrl(L"BUTTON", L"200°",    BS_PUSHBUTTON, 0, px2 + 250, ty + 25, 52, 26, hwnd, ID_BTN_LIVE_NOZ_200, g_app.hFont, 4);
    mkCtrl(L"BUTTON", L"236°",    BS_PUSHBUTTON, 0, px2 + 307, ty + 25, 52, 26, hwnd, ID_BTN_LIVE_NOZ_236, g_app.hFont, 4);
    mkCtrl(L"BUTTON", L"248°",    BS_PUSHBUTTON, 0, px2 + 364, ty + 25, 54, 26, hwnd, ID_BTN_LIVE_NOZ_248, g_app.hFontBold, 4);

    mkCtrl(L"STATIC", L"Cama (°C):", SS_LEFT, 0, px2 + 14, ty + 66, 96, 20, hwnd, 0, g_app.hFont, 4);
    g_app.hEditLiveBed = mkCtrl(L"EDIT", L"95", ES_NUMBER, WS_EX_CLIENTEDGE, px2 + 114, ty + 62, 56, 24, hwnd, ID_EDIT_LIVE_BED, g_app.hFont, 4);
    mkCtrl(L"BUTTON", L"Aplicar", BS_PUSHBUTTON, 0, px2 + 176, ty + 61, 68, 26, hwnd, ID_BTN_LIVE_BED,     g_app.hFont, 4);
    mkCtrl(L"BUTTON", L"60°",     BS_PUSHBUTTON, 0, px2 + 250, ty + 61, 52, 26, hwnd, ID_BTN_LIVE_BED_60,  g_app.hFont, 4);
    mkCtrl(L"BUTTON", L"95°",     BS_PUSHBUTTON, 0, px2 + 307, ty + 61, 52, 26, hwnd, ID_BTN_LIVE_BED_95,  g_app.hFontBold, 4);
    mkCtrl(L"BUTTON", L"100°",    BS_PUSHBUTTON, 0, px2 + 364, ty + 61, 54, 26, hwnd, ID_BTN_LIVE_BED_100, g_app.hFont, 4);

    mkCtrl(L"STATIC", L"Ventilador (%):", SS_LEFT, 0, px2 + 14, ty + 102, 96, 20, hwnd, 0, g_app.hFont, 4);
    g_app.hEditLiveFan = mkCtrl(L"EDIT", L"0", ES_NUMBER, WS_EX_CLIENTEDGE, px2 + 114, ty + 98, 56, 24, hwnd, ID_EDIT_LIVE_FAN, g_app.hFont, 4);
    mkCtrl(L"BUTTON", L"Aplicar", BS_PUSHBUTTON, 0, px2 + 176, ty + 97, 68, 26, hwnd, ID_BTN_LIVE_FAN,     g_app.hFont, 4);
    mkCtrl(L"BUTTON", L"0%",      BS_PUSHBUTTON, 0, px2 + 250, ty + 97, 52, 26, hwnd, ID_BTN_LIVE_FAN_0,   g_app.hFontBold, 4);
    mkCtrl(L"BUTTON", L"50%",     BS_PUSHBUTTON, 0, px2 + 307, ty + 97, 52, 26, hwnd, ID_BTN_LIVE_FAN_50,  g_app.hFont, 4);
    mkCtrl(L"BUTTON", L"100%",    BS_PUSHBUTTON, 0, px2 + 364, ty + 97, 54, 26, hwnd, ID_BTN_LIVE_FAN_100, g_app.hFont, 4);

    mkCtrl(L"STATIC", L"Velocidad (%):", SS_LEFT, 0, px2 + 14, ty + 138, 96, 20, hwnd, 0, g_app.hFont, 4);
    g_app.hEditLiveSpd = mkCtrl(L"EDIT", L"100", ES_NUMBER, WS_EX_CLIENTEDGE, px2 + 114, ty + 134, 56, 24, hwnd, ID_EDIT_LIVE_SPD, g_app.hFont, 4);
    mkCtrl(L"BUTTON", L"Aplicar", BS_PUSHBUTTON, 0, px2 + 176, ty + 133, 68, 26, hwnd, ID_BTN_LIVE_SPD,     g_app.hFont, 4);
    mkCtrl(L"BUTTON", L"50%",     BS_PUSHBUTTON, 0, px2 + 250, ty + 133, 52, 26, hwnd, ID_BTN_LIVE_SPD_50,  g_app.hFont, 4);
    mkCtrl(L"BUTTON", L"100%",    BS_PUSHBUTTON, 0, px2 + 307, ty + 133, 52, 26, hwnd, ID_BTN_LIVE_SPD_100, g_app.hFontBold, 4);
    mkCtrl(L"BUTTON", L"125%",    BS_PUSHBUTTON, 0, px2 + 364, ty + 133, 54, 26, hwnd, ID_BTN_LIVE_SPD_125, g_app.hFont, 4);

    mkCtrl(L"STATIC", L"Flujo (%):", SS_LEFT, 0, px2 + 14, ty + 174, 96, 20, hwnd, 0, g_app.hFont, 4);
    g_app.hEditLiveFlw = mkCtrl(L"EDIT", L"100", ES_NUMBER, WS_EX_CLIENTEDGE, px2 + 114, ty + 170, 56, 24, hwnd, ID_EDIT_LIVE_FLW, g_app.hFont, 4);
    mkCtrl(L"BUTTON", L"Aplicar", BS_PUSHBUTTON, 0, px2 + 176, ty + 169, 68, 26, hwnd, ID_BTN_LIVE_FLW,     g_app.hFont, 4);
    mkCtrl(L"BUTTON", L"95%",     BS_PUSHBUTTON, 0, px2 + 250, ty + 169, 52, 26, hwnd, ID_BTN_LIVE_FLW_95,  g_app.hFont, 4);
    mkCtrl(L"BUTTON", L"100%",    BS_PUSHBUTTON, 0, px2 + 307, ty + 169, 52, 26, hwnd, ID_BTN_LIVE_FLW_100, g_app.hFontBold, 4);
    mkCtrl(L"BUTTON", L"105%",    BS_PUSHBUTTON, 0, px2 + 364, ty + 169, 54, 26, hwnd, ID_BTN_LIVE_FLW_105, g_app.hFont, 4);

    g_app.hLblLiveZOff = mkCtrl(L"STATIC", L"Z-Offset en vivo (Babystep): — mm", SS_LEFT, 0,
                                px2 + 14, ty + 208, 404, 18, hwnd, ID_LBL_LIVE_ZOFF, g_app.hFontBold, 4);
    mkCtrl(L"BUTTON", L"Subir +0.05", BS_PUSHBUTTON, 0, px2 + 14,  ty + 232, 96, 36, hwnd, ID_BTN_LIVE_Z_UP05, g_app.hFont, 4);
    mkCtrl(L"BUTTON", L"Subir +0.01", BS_PUSHBUTTON, 0, px2 + 116, ty + 232, 96, 36, hwnd, ID_BTN_LIVE_Z_UP01, g_app.hFontBold, 4);
    mkCtrl(L"BUTTON", L"Bajar -0.01", BS_PUSHBUTTON, 0, px2 + 218, ty + 232, 96, 36, hwnd, ID_BTN_LIVE_Z_DN01, g_app.hFontBold, 4);
    mkCtrl(L"BUTTON", L"Bajar -0.05", BS_PUSHBUTTON, 0, px2 + 320, ty + 232, 96, 36, hwnd, ID_BTN_LIVE_Z_DN05, g_app.hFont, 4);

    // Snapshot normal Tab 4 controls before creating the two 2D Cartesian canvases that replace them during printing
    g_app.tab4NormalControls = g_app.tabControls[4];
    g_app.hPrintFrontCanvas = mkCtrl(CARTESIAN_CLASS, L"", WS_BORDER, 0, tx,  ty, 436, 286, hwnd, ID_PRINT_CANVAS_FRONT, nullptr, 4);
    g_app.hPrintTopCanvas   = mkCtrl(CARTESIAN_CLASS, L"", WS_BORDER, 0, px2, ty, 434, 286, hwnd, ID_PRINT_CANVAS_TOP,   nullptr, 4);
    ShowWindow(g_app.hPrintFrontCanvas, SW_HIDE);
    ShowWindow(g_app.hPrintTopCanvas, SW_HIDE);

    // ---- BOTTOM: Interactive G-Code Console ----
    g_app.hEditConsole = mkCtrl(L"EDIT", L"", ES_MULTILINE | ES_AUTOVSCROLL | ES_READONLY | WS_VSCROLL, WS_EX_CLIENTEDGE,
                                12, 474, 1020, 128, hwnd, ID_EDIT_CONSOLE, g_app.hFontMono);
    SendMessageW(g_app.hEditConsole, EM_SETLIMITTEXT, 262144, 0);
    g_app.hEditGcodeIn = mkCtrl(L"EDIT", L"", ES_AUTOHSCROLL, WS_EX_CLIENTEDGE,
                                12, 608, 898, 26, hwnd, ID_EDIT_GCODE_IN, g_app.hFontMono);
    g_app.origGcodeEditProc = (WNDPROC)SetWindowLongPtrW(g_app.hEditGcodeIn, GWLP_WNDPROC, (LONG_PTR)GcodeEditProc);
    g_app.hBtnSendGcode = mkCtrl(L"BUTTON", L"Enviar G-Code", BS_PUSHBUTTON, 0, 918, 607, 114, 28, hwnd, ID_BTN_SEND_GCODE, g_app.hFontBold);

    g_app.hStatusBar = CreateWindowExW(0, STATUSCLASSNAMEW, nullptr, WS_CHILD | WS_VISIBLE,
                                       0, 0, 0, 0, hwnd, (HMENU)ID_STATUSBAR, nullptr, nullptr);

    resetCartesianDibs();
    loadZOffsetProfiles();
    updateZOffsetProfileButtonsUI();
    switchTab(0);
    refreshPortsUI();
    updateControlsEnabled();
}

static double getJogStep() {
    const double vals[] = {0.1, 1.0, 10.0, 50.0};
    int sel = (int)SendMessageW(g_app.hCmbStep, CB_GETCURSEL, 0, 0);
    return (sel >= 0 && sel < 4) ? vals[sel] : 10.0;
}

static void sendJog(char axis, double delta, int feedrate) {
    char cmd[64];
    snprintf(cmd, sizeof(cmd), "G0 %c%.2f F%d", axis, delta, feedrate);
    enqueueCmd("G91", false, 3000);
    enqueueCmd(cmd, true, 5000);
    enqueueCmd("G90", false, 3000);
    enqueueCmd("M114", false, 3000);
}

static void sendExtrude(double deltaMm) {
    double curNoz = 0;
    {
        std::lock_guard<std::mutex> lk(g_app.dataMutex);
        curNoz = g_app.telemetry.nozCur;
    }
    if (curNoz < 180.0) {
        wchar_t msg[200];
        swprintf_s(msg, L"La boquilla esta fria (%.1f %s).\nCalientala al menos a %.0f %s antes de extruir o retraer filamento.",
                   dispTemp(curNoz), tempUnitStr(), dispTemp(180.0), tempUnitStr());
        MessageBoxW(g_app.hwnd, msg, APP_TITLE, MB_ICONWARNING);
        return;
    }
    char cmd[64];
    snprintf(cmd, sizeof(cmd), "G1 E%.1f F%d", deltaMm, g_cfg.extrudeFeed);
    enqueueCmd("M83", false, 3000);
    enqueueCmd(cmd, true, 15000);
    enqueueCmd("M114", false, 3000);
}

static void moveToMeshCell(int col, int row) {
    if (!g_app.connected) {
        appendConsoleUI(L"[Malla] Conecta primero la impresora para mover a ese punto.");
        return;
    }
    bool printing = false;
    MeshData m;
    {
        std::lock_guard<std::mutex> lk(g_app.dataMutex);
        printing = g_app.telemetry.printing;
        m = g_app.mesh;
    }
    if (printing) {
        appendConsoleUI(L"[Malla] No se puede mover a un punto de nivelacion mientras imprime.");
        return;
    }
    if (!m.valid || col < 0 || col >= m.cols || row < 0 || row >= m.rows) return;

    g_app.selMeshCol = col;
    g_app.selMeshRow = row;
    updateMeshSelectionUI();
    updateControlsEnabled();
    if (g_app.hMeshCanvas) InvalidateRect(g_app.hMeshCanvas, nullptr, TRUE);

    double x = 0.0, y = 0.0;
    getMeshPhysicalXY(col, row, m.cols, m.rows, x, y);
    double curVal = m.values[row][col];

    wchar_t info[200];
    swprintf_s(info, L"[Malla] Moviendo boquilla a [Col %d, Fila %d] (X=%.1f, Y=%.1f mm | nivel actual %+.2f mm)...",
               col, row, x, y, curVal);
    appendConsoleUI(info);

    if (!g_app.homed.load()) {
        appendConsoleUI(L"[Malla] Haciendo Home (G28) por seguridad antes del primer movimiento...");
        enqueueCmd("G28", true, 30000);
        g_app.homed = true;
    }

    char cmdXY[64], cmdTrvZ[48];
    snprintf(cmdXY,   sizeof(cmdXY),   "G0 X%.2f Y%.2f F%d", x, y, g_cfg.jogFeedXY);
    snprintf(cmdTrvZ, sizeof(cmdTrvZ), "G0 Z%.1f F%d", g_cfg.meshTravelZ, g_cfg.jogFeedZ);
    enqueueCmd("M420 S1", false, 3000);
    enqueueCmd("G90", false, 3000);
    enqueueCmd(cmdTrvZ, false, 6000);
    enqueueCmd(cmdXY, true, 12000);
    enqueueCmd("G0 Z0 F300", true, 8000);
    enqueueCmd("M114", false, 3000);
}

static void adjustSelectedMeshPoint(double deltaMm) {
    if (!g_app.connected) return;
    int col = g_app.selMeshCol;
    int row = g_app.selMeshRow;
    if (col < 0 || row < 0) return;

    double newVal = 0.0;
    bool ok = false;
    {
        std::lock_guard<std::mutex> lk(g_app.dataMutex);
        if (!g_app.telemetry.printing && g_app.mesh.valid &&
            col < g_app.mesh.cols && row < g_app.mesh.rows) {
            double cur = g_app.mesh.values[row][col];
            double nxt = std::round((cur + deltaMm) * 1000.0) / 1000.0;
            nxt = std::clamp(nxt, g_cfg.meshEditMinZ, g_cfg.meshEditMaxZ);
            g_app.mesh.values[row][col] = nxt;
            g_app.mesh.active = true;
            newVal = nxt;
            ok = true;
        }
    }
    if (!ok) return;

    updateMeshStatsUI();

    char cmdM421[64];
    snprintf(cmdM421, sizeof(cmdM421), "M421 I%d J%d Z%.2f", col, row, newVal);
    enqueueCmd(cmdM421, true, 4000);
    enqueueCmd("M420 S1", false, 3000);
    enqueueCmd("G0 Z0.3 F600", false, 4000);
    enqueueCmd("G0 Z0 F300", false, 5000);
}

static bool getSelectedSdFile(SdFileEntry& outEntry) {
    if (!g_app.hListSdFiles) return false;
    int idx = ListView_GetNextItem(g_app.hListSdFiles, -1, LVNI_SELECTED);
    if (idx < 0) return false;
    std::lock_guard<std::mutex> lk(g_app.dataMutex);
    if (idx >= (int)g_app.sdFiles.size()) return false;
    outEntry = g_app.sdFiles[idx];
    return true;
}

static void startPrintSelectedSdFile() {
    if (!g_app.connected) return;
    {
        std::lock_guard<std::mutex> lk(g_app.dataMutex);
        if (g_app.telemetry.printing) return;
    }
    SdFileEntry entry;
    if (!getSelectedSdFile(entry)) {
        MessageBoxW(g_app.hwnd, L"Selecciona primero un archivo G-Code de la lista de la SD.", APP_TITLE, MB_ICONINFORMATION);
        return;
    }
    std::wstring msg = L"¿Iniciar impresión desde la tarjeta SD?\n\nArchivo: " + utf8ToWide(entry.displayName) +
                       L"\nTamaño: " + formatBytes(entry.sizeBytes) +
                       L"\n\nMientras imprima, los comandos de movimiento y consola se bloquearán por seguridad.";
    if (MessageBoxW(g_app.hwnd, msg.c_str(), APP_TITLE, MB_YESNO | MB_ICONQUESTION) == IDYES) {
        enqueueCmd("M23 " + entry.shortName, true, 5000);
        enqueueCmd("M24", true, 5000);
        enqueueCmd("M27", false, 3000);
        enqueueCmd("M27 C", false, 3000);
        enqueueCmd("M105", false, 3000);
    }
}

static void deleteSelectedSdFile() {
    if (!g_app.connected) return;
    {
        std::lock_guard<std::mutex> lk(g_app.dataMutex);
        if (g_app.telemetry.printing) return;
    }
    SdFileEntry entry;
    if (!getSelectedSdFile(entry)) {
        MessageBoxW(g_app.hwnd, L"Selecciona primero un archivo de la SD para borrar.", APP_TITLE, MB_ICONINFORMATION);
        return;
    }
    std::wstring msg = L"¿Borrar permanentemente este archivo de la tarjeta SD?\n\n" + utf8ToWide(entry.displayName);
    if (MessageBoxW(g_app.hwnd, msg.c_str(), APP_TITLE, MB_YESNO | MB_ICONWARNING) == IDYES) {
        enqueueCmd("M30 " + entry.shortName, true, 5000);
        enqueueCmd("M20 L", false, 10000);
    }
}

static bool sdFileExistsInList(const std::string& sdName) {
    std::string target = toUpperAscii(sdName);
    std::lock_guard<std::mutex> lk(g_app.dataMutex);
    for (const auto& f : g_app.sdFiles) {
        if (toUpperAscii(f.shortName) == target) return true;
    }
    return false;
}

static std::string makeUniqueSdName(const std::string& baseSdName) {
    size_t dot = baseSdName.find_last_of('.');
    std::string stem = (dot != std::string::npos) ? baseSdName.substr(0, dot) : baseSdName;
    if (stem.size() > 6) stem = stem.substr(0, 6);
    for (int i = 1; i <= 99; ++i) {
        std::string cand = stem + "_" + std::to_string(i) + ".GCO";
        if (cand.size() > 12) cand = stem.substr(0, 5) + "_" + std::to_string(i) + ".GCO";
        if (!sdFileExistsInList(cand)) return cand;
    }
    return baseSdName;
}

static void browseAndProcessGcode() {
    if (!g_app.connected || g_app.uploading.load()) return;
    {
        std::lock_guard<std::mutex> lk(g_app.dataMutex);
        if (g_app.telemetry.printing) return;
    }

    wchar_t fileBuf[MAX_PATH * 2] = {};
    OPENFILENAMEW ofn = {};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = g_app.hwnd;
    ofn.lpstrFilter = L"Archivos G-Code (*.gcode;*.gco)\0*.gcode;*.gco\0Todos los archivos (*.*)\0*.*\0";
    ofn.lpstrFile = fileBuf;
    ofn.nMaxFile = (DWORD)(sizeof(fileBuf) / sizeof(fileBuf[0]));
    std::wstring initDir = loadLastGcodeDir();
    if (!initDir.empty()) ofn.lpstrInitialDir = initDir.c_str();
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    ofn.lpstrTitle = L"Seleccionar G-Code para subir a la SD e imprimir automaticamente";

    if (!GetOpenFileNameW(&ofn)) return;

    std::wstring localPath = fileBuf;
    if (!hasGcodeExt(wideToUtf8(localPath))) {
        MessageBoxW(g_app.hwnd,
                    L"Solo se pueden subir archivos G-Code (.gcode / .gco).\n"
                    L"Primero lamina tu modelo en OrcaSlicer y exporta el .gcode.",
                    APP_TITLE, MB_ICONWARNING);
        return;
    }

    std::string sdName = make83Filename(localPath);
    if (sdFileExistsInList(sdName)) {
        std::string altName = makeUniqueSdName(sdName);
        std::wstring msg = L"El archivo '" + utf8ToWide(sdName) + L"' ya existe en la tarjeta SD.\n\n"
                           L"• Si: Sobrescribir '" + utf8ToWide(sdName) + L"' e imprimir\n"
                           L"• No: Guardar como '" + utf8ToWide(altName) + L"' e imprimir\n"
                           L"• Cancelar: No subir";
        int res = MessageBoxW(g_app.hwnd, msg.c_str(), APP_TITLE, MB_YESNOCANCEL | MB_ICONQUESTION);
        if (res == IDCANCEL) return;
        if (res == IDNO) sdName = altName;
    }

    // Fast pre-upload preview summary (dimensions X x Y x Z cm, layers, lines, est. upload time)
    {
        std::vector<PrintSeg> prevSegs;
        std::vector<LayerSpan> prevSpans;
        int prevLayers = 0;
        uint64_t prevRawSz = 0, prevStripSz = 0;
        if (parseGcodeFileForVis(localPath, prevSegs, prevSpans, prevLayers, prevRawSz, prevStripSz)) {
            float mnX = 1e9f, mxX = -1e9f, mnY = 1e9f, mxY = -1e9f, mxZ = 0.0f;
            for (const auto& s : prevSegs) {
                if (s.layer <= 0) continue;
                mnX = std::min({mnX, s.x0, s.x1});
                mxX = std::max({mxX, s.x0, s.x1});
                mnY = std::min({mnY, s.y0, s.y1});
                mxY = std::max({mxY, s.y0, s.y1});
                mxZ = std::max({mxZ, s.z0, s.z1});
            }
            double wCm = (mxX > mnX) ? (mxX - mnX) / 10.0 : 0.0;
            double dCm = (mxY > mnY) ? (mxY - mnY) / 10.0 : 0.0;
            double hCm = mxZ / 10.0;
            int estUpSec = std::max(2, (int)(prevStripSz / 7200ULL)); // ~7.2 KB/s pipelined M28
            std::wstring baseName = std::filesystem::path(localPath).filename().wstring();
            wchar_t summary[512];
            swprintf_s(summary,
                       L"Vista previa antes de subir e imprimir:\n\n"
                       L"• Archivo: %s  ->  SD:/%S\n"
                       L"• Medidas de la pieza: %.1f × %.1f × %.1f cm  (X × Y × Z)\n"
                       L"• Total de capas: %d capas  (%s)\n"
                       L"• Tiempo estimado de subida: ~%dm %02ds\n\n"
                       L"¿Subir a la SD e iniciar la impresión automáticamente?",
                       baseName.c_str(), sdName.c_str(),
                       wCm, dCm, hCm, prevLayers, formatBytes(prevStripSz).c_str(),
                       estUpSec / 60, estUpSec % 60);
            if (MessageBoxW(g_app.hwnd, summary, APP_TITLE, MB_YESNO | MB_ICONINFORMATION) != IDYES) {
                return;
            }
        }
    }

    {
        std::lock_guard<std::mutex> lk(g_app.dataMutex);
        g_app.uploadLocalPath = localPath;
        g_app.uploadSdName = sdName;
    }
    g_app.cancelUpload = false;
    g_app.uploading = true;
    g_app.reqUpload = true;
    g_app.queueCv.notify_one();

    if (g_app.hLblPrintState) {
        SetWindowTextW(g_app.hLblPrintState, (L"SUBIENDO A SD: " + utf8ToWide(sdName) + L" (preparando...)").c_str());
    }
    if (g_app.hProgPrint) {
        SendMessageW(g_app.hProgPrint, PBM_SETRANGE32, 0, 1000);
        SendMessageW(g_app.hProgPrint, PBM_SETPOS, 0, 0);
    }
    if (g_app.hLblSdInfo) {
        SetWindowTextW(g_app.hLblSdInfo, (L"Subiendo " + utf8ToWide(sdName) + L" (iniciara impresion al terminar)...").c_str());
    }
    updateControlsEnabled();
}

static void browseAndLoadLocalGcode() {
    wchar_t fileBuf[MAX_PATH * 2] = {};
    OPENFILENAMEW ofn = {};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = g_app.hwnd;
    ofn.lpstrFilter = L"Archivos G-Code (*.gcode;*.gco)\0*.gcode;*.gco\0Todos los archivos (*.*)\0*.*\0";
    ofn.lpstrFile = fileBuf;
    ofn.nMaxFile = (DWORD)(sizeof(fileBuf) / sizeof(fileBuf[0]));
    std::wstring initDir = loadLastGcodeDir();
    if (!initDir.empty()) ofn.lpstrInitialDir = initDir.c_str();
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    ofn.lpstrTitle = L"Seleccionar el archivo .gcode local para dibujar todas las capas (sin interrumpir la impresora)";

    if (GetOpenFileNameW(&ofn)) {
        std::string curFile;
        uint64_t totBytes = 0;
        {
            std::lock_guard<std::mutex> lk(g_app.dataMutex);
            curFile = g_app.telemetry.currentFile;
            totBytes = g_app.telemetry.sdByteTot;
        }
        std::string key = makePrintKey(curFile, totBytes);
        startLoadGcodeAsync(key, curFile, totBytes, std::wstring(fileBuf));
    }
}

static void drawNavButton(const DRAWITEMSTRUCT* dis) {
    int idx = (int)dis->CtlID - ID_NAV_PREPARAR;
    if (idx < 0 || idx >= 5) return;

    bool active = (g_app.activeTab == idx);
    bool pressed = (dis->itemState & ODS_SELECTED) != 0;
    bool disabled = (dis->itemState & ODS_DISABLED) != 0;
    bool printing = false;
    {
        std::lock_guard<std::mutex> lk(g_app.dataMutex);
        printing = g_app.telemetry.printing;
    }

    RECT rc = dis->rcItem;
    HDC hdc = dis->hDC;

    COLORREF bgColor = RGB(238, 241, 246);
    COLORREF txtColor = RGB(32, 40, 52);
    COLORREF borderColor = RGB(200, 208, 220);
    if (disabled) {
        bgColor = RGB(230, 233, 238);
        txtColor = RGB(158, 165, 176);
        borderColor = RGB(212, 217, 224);
    } else if (active) {
        bgColor = (idx == 4 && printing) ? RGB(24, 128, 72) : g_cfg.colNavActiveBg;
        txtColor = RGB(255, 255, 255);
        borderColor = bgColor;
    } else if (idx == 4 && printing) {
        bgColor = RGB(222, 245, 231);
        txtColor = RGB(18, 92, 48);
        borderColor = RGB(90, 178, 122);
    } else if (pressed) {
        bgColor = RGB(218, 226, 238);
    }

    HBRUSH hbr = CreateSolidBrush(bgColor);
    FillRect(hdc, &rc, hbr);
    DeleteObject(hbr);

    HPEN hpen = CreatePen(PS_SOLID, 1, borderColor);
    HGDIOBJ oldPen = SelectObject(hdc, hpen);
    HGDIOBJ oldBr = SelectObject(hdc, GetStockObject(NULL_BRUSH));
    Rectangle(hdc, rc.left, rc.top, rc.right, rc.bottom);
    SelectObject(hdc, oldBr);
    SelectObject(hdc, oldPen);
    DeleteObject(hpen);

    if (active) {
        RECT bar = {rc.left, rc.top, rc.left + 5, rc.bottom};
        HBRUSH accent = CreateSolidBrush((idx == 4 && printing) ? RGB(130, 245, 170) : RGB(98, 205, 255));
        FillRect(hdc, &bar, accent);
        DeleteObject(accent);
    }

    wchar_t text[64] = {};
    GetWindowTextW(dis->hwndItem, text, 64);
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, txtColor);
    HGDIOBJ oldFont = SelectObject(hdc, g_app.hFontBold);
    RECT trc = {rc.left + 12, rc.top, rc.right - 6, rc.bottom};
    DrawTextW(hdc, text, -1, &trc, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    SelectObject(hdc, oldFont);
}

static bool isTrackableActionButton(int id) {
    if (id == 0) return false;
    if (id >= ID_NAV_PREPARAR && id <= ID_NAV_IMPRIMIR) return false;
    if (id == ID_BTN_DETECT_COM || id == ID_BTN_CONNECT || id == ID_CHK_LIVE_POLL || id == ID_BTN_SETTINGS) return false;
    if (id == ID_BTN_LOAD_GCODE || id == ID_BTN_TOGGLE_PRINT_VIEW) return false;
    if (id == ID_COMBO_PORT || id == ID_CMB_STEP || id == ID_LIST_SD_FILES) return false;
    HWND h = GetDlgItem(g_app.hwnd, id);
    if (!h) return false;
    wchar_t cls[32] = {};
    GetClassNameW(h, cls, 32);
    if (_wcsicmp(cls, L"BUTTON") != 0) return false;
    LONG style = GetWindowLongW(h, GWL_STYLE);
    int btype = style & BS_TYPEMASK;
    return (btype == BS_PUSHBUTTON || btype == BS_DEFPUSHBUTTON);
}

static void setLastPressedButton(int id) {
    if (!isTrackableActionButton(id)) return;
    int prev = g_app.lastPressedBtnId;
    g_app.lastPressedBtnId = id;
    if (prev != 0 && prev != id) {
        if (HWND hp = GetDlgItem(g_app.hwnd, prev)) InvalidateRect(hp, nullptr, TRUE);
    }
    if (HWND hc = GetDlgItem(g_app.hwnd, id)) InvalidateRect(hc, nullptr, TRUE);
}

// Reversible ES <-> EN translator for all static labels, groupboxes and buttons
static void translateWindowChildren(HWND hParent) {
    if (!hParent) return;
    struct BiPair { const wchar_t* es; const wchar_t* en; };
    static const BiPair kDict[] = {
        // Main top bar & sidebar
        { L"Detectar COM", L"Detect COM" },
        { L"Pausar", L"Pause" },
        { L"Reanudar", L"Resume" },
        { L"Detener", L"Stop" },
        { L"Preparar", L"Prepare" },
        { L"Control", L"Control" },
        { L"Nivelación", L"Leveling" },
        { L"Sensores", L"Sensors" },
        { L"Imprimir", L"Print" },
        { L"Cargar .gcode (PC)", L"Load .gcode (PC)" },
        { L"Enviar G-Code", L"Send G-Code" },
        // Tab 0: Preparar
        { L"Movimiento de Ejes (Jog)", L"Axis Movement (Jog)" },
        { L"Paso:", L"Step:" },
        { L"Z + (Subir)", L"Z + (Up)" },
        { L"Z - (Bajar)", L"Z - (Down)" },
        { L"Apagar Motores (M84)", L"Disable Steppers (M84)" },
        { L"Precalentamiento y Temperaturas", L"Preheat & Temperatures" },
        { L"Boquilla (°C):", L"Nozzle (°C/°F):" },
        { L"Cama (°C):", L"Bed (°C/°F):" },
        { L"Ventilador (%):", L"Fan (%):" },
        { L"Aplicar", L"Apply" },
        { L"Extrusor (Filamento)", L"Extruder (Filament)" },
        { L"Requiere boquilla >= 180°C", L"Requires nozzle >= 180°C" },
        { L"Cambio / Limpieza", L"Filament Swap / Clean" },
        // Tab 1: Control
        { L"Ajustes en Reposo (Velocidad / Flujo / Z-Offset)", L"Idle Tuning (Speed / Flow / Z-Offset)" },
        { L"Velocidad (%):", L"Speed (%):" },
        { L"Flujo (%):", L"Flow (%):" },
        { L"Leer (M851)", L"Read (M851)" },
        { L"Perfiles guardados de Z-Offset (PLA 60°C vs ABS 95°C):", L"Saved Z-Offset Profiles:" },
        { L"Guardar", L"Save" },
        { L"Avanzado (V1.1.0C_IA4) y Memoria EEPROM", L"Advanced (Marlin CNC) & EEPROM" },
        { L"Aplicar K", L"Apply K" },
        { L"Aplicar M593", L"Apply M593" },
        { L"Calibracion PID termica (guarda automatico con U1):", L"Thermal PID Autotune (auto-applies with U1):" },
        { L"PID Boquilla 248°C (M303)", L"Nozzle PID 248°C (M303)" },
        { L"PID Cama 95°C (M303)", L"Bed PID 95°C (M303)" },
        { L"Memoria permanente de la impresora (EEPROM):", L"Printer Permanent Memory (EEPROM):" },
        { L"Guardar (M500)", L"Save (M500)" },
        { L"Cargar (M501)", L"Load (M501)" },
        { L"Reset Fabrica (M502)", L"Factory Reset (M502)" },
        // Tab 2: Nivelacion
        { L"Ajustar Punto Tocado (solo botones seguros)", L"Adjust Selected Point (safe step buttons)" },
        { L"Toca un color en la malla; la boquilla ira ahi para probar con papel:", L"Click any square on the grid; nozzle moves there for paper test:" },
        { L"Guardar Malla (M500)", L"Save Mesh (M500)" },
        { L"Malla 6x6 y Sensor CR-Touch", L"6x6 Bed Mesh & CR-Touch Probe" },
        { L"Leer Malla (M420 V)", L"Read Mesh (M420 V)" },
        { L"Activar (S1)", L"Enable (S1)" },
        { L"Apagar (S0)", L"Disable (S0)" },
        { L"Pruebas del sensor CR-Touch:", L"CR-Touch Probe Tests:" },
        { L"Desplegar", L"Deploy" },
        { L"Autotest", L"Self-Test" },
        // Tab 3: Sensores
        { L"Posicion Real y Contadores de Pasos / Encoders (M114)", L"Live Position & Stepper Counters / Encoders (M114)" },
        { L"Finales de Carrera y Sensores (M119)", L"Endstops & Hardware Sensors (M119)" },
        { L"Sensor de Presion HX711 — Celda de Carga de la Cama (M8016, presiona la esquina delantera izq. para probar)", L"HX711 Load Cell Sensor — Bed Strain Gauge (M8016, press front-left corner to test)" },
        { L"Tarar (Cero)", L"Tare (Zero)" },
        { L"Leer HX711", L"Read HX711" },
        { L"Actualizar Todo", L"Refresh All" },
        // Tab 4: Imprimir
        { L"Archivos G-Code en la Tarjeta SD", L"SD Card G-Code Files" },
        { L"Borrar", L"Delete" },
        { L"Ajustes en Vivo (permitidos mientras imprime)", L"Safe Live Tuning (allowed while printing)" },
        // Settings Popup Tabs 1..11 major groupboxes & buttons
        { L"Los 4 Botones de Precalentamiento en Preparar (100% Editables)", L"4 Preheat Buttons in Prepare Tab (100% Editable)" },
        { L"Etiqueta del botón", L"Button Label" },
        { L"Boq (°C)", L"Noz (°C)" },
        { L"Cama (°C)", L"Bed (°C)" },
        { L"Velocidades de Movimiento Manual (Jog CNC) y Extrusor", L"Manual Jog & Extruder Feedrates (CNC)" },
        { L"Posición de Servicio (Cambio / Limpieza) y Perfiles Z-Offset", L"Service Position (Swap / Clean) & Z-Offset Profiles" },
        { L"Paleta de Nivelación 6×6 (haz clic en cualquier color para cambiarlo)", L"6×6 Leveling Color Palette (click any swatch to customize)" },
        { L"Restaurar Paleta Oficial Creality Ender-3 V3 SE", L"Restore Official Creality Ender-3 V3 SE Palette" },
        { L"Colores del Visor 2D (Vista de Frente y Vista desde Arriba)", L"2D Print Visualizer Colors (Front & Top Views)" },
        { L"Colores de Interfaz y Botones", L"UI & Button Highlight Colors" },
        { L"Volumen Físico de la Cama CNC (mm)", L"CNC Bed Physical Build Volume (mm)" },
        { L"Umbrales de Colores de la Malla 6×6 (mm)", L"6×6 Mesh Color Thresholds (mm)" },
        { L"Edición Manual de Puntos y Alturas de Seguridad (mm)", L"Manual Mesh Editing Limits & Safe Z Heights (mm)" },
        { L"Área de Sondeo 6×6 en Vivo (G30)", L"Live 6×6 Probing Area (G30)" },
        { L"Diagnóstico Completo de Sensores en Vivo", L"Full Live Sensor Diagnostics" },
        { L"Revisar Todos los Sensores Ahora (M119 + M105 + M114 + HX711)", L"Check All Sensors Now (M119 + M105 + M114 + HX711)" },
        { L"Umbrales de Sensor de Presión HX711 y Seguridad", L"HX711 Load Cell Thresholds & Safety Guard" },
        { L"Alertas Sonoras, Barra de Tareas y Vigilancia Térmica", L"Sound Alerts, Taskbar Flash & Thermal Watchdog" },
        { L"Probar", L"Test" },
        { L"Pasos por Milímetro — Calibración Dimensional CNC (M92)", L"Steps per Millimeter — CNC Dimensional Calibration (M92)" },
        { L"Velocidades Máximas por Eje — Feedrate Límite (M203, mm/s)", L"Maximum Axis Feedrates (M203, mm/s)" },
        { L"Aceleraciones Máximas por Eje (M201, mm/s²)", L"Maximum Axis Accelerations (M201, mm/s²)" },
        { L"Aceleraciones de Trabajo (M204, mm/s²)", L"Working Accelerations (M204, mm/s²)" },
        { L"Planificador CNC Avanzado — Junction Deviation y Segmentos (M205)", L"Advanced CNC Planner — Junction Deviation & Segments (M205)" },
        { L"Input Shaping — Cancelación de Resonancia y Ghosting (M593)", L"Input Shaping — Resonance & Ringing Cancellation (M593)" },
        { L"Linear Advance — Control de Presión en Boquilla (M900)", L"Linear Advance — Nozzle Pressure Control (M900)" },
        { L"Extrusión Volumétrica (M200)", L"Volumetric Extrusion (M200)" },
        { L"Corriente RMS de Motores Paso a Paso — TMC2208 UART (M906, mA)", L"TMC2208 UART Stepper RMS Currents (M906, mA)" },
        { L"Modo de Conmutación: StealthChop (Silencioso) vs SpreadCycle (Alto Torque) — M569", L"Stepping Mode: StealthChop (Silent) vs SpreadCycle (High Torque) — M569" },
        { L"Umbral Híbrido StealthChop → SpreadCycle (M913, mm/s)", L"Hybrid Threshold StealthChop → SpreadCycle (M913, mm/s)" },
        { L"Control PID de Boquilla (M301) y Autotune (M303 E0)", L"Hotend PID Control (M301) & Autotune (M303 E0)" },
        { L"Ejecutar PID Autotune Boquilla", L"Run Hotend PID Autotune" },
        { L"Control PID de Cama Caliente (M304) y Autotune (M303 E-1)", L"Heated Bed PID Control (M304) & Autotune (M303 E-1)" },
        { L"Ejecutar PID Autotune Cama", L"Run Bed PID Autotune" },
        { L"Perfiles Internos de Precalentamiento en Pantalla LCD (M145)", L"Internal LCD Preheat Presets (M145)" },
        { L"Offset de Sonda CR-Touch (M851) y Offsets de Home (M206)", L"CR-Touch Probe Offset (M851) & Home Offsets (M206)" },
        { L"Compensación de Malla (M420) y Escuadra CNC / Skew (M852)", L"Mesh Compensation (M420) & CNC Squareness / Skew (M852)" },
        { L"Metrología: Test de Repetibilidad CR-Touch (M48)", L"Metrology: CR-Touch Repeatability Test (M48)" },
        { L"Ejecutar Test M48", L"Run M48 Probe Test" },
        { L"Protecciones de Seguridad y Hardware (M211, M302, M412, M413)", L"Hardware & Safety Protections (M211, M302, M412, M413)" },
        { L"Cambio de Filamento M600 (M603) y Temporizadores (M85 / M113)", L"Filament Change M600 (M603) & System Timers (M85 / M113)" },
        { L"Memoria EEPROM de la Impresora", L"Printer EEPROM Storage" },
        { L"Recargar (M501)", L"Reload (M501)" },
        { L"Fábrica (M502)", L"Factory (M502)" },
        { L"Copiar M503", L"Copy M503" }
    };
    EnumChildWindows(hParent, [](HWND child, LPARAM) -> BOOL {
        wchar_t cls[32] = {};
        GetClassNameW(child, cls, 32);
        if (_wcsicmp(cls, L"EDIT") == 0 || _wcsicmp(cls, L"COMBOBOX") == 0 || _wcsicmp(cls, L"SysListView32") == 0)
            return TRUE;
        wchar_t cur[256] = {};
        GetWindowTextW(child, cur, 256);
        if (!cur[0]) return TRUE;
        for (const auto& pair : kDict) {
            if (g_cfg.useEnglish && wcscmp(cur, pair.es) == 0) {
                SetWindowTextW(child, pair.en);
                break;
            } else if (!g_cfg.useEnglish && wcscmp(cur, pair.en) == 0) {
                SetWindowTextW(child, pair.es);
                break;
            }
        }
        return TRUE;
    }, 0);
}

static void applyAppConfigToMainUI() {
    if (!g_app.hwnd) return;
    translateWindowChildren(g_app.hwnd);
    if (g_app.hBtnSettings) InvalidateRect(g_app.hBtnSettings, nullptr, TRUE);
    auto fmtPreset = [](const PreheatPreset& pr) -> std::wstring {
        wchar_t b[128];
        if (pr.nozC == 0 && pr.bedC == 0) {
            swprintf_s(b, L"%s (%.0f%s / Fan %d%%)", pr.name.c_str(), dispTemp(0.0), tempUnitStr(), pr.fanPct);
        } else if (pr.fanPct > 0) {
            swprintf_s(b, L"%s (%.0f / %.0f %s | F%d%%)", pr.name.c_str(),
                       dispTemp((double)pr.nozC), dispTemp((double)pr.bedC), tempUnitStr(), pr.fanPct);
        } else {
            swprintf_s(b, L"%s (%.0f / %.0f %s)", pr.name.c_str(),
                       dispTemp((double)pr.nozC), dispTemp((double)pr.bedC), tempUnitStr());
        }
        return b;
    };
    int preIds[4] = { ID_BTN_PRE_PLA, ID_BTN_PRE_ABS248, ID_BTN_PRE_ABS236, ID_BTN_COOLDOWN };
    for (int i = 0; i < 4; ++i) {
        if (HWND h = GetDlgItem(g_app.hwnd, preIds[i]))
            SetWindowTextW(h, fmtPreset(g_cfg.presets[i]).c_str());
    }
    // Extruder buttons (mm or in, ES or EN)
    int ep = g_cfg.useInches ? 2 : 0;
    wchar_t eb[64];
    if (HWND h = GetDlgItem(g_app.hwnd, ID_BTN_EXT_10)) {
        swprintf_s(eb, L"%s +%.*f %s", tr(L"Extruir", L"Extrude"), ep, dispLenMm(g_cfg.extrudeShortMm), lenUnitMm());
        SetWindowTextW(h, eb);
    }
    if (HWND h = GetDlgItem(g_app.hwnd, ID_BTN_EXT_50)) {
        swprintf_s(eb, L"%s +%.*f %s", tr(L"Extruir", L"Extrude"), ep, dispLenMm(g_cfg.extrudeLongMm), lenUnitMm());
        SetWindowTextW(h, eb);
    }
    if (HWND h = GetDlgItem(g_app.hwnd, ID_BTN_RET_10)) {
        swprintf_s(eb, L"%s -%.*f %s", tr(L"Retraer", L"Retract"), ep, dispLenMm(g_cfg.extrudeShortMm), lenUnitMm());
        SetWindowTextW(h, eb);
    }
    if (HWND h = GetDlgItem(g_app.hwnd, ID_BTN_RET_50)) {
        swprintf_s(eb, L"%s -%.*f %s", tr(L"Retraer", L"Retract"), ep, dispLenMm(g_cfg.extrudeLongMm), lenUnitMm());
        SetWindowTextW(h, eb);
    }
    // Mesh step & lift Z buttons
    int mp = g_cfg.useInches ? 3 : 2;
    if (HWND h = GetDlgItem(g_app.hwnd, ID_BTN_MESH_UP05)) {
        swprintf_s(eb, L"%s +%.*f", tr(L"Subir", L"Raise"), mp, dispLenMm(g_cfg.meshStepCoarse));
        SetWindowTextW(h, eb);
    }
    if (HWND h = GetDlgItem(g_app.hwnd, ID_BTN_MESH_UP01)) {
        swprintf_s(eb, L"%s +%.*f", tr(L"Subir", L"Raise"), mp, dispLenMm(g_cfg.meshStepFine));
        SetWindowTextW(h, eb);
    }
    if (HWND h = GetDlgItem(g_app.hwnd, ID_BTN_MESH_DN01)) {
        swprintf_s(eb, L"%s -%.*f", tr(L"Bajar", L"Lower"), mp, dispLenMm(g_cfg.meshStepFine));
        SetWindowTextW(h, eb);
    }
    if (HWND h = GetDlgItem(g_app.hwnd, ID_BTN_MESH_DN05)) {
        swprintf_s(eb, L"%s -%.*f", tr(L"Bajar", L"Lower"), mp, dispLenMm(g_cfg.meshStepCoarse));
        SetWindowTextW(h, eb);
    }
    if (HWND h = GetDlgItem(g_app.hwnd, ID_BTN_MESH_LIFTZ)) {
        swprintf_s(eb, L"%s (+%.*f %s)", tr(L"Subir Z", L"Lift Z"), g_cfg.useInches ? 2 : 0, dispLenMm(g_cfg.meshLiftZ), lenUnitMm());
        SetWindowTextW(h, eb);
    }
    // Update SD listview column headers for ES/EN
    if (g_app.hListSdFiles) {
        LVCOLUMNW col = {};
        col.mask = LVCF_TEXT;
        col.pszText = (LPWSTR)tr(L"Archivo G-Code", L"G-Code File");
        ListView_SetColumn(g_app.hListSdFiles, 0, &col);
        col.pszText = (LPWSTR)tr(L"Tamaño", L"Size");
        ListView_SetColumn(g_app.hListSdFiles, 1, &col);
    }
    // Refresh section header for current tab
    switchTab(g_app.activeTab);
    updateZOffsetProfileButtonsUI();
    updateTelemetryUI();
    updateMeshStatsUI();
    g_app.drawnKey.clear(); // force 2D DIB redraw with any new background/layer colors
    syncCartesianDibsFromProgress();
    if (g_app.hPrintFrontCanvas) InvalidateRect(g_app.hPrintFrontCanvas, nullptr, TRUE);
    if (g_app.hPrintTopCanvas)   InvalidateRect(g_app.hPrintTopCanvas,   nullptr, TRUE);
    if (g_app.hMeshCanvas)       InvalidateRect(g_app.hMeshCanvas,       nullptr, TRUE);
    for (int i = 0; i < 5; ++i) if (g_app.hNavBtns[i]) InvalidateRect(g_app.hNavBtns[i], nullptr, TRUE);
    if (g_app.lastPressedBtnId != 0) {
        if (HWND hb = GetDlgItem(g_app.hwnd, g_app.lastPressedBtnId)) InvalidateRect(hb, nullptr, TRUE);
    }
}

#include "settings_dialog.h"

// ============================================================================
// Window Procedure
// ============================================================================
static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE:
        g_app.hwnd = hwnd;
        buildUI(hwnd);
        applyAppConfigToMainUI();
        g_app.serialThread = std::thread(serialWorkerMain);
        appendConsoleUI(L"Listo. Selecciona el puerto de tu Ender 3 V3 SE y pulsa Conectar.");
        // Auto-connect if enabled (or CH340 detected when autoConnect is active)
        if (g_cfg.autoConnect && !g_app.ports.empty() && g_app.ports[0].isLikelyPrinter) {
            {
                std::lock_guard<std::mutex> lk(g_app.dataMutex);
                g_app.targetComPort = g_app.ports[0].comName;
            }
            g_app.reqConnect = true;
            g_app.queueCv.notify_one();
        }
        return 0;

    case WM_SIZE:
        SendMessageW(g_app.hStatusBar, WM_SIZE, 0, 0);
        return 0;

    case WM_DRAWITEM: {
        auto* dis = (const DRAWITEMSTRUCT*)lParam;
        if (dis && dis->CtlID == ID_BTN_SETTINGS) {
            drawGearButton(dis);
            return TRUE;
        }
        if (dis && dis->CtlID >= ID_NAV_PREPARAR && dis->CtlID <= ID_NAV_IMPRIMIR) {
            drawNavButton(dis);
            return TRUE;
        }
        break;
    }

    case WM_NOTIFY: {
        auto* nm = (NMHDR*)lParam;
        if (nm && nm->idFrom == ID_LIST_SD_FILES && nm->code == NM_DBLCLK) {
            startPrintSelectedSdFile();
        } else if (nm && nm->code == NM_CUSTOMDRAW && g_app.lastPressedBtnId != 0 &&
                   nm->idFrom == (UINT_PTR)g_app.lastPressedBtnId) {
            auto* cd = (NMCUSTOMDRAW*)lParam;
            if (cd->dwDrawStage == CDDS_PREPAINT) {
                RECT r = cd->rc;
                bool dis = (cd->uItemState & CDIS_DISABLED) != 0;
                bool sel = (cd->uItemState & CDIS_SELECTED) != 0;
                COLORREF base = g_cfg.colLastBtnBg;
                auto mixCol = [](COLORREF c, double f, int add) -> COLORREF {
                    int rr = std::clamp((int)std::lround(GetRValue(c) * f + add), 0, 255);
                    int gg = std::clamp((int)std::lround(GetGValue(c) * f + add), 0, 255);
                    int bb = std::clamp((int)std::lround(GetBValue(c) * f + add), 0, 255);
                    return RGB(rr, gg, bb);
                };
                COLORREF fillCol = dis ? mixCol(base, 0.55, 85) : (sel ? mixCol(base, 0.78, 0) : base);
                COLORREF brdCol  = mixCol(base, 0.70, 0);
                double lum = 0.299 * GetRValue(fillCol) + 0.587 * GetGValue(fillCol) + 0.114 * GetBValue(fillCol);

                HBRUSH bgBr = (HBRUSH)(COLOR_BTNFACE + 1);
                FillRect(cd->hdc, &r, bgBr);

                HBRUSH hbr = CreateSolidBrush(fillCol);
                HPEN hpen = CreatePen(PS_SOLID, 1, brdCol);
                HGDIOBJ ob = SelectObject(cd->hdc, hbr);
                HGDIOBJ op = SelectObject(cd->hdc, hpen);
                RoundRect(cd->hdc, r.left, r.top, r.right, r.bottom, 6, 6);
                SelectObject(cd->hdc, ob);
                SelectObject(cd->hdc, op);
                DeleteObject(hbr);
                DeleteObject(hpen);

                wchar_t txt[128] = {};
                GetWindowTextW(cd->hdr.hwndFrom, txt, 128);
                HFONT hf = (HFONT)SendMessageW(cd->hdr.hwndFrom, WM_GETFONT, 0, 0);
                HGDIOBJ of = hf ? SelectObject(cd->hdc, hf) : nullptr;
                SetBkMode(cd->hdc, TRANSPARENT);
                SetTextColor(cd->hdc, lum > 175.0 ? RGB(18, 22, 28) : RGB(255, 255, 255));
                RECT tr = {r.left + 4, r.top, r.right - 4, r.bottom};
                DrawTextW(cd->hdc, txt, -1, &tr, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
                if (of) SelectObject(cd->hdc, of);
                return CDRF_SKIPDEFAULT;
            }
        }
        return 0;
    }

    case WM_COMMAND: {
        int id = LOWORD(wParam);
        if (HIWORD(wParam) == BN_CLICKED) {
            setLastPressedButton(id);
        }
        switch (id) {
        // Left Sidebar Navigation
        case ID_NAV_PREPARAR:   switchTab(0); break;
        case ID_NAV_CONTROL:    switchTab(1); break;
        case ID_NAV_NIVELACION: switchTab(2); break;
        case ID_NAV_SENSORES:   switchTab(3); break;
        case ID_NAV_IMPRIMIR:   switchTab(4); break;

        case ID_BTN_SETTINGS:
            openSettingsWindow(hwnd);
            break;
        case ID_BTN_DETECT_COM:
            refreshPortsUI();
            break;
        case ID_BTN_CONNECT:
            if (g_app.connected) {
                g_app.reqDisconnect = true;
                g_app.queueCv.notify_one();
            } else {
                int sel = (int)SendMessageW(g_app.hComboPort, CB_GETCURSEL, 0, 0);
                if (sel >= 0 && sel < (int)g_app.ports.size()) {
                    {
                        std::lock_guard<std::mutex> lk(g_app.dataMutex);
                        g_app.targetComPort = g_app.ports[sel].comName;
                    }
                    g_app.reqConnect = true;
                    g_app.queueCv.notify_one();
                }
            }
            break;
        case ID_CHK_LIVE_POLL:
            g_app.livePoll = (SendMessageW(g_app.hChkLive, BM_GETCHECK, 0, 0) == BST_CHECKED);
            break;

        // Print controls
        case ID_BTN_PAUSE:
            playEventSound(ALERT_PAUSE_STOP);
            enqueueCmd("M25", true, 5000);
            break;
        case ID_BTN_RESUME:
            enqueueCmd("M24", true, 5000);
            break;
        case ID_BTN_STOP_PRINT:
            if (!g_cfg.confirmStopPrint ||
                MessageBoxW(hwnd, L"¿Detener y cancelar la impresion actual en la SD?", APP_TITLE, MB_YESNO | MB_ICONWARNING) == IDYES) {
                g_app.userStoppedPrint = true;
                playEventSound(ALERT_PAUSE_STOP);
                enqueueCmd("M524", true, 6000);
                enqueueCmd("M104 S0", true, 3000);
                enqueueCmd("M140 S0", true, 3000);
                enqueueCmd("M106 S0", true, 3000);
            }
            break;

        // Tab 0: Jog & Home (uses configurable CNC jog feedrates)
        case ID_BTN_YP: sendJog('Y', +getJogStep(), g_cfg.jogFeedXY); break;
        case ID_BTN_YM: sendJog('Y', -getJogStep(), g_cfg.jogFeedXY); break;
        case ID_BTN_XP: sendJog('X', +getJogStep(), g_cfg.jogFeedXY); break;
        case ID_BTN_XM: sendJog('X', -getJogStep(), g_cfg.jogFeedXY); break;
        case ID_BTN_ZP: sendJog('Z', +getJogStep(), g_cfg.jogFeedZ);  break;
        case ID_BTN_ZM: sendJog('Z', -getJogStep(), g_cfg.jogFeedZ);  break;
        case ID_BTN_HOME_ALL: enqueueCmd("G28", true, 25000); g_app.homed = true; enqueueCmd("M114", false, 3000); break;
        case ID_BTN_HOME_XY:  enqueueCmd("G28 X Y", true, 15000); enqueueCmd("M114", false, 3000); break;
        case ID_BTN_HOME_Z:   enqueueCmd("G28 Z", true, 20000); enqueueCmd("M114", false, 3000); break;
        case ID_BTN_MOTORS_OFF: enqueueCmd("M84", true, 3000); g_app.homed = false; break;

        // Tab 0: Temps (100% driven by g_cfg.presets[0..3] & °C/°F conversion!)
        case ID_BTN_PRE_PLA:
        case ID_BTN_PRE_ABS248:
        case ID_BTN_PRE_ABS236:
        case ID_BTN_COOLDOWN: {
            int pi = (id == ID_BTN_PRE_PLA) ? 0 : ((id == ID_BTN_PRE_ABS248) ? 1 : ((id == ID_BTN_PRE_ABS236) ? 2 : 3));
            const auto& pr = g_cfg.presets[pi];
            int noz = std::clamp(pr.nozC, 0, g_cfg.maxNozSafeC);
            int bed = std::clamp(pr.bedC, 0, g_cfg.maxBedSafeC);
            int fanPwm = (std::clamp(pr.fanPct, 0, 100) * 255) / 100;
            enqueueCmd("M104 S" + std::to_string(noz), true, 3000);
            enqueueCmd("M140 S" + std::to_string(bed), true, 3000);
            if (pi == 3 || pr.fanPct > 0) enqueueCmd("M106 S" + std::to_string(fanPwm), true, 3000);
            break;
        }
        case ID_BTN_SET_NOZ: {
            double raw = _wtof(getEditText(g_app.hEditSetNoz).c_str());
            int t = std::clamp((int)std::lround(inputTempToC(raw)), 0, g_cfg.maxNozSafeC);
            enqueueCmd("M104 S" + std::to_string(t), true, 3000);
            break;
        }
        case ID_BTN_SET_BED: {
            double raw = _wtof(getEditText(g_app.hEditSetBed).c_str());
            int t = std::clamp((int)std::lround(inputTempToC(raw)), 0, g_cfg.maxBedSafeC);
            enqueueCmd("M140 S" + std::to_string(t), true, 3000);
            break;
        }
        case ID_BTN_SET_FAN: {
            int pct = std::clamp(_wtoi(getEditText(g_app.hEditSetFan).c_str()), 0, 100);
            int pwm = (pct * 255) / 100;
            enqueueCmd("M106 S" + std::to_string(pwm), true, 3000);
            break;
        }
        case ID_BTN_EXT_10: sendExtrude(+g_cfg.extrudeShortMm); break;
        case ID_BTN_EXT_50: sendExtrude(+g_cfg.extrudeLongMm);  break;
        case ID_BTN_RET_10: sendExtrude(-g_cfg.extrudeShortMm); break;
        case ID_BTN_RET_50: sendExtrude(-g_cfg.extrudeLongMm);  break;
        case ID_BTN_SERVICE_POS: {
            wchar_t q[240];
            int lp = g_cfg.useInches ? 2 : 0;
            swprintf_s(q, L"¿Mover a posición de Cambio de Filamento / Limpieza?\n\n"
                          L"Subirá Z a %.*f %s y moverá a X=%.*f, Y=%.*f %s.",
                       lp, dispLenMm(g_cfg.serviceZ), lenUnitMm(),
                       lp, dispLenMm(g_cfg.serviceX), lp, dispLenMm(g_cfg.serviceY), lenUnitMm());
            if (MessageBoxW(hwnd, q, APP_TITLE, MB_YESNO | MB_ICONQUESTION) == IDYES) {
                if (!g_app.homed.load()) {
                    enqueueCmd("G28", true, 30000);
                    g_app.homed = true;
                }
                char cZ[48], cXY[64];
                snprintf(cZ,  sizeof(cZ),  "G0 Z%.1f F%d", g_cfg.serviceZ, g_cfg.jogFeedZ);
                snprintf(cXY, sizeof(cXY), "G0 X%.1f Y%.1f F%d", g_cfg.serviceX, g_cfg.serviceY, g_cfg.jogFeedXY);
                enqueueCmd("G90", false, 3000);
                enqueueCmd(cZ, true, 15000);
                enqueueCmd(cXY, true, 10000);
                enqueueCmd("M114", false, 3000);
                appendConsoleUI(L"[Servicio] Cabezal en posición de servicio para cambio de filamento o limpieza.");
            }
            break;
        }

        // Tab 1: Control
        case ID_BTN_SET_SPEED: {
            int s = std::clamp(_wtoi(getEditText(g_app.hEditSpeed).c_str()), 10, 300);
            enqueueCmd("M220 S" + std::to_string(s), true, 3000);
            break;
        }
        case ID_BTN_SPD_50:  SetWindowTextW(g_app.hEditSpeed, L"50");  enqueueCmd("M220 S50", true, 3000); break;
        case ID_BTN_SPD_100: SetWindowTextW(g_app.hEditSpeed, L"100"); enqueueCmd("M220 S100", true, 3000); break;
        case ID_BTN_SPD_125: SetWindowTextW(g_app.hEditSpeed, L"125"); enqueueCmd("M220 S125", true, 3000); break;
        case ID_BTN_SPD_150: SetWindowTextW(g_app.hEditSpeed, L"150"); enqueueCmd("M220 S150", true, 3000); break;

        case ID_BTN_SET_FLOW: {
            int f = std::clamp(_wtoi(getEditText(g_app.hEditFlow).c_str()), 50, 150);
            enqueueCmd("M221 S" + std::to_string(f), true, 3000);
            break;
        }
        case ID_BTN_FLW_90:  SetWindowTextW(g_app.hEditFlow, L"90");  enqueueCmd("M221 S90", true, 3000); break;
        case ID_BTN_FLW_95:  SetWindowTextW(g_app.hEditFlow, L"95");  enqueueCmd("M221 S95", true, 3000); break;
        case ID_BTN_FLW_100: SetWindowTextW(g_app.hEditFlow, L"100"); enqueueCmd("M221 S100", true, 3000); break;
        case ID_BTN_FLW_105: SetWindowTextW(g_app.hEditFlow, L"105"); enqueueCmd("M221 S105", true, 3000); break;

        case ID_BTN_READ_ZOFF: enqueueCmd("M851", true, 3000); break;
        case ID_BTN_Z_UP05: enqueueCmd("M290 Z0.05", true, 3000);  enqueueCmd("M851", false, 3000); break;
        case ID_BTN_Z_UP01: enqueueCmd("M290 Z0.01", true, 3000);  enqueueCmd("M851", false, 3000); break;
        case ID_BTN_Z_DN01: enqueueCmd("M290 Z-0.01", true, 3000); enqueueCmd("M851", false, 3000); break;
        case ID_BTN_Z_DN05: enqueueCmd("M290 Z-0.05", true, 3000); enqueueCmd("M851", false, 3000); break;

        case ID_BTN_ZOFF_SAVE_PLA:
        case ID_BTN_ZOFF_SAVE_ABS: {
            bool isAbs = (id == ID_BTN_ZOFF_SAVE_ABS);
            bool hasZ = false;
            double curZ = 0.0;
            {
                std::lock_guard<std::mutex> lk(g_app.dataMutex);
                hasZ = g_app.telemetry.hasZOffset;
                curZ = g_app.telemetry.zOffset;
            }
            if (!hasZ) {
                MessageBoxW(hwnd, L"Primero pulsa 'Leer (M851)' para conocer el Z-Offset actual.", APP_TITLE, MB_ICONINFORMATION);
                break;
            }
            saveZOffsetProfile(isAbs, curZ);
            updateZOffsetProfileButtonsUI();
            wchar_t msg[160];
            swprintf_s(msg, L"[Z-Offset] Guardado perfil %s = %.2f mm.", isAbs ? L"ABS (95°C)" : L"PLA (60°C)", curZ);
            appendConsoleUI(msg);
            break;
        }
        case ID_BTN_ZOFF_LOAD_PLA:
        case ID_BTN_ZOFF_LOAD_ABS: {
            bool isAbs = (id == ID_BTN_ZOFF_LOAD_ABS);
            bool hasSaved = isAbs ? g_app.hasSavedZOffAbs : g_app.hasSavedZOffPla;
            double val = isAbs ? g_app.savedZOffAbs : g_app.savedZOffPla;
            if (!hasSaved) {
                MessageBoxW(hwnd,
                            isAbs ? L"Aún no has guardado un Z-Offset para ABS. Ajusta el valor y pulsa 'Guardar' junto a ABS."
                                  : L"Aún no has guardado un Z-Offset para PLA. Ajusta el valor y pulsa 'Guardar' junto a PLA.",
                            APP_TITLE, MB_ICONINFORMATION);
                break;
            }
            char cmd[64];
            snprintf(cmd, sizeof(cmd), "M851 Z%.2f", val);
            enqueueCmd(cmd, true, 3000);
            enqueueCmd("M500", true, 4000);
            enqueueCmd("M851", false, 3000);
            wchar_t msg[160];
            swprintf_s(msg, L"[Z-Offset] Aplicado perfil %s (%.2f mm) y guardado en EEPROM.",
                       isAbs ? L"ABS (95°C)" : L"PLA (60°C)", val);
            appendConsoleUI(msg);
            break;
        }

        case ID_BTN_SET_LA: {
            std::string k = trimAscii(wideToUtf8(getEditText(g_app.hEditLaK)));
            if (!k.empty()) enqueueCmd("M900 K" + k, true, 3000);
            break;
        }
        case ID_BTN_SET_IS: {
            std::string fx = trimAscii(wideToUtf8(getEditText(g_app.hEditIsX)));
            std::string fy = trimAscii(wideToUtf8(getEditText(g_app.hEditIsY)));
            if (!fx.empty()) enqueueCmd("M593 X F" + fx, true, 3000);
            if (!fy.empty()) enqueueCmd("M593 Y F" + fy, true, 3000);
            break;
        }
        case ID_BTN_PID_NOZ:
            if (MessageBoxW(hwnd, L"¿Ejecutar PID Autotune de la boquilla a 248 °C (8 ciclos)?\nTarda ~3 minutos. Al terminar pulsa 'Guardar (M500)'.", APP_TITLE, MB_YESNO | MB_ICONQUESTION) == IDYES) {
                enqueueCmd("M303 E0 S248 C8 U1", true, 240000);
            }
            break;
        case ID_BTN_PID_BED:
            if (MessageBoxW(hwnd, L"¿Ejecutar PID Autotune de la cama a 95 °C (8 ciclos)?\nTarda ~5 minutos. Al terminar pulsa 'Guardar (M500)'.", APP_TITLE, MB_YESNO | MB_ICONQUESTION) == IDYES) {
                enqueueCmd("M303 E-1 S95 C8 U1", true, 360000);
            }
            break;
        case ID_BTN_EEPROM_SAVE:  enqueueCmd("M500", true, 5000); break;
        case ID_BTN_EEPROM_LOAD:  enqueueCmd("M501", true, 5000); enqueueCmd("M851", false, 3000); break;
        case ID_BTN_EEPROM_RESET:
            if (MessageBoxW(hwnd, L"¿Restaurar valores de fabrica (M502) y guardar en EEPROM (M500)?", APP_TITLE, MB_YESNO | MB_ICONWARNING) == IDYES) {
                enqueueCmd("M502", true, 4000);
                enqueueCmd("M500", true, 4000);
            }
            break;

        // Tab 2: Leveling (configurable step sizes & lift height)
        case ID_BTN_MESH_UP05: adjustSelectedMeshPoint(+g_cfg.meshStepCoarse); break;
        case ID_BTN_MESH_UP01: adjustSelectedMeshPoint(+g_cfg.meshStepFine);   break;
        case ID_BTN_MESH_DN01: adjustSelectedMeshPoint(-g_cfg.meshStepFine);   break;
        case ID_BTN_MESH_DN05: adjustSelectedMeshPoint(-g_cfg.meshStepCoarse); break;
        case ID_BTN_MESH_LIFTZ: {
            char cLift[48];
            snprintf(cLift, sizeof(cLift), "G0 Z%.1f F%d", g_cfg.meshLiftZ, g_cfg.jogFeedZ);
            enqueueCmd("G90", false, 3000);
            enqueueCmd(cLift, true, 6000);
            enqueueCmd("M114", false, 3000);
            break;
        }
        case ID_BTN_MESH_SAVE:
            enqueueCmd("M500", true, 5000);
            enqueueCmd("M420 V", false, 6000);
            appendConsoleUI(L"[Malla] Cambios guardados permanentemente en la EEPROM (M500).");
            break;
        case ID_BTN_MESH_READ: enqueueCmd("M420 V", true, 6000); break;
        case ID_BTN_MESH_ON:   enqueueCmd("M420 S1", true, 3000); enqueueCmd("M420 V", false, 6000); break;
        case ID_BTN_MESH_OFF:  enqueueCmd("M420 S0", true, 3000); enqueueCmd("M420 V", false, 6000); break;
        case ID_BTN_LEVEL_6X6:
            if (g_app.levelingInProgress.load()) {
                // Instant stop with ZERO popup!
                if (!g_app.cancelLeveling.exchange(true)) {
                    playEventSound(ALERT_PAUSE_STOP);
                    appendConsoleUI(L"[Nivelacion] Deteniendo al terminar este punto...");
                    if (g_app.hLblMeshStats) SetWindowTextW(g_app.hLblMeshStats, L"Deteniendo nivelacion (subiendo Z y restaurando malla)...");
                    updateControlsEnabled();
                }
            } else {
                {
                    std::lock_guard<std::mutex> lk(g_app.dataMutex);
                    std::memset(g_app.meshProbedMask, 0, sizeof(g_app.meshProbedMask));
                    g_app.mesh.cols = 6;
                    g_app.mesh.rows = 6;
                    g_app.mesh.valid = true;
                    g_app.levelingPtCur = 0;
                    g_app.levelingPtTot = 36;
                    g_app.levelingActiveCol = -1;
                    g_app.levelingActiveRow = -1;
                }
                g_app.selMeshCol = -1;
                g_app.selMeshRow = -1;
                g_app.cancelLeveling = false;
                g_app.levelingInProgress = true;
                g_app.reqLevel6x6 = true;
                g_app.queueCv.notify_one();
                updateMeshStatsUI();
            }
            break;
        case ID_BTN_AUTO_ZOFF: {
            bool hxFault = false;
            {
                std::lock_guard<std::mutex> lk(g_app.dataMutex);
                hxFault = isHx711Fault(g_app.telemetry);
            }
            if (hxFault) {
                MessageBoxW(hwnd,
                            L"Bloqueado por seguridad: el sensor HX711 esta saturado o sin senal.\n"
                            L"Ejecutar Auto Z-Offset ahora podria aplastar la boquilla contra la cama.\n"
                            L"Ajusta el Z-Offset manualmente en la pestana 2 o toca los puntos de la malla 6x6.",
                            APP_TITLE, MB_ICONERROR);
                break;
            }
            if (MessageBoxW(hwnd, L"¿Ejecutar Auto Z-Offset (M8015 S0)?\nAsegurate de tener la punta de la boquilla limpia.", APP_TITLE, MB_YESNO | MB_ICONWARNING) == IDYES) {
                enqueueCmd("M8015 S0", true, 180000);
                g_app.homed = true;
                enqueueCmd("M851", true, 3000);
            }
            break;
        }
        case ID_BTN_CR_DEPLOY: enqueueCmd("M401", true, 4000); break;
        case ID_BTN_CR_STOW:   enqueueCmd("M402", true, 4000); break;
        case ID_BTN_CR_TEST:   enqueueCmd("M280 P0 S120", true, 5000); break;

        // Tab 3: Sensors & HX711
        case ID_BTN_HX711_TARE: {
            {
                std::lock_guard<std::mutex> lk(g_app.dataMutex);
                g_app.telemetry.hxTare = g_app.telemetry.hxRaw;
                g_app.telemetry.hasHxTare = true;
            }
            updateTelemetryUI();
            appendConsoleUI(L"[HX711] Tara establecida en el valor actual (Delta = 0).");
            break;
        }
        case ID_BTN_HX711_READ:
            enqueueCmd("M8016", true, 2500);
            break;
        case ID_BTN_REFRESH_SENSORS:
            enqueueCmd("M105", false, 3000);
            enqueueCmd("M114", true, 3000);
            enqueueCmd("M119", true, 3000);
            enqueueCmd("M8016", true, 2500);
            enqueueCmd("M115", false, 3000);
            break;

        // Tab 4: Imprimir (SD + Safe Live Print Tuning)
        case ID_BTN_SD_PROCESS:
            if (g_app.uploading.load()) {
                if (MessageBoxW(hwnd, L"¿Cancelar la subida actual y eliminar el archivo incompleto de la SD?", APP_TITLE, MB_YESNO | MB_ICONWARNING) == IDYES) {
                    g_app.cancelUpload = true;
                    if (g_app.hLblSdInfo) SetWindowTextW(g_app.hLblSdInfo, L"Cancelando subida y limpiando SD...");
                }
            } else {
                browseAndProcessGcode();
            }
            break;
        case ID_BTN_SD_PRINT:
            startPrintSelectedSdFile();
            break;
        case ID_BTN_SD_DELETE:
            deleteSelectedSdFile();
            break;

        case ID_BTN_LIVE_NOZ: {
            double raw = _wtof(getEditText(g_app.hEditLiveNoz).c_str());
            int t = std::clamp((int)std::lround(inputTempToC(raw)), 0, g_cfg.maxNozSafeC);
            enqueueCmd("M104 S" + std::to_string(t), true, 3000);
            break;
        }
        case ID_BTN_LIVE_NOZ_200: SetWindowTextW(g_app.hEditLiveNoz, L"200"); enqueueCmd("M104 S200", true, 3000); break;
        case ID_BTN_LIVE_NOZ_236: SetWindowTextW(g_app.hEditLiveNoz, L"236"); enqueueCmd("M104 S236", true, 3000); break;
        case ID_BTN_LIVE_NOZ_248: SetWindowTextW(g_app.hEditLiveNoz, L"248"); enqueueCmd("M104 S248", true, 3000); break;

        case ID_BTN_LIVE_BED: {
            double raw = _wtof(getEditText(g_app.hEditLiveBed).c_str());
            int t = std::clamp((int)std::lround(inputTempToC(raw)), 0, g_cfg.maxBedSafeC);
            enqueueCmd("M140 S" + std::to_string(t), true, 3000);
            break;
        }
        case ID_BTN_LIVE_BED_60:  SetWindowTextW(g_app.hEditLiveBed, L"60");  enqueueCmd("M140 S60",  true, 3000); break;
        case ID_BTN_LIVE_BED_95:  SetWindowTextW(g_app.hEditLiveBed, L"95");  enqueueCmd("M140 S95",  true, 3000); break;
        case ID_BTN_LIVE_BED_100: SetWindowTextW(g_app.hEditLiveBed, L"100"); enqueueCmd("M140 S100", true, 3000); break;

        case ID_BTN_LIVE_FAN: {
            int pct = std::clamp(_wtoi(getEditText(g_app.hEditLiveFan).c_str()), 0, 100);
            int pwm = (pct * 255) / 100;
            enqueueCmd("M106 S" + std::to_string(pwm), true, 3000);
            break;
        }
        case ID_BTN_LIVE_FAN_0:   SetWindowTextW(g_app.hEditLiveFan, L"0");   enqueueCmd("M106 S0",   true, 3000); break;
        case ID_BTN_LIVE_FAN_50:  SetWindowTextW(g_app.hEditLiveFan, L"50");  enqueueCmd("M106 S128", true, 3000); break;
        case ID_BTN_LIVE_FAN_100: SetWindowTextW(g_app.hEditLiveFan, L"100"); enqueueCmd("M106 S255", true, 3000); break;

        case ID_BTN_LIVE_SPD: {
            int s = std::clamp(_wtoi(getEditText(g_app.hEditLiveSpd).c_str()), 10, 300);
            enqueueCmd("M220 S" + std::to_string(s), true, 3000);
            break;
        }
        case ID_BTN_LIVE_SPD_50:  SetWindowTextW(g_app.hEditLiveSpd, L"50");  enqueueCmd("M220 S50",  true, 3000); break;
        case ID_BTN_LIVE_SPD_100: SetWindowTextW(g_app.hEditLiveSpd, L"100"); enqueueCmd("M220 S100", true, 3000); break;
        case ID_BTN_LIVE_SPD_125: SetWindowTextW(g_app.hEditLiveSpd, L"125"); enqueueCmd("M220 S125", true, 3000); break;

        case ID_BTN_LIVE_FLW: {
            int f = std::clamp(_wtoi(getEditText(g_app.hEditLiveFlw).c_str()), 50, 150);
            enqueueCmd("M221 S" + std::to_string(f), true, 3000);
            break;
        }
        case ID_BTN_LIVE_FLW_95:  SetWindowTextW(g_app.hEditLiveFlw, L"95");  enqueueCmd("M221 S95",  true, 3000); break;
        case ID_BTN_LIVE_FLW_100: SetWindowTextW(g_app.hEditLiveFlw, L"100"); enqueueCmd("M221 S100", true, 3000); break;
        case ID_BTN_LIVE_FLW_105: SetWindowTextW(g_app.hEditLiveFlw, L"105"); enqueueCmd("M221 S105", true, 3000); break;

        case ID_BTN_LIVE_Z_UP05: enqueueCmd("M290 Z0.05",  true, 3000); enqueueCmd("M851", false, 3000); break;
        case ID_BTN_LIVE_Z_UP01: enqueueCmd("M290 Z0.01",  true, 3000); enqueueCmd("M851", false, 3000); break;
        case ID_BTN_LIVE_Z_DN01: enqueueCmd("M290 Z-0.01", true, 3000); enqueueCmd("M851", false, 3000); break;
        case ID_BTN_LIVE_Z_DN05: enqueueCmd("M290 Z-0.05", true, 3000); enqueueCmd("M851", false, 3000); break;

        case ID_BTN_LOAD_GCODE:
            browseAndLoadLocalGcode();
            break;
        case ID_BTN_TOGGLE_PRINT_VIEW:
            g_app.showLiveTuningInPrint = !g_app.showLiveTuningInPrint;
            syncTab4PrintModeUI();
            break;

        // Console (blocked while printing for safety!)
        case ID_BTN_SEND_GCODE: {
            bool printing = false;
            {
                std::lock_guard<std::mutex> lk(g_app.dataMutex);
                printing = g_app.telemetry.printing;
            }
            if (printing) {
                appendConsoleUI(L"[Seguridad] Consola bloqueada mientras imprime. Usa los ajustes seguros en 'Imprimir'.");
                break;
            }
            std::string cmd = trimAscii(wideToUtf8(getEditText(g_app.hEditGcodeIn)));
            if (!cmd.empty()) {
                SetWindowTextW(g_app.hEditGcodeIn, L"");
                enqueueCmd(cmd, true, 10000);
            }
            break;
        }
        }
        return 0;
    }

    case WM_APP_LOG: {
        auto* s = (std::wstring*)lParam;
        appendConsoleUI(*s);
        delete s;
        return 0;
    }
    case WM_APP_STATUS_TEXT: {
        auto* s = (std::wstring*)lParam;
        SendMessageW(g_app.hStatusBar, SB_SETTEXTW, 0, (LPARAM)s->c_str());
        delete s;
        return 0;
    }
    case WM_APP_TELEMETRY:
        updateTelemetryUI();
        refreshSettingsSensorDiagUI();
        return 0;
    case WM_APP_FWCFG_UPDATED:
        refreshSettingsFirmwareUI();
        return 0;
    case WM_APP_MESH_UPDATED:
        updateMeshStatsUI();
        return 0;
    case WM_APP_MESH_CELL_CLICKED:
        moveToMeshCell((int)wParam, (int)lParam);
        return 0;
    case WM_APP_SD_UPDATED:
        populateSdFilesUI();
        return 0;
    case WM_APP_SWITCH_TAB:
        switchTab((int)wParam);
        return 0;
    case WM_APP_GCODE_LOADED:
        g_app.drawnKey.clear();
        syncCartesianDibsFromProgress();
        if (g_app.hPrintFrontCanvas) InvalidateRect(g_app.hPrintFrontCanvas, nullptr, FALSE);
        if (g_app.hPrintTopCanvas) InvalidateRect(g_app.hPrintTopCanvas, nullptr, FALSE);
        return 0;
    case WM_APP_UPLOAD_PROGRESS: {
        auto* up = (UploadProgressMsg*)lParam;
        if (up) {
            wchar_t buf[256];
            int etaM = up->etaSec / 60;
            int etaS = up->etaSec % 60;
            swprintf_s(buf, L"SUBIENDO A SD: %s  —  %.1f%%  (%.1f KB/s  |  Restante %dm %02ds)",
                       up->sdName.c_str(), up->percent, up->kbPerSec, etaM, etaS);
            if (g_app.hLblPrintState) SetWindowTextW(g_app.hLblPrintState, buf);
            if (g_app.hProgPrint) {
                SendMessageW(g_app.hProgPrint, PBM_SETRANGE32, 0, 1000);
                SendMessageW(g_app.hProgPrint, PBM_SETPOS, (int)(up->percent * 10.0), 0);
            }
            swprintf_s(buf, L"Subiendo %s: %.1f%% (%zu/%zu lineas, %.1f KB/s)",
                       up->sdName.c_str(), up->percent, up->doneLines, up->totalLines, up->kbPerSec);
            if (g_app.hLblSdInfo) SetWindowTextW(g_app.hLblSdInfo, buf);
            delete up;
        }
        return 0;
    }
    case WM_APP_UPLOAD_DONE:
        updateControlsEnabled();
        updateTelemetryUI();
        populateSdFilesUI();
        return 0;
    case WM_APP_CONN_CHANGED:
        if (!g_app.connected) {
            g_app.selMeshCol = -1;
            g_app.selMeshRow = -1;
            g_app.prevPrintingUi = false;
            g_app.showLiveTuningInPrint = false;
            {
                std::lock_guard<std::mutex> lk(g_app.dataMutex);
                g_app.sdFiles.clear();
                g_app.sdNoMedia = false;
                g_app.telemetry.printing = false;
            }
            populateSdFilesUI();
            updateMeshSelectionUI();
            if (g_app.hMeshCanvas) InvalidateRect(g_app.hMeshCanvas, nullptr, TRUE);
        }
        updateControlsEnabled();
        updateTelemetryUI();
        refreshSettingsFirmwareUI();
        refreshSettingsSensorDiagUI();
        return 0;

    case WM_CLOSE:
        if (g_set.hwnd && IsWindow(g_set.hwnd)) DestroyWindow(g_set.hwnd);
        g_app.cancelUpload = true;
        g_app.stopWorker = true;
        g_app.queueCv.notify_all();
        DestroyWindow(hwnd);
        return 0;

    case WM_DESTROY:
        if (g_app.serialThread.joinable()) g_app.serialThread.join();
        if (g_app.gcodeLoaderThread.joinable()) g_app.gcodeLoaderThread.join();
        if (g_app.hDibFront) DeleteObject(g_app.hDibFront);
        if (g_app.hDibTop) DeleteObject(g_app.hDibTop);
        if (g_app.hFont) DeleteObject(g_app.hFont);
        if (g_app.hFontBold) DeleteObject(g_app.hFontBold);
        if (g_app.hFontBig) DeleteObject(g_app.hFontBig);
        if (g_app.hFontMono) DeleteObject(g_app.hFontMono);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE hInst, HINSTANCE, LPWSTR, int nCmdShow) {
    INITCOMMONCONTROLSEX icc = {sizeof(icc), ICC_WIN95_CLASSES | ICC_TAB_CLASSES | ICC_PROGRESS_CLASS | ICC_BAR_CLASSES};
    InitCommonControlsEx(&icc);

    loadAppConfig(g_cfg);
    registerSettingsWindowClass(hInst);

    WNDCLASSEXW mc = {};
    mc.cbSize = sizeof(mc);
    mc.lpfnWndProc = MeshCanvasProc;
    mc.hInstance = hInst;
    mc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    mc.lpszClassName = MESH_CLASS;
    RegisterClassExW(&mc);

    WNDCLASSEXW cc = {};
    cc.cbSize = sizeof(cc);
    cc.lpfnWndProc = CartesianCanvasProc;
    cc.hInstance = hInst;
    cc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    cc.lpszClassName = CARTESIAN_CLASS;
    RegisterClassExW(&cc);

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    wc.lpszClassName = WND_CLASS;
    wc.hIcon = (HICON)LoadImageW(hInst, MAKEINTRESOURCEW(IDI_APP_ICON), IMAGE_ICON, 32, 32, LR_DEFAULTCOLOR);
    wc.hIconSm = (HICON)LoadImageW(hInst, MAKEINTRESOURCEW(IDI_APP_ICON), IMAGE_ICON, 16, 16, LR_DEFAULTCOLOR);
    RegisterClassExW(&wc);

    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    RECT rc = {0, 0, 1044, 668};
    AdjustWindowRect(&rc, style, FALSE);

    HWND hwnd = CreateWindowExW(
        0, WND_CLASS, APP_TITLE, style,
        CW_USEDEFAULT, CW_USEDEFAULT, rc.right - rc.left, rc.bottom - rc.top,
        nullptr, nullptr, hInst, nullptr);

    if (!hwnd) return 1;
    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return (int)msg.wParam;
}
