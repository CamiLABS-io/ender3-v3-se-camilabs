#pragma once
// ============================================================================
// Persistent Program & Industrial CNC Firmware Configuration (app_config.h)
// ============================================================================

struct PreheatPreset {
    std::wstring name;
    int nozC = 0;
    int bedC = 0;
    int fanPct = 0;
};

struct AppConfig {
    // 1. General, Language & Units
    bool useEnglish       = false; // false = Español (default), true = English
    bool useFahrenheit    = false; // false = °C, true = °F
    bool useInches        = false; // false = mm / cm, true = in
    int  pollIdleMs       = 1000;  // 250..5000 ms
    int  pollPrintMs      = 1000;  // 250..5000 ms
    int  pollSensorMs     = 600;   // 200..3000 ms
    int  baudRate         = 115200;
    bool autoConnect      = true;
    bool confirmStopPrint = true;
    bool keepAwake        = true;
    bool streamLiveGcode  = true;
    int  consoleTrimLimit = 22000;
    int  maxNozSafeC      = 300;
    int  maxBedSafeC      = 110;

    // 2. Prepare, Temperatures, Jog & Service
    PreheatPreset presets[4] = {
        { L"Precalentar PLA",       200, 60, 0 },
        { L"Precalentar ABS",       248, 95, 0 },
        { L"Precalentar ABS Suave", 236, 95, 0 },
        { L"Enfriar Todo",            0,  0, 0 }
    };
    int    jogFeedXY       = 3600;
    int    jogFeedZ        = 600;
    int    extrudeFeed     = 240;
    double extrudeShortMm  = 10.0;
    double extrudeLongMm   = 50.0;
    double serviceX        = 110.0;
    double serviceY        = 200.0;
    double serviceZ        = 100.0;
    std::wstring zProf1Name = L"PLA 60°C";
    std::wstring zProf2Name = L"ABS 95°C";

    // 3. Colors & Appearance (Creality defaults, 100% customizable)
    COLORREF colMeshFlat       = RGB(123, 255, 0);   // Creality 0x7FE0
    COLORREF colMeshRelFlat    = RGB(25, 146, 255);  // Creality 0x1C9F
    COLORREF colMeshSlopeSmall = RGB(255, 240, 0);   // Creality 0xFFE0
    COLORREF colMeshSlopeBig   = RGB(255, 52, 52);   // Creality 0xF800
    COLORREF colMeshSel        = RGB(255, 232, 0);   // Creality Select_Block_Color
    COLORREF colMeshBg         = RGB(22, 27, 36);
    COLORREF col2DBg           = RGB(255, 255, 255);
    COLORREF col2DFrontPrev    = RGB(168, 176, 188);
    COLORREF col2DTopPrev      = RGB(220, 224, 231);
    COLORREF col2DActive       = RGB(20, 96, 210);
    COLORREF col2DNozzle       = RGB(228, 38, 38);
    int      activeLayerWidth  = 2;                  // 1..3 px
    COLORREF colLastBtnBg      = RGB(62, 158, 98);
    COLORREF colNavActiveBg    = RGB(31, 111, 235);

    // 4. Bed & Leveling
    double bedSizeX        = 220.0;
    double bedSizeY        = 220.0;
    double bedSizeZ        = 250.0;
    double meshThrFlat     = 0.50;
    double meshThrRel      = 1.00;
    double meshThrBig      = 2.00;
    double meshEditMinZ    = -1.50;
    double meshEditMaxZ    = 1.50;
    double meshStepFine    = 0.01;
    double meshStepCoarse  = 0.05;
    double meshTravelZ     = 5.0;
    double meshLiftZ       = 10.0;
    double meshAbortLiftZ  = 15.0;
    bool   levelBoundsAuto = true;
    double levelMinX       = 3.0;
    double levelMaxX       = 195.75;
    double levelMinY       = 3.0;
    double levelMaxY       = 207.0;

    // 5. Sensors & Alerts
    long   hxContactThr       = 1500;
    long   hxOverloadThr      = 6000;
    long   hxSatThr           = 8388600;
    bool   hxGuardAutoZ       = true;
    bool   sndPrintDone       = true;
    bool   sndUploadLevelDone = true;
    bool   sndPauseStop       = true;
    bool   sndThermalDisc     = true;
    bool   flashTaskbar       = true;
    double thermalDropAlertC  = 15.0;
};

struct FirmwareConfig {
    bool loaded = false;

    // 6. CNC Kinematics (M92, M203, M201)
    double stepsX = 80.0,   stepsY = 80.0,   stepsZ = 400.0,  stepsE = 424.9;
    double maxFrX = 500.0,  maxFrY = 500.0,  maxFrZ = 20.0,   maxFrE = 30.0;
    double maxAccX = 3000.0, maxAccY = 3000.0, maxAccZ = 100.0, maxAccE = 3000.0;

    // 7. Acceleration & Planner (M204, M205)
    double accPrint = 1500.0, accRetract = 1500.0, accTravel = 1500.0;
    double juncDev = 0.04, minSegTimeUs = 20000.0, minFeed = 0.0, minTravel = 0.0, eJerk = 5.0;

    // 8. Dynamics: Input Shaping, Linear Advance & Volumetric (M593, M900, M200)
    double isFreqX = 42.0, isZetaX = 0.15;
    double isFreqY = 40.0, isZetaY = 0.15;
    double linAdvK = 0.0;
    bool   volEnabled = false;
    double filDiam = 1.75;

    // 9. TMC2208 UART Drivers (M906, M569, M913)
    int  curX = 550, curY = 550, curZ = 800, curE = 600;
    bool stealthX = true, stealthY = true, stealthZ = true, stealthE = true;
    int  hybX = 100, hybY = 100, hybZ = 3, hybE = 30;

    // 10. Thermal PID & LCD Preheat Presets (M301, M304, M145)
    double nozKp = 17.10, nozKi = 1.39,  nozKd = 52.79;
    double bedKp = 54.86, bedKi = 10.06, bedKd = 199.38;
    int    lcdPlaNoz = 200, lcdPlaBed = 60, lcdPlaFan = 0;
    int    lcdAbsNoz = 236, lcdAbsBed = 95, lcdAbsFan = 0;

    // 11. Geometry, Probe, Fade & Skew (M851, M206, M420, M852)
    double probeOffX = -24.25, probeOffY = -15.00, probeOffZ = 0.0;
    double homeOffX  = 0.0,    homeOffY  = 0.0,    homeOffZ  = 0.0;
    bool   meshActive = true;
    double fadeHeight = 10.0;
    double skewXY = 0.0, skewXZ = 0.0, skewYZ = 0.0;

    // 12. Safety, Filament & System (M211, M302, M412, M413, M603, M85, M113)
    bool   softEndstops   = true;
    bool   coldExtProtect = true;
    int    coldExtMinC    = 180;
    bool   filSensorEn    = true;
    bool   powerLossEn    = true;
    double filLoadLen     = 0.0;
    double filUnloadLen   = 100.0;
    int    stepperTimeout = 0;
    int    keepaliveSec   = 2;

    // Raw M503 & M48 last report text
    std::string rawM503;
    std::string lastM48Report;
};

static AppConfig      g_cfg;
static FirmwareConfig g_fwCfg;

// ============================================================================
// Bilingual Helper (Spanish default / English)
// ============================================================================
static inline const wchar_t* tr(const wchar_t* es, const wchar_t* en) {
    return g_cfg.useEnglish ? en : es;
}

// ============================================================================
// Scale / Unit Conversion Helpers (°C/°F and mm/cm/in)
// ============================================================================
static inline double dispTemp(double c) {
    return g_cfg.useFahrenheit ? (c * 9.0 / 5.0 + 32.0) : c;
}
static inline double dispTempDelta(double dc) {
    return g_cfg.useFahrenheit ? (dc * 9.0 / 5.0) : dc;
}
static inline double inputTempToC(double v) {
    return g_cfg.useFahrenheit ? ((v - 32.0) * 5.0 / 9.0) : v;
}
static inline const wchar_t* tempUnitStr() {
    return g_cfg.useFahrenheit ? L"°F" : L"°C";
}
static inline double dispLenMm(double mm) {
    return g_cfg.useInches ? (mm / 25.4) : mm;
}
static inline double dispLenCm(double cm) {
    return g_cfg.useInches ? (cm / 2.54) : cm;
}
static inline double inputLenToMm(double v) {
    return g_cfg.useInches ? (v * 25.4) : v;
}
static inline const wchar_t* lenUnitMm() {
    return g_cfg.useInches ? L"in" : L"mm";
}
static inline const wchar_t* lenUnitCm() {
    return g_cfg.useInches ? L"in" : L"cm";
}

// Convert COLORREF <-> 0x00RRGGBB (DIB pixel format)
static inline uint32_t colorRefToDib(COLORREF c) {
    return ((uint32_t)GetRValue(c) << 16) | ((uint32_t)GetGValue(c) << 8) | (uint32_t)GetBValue(c);
}

// Derive a subtle dark tinted interior from any bright accent color for Creality-style mesh tiles
static inline COLORREF darkenAccent(COLORREF c, double factor = 0.22) {
    int r = std::clamp((int)std::lround(GetRValue(c) * factor), 8, 95);
    int g = std::clamp((int)std::lround(GetGValue(c) * factor), 8, 95);
    int b = std::clamp((int)std::lround(GetBValue(c) * factor), 8, 95);
    return RGB(r, g, b);
}

// ============================================================================
// INI Persistence (%LOCALAPPDATA%\Ender3ControlCenter\config.ini)
// ============================================================================
static std::filesystem::path getAppConfigPath() {
    return getAppDataRoot() / L"config.ini";
}

static void saveAppConfig(const AppConfig& c) {
    std::filesystem::path p = getAppConfigPath();
    std::error_code ec;
    std::filesystem::create_directories(p.parent_path(), ec);
    std::ofstream out(p, std::ios::trunc);
    if (!out) return;

    auto wStr = [&](const char* k, const std::wstring& v) {
        std::string u = wideToUtf8(v);
        for (char& ch : u) if (ch == '\r' || ch == '\n') ch = ' ';
        out << k << "=" << u << "\n";
    };
    auto wInt = [&](const char* k, long long v) { out << k << "=" << v << "\n"; };
    auto wDbl = [&](const char* k, double v)    { out << k << "=" << std::fixed << std::setprecision(4) << v << "\n"; };
    auto wCol = [&](const char* k, COLORREF col){ out << k << "=" << (unsigned long)col << "\n"; };

    wInt("useEnglish",       c.useEnglish ? 1 : 0);
    wInt("useFahrenheit",    c.useFahrenheit ? 1 : 0);
    wInt("useInches",        c.useInches ? 1 : 0);
    wInt("pollIdleMs",       c.pollIdleMs);
    wInt("pollPrintMs",      c.pollPrintMs);
    wInt("pollSensorMs",     c.pollSensorMs);
    wInt("baudRate",         c.baudRate);
    wInt("autoConnect",      c.autoConnect ? 1 : 0);
    wInt("confirmStopPrint", c.confirmStopPrint ? 1 : 0);
    wInt("keepAwake",        c.keepAwake ? 1 : 0);
    wInt("streamLiveGcode",  c.streamLiveGcode ? 1 : 0);
    wInt("consoleTrimLimit", c.consoleTrimLimit);
    wInt("maxNozSafeC",      c.maxNozSafeC);
    wInt("maxBedSafeC",      c.maxBedSafeC);

    for (int i = 0; i < 4; ++i) {
        char k[32];
        snprintf(k, sizeof(k), "preset%d_name", i); wStr(k, c.presets[i].name);
        snprintf(k, sizeof(k), "preset%d_noz",  i); wInt(k, c.presets[i].nozC);
        snprintf(k, sizeof(k), "preset%d_bed",  i); wInt(k, c.presets[i].bedC);
        snprintf(k, sizeof(k), "preset%d_fan",  i); wInt(k, c.presets[i].fanPct);
    }
    wInt("jogFeedXY",      c.jogFeedXY);
    wInt("jogFeedZ",       c.jogFeedZ);
    wInt("extrudeFeed",    c.extrudeFeed);
    wDbl("extrudeShortMm", c.extrudeShortMm);
    wDbl("extrudeLongMm",  c.extrudeLongMm);
    wDbl("serviceX",       c.serviceX);
    wDbl("serviceY",       c.serviceY);
    wDbl("serviceZ",       c.serviceZ);
    wStr("zProf1Name",     c.zProf1Name);
    wStr("zProf2Name",     c.zProf2Name);

    wCol("colMeshFlat",       c.colMeshFlat);
    wCol("colMeshRelFlat",    c.colMeshRelFlat);
    wCol("colMeshSlopeSmall", c.colMeshSlopeSmall);
    wCol("colMeshSlopeBig",   c.colMeshSlopeBig);
    wCol("colMeshSel",        c.colMeshSel);
    wCol("colMeshBg",         c.colMeshBg);
    wCol("col2DBg",           c.col2DBg);
    wCol("col2DFrontPrev",    c.col2DFrontPrev);
    wCol("col2DTopPrev",      c.col2DTopPrev);
    wCol("col2DActive",       c.col2DActive);
    wCol("col2DNozzle",       c.col2DNozzle);
    wInt("activeLayerWidth",  c.activeLayerWidth);
    wCol("colLastBtnBg",      c.colLastBtnBg);
    wCol("colNavActiveBg",    c.colNavActiveBg);

    wDbl("bedSizeX",        c.bedSizeX);
    wDbl("bedSizeY",        c.bedSizeY);
    wDbl("bedSizeZ",        c.bedSizeZ);
    wDbl("meshThrFlat",     c.meshThrFlat);
    wDbl("meshThrRel",      c.meshThrRel);
    wDbl("meshThrBig",      c.meshThrBig);
    wDbl("meshEditMinZ",    c.meshEditMinZ);
    wDbl("meshEditMaxZ",    c.meshEditMaxZ);
    wDbl("meshStepFine",    c.meshStepFine);
    wDbl("meshStepCoarse",  c.meshStepCoarse);
    wDbl("meshTravelZ",     c.meshTravelZ);
    wDbl("meshLiftZ",       c.meshLiftZ);
    wDbl("meshAbortLiftZ",  c.meshAbortLiftZ);
    wInt("levelBoundsAuto", c.levelBoundsAuto ? 1 : 0);
    wDbl("levelMinX",       c.levelMinX);
    wDbl("levelMaxX",       c.levelMaxX);
    wDbl("levelMinY",       c.levelMinY);
    wDbl("levelMaxY",       c.levelMaxY);

    wInt("hxContactThr",       c.hxContactThr);
    wInt("hxOverloadThr",      c.hxOverloadThr);
    wInt("hxSatThr",           c.hxSatThr);
    wInt("hxGuardAutoZ",       c.hxGuardAutoZ ? 1 : 0);
    wInt("sndPrintDone",       c.sndPrintDone ? 1 : 0);
    wInt("sndUploadLevelDone", c.sndUploadLevelDone ? 1 : 0);
    wInt("sndPauseStop",       c.sndPauseStop ? 1 : 0);
    wInt("sndThermalDisc",     c.sndThermalDisc ? 1 : 0);
    wInt("flashTaskbar",       c.flashTaskbar ? 1 : 0);
    wDbl("thermalDropAlertC",  c.thermalDropAlertC);
}

static void loadAppConfig(AppConfig& c) {
    c = AppConfig(); // start with clean defaults
    std::ifstream in(getAppConfigPath());
    if (!in) return;

    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        size_t eq = line.find('=');
        if (eq == std::string::npos) continue;
        std::string k = trimAscii(line.substr(0, eq));
        std::string v = line.substr(eq + 1);
        auto asInt = [&]() -> long long { try { return std::stoll(v); } catch (...) { return 0; } };
        auto asDbl = [&]() -> double    { try { return std::stod(v);  } catch (...) { return 0.0; } };
        auto asCol = [&]() -> COLORREF  { try { return (COLORREF)std::stoul(v); } catch (...) { return 0; } };

        if      (k == "useEnglish")         c.useEnglish         = (asInt() != 0);
        else if (k == "useFahrenheit")      c.useFahrenheit      = (asInt() != 0);
        else if (k == "useInches")          c.useInches          = (asInt() != 0);
        else if (k == "pollIdleMs")         c.pollIdleMs         = std::clamp((int)asInt(), 250, 5000);
        else if (k == "pollPrintMs")        c.pollPrintMs        = std::clamp((int)asInt(), 250, 5000);
        else if (k == "pollSensorMs")       c.pollSensorMs       = std::clamp((int)asInt(), 200, 3000);
        else if (k == "baudRate")           c.baudRate           = std::clamp((int)asInt(), 9600, 1000000);
        else if (k == "autoConnect")        c.autoConnect        = (asInt() != 0);
        else if (k == "confirmStopPrint")   c.confirmStopPrint   = (asInt() != 0);
        else if (k == "keepAwake")          c.keepAwake          = (asInt() != 0);
        else if (k == "streamLiveGcode")    c.streamLiveGcode    = (asInt() != 0);
        else if (k == "consoleTrimLimit")   c.consoleTrimLimit   = std::clamp((int)asInt(), 8000, 180000);
        else if (k == "maxNozSafeC")        c.maxNozSafeC        = std::clamp((int)asInt(), 180, 315);
        else if (k == "maxBedSafeC")        c.maxBedSafeC        = std::clamp((int)asInt(), 50, 120);
        else if (k == "jogFeedXY")          c.jogFeedXY          = std::clamp((int)asInt(), 300, 12000);
        else if (k == "jogFeedZ")           c.jogFeedZ           = std::clamp((int)asInt(), 100, 1800);
        else if (k == "extrudeFeed")        c.extrudeFeed        = std::clamp((int)asInt(), 60, 1200);
        else if (k == "extrudeShortMm")     c.extrudeShortMm     = std::clamp(asDbl(), 1.0, 200.0);
        else if (k == "extrudeLongMm")      c.extrudeLongMm      = std::clamp(asDbl(), 1.0, 300.0);
        else if (k == "serviceX")           c.serviceX           = std::clamp(asDbl(), 0.0, 220.0);
        else if (k == "serviceY")           c.serviceY           = std::clamp(asDbl(), 0.0, 220.0);
        else if (k == "serviceZ")           c.serviceZ           = std::clamp(asDbl(), 10.0, 240.0);
        else if (k == "zProf1Name")         c.zProf1Name         = utf8ToWide(v);
        else if (k == "zProf2Name")         c.zProf2Name         = utf8ToWide(v);
        else if (k == "colMeshFlat")        c.colMeshFlat        = asCol();
        else if (k == "colMeshRelFlat")     c.colMeshRelFlat     = asCol();
        else if (k == "colMeshSlopeSmall")  c.colMeshSlopeSmall  = asCol();
        else if (k == "colMeshSlopeBig")    c.colMeshSlopeBig    = asCol();
        else if (k == "colMeshSel")         c.colMeshSel         = asCol();
        else if (k == "colMeshBg")          c.colMeshBg          = asCol();
        else if (k == "col2DBg")            c.col2DBg            = asCol();
        else if (k == "col2DFrontPrev")     c.col2DFrontPrev     = asCol();
        else if (k == "col2DTopPrev")       c.col2DTopPrev       = asCol();
        else if (k == "col2DActive")        c.col2DActive        = asCol();
        else if (k == "col2DNozzle")        c.col2DNozzle        = asCol();
        else if (k == "activeLayerWidth")   c.activeLayerWidth   = std::clamp((int)asInt(), 1, 4);
        else if (k == "colLastBtnBg")       c.colLastBtnBg       = asCol();
        else if (k == "colNavActiveBg")     c.colNavActiveBg     = asCol();
        else if (k == "bedSizeX")           c.bedSizeX           = std::clamp(asDbl(), 100.0, 500.0);
        else if (k == "bedSizeY")           c.bedSizeY           = std::clamp(asDbl(), 100.0, 500.0);
        else if (k == "bedSizeZ")           c.bedSizeZ           = std::clamp(asDbl(), 100.0, 500.0);
        else if (k == "meshThrFlat")        c.meshThrFlat        = std::clamp(asDbl(), 0.02, 5.0);
        else if (k == "meshThrRel")         c.meshThrRel         = std::clamp(asDbl(), 0.05, 5.0);
        else if (k == "meshThrBig")         c.meshThrBig         = std::clamp(asDbl(), 0.10, 10.0);
        else if (k == "meshEditMinZ")       c.meshEditMinZ       = std::clamp(asDbl(), -5.0, 0.0);
        else if (k == "meshEditMaxZ")       c.meshEditMaxZ       = std::clamp(asDbl(), 0.0, 5.0);
        else if (k == "meshStepFine")       c.meshStepFine       = std::clamp(asDbl(), 0.005, 0.5);
        else if (k == "meshStepCoarse")     c.meshStepCoarse     = std::clamp(asDbl(), 0.01, 1.0);
        else if (k == "meshTravelZ")        c.meshTravelZ        = std::clamp(asDbl(), 1.0, 50.0);
        else if (k == "meshLiftZ")          c.meshLiftZ          = std::clamp(asDbl(), 2.0, 100.0);
        else if (k == "meshAbortLiftZ")     c.meshAbortLiftZ     = std::clamp(asDbl(), 5.0, 100.0);
        else if (k == "levelBoundsAuto")    c.levelBoundsAuto    = (asInt() != 0);
        else if (k == "levelMinX")          c.levelMinX          = std::clamp(asDbl(), 0.0, 200.0);
        else if (k == "levelMaxX")          c.levelMaxX          = std::clamp(asDbl(), 20.0, 220.0);
        else if (k == "levelMinY")          c.levelMinY          = std::clamp(asDbl(), 0.0, 200.0);
        else if (k == "levelMaxY")          c.levelMaxY          = std::clamp(asDbl(), 20.0, 220.0);
        else if (k == "hxContactThr")       c.hxContactThr       = std::clamp((long)asInt(), 100L, 100000L);
        else if (k == "hxOverloadThr")      c.hxOverloadThr      = std::clamp((long)asInt(), 500L, 500000L);
        else if (k == "hxSatThr")           c.hxSatThr           = std::clamp((long)asInt(), 100000L, 8388607L);
        else if (k == "hxGuardAutoZ")       c.hxGuardAutoZ       = (asInt() != 0);
        else if (k == "sndPrintDone")       c.sndPrintDone       = (asInt() != 0);
        else if (k == "sndUploadLevelDone") c.sndUploadLevelDone = (asInt() != 0);
        else if (k == "sndPauseStop")       c.sndPauseStop       = (asInt() != 0);
        else if (k == "sndThermalDisc")     c.sndThermalDisc     = (asInt() != 0);
        else if (k == "flashTaskbar")       c.flashTaskbar       = (asInt() != 0);
        else if (k == "thermalDropAlertC")  c.thermalDropAlertC  = std::clamp(asDbl(), 5.0, 60.0);
        else {
            for (int i = 0; i < 4; ++i) {
                std::string pfx = "preset" + std::to_string(i) + "_";
                if (k == pfx + "name") c.presets[i].name   = utf8ToWide(v);
                else if (k == pfx + "noz") c.presets[i].nozC   = std::clamp((int)asInt(), 0, 315);
                else if (k == pfx + "bed") c.presets[i].bedC   = std::clamp((int)asInt(), 0, 120);
                else if (k == pfx + "fan") c.presets[i].fanPct = std::clamp((int)asInt(), 0, 100);
            }
        }
    }
}

// ============================================================================
// Comprehensive Marlin M503 / M211 / M302 / M48 Response Parser
// ============================================================================
static bool extractParamDbl(const std::string& s, char code, double& out) {
    for (size_t i = 0; i + 1 < s.size(); ++i) {
        if ((char)toupper((unsigned char)s[i]) == code &&
            (i == 0 || s[i - 1] == ' ' || s[i - 1] == '\t' || s[i - 1] == ':')) {
            char nxt = s[i + 1];
            if ((nxt >= '0' && nxt <= '9') || nxt == '-' || nxt == '+' || nxt == '.') {
                char* ep = nullptr;
                double v = strtod(s.c_str() + i + 1, &ep);
                if (ep != s.c_str() + i + 1) { out = v; return true; }
            }
        }
    }
    return false;
}

static bool parseFirmwareConfigLines(const std::string& cmd, const std::vector<std::string>& lines, FirmwareConfig& fw) {
    bool isM503 = (cmd.rfind("M503", 0) == 0);
    bool isM48  = (cmd.rfind("M48",  0) == 0);
    bool changed = false;

    if (isM503 && !lines.empty()) {
        // Reset stealth flags because Marlin M503 only emits M569 S1 for axes that HAVE StealthChop enabled
        fw.stealthX = fw.stealthY = fw.stealthZ = fw.stealthE = false;
        fw.rawM503.clear();
        for (const auto& l : lines) fw.rawM503 += l + "\r\n";
        fw.loaded = true;
        changed = true;
    }
    if (isM48 && !lines.empty()) {
        fw.lastM48Report.clear();
        for (const auto& l : lines) {
            if (l.find("Mean:") != std::string::npos || l.find("Standard Deviation:") != std::string::npos ||
                l.find("Range:") != std::string::npos || l.find("Finished") != std::string::npos) {
                fw.lastM48Report += l + "  ";
            }
        }
        changed = true;
    }

    for (const auto& raw : lines) {
        std::string s = raw;
        if (s.rfind("echo:", 0) == 0) s = s.substr(5);
        s = trimAscii(s);
        std::string low = toLowerAscii(s);

        // M211 Soft Endstops report
        if (low.find("soft endstops:") != std::string::npos) {
            fw.softEndstops = (low.find("on") != std::string::npos);
            changed = true;
            continue;
        }
        // M302 Cold Extrusion report
        if (low.find("cold extrudes are") != std::string::npos) {
            fw.coldExtProtect = (low.find("disabled") != std::string::npos);
            std::regex re("min temp\\s+(\\d+)");
            std::smatch m;
            if (std::regex_search(low, m, re)) fw.coldExtMinC = std::stoi(m[1].str());
            changed = true;
            continue;
        }

        // Token-based M-code parsing (matches Marlin M503 and individual command echoes)
        auto startsM = [&](const char* mcode) -> bool {
            size_t n = strlen(mcode);
            return s.size() >= n && s.compare(0, n, mcode) == 0 &&
                   (s.size() == n || s[n] == ' ' || s[n] == '\t');
        };

        double v = 0;
        if (startsM("M92")) {
            if (extractParamDbl(s, 'X', v)) fw.stepsX = v;
            if (extractParamDbl(s, 'Y', v)) fw.stepsY = v;
            if (extractParamDbl(s, 'Z', v)) fw.stepsZ = v;
            if (extractParamDbl(s, 'E', v)) fw.stepsE = v;
            changed = true;
        } else if (startsM("M203")) {
            if (extractParamDbl(s, 'X', v)) fw.maxFrX = v;
            if (extractParamDbl(s, 'Y', v)) fw.maxFrY = v;
            if (extractParamDbl(s, 'Z', v)) fw.maxFrZ = v;
            if (extractParamDbl(s, 'E', v)) fw.maxFrE = v;
            changed = true;
        } else if (startsM("M201")) {
            if (extractParamDbl(s, 'X', v)) fw.maxAccX = v;
            if (extractParamDbl(s, 'Y', v)) fw.maxAccY = v;
            if (extractParamDbl(s, 'Z', v)) fw.maxAccZ = v;
            if (extractParamDbl(s, 'E', v)) fw.maxAccE = v;
            changed = true;
        } else if (startsM("M204")) {
            if (extractParamDbl(s, 'P', v)) fw.accPrint   = v;
            if (extractParamDbl(s, 'R', v)) fw.accRetract = v;
            if (extractParamDbl(s, 'T', v)) fw.accTravel  = v;
            changed = true;
        } else if (startsM("M205")) {
            if (extractParamDbl(s, 'B', v)) fw.minSegTimeUs = v;
            if (extractParamDbl(s, 'S', v)) fw.minFeed      = v;
            if (extractParamDbl(s, 'T', v)) fw.minTravel    = v;
            if (extractParamDbl(s, 'J', v)) fw.juncDev      = v;
            if (extractParamDbl(s, 'E', v)) fw.eJerk        = v;
            changed = true;
        } else if (startsM("M206")) {
            if (extractParamDbl(s, 'X', v)) fw.homeOffX = v;
            if (extractParamDbl(s, 'Y', v)) fw.homeOffY = v;
            if (extractParamDbl(s, 'Z', v)) fw.homeOffZ = v;
            changed = true;
        } else if (startsM("M200")) {
            if (extractParamDbl(s, 'S', v)) fw.volEnabled = (v >= 0.5);
            if (extractParamDbl(s, 'D', v) && v > 0.5) fw.filDiam = v;
            changed = true;
        } else if (startsM("M420")) {
            if (extractParamDbl(s, 'S', v)) fw.meshActive = (v >= 0.5);
            if (extractParamDbl(s, 'Z', v)) fw.fadeHeight = v;
            changed = true;
        } else if (startsM("M145")) {
            double idx = -1;
            if (extractParamDbl(s, 'S', idx)) {
                int ii = (int)std::lround(idx);
                if (ii == 0) {
                    if (extractParamDbl(s, 'H', v)) fw.lcdPlaNoz = (int)std::lround(v);
                    if (extractParamDbl(s, 'B', v)) fw.lcdPlaBed = (int)std::lround(v);
                    if (extractParamDbl(s, 'F', v)) fw.lcdPlaFan = (int)std::lround(v);
                } else if (ii == 1) {
                    if (extractParamDbl(s, 'H', v)) fw.lcdAbsNoz = (int)std::lround(v);
                    if (extractParamDbl(s, 'B', v)) fw.lcdAbsBed = (int)std::lround(v);
                    if (extractParamDbl(s, 'F', v)) fw.lcdAbsFan = (int)std::lround(v);
                }
                changed = true;
            }
        } else if (startsM("M301")) {
            if (extractParamDbl(s, 'P', v)) fw.nozKp = v;
            if (extractParamDbl(s, 'I', v)) fw.nozKi = v;
            if (extractParamDbl(s, 'D', v)) fw.nozKd = v;
            changed = true;
        } else if (startsM("M304")) {
            if (extractParamDbl(s, 'P', v)) fw.bedKp = v;
            if (extractParamDbl(s, 'I', v)) fw.bedKi = v;
            if (extractParamDbl(s, 'D', v)) fw.bedKd = v;
            changed = true;
        } else if (startsM("M412")) {
            if (extractParamDbl(s, 'S', v)) fw.filSensorEn = (v >= 0.5);
            changed = true;
        } else if (startsM("M413")) {
            if (extractParamDbl(s, 'S', v)) fw.powerLossEn = (v >= 0.5);
            changed = true;
        } else if (startsM("M851")) {
            if (extractParamDbl(s, 'X', v)) fw.probeOffX = v;
            if (extractParamDbl(s, 'Y', v)) fw.probeOffY = v;
            if (extractParamDbl(s, 'Z', v)) fw.probeOffZ = v;
            changed = true;
        } else if (startsM("M852")) {
            if (extractParamDbl(s, 'I', v)) fw.skewXY = v;
            if (extractParamDbl(s, 'S', v)) fw.skewXY = v;
            if (extractParamDbl(s, 'J', v)) fw.skewXZ = v;
            if (extractParamDbl(s, 'K', v)) fw.skewYZ = v;
            changed = true;
        } else if (startsM("M906")) {
            if (extractParamDbl(s, 'X', v)) fw.curX = (int)std::lround(v);
            if (extractParamDbl(s, 'Y', v)) fw.curY = (int)std::lround(v);
            if (extractParamDbl(s, 'Z', v)) fw.curZ = (int)std::lround(v);
            if (extractParamDbl(s, 'E', v)) fw.curE = (int)std::lround(v);
            changed = true;
        } else if (startsM("M913")) {
            if (extractParamDbl(s, 'X', v)) fw.hybX = (int)std::lround(v);
            if (extractParamDbl(s, 'Y', v)) fw.hybY = (int)std::lround(v);
            if (extractParamDbl(s, 'Z', v)) fw.hybZ = (int)std::lround(v);
            if (extractParamDbl(s, 'E', v)) fw.hybE = (int)std::lround(v);
            changed = true;
        } else if (startsM("M569")) {
            bool en = true;
            if (extractParamDbl(s, 'S', v)) en = (v >= 0.5);
            // Axes appear as standalone tokens " X", " Y", " Z", " E"
            std::istringstream iss(s);
            std::string tok;
            while (iss >> tok) {
                if (tok == "X") fw.stealthX = en;
                else if (tok == "Y") fw.stealthY = en;
                else if (tok == "Z") fw.stealthZ = en;
                else if (tok == "E") fw.stealthE = en;
            }
            changed = true;
        } else if (startsM("M593")) {
            bool hasX = (s.find(" X") != std::string::npos);
            bool hasY = (s.find(" Y") != std::string::npos);
            double fVal = -1, dVal = -1;
            bool hasF = extractParamDbl(s, 'F', fVal);
            bool hasD = extractParamDbl(s, 'D', dVal);
            if (hasX || (!hasX && !hasY)) {
                if (hasF) fw.isFreqX = fVal;
                if (hasD) fw.isZetaX = dVal;
            }
            if (hasY || (!hasX && !hasY)) {
                if (hasF) fw.isFreqY = fVal;
                if (hasD) fw.isZetaY = dVal;
            }
            changed = true;
        } else if (startsM("M900")) {
            if (extractParamDbl(s, 'K', v)) fw.linAdvK = v;
            changed = true;
        } else if (startsM("M603")) {
            if (extractParamDbl(s, 'L', v)) fw.filLoadLen   = v;
            if (extractParamDbl(s, 'U', v)) fw.filUnloadLen = v;
            changed = true;
        }
    }
    return changed;
}
