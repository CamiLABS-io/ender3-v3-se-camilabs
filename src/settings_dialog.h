#pragma once
// ============================================================================
// Industrial CNC Multi-Tab Settings Popup Window (settings_dialog.h)
// 13 Organized Tabs: 5 Program & UI Tabs + 7 Marlin CNC Tabs + About/License
// ============================================================================

static const wchar_t* SETTINGS_WND_CLASS = L"Ender3CNCSettingsPopupClass";
static constexpr int kSetTabCount = 13;

enum SettingsCtrlId {
    SID_TAB_BASE = 4000, // 4000..4012

    // Bottom bar
    SID_BTN_PC_RESET = 4050,
    SID_BTN_PC_APPLY,
    SID_BTN_PC_SAVE_CLOSE,
    SID_BTN_FW_READ,
    SID_BTN_FW_APPLY_TAB,
    SID_BTN_FW_SAVE_EEPROM,
    SID_BTN_CLOSE,

    // Tab 0: General, Idioma y Escalas
    SID_RAD_LANG_ES = 4098, SID_RAD_LANG_EN,
    SID_RAD_TEMP_C = 4100, SID_RAD_TEMP_F,
    SID_RAD_LEN_MM, SID_RAD_LEN_IN,
    SID_ED_POLL_IDLE, SID_ED_POLL_PRINT, SID_ED_POLL_SENS,
    SID_CB_BAUD,
    SID_CHK_AUTOCONN, SID_CHK_CONF_STOP, SID_CHK_KEEPAWAKE, SID_CHK_STREAM_GC,
    SID_ED_CONSOLE_LIM, SID_ED_MAX_NOZ, SID_ED_MAX_BED,

    // Tab 1: Preparar y Temps
    SID_ED_P0_NAME = 4150, SID_ED_P0_NOZ, SID_ED_P0_BED, SID_ED_P0_FAN,
    SID_ED_P1_NAME, SID_ED_P1_NOZ, SID_ED_P1_BED, SID_ED_P1_FAN,
    SID_ED_P2_NAME, SID_ED_P2_NOZ, SID_ED_P2_BED, SID_ED_P2_FAN,
    SID_ED_P3_NAME, SID_ED_P3_NOZ, SID_ED_P3_BED, SID_ED_P3_FAN,
    SID_ED_JOG_XY, SID_ED_JOG_Z, SID_ED_EXT_FEED,
    SID_ED_EXT_SHORT, SID_ED_EXT_LONG,
    SID_ED_SRV_X, SID_ED_SRV_Y, SID_ED_SRV_Z,
    SID_ED_ZPROF1_NAME, SID_ED_ZPROF2_NAME,

    // Tab 2: Colores y Apariencia (13 color swatches + width + restore)
    SID_COL_BASE = 4200, // 4200..4212
    SID_CB_2D_WIDTH = 4220,
    SID_BTN_COL_CREALITY,

    // Tab 3: Nivelacion y Cama
    SID_ED_BED_X = 4250, SID_ED_BED_Y, SID_ED_BED_Z,
    SID_ED_THR_FLAT, SID_ED_THR_REL, SID_ED_THR_BIG,
    SID_ED_MESH_MINZ, SID_ED_MESH_MAXZ,
    SID_ED_STEP_FINE, SID_ED_STEP_COARSE,
    SID_ED_MESH_TRVZ, SID_ED_MESH_LIFTZ, SID_ED_MESH_ABORTZ,
    SID_CHK_LVL_AUTO, SID_ED_LVL_MINX, SID_ED_LVL_MAXX, SID_ED_LVL_MINY, SID_ED_LVL_MAXY,

    // Tab 4: Sensores y Alertas
    SID_BTN_DIAG_RUN = 4300,
    SID_LBL_DIAG_BOX,
    SID_ED_HX_CONTACT, SID_ED_HX_OVER, SID_ED_HX_SAT, SID_CHK_HX_GUARD,
    SID_CHK_SND_PRINT, SID_CHK_SND_UPL, SID_CHK_SND_STOP, SID_CHK_SND_ERR, SID_CHK_FLASH_TB,
    SID_ED_THERM_DROP,
    SID_BTN_TEST_SND1, SID_BTN_TEST_SND2, SID_BTN_TEST_SND3, SID_BTN_TEST_SND4,

    // Tab 5: Cinematica CNC (M92, M203, M201)
    SID_FW_SX = 4400, SID_FW_SY, SID_FW_SZ, SID_FW_SE,
    SID_FW_FX, SID_FW_FY, SID_FW_FZ, SID_FW_FE,
    SID_FW_AX, SID_FW_AY, SID_FW_AZ, SID_FW_AE,

    // Tab 6: Planificador (M204, M205)
    SID_FW_AP = 4440, SID_FW_AR, SID_FW_AT,
    SID_FW_JD, SID_FW_MINSEG, SID_FW_MINFR, SID_FW_MINTRV, SID_FW_EJERK,

    // Tab 7: Shaping y Linear Advance (M593, M900, M200)
    SID_FW_ISFX = 4480, SID_FW_ISDX, SID_FW_ISFY, SID_FW_ISDY,
    SID_FW_LAK, SID_CHK_FW_VOL, SID_FW_FILDIAM,

    // Tab 8: Drivers TMC2208 (M906, M569, M913)
    SID_FW_CX = 4520, SID_FW_CY, SID_FW_CZ, SID_FW_CE,
    SID_CHK_STX, SID_CHK_STY, SID_CHK_STZ, SID_CHK_STE,
    SID_FW_HX, SID_FW_HY, SID_FW_HZ, SID_FW_HE,

    // Tab 9: Termica y PID (M301, M304, M145, M303)
    SID_FW_NKP = 4560, SID_FW_NKI, SID_FW_NKD, SID_FW_AT_NTEMP, SID_FW_AT_NCYC, SID_BTN_AT_NOZ,
    SID_FW_BKP, SID_FW_BKI, SID_FW_BKD, SID_FW_AT_BTEMP, SID_FW_AT_BCYC, SID_BTN_AT_BED,
    SID_FW_L0_N, SID_FW_L0_B, SID_FW_L0_F,
    SID_FW_L1_N, SID_FW_L1_B, SID_FW_L1_F,

    // Tab 10: Sonda, Geometria y Skew (M851, M206, M420, M852, M48)
    SID_FW_PX = 4600, SID_FW_PY, SID_FW_PZ,
    SID_FW_HOX, SID_FW_HOY, SID_FW_HOZ,
    SID_CHK_FW_MESH, SID_FW_FADE,
    SID_FW_SKXY, SID_FW_SKXZ, SID_FW_SKYZ,
    SID_FW_M48_P, SID_FW_M48_X, SID_FW_M48_Y, SID_BTN_RUN_M48, SID_LBL_M48_RES,

    // Tab 11: Seguridad, Filamento y EEPROM (M211, M302, M412, M413, M603, M85, M113, M500/501/502)
    SID_CHK_FW_SOFTEND = 4650,
    SID_CHK_FW_COLD, SID_FW_COLDMIN,
    SID_CHK_FW_FILSEN, SID_CHK_FW_PLR,
    SID_FW_LOADLEN, SID_FW_UNLOADLEN,
    SID_FW_STPTMO, SID_FW_KEEPALIVE,
    SID_BTN_EE_SAVE, SID_BTN_EE_LOAD, SID_BTN_EE_RESET, SID_BTN_EE_COPY,
    SID_LBL_FW_STATUS,

    // Tab 12: Acerca de, Comunidad GitHub y Licencia Freeware
    SID_BTN_ABOUT_COPY = 4700
};

struct SettingsDialogState {
    HWND hwnd = nullptr;
    int activeTab = 0;
    HWND hTabBtns[kSetTabCount] = {};
    std::vector<HWND> tabCtrls[kSetTabCount];
    COLORREF editColors[13] = {};
    COLORREF customPalette[16] = {};
    HWND hLblFwBanner = nullptr;
    HWND hLblDiag = nullptr;
    HWND hLblM48 = nullptr;
};

static SettingsDialogState g_set;

// ============================================================================
// Crisp Vector Gear Icon Button (drawn directly above "Detener")
// ============================================================================
static void drawGearButton(const DRAWITEMSTRUCT* dis) {
    HDC hdc = dis->hDC;
    RECT rc = dis->rcItem;
    bool pressed = (dis->itemState & ODS_SELECTED) != 0;
    bool focused = (dis->itemState & ODS_FOCUS) != 0;

    COLORREF bg = pressed ? RGB(214, 224, 238) : RGB(242, 245, 250);
    COLORREF bd = pressed ? RGB(31, 111, 235)  : RGB(150, 162, 180);
    HBRUSH br = CreateSolidBrush(bg);
    HPEN pen = CreatePen(PS_SOLID, 1, bd);
    HGDIOBJ ob = SelectObject(hdc, br);
    HGDIOBJ op = SelectObject(hdc, pen);
    RoundRect(hdc, rc.left, rc.top, rc.right, rc.bottom, 5, 5);
    SelectObject(hdc, ob);
    SelectObject(hdc, op);
    DeleteObject(br);
    DeleteObject(pen);

    // Draw crisp 8-tooth industrial gear vector icon on the left side
    double cx = rc.left + 17.0 + (pressed ? 1.0 : 0.0);
    double cy = (rc.top + rc.bottom) * 0.5 + (pressed ? 1.0 : 0.0);
    double rOut = 8.4, rIn = 5.6;
    POINT poly[32];
    int pi = 0;
    constexpr double kPi = 3.14159265358979323846;
    for (int t = 0; t < 8; ++t) {
        double a0 = (t * 2.0 * kPi) / 8.0;
        double step = (2.0 * kPi) / 32.0;
        double angs[4] = { a0 - step * 0.7, a0 + step * 0.7, a0 + step * 1.3, a0 + step * 2.7 };
        double rads[4] = { rOut, rOut, rIn, rIn };
        for (int k = 0; k < 4; ++k) {
            poly[pi].x = (LONG)std::lround(cx + rads[k] * std::cos(angs[k]));
            poly[pi].y = (LONG)std::lround(cy + rads[k] * std::sin(angs[k]));
            pi++;
        }
    }
    HBRUSH gearBr = CreateSolidBrush(RGB(44, 58, 80));
    HPEN gearPen = CreatePen(PS_SOLID, 1, RGB(28, 38, 54));
    ob = SelectObject(hdc, gearBr);
    op = SelectObject(hdc, gearPen);
    Polygon(hdc, poly, 32);
    SelectObject(hdc, ob);
    SelectObject(hdc, op);
    DeleteObject(gearBr);
    DeleteObject(gearPen);

    // Inner hub hole
    HBRUSH holeBr = CreateSolidBrush(bg);
    HPEN holePen = CreatePen(PS_SOLID, 1, RGB(44, 58, 80));
    ob = SelectObject(hdc, holeBr);
    op = SelectObject(hdc, holePen);
    Ellipse(hdc, (int)std::lround(cx - 2.8), (int)std::lround(cy - 2.8),
                 (int)std::lround(cx + 3.2), (int)std::lround(cy + 3.2));
    SelectObject(hdc, ob);
    SelectObject(hdc, op);
    DeleteObject(holeBr);
    DeleteObject(holePen);

    // Label "Ajustes" / "Settings"
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, RGB(28, 36, 48));
    HGDIOBJ of = SelectObject(hdc, g_app.hFontBold);
    RECT trc = { rc.left + 30 + (pressed ? 1 : 0), rc.top + (pressed ? 1 : 0), rc.right - 4, rc.bottom };
    DrawTextW(hdc, tr(L"Ajustes", L"Settings"), -1, &trc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    SelectObject(hdc, of);

    if (focused) {
        RECT fr = { rc.left + 3, rc.top + 3, rc.right - 3, rc.bottom - 3 };
        DrawFocusRect(hdc, &fr);
    }
}

// ============================================================================
// Helper accessors for Settings Dialog controls
// ============================================================================
static std::wstring setGetStr(int id) {
    HWND h = GetDlgItem(g_set.hwnd, id);
    if (!h) return L"";
    int len = GetWindowTextLengthW(h);
    std::wstring s((size_t)len + 1, L'\0');
    GetWindowTextW(h, &s[0], len + 1);
    s.resize((size_t)len);
    return s;
}
static double setGetDbl(int id, double fallback = 0.0) {
    std::wstring s = setGetStr(id);
    if (s.empty()) return fallback;
    wchar_t* ep = nullptr;
    double v = wcstod(s.c_str(), &ep);
    return (ep != s.c_str()) ? v : fallback;
}
static int setGetInt(int id, int fallback = 0) {
    return (int)std::lround(setGetDbl(id, (double)fallback));
}
static bool setGetChk(int id) {
    HWND h = GetDlgItem(g_set.hwnd, id);
    return h && (SendMessageW(h, BM_GETCHECK, 0, 0) == BST_CHECKED);
}
static void setPutStr(int id, const std::wstring& s) {
    if (HWND h = GetDlgItem(g_set.hwnd, id)) SetWindowTextW(h, s.c_str());
}
static void setPutDbl(int id, double v, int prec = 2) {
    wchar_t b[64];
    swprintf_s(b, L"%.*f", prec, v);
    setPutStr(id, b);
}
static void setPutInt(int id, long long v) {
    wchar_t b[64];
    swprintf_s(b, L"%lld", v);
    setPutStr(id, b);
}
static void setPutChk(int id, bool v) {
    if (HWND h = GetDlgItem(g_set.hwnd, id)) SendMessageW(h, BM_SETCHECK, v ? BST_CHECKED : BST_UNCHECKED, 0);
}

static void populateSettingsPcFieldsFromCfg(const AppConfig& c) {
    if (!g_set.hwnd) return;
    // Tab 0
    setPutChk(SID_RAD_LANG_ES, !c.useEnglish);
    setPutChk(SID_RAD_LANG_EN,  c.useEnglish);
    setPutChk(SID_RAD_TEMP_C, !c.useFahrenheit);
    setPutChk(SID_RAD_TEMP_F,  c.useFahrenheit);
    setPutChk(SID_RAD_LEN_MM, !c.useInches);
    setPutChk(SID_RAD_LEN_IN,  c.useInches);
    setPutInt(SID_ED_POLL_IDLE,  c.pollIdleMs);
    setPutInt(SID_ED_POLL_PRINT, c.pollPrintMs);
    setPutInt(SID_ED_POLL_SENS,  c.pollSensorMs);
    if (HWND hCb = GetDlgItem(g_set.hwnd, SID_CB_BAUD)) {
        int idx = 1;
        if (c.baudRate == 57600) idx = 0;
        else if (c.baudRate == 115200) idx = 1;
        else if (c.baudRate == 250000) idx = 2;
        SendMessageW(hCb, CB_SETCURSEL, idx, 0);
    }
    setPutChk(SID_CHK_AUTOCONN,  c.autoConnect);
    setPutChk(SID_CHK_CONF_STOP, c.confirmStopPrint);
    setPutChk(SID_CHK_KEEPAWAKE, c.keepAwake);
    setPutChk(SID_CHK_STREAM_GC, c.streamLiveGcode);
    setPutInt(SID_ED_CONSOLE_LIM, c.consoleTrimLimit);
    setPutInt(SID_ED_MAX_NOZ,     c.maxNozSafeC);
    setPutInt(SID_ED_MAX_BED,     c.maxBedSafeC);

    // Tab 1
    int pBase[4] = { SID_ED_P0_NAME, SID_ED_P1_NAME, SID_ED_P2_NAME, SID_ED_P3_NAME };
    for (int i = 0; i < 4; ++i) {
        setPutStr(pBase[i] + 0, c.presets[i].name);
        setPutInt(pBase[i] + 1, c.presets[i].nozC);
        setPutInt(pBase[i] + 2, c.presets[i].bedC);
        setPutInt(pBase[i] + 3, c.presets[i].fanPct);
    }
    setPutInt(SID_ED_JOG_XY,    c.jogFeedXY);
    setPutInt(SID_ED_JOG_Z,     c.jogFeedZ);
    setPutInt(SID_ED_EXT_FEED,  c.extrudeFeed);
    setPutDbl(SID_ED_EXT_SHORT, c.extrudeShortMm, 1);
    setPutDbl(SID_ED_EXT_LONG,  c.extrudeLongMm, 1);
    setPutDbl(SID_ED_SRV_X,     c.serviceX, 1);
    setPutDbl(SID_ED_SRV_Y,     c.serviceY, 1);
    setPutDbl(SID_ED_SRV_Z,     c.serviceZ, 1);
    setPutStr(SID_ED_ZPROF1_NAME, c.zProf1Name);
    setPutStr(SID_ED_ZPROF2_NAME, c.zProf2Name);

    // Tab 2: Colors
    g_set.editColors[0]  = c.colMeshFlat;
    g_set.editColors[1]  = c.colMeshRelFlat;
    g_set.editColors[2]  = c.colMeshSlopeSmall;
    g_set.editColors[3]  = c.colMeshSlopeBig;
    g_set.editColors[4]  = c.colMeshSel;
    g_set.editColors[5]  = c.colMeshBg;
    g_set.editColors[6]  = c.col2DBg;
    g_set.editColors[7]  = c.col2DFrontPrev;
    g_set.editColors[8]  = c.col2DTopPrev;
    g_set.editColors[9]  = c.col2DActive;
    g_set.editColors[10] = c.col2DNozzle;
    g_set.editColors[11] = c.colLastBtnBg;
    g_set.editColors[12] = c.colNavActiveBg;
    for (int i = 0; i < 13; ++i) {
        if (HWND h = GetDlgItem(g_set.hwnd, SID_COL_BASE + i)) InvalidateRect(h, nullptr, TRUE);
    }
    if (HWND hW = GetDlgItem(g_set.hwnd, SID_CB_2D_WIDTH)) {
        SendMessageW(hW, CB_SETCURSEL, std::clamp(c.activeLayerWidth - 1, 0, 2), 0);
    }

    // Tab 3: Bed & Leveling
    setPutDbl(SID_ED_BED_X,       c.bedSizeX, 1);
    setPutDbl(SID_ED_BED_Y,       c.bedSizeY, 1);
    setPutDbl(SID_ED_BED_Z,       c.bedSizeZ, 1);
    setPutDbl(SID_ED_THR_FLAT,    c.meshThrFlat, 2);
    setPutDbl(SID_ED_THR_REL,     c.meshThrRel, 2);
    setPutDbl(SID_ED_THR_BIG,     c.meshThrBig, 2);
    setPutDbl(SID_ED_MESH_MINZ,   c.meshEditMinZ, 2);
    setPutDbl(SID_ED_MESH_MAXZ,   c.meshEditMaxZ, 2);
    setPutDbl(SID_ED_STEP_FINE,   c.meshStepFine, 3);
    setPutDbl(SID_ED_STEP_COARSE, c.meshStepCoarse, 3);
    setPutDbl(SID_ED_MESH_TRVZ,   c.meshTravelZ, 1);
    setPutDbl(SID_ED_MESH_LIFTZ,  c.meshLiftZ, 1);
    setPutDbl(SID_ED_MESH_ABORTZ, c.meshAbortLiftZ, 1);
    setPutChk(SID_CHK_LVL_AUTO,   c.levelBoundsAuto);
    setPutDbl(SID_ED_LVL_MINX,    c.levelMinX, 2);
    setPutDbl(SID_ED_LVL_MAXX,    c.levelMaxX, 2);
    setPutDbl(SID_ED_LVL_MINY,    c.levelMinY, 2);
    setPutDbl(SID_ED_LVL_MAXY,    c.levelMaxY, 2);

    // Tab 4: Sensors & Alerts
    setPutInt(SID_ED_HX_CONTACT, c.hxContactThr);
    setPutInt(SID_ED_HX_OVER,    c.hxOverloadThr);
    setPutInt(SID_ED_HX_SAT,     c.hxSatThr);
    setPutChk(SID_CHK_HX_GUARD,  c.hxGuardAutoZ);
    setPutChk(SID_CHK_SND_PRINT, c.sndPrintDone);
    setPutChk(SID_CHK_SND_UPL,   c.sndUploadLevelDone);
    setPutChk(SID_CHK_SND_STOP,  c.sndPauseStop);
    setPutChk(SID_CHK_SND_ERR,   c.sndThermalDisc);
    setPutChk(SID_CHK_FLASH_TB,  c.flashTaskbar);
    setPutDbl(SID_ED_THERM_DROP, c.thermalDropAlertC, 1);
}

static void readSettingsPcFieldsIntoCfg(AppConfig& c) {
    if (!g_set.hwnd) return;
    // Tab 0
    c.useEnglish       = setGetChk(SID_RAD_LANG_EN);
    c.useFahrenheit    = setGetChk(SID_RAD_TEMP_F);
    c.useInches        = setGetChk(SID_RAD_LEN_IN);
    c.pollIdleMs       = std::clamp(setGetInt(SID_ED_POLL_IDLE, 1000), 250, 5000);
    c.pollPrintMs      = std::clamp(setGetInt(SID_ED_POLL_PRINT, 1000), 250, 5000);
    c.pollSensorMs     = std::clamp(setGetInt(SID_ED_POLL_SENS, 600), 200, 3000);
    if (HWND hCb = GetDlgItem(g_set.hwnd, SID_CB_BAUD)) {
        int sel = (int)SendMessageW(hCb, CB_GETCURSEL, 0, 0);
        c.baudRate = (sel == 0) ? 57600 : ((sel == 2) ? 250000 : 115200);
    }
    c.autoConnect      = setGetChk(SID_CHK_AUTOCONN);
    c.confirmStopPrint = setGetChk(SID_CHK_CONF_STOP);
    c.keepAwake        = setGetChk(SID_CHK_KEEPAWAKE);
    c.streamLiveGcode  = setGetChk(SID_CHK_STREAM_GC);
    c.consoleTrimLimit = std::clamp(setGetInt(SID_ED_CONSOLE_LIM, 22000), 8000, 180000);
    c.maxNozSafeC      = std::clamp(setGetInt(SID_ED_MAX_NOZ, 300), 180, 315);
    c.maxBedSafeC      = std::clamp(setGetInt(SID_ED_MAX_BED, 110), 50, 120);

    // Tab 1
    int pBase[4] = { SID_ED_P0_NAME, SID_ED_P1_NAME, SID_ED_P2_NAME, SID_ED_P3_NAME };
    for (int i = 0; i < 4; ++i) {
        std::wstring nm = setGetStr(pBase[i] + 0);
        if (!nm.empty()) c.presets[i].name = nm;
        c.presets[i].nozC   = std::clamp(setGetInt(pBase[i] + 1, c.presets[i].nozC), 0, c.maxNozSafeC);
        c.presets[i].bedC   = std::clamp(setGetInt(pBase[i] + 2, c.presets[i].bedC), 0, c.maxBedSafeC);
        c.presets[i].fanPct = std::clamp(setGetInt(pBase[i] + 3, c.presets[i].fanPct), 0, 100);
    }
    c.jogFeedXY      = std::clamp(setGetInt(SID_ED_JOG_XY, 3600), 300, 12000);
    c.jogFeedZ       = std::clamp(setGetInt(SID_ED_JOG_Z, 600), 100, 1800);
    c.extrudeFeed    = std::clamp(setGetInt(SID_ED_EXT_FEED, 240), 60, 1200);
    c.extrudeShortMm = std::clamp(setGetDbl(SID_ED_EXT_SHORT, 10.0), 1.0, 200.0);
    c.extrudeLongMm  = std::clamp(setGetDbl(SID_ED_EXT_LONG, 50.0), 1.0, 300.0);
    c.serviceX       = std::clamp(setGetDbl(SID_ED_SRV_X, 110.0), 0.0, c.bedSizeX);
    c.serviceY       = std::clamp(setGetDbl(SID_ED_SRV_Y, 200.0), 0.0, c.bedSizeY);
    c.serviceZ       = std::clamp(setGetDbl(SID_ED_SRV_Z, 100.0), 10.0, c.bedSizeZ - 10.0);
    {
        std::wstring z1 = setGetStr(SID_ED_ZPROF1_NAME);
        std::wstring z2 = setGetStr(SID_ED_ZPROF2_NAME);
        if (!z1.empty()) c.zProf1Name = z1;
        if (!z2.empty()) c.zProf2Name = z2;
    }

    // Tab 2
    c.colMeshFlat       = g_set.editColors[0];
    c.colMeshRelFlat    = g_set.editColors[1];
    c.colMeshSlopeSmall = g_set.editColors[2];
    c.colMeshSlopeBig   = g_set.editColors[3];
    c.colMeshSel        = g_set.editColors[4];
    c.colMeshBg         = g_set.editColors[5];
    c.col2DBg           = g_set.editColors[6];
    c.col2DFrontPrev    = g_set.editColors[7];
    c.col2DTopPrev      = g_set.editColors[8];
    c.col2DActive       = g_set.editColors[9];
    c.col2DNozzle       = g_set.editColors[10];
    c.colLastBtnBg      = g_set.editColors[11];
    c.colNavActiveBg    = g_set.editColors[12];
    if (HWND hW = GetDlgItem(g_set.hwnd, SID_CB_2D_WIDTH)) {
        int sel = (int)SendMessageW(hW, CB_GETCURSEL, 0, 0);
        c.activeLayerWidth = std::clamp(sel + 1, 1, 3);
    }

    // Tab 3
    c.bedSizeX        = std::clamp(setGetDbl(SID_ED_BED_X, 220.0), 100.0, 500.0);
    c.bedSizeY        = std::clamp(setGetDbl(SID_ED_BED_Y, 220.0), 100.0, 500.0);
    c.bedSizeZ        = std::clamp(setGetDbl(SID_ED_BED_Z, 250.0), 100.0, 500.0);
    c.meshThrFlat     = std::clamp(setGetDbl(SID_ED_THR_FLAT, 0.50), 0.02, 5.0);
    c.meshThrRel      = std::clamp(setGetDbl(SID_ED_THR_REL,  1.00), c.meshThrFlat + 0.01, 5.0);
    c.meshThrBig      = std::clamp(setGetDbl(SID_ED_THR_BIG,  2.00), c.meshThrRel + 0.01, 10.0);
    c.meshEditMinZ    = std::clamp(setGetDbl(SID_ED_MESH_MINZ, -1.50), -5.0, -0.05);
    c.meshEditMaxZ    = std::clamp(setGetDbl(SID_ED_MESH_MAXZ,  1.50),  0.05, 5.0);
    c.meshStepFine    = std::clamp(setGetDbl(SID_ED_STEP_FINE, 0.01), 0.005, 0.5);
    c.meshStepCoarse  = std::clamp(setGetDbl(SID_ED_STEP_COARSE, 0.05), 0.01, 1.0);
    c.meshTravelZ     = std::clamp(setGetDbl(SID_ED_MESH_TRVZ, 5.0), 1.0, 50.0);
    c.meshLiftZ       = std::clamp(setGetDbl(SID_ED_MESH_LIFTZ, 10.0), 2.0, 100.0);
    c.meshAbortLiftZ  = std::clamp(setGetDbl(SID_ED_MESH_ABORTZ, 15.0), 5.0, 100.0);
    c.levelBoundsAuto = setGetChk(SID_CHK_LVL_AUTO);
    c.levelMinX       = std::clamp(setGetDbl(SID_ED_LVL_MINX, 3.0), 0.0, 200.0);
    c.levelMaxX       = std::clamp(setGetDbl(SID_ED_LVL_MAXX, 195.75), c.levelMinX + 20.0, 220.0);
    c.levelMinY       = std::clamp(setGetDbl(SID_ED_LVL_MINY, 3.0), 0.0, 200.0);
    c.levelMaxY       = std::clamp(setGetDbl(SID_ED_LVL_MAXY, 207.0), c.levelMinY + 20.0, 220.0);

    // Tab 4
    c.hxContactThr       = std::clamp((long)setGetInt(SID_ED_HX_CONTACT, 1500), 100L, 100000L);
    c.hxOverloadThr      = std::clamp((long)setGetInt(SID_ED_HX_OVER, 6000), 500L, 500000L);
    c.hxSatThr           = std::clamp((long)setGetInt(SID_ED_HX_SAT, 8388600), 100000L, 8388607L);
    c.hxGuardAutoZ       = setGetChk(SID_CHK_HX_GUARD);
    c.sndPrintDone       = setGetChk(SID_CHK_SND_PRINT);
    c.sndUploadLevelDone = setGetChk(SID_CHK_SND_UPL);
    c.sndPauseStop       = setGetChk(SID_CHK_SND_STOP);
    c.sndThermalDisc     = setGetChk(SID_CHK_SND_ERR);
    c.flashTaskbar       = setGetChk(SID_CHK_FLASH_TB);
    c.thermalDropAlertC  = std::clamp(setGetDbl(SID_ED_THERM_DROP, 15.0), 5.0, 60.0);
}

static void refreshSettingsFirmwareUI() {
    if (!g_set.hwnd) return;
    FirmwareConfig fw;
    {
        std::lock_guard<std::mutex> lk(g_app.dataMutex);
        fw = g_fwCfg;
    }

    // Tab 5: Kinematics
    setPutDbl(SID_FW_SX, fw.stepsX, 2); setPutDbl(SID_FW_SY, fw.stepsY, 2);
    setPutDbl(SID_FW_SZ, fw.stepsZ, 2); setPutDbl(SID_FW_SE, fw.stepsE, 2);
    setPutDbl(SID_FW_FX, fw.maxFrX, 1); setPutDbl(SID_FW_FY, fw.maxFrY, 1);
    setPutDbl(SID_FW_FZ, fw.maxFrZ, 1); setPutDbl(SID_FW_FE, fw.maxFrE, 1);
    setPutDbl(SID_FW_AX, fw.maxAccX, 0); setPutDbl(SID_FW_AY, fw.maxAccY, 0);
    setPutDbl(SID_FW_AZ, fw.maxAccZ, 0); setPutDbl(SID_FW_AE, fw.maxAccE, 0);

    // Tab 6: Planner
    setPutDbl(SID_FW_AP, fw.accPrint, 0); setPutDbl(SID_FW_AR, fw.accRetract, 0); setPutDbl(SID_FW_AT, fw.accTravel, 0);
    setPutDbl(SID_FW_JD, fw.juncDev, 3);
    setPutDbl(SID_FW_MINSEG, fw.minSegTimeUs, 0);
    setPutDbl(SID_FW_MINFR,  fw.minFeed, 2);
    setPutDbl(SID_FW_MINTRV, fw.minTravel, 2);
    setPutDbl(SID_FW_EJERK,  fw.eJerk, 2);

    // Tab 7: Dynamics
    setPutDbl(SID_FW_ISFX, fw.isFreqX, 2); setPutDbl(SID_FW_ISDX, fw.isZetaX, 3);
    setPutDbl(SID_FW_ISFY, fw.isFreqY, 2); setPutDbl(SID_FW_ISDY, fw.isZetaY, 3);
    setPutDbl(SID_FW_LAK,  fw.linAdvK, 3);
    setPutChk(SID_CHK_FW_VOL, fw.volEnabled);
    setPutDbl(SID_FW_FILDIAM, fw.filDiam, 2);

    // Tab 8: TMC2208
    setPutInt(SID_FW_CX, fw.curX); setPutInt(SID_FW_CY, fw.curY);
    setPutInt(SID_FW_CZ, fw.curZ); setPutInt(SID_FW_CE, fw.curE);
    setPutChk(SID_CHK_STX, fw.stealthX); setPutChk(SID_CHK_STY, fw.stealthY);
    setPutChk(SID_CHK_STZ, fw.stealthZ); setPutChk(SID_CHK_STE, fw.stealthE);
    setPutInt(SID_FW_HX, fw.hybX); setPutInt(SID_FW_HY, fw.hybY);
    setPutInt(SID_FW_HZ, fw.hybZ); setPutInt(SID_FW_HE, fw.hybE);

    // Tab 9: Thermal PID & LCD presets
    setPutDbl(SID_FW_NKP, fw.nozKp, 2); setPutDbl(SID_FW_NKI, fw.nozKi, 2); setPutDbl(SID_FW_NKD, fw.nozKd, 2);
    setPutDbl(SID_FW_BKP, fw.bedKp, 2); setPutDbl(SID_FW_BKI, fw.bedKi, 2); setPutDbl(SID_FW_BKD, fw.bedKd, 2);
    setPutInt(SID_FW_L0_N, fw.lcdPlaNoz); setPutInt(SID_FW_L0_B, fw.lcdPlaBed); setPutInt(SID_FW_L0_F, fw.lcdPlaFan);
    setPutInt(SID_FW_L1_N, fw.lcdAbsNoz); setPutInt(SID_FW_L1_B, fw.lcdAbsBed); setPutInt(SID_FW_L1_F, fw.lcdAbsFan);

    // Tab 10: Probe, Geometry, Skew
    setPutDbl(SID_FW_PX, fw.probeOffX, 2); setPutDbl(SID_FW_PY, fw.probeOffY, 2); setPutDbl(SID_FW_PZ, fw.probeOffZ, 2);
    setPutDbl(SID_FW_HOX, fw.homeOffX, 2); setPutDbl(SID_FW_HOY, fw.homeOffY, 2); setPutDbl(SID_FW_HOZ, fw.homeOffZ, 2);
    setPutChk(SID_CHK_FW_MESH, fw.meshActive);
    setPutDbl(SID_FW_FADE, fw.fadeHeight, 2);
    setPutDbl(SID_FW_SKXY, fw.skewXY, 5); setPutDbl(SID_FW_SKXZ, fw.skewXZ, 5); setPutDbl(SID_FW_SKYZ, fw.skewYZ, 5);
    if (g_set.hLblM48 && !fw.lastM48Report.empty()) {
        SetWindowTextW(g_set.hLblM48, utf8ToWide(fw.lastM48Report).c_str());
    }

    // Tab 11: Safety & System
    setPutChk(SID_CHK_FW_SOFTEND, fw.softEndstops);
    setPutChk(SID_CHK_FW_COLD,    fw.coldExtProtect);
    setPutInt(SID_FW_COLDMIN,     fw.coldExtMinC);
    setPutChk(SID_CHK_FW_FILSEN,  fw.filSensorEn);
    setPutChk(SID_CHK_FW_PLR,     fw.powerLossEn);
    setPutDbl(SID_FW_LOADLEN,     fw.filLoadLen, 1);
    setPutDbl(SID_FW_UNLOADLEN,   fw.filUnloadLen, 1);
    setPutInt(SID_FW_STPTMO,      fw.stepperTimeout);
    setPutInt(SID_FW_KEEPALIVE,   fw.keepaliveSec);

    if (g_set.hLblFwBanner) {
        if (!g_app.connected.load()) {
            SetWindowTextW(g_set.hLblFwBanner, tr(
                L"Impresora desconectada — conecta primero para leer o aplicar parámetros CNC.",
                L"Printer disconnected — connect first to read or apply CNC parameters."));
        } else if (fw.loaded) {
            SetWindowTextW(g_set.hLblFwBanner, tr(
                L"Parámetros leídos en vivo desde Marlin (M503). Aplica cambios y guarda en EEPROM (M500).",
                L"Live parameters loaded from Marlin (M503). Apply changes and Save to EEPROM (M500)."));
        } else {
            SetWindowTextW(g_set.hLblFwBanner, tr(
                L"Pulsa 'Leer del Firmware (M503)' para traer los valores reales actuales de la impresora.",
                L"Click 'Read Firmware (M503)' to load the printer's actual live parameters."));
        }
    }
}

static void refreshSettingsSensorDiagUI() {
    if (!g_set.hwnd || !g_set.hLblDiag) return;
    TelemetrySnapshot t;
    {
        std::lock_guard<std::mutex> lk(g_app.dataMutex);
        t = g_app.telemetry;
    }
    if (!g_app.connected.load()) {
        SetWindowTextW(g_set.hLblDiag, L"Desconectada. Conecta la impresora y pulsa 'Revisar Todos los Sensores'.");
        return;
    }
    bool nozOk = t.hasTemps && (t.nozCur > 5.0 && t.nozCur < 320.0);
    bool bedOk = t.hasTemps && (t.bedCur > 5.0 && t.bedCur < 130.0);
    bool hxSat = t.hasHx && (std::labs(t.hxRaw) >= g_cfg.hxSatThr);
    wchar_t buf[768];
    swprintf_s(buf,
        L"• Termistor Boquilla: %.1f %s [%s]   |   Termistor Cama: %.1f %s [%s]\r\n"
        L"• Endstops (M119):  X=%s  |  Y=%s  |  Z/CR-Touch=%s  |  Filamento=%s\r\n"
        L"• Celda HX711: %ld (%s)   |   Posición actual: X=%.2f Y=%.2f Z=%.2f %s",
        dispTemp(t.nozCur), tempUnitStr(), nozOk ? L"OK" : L"REVISAR",
        dispTemp(t.bedCur), tempUnitStr(), bedOk ? L"OK" : L"REVISAR",
        utf8ToWide(t.endX).c_str(), utf8ToWide(t.endY).c_str(),
        utf8ToWide(t.endZ).c_str(), utf8ToWide(t.endFil).c_str(),
        t.hxRaw, !t.hasHx ? L"Sin lectura" : (hxSat ? L"SATURADO!" : L"OK"),
        dispLenMm(t.posX), dispLenMm(t.posY), dispLenMm(t.posZ), lenUnitMm());
    SetWindowTextW(g_set.hLblDiag, buf);
}

static void requestReadAllFirmwareParams() {
    if (!g_app.connected.load()) {
        MessageBoxW(g_set.hwnd, L"Conecta la impresora primero para leer el firmware.", APP_TITLE, MB_ICONINFORMATION);
        return;
    }
    bool prn = false;
    {
        std::lock_guard<std::mutex> lk(g_app.dataMutex);
        prn = g_app.telemetry.printing;
    }
    if (prn || g_app.uploading.load() || g_app.levelingInProgress.load()) {
        MessageBoxW(g_set.hwnd, L"Espera a terminar la impresión/subida/nivelación para leer M503 completo.", APP_TITLE, MB_ICONWARNING);
        return;
    }
    enqueueCmd("M503", false, 6000);
    enqueueCmd("M211", false, 3000);
    enqueueCmd("M302", false, 3000);
    enqueueCmd("M851", false, 3000);
    appendConsoleUI(L"[Ajustes CNC] Leyendo configuración completa del firmware (M503 + M211 + M302)...");
}

static bool canSendFirmwareConfigNow() {
    if (!g_app.connected.load()) {
        MessageBoxW(g_set.hwnd, L"Conecta la impresora primero.", APP_TITLE, MB_ICONINFORMATION);
        return false;
    }
    bool prn = false;
    {
        std::lock_guard<std::mutex> lk(g_app.dataMutex);
        prn = g_app.telemetry.printing;
    }
    if (prn || g_app.uploading.load() || g_app.levelingInProgress.load()) {
        MessageBoxW(g_set.hwnd, L"Bloqueado por seguridad durante impresión, subida o nivelación activa.", APP_TITLE, MB_ICONWARNING);
        return false;
    }
    return true;
}

static void applyActiveFirmwareTabToPrinter() {
    if (!canSendFirmwareConfigNow()) return;
    char cmd[160];
    int tab = g_set.activeTab;

    if (tab == 5) {
        double sx = std::clamp(setGetDbl(SID_FW_SX, 80.0), 10.0, 2000.0);
        double sy = std::clamp(setGetDbl(SID_FW_SY, 80.0), 10.0, 2000.0);
        double sz = std::clamp(setGetDbl(SID_FW_SZ, 400.0), 20.0, 4000.0);
        double se = std::clamp(setGetDbl(SID_FW_SE, 424.9), 20.0, 2000.0);
        snprintf(cmd, sizeof(cmd), "M92 X%.2f Y%.2f Z%.2f E%.2f", sx, sy, sz, se);
        enqueueCmd(cmd, true, 3000);

        double fx = std::clamp(setGetDbl(SID_FW_FX, 500.0), 10.0, 1000.0);
        double fy = std::clamp(setGetDbl(SID_FW_FY, 500.0), 10.0, 1000.0);
        double fz = std::clamp(setGetDbl(SID_FW_FZ, 20.0), 1.0, 60.0);
        double fe = std::clamp(setGetDbl(SID_FW_FE, 30.0), 5.0, 200.0);
        snprintf(cmd, sizeof(cmd), "M203 X%.1f Y%.1f Z%.1f E%.1f", fx, fy, fz, fe);
        enqueueCmd(cmd, true, 3000);

        double ax = std::clamp(setGetDbl(SID_FW_AX, 3000.0), 100.0, 10000.0);
        double ay = std::clamp(setGetDbl(SID_FW_AY, 3000.0), 100.0, 10000.0);
        double az = std::clamp(setGetDbl(SID_FW_AZ, 100.0), 10.0, 1000.0);
        double ae = std::clamp(setGetDbl(SID_FW_AE, 3000.0), 100.0, 10000.0);
        snprintf(cmd, sizeof(cmd), "M201 X%.0f Y%.0f Z%.0f E%.0f", ax, ay, az, ae);
        enqueueCmd(cmd, true, 3000);
    } else if (tab == 6) {
        double ap = std::clamp(setGetDbl(SID_FW_AP, 1500.0), 100.0, 8000.0);
        double ar = std::clamp(setGetDbl(SID_FW_AR, 1500.0), 100.0, 8000.0);
        double at = std::clamp(setGetDbl(SID_FW_AT, 1500.0), 100.0, 8000.0);
        snprintf(cmd, sizeof(cmd), "M204 P%.0f R%.0f T%.0f", ap, ar, at);
        enqueueCmd(cmd, true, 3000);

        double jd = std::clamp(setGetDbl(SID_FW_JD, 0.04), 0.005, 0.25);
        double bs = std::clamp(setGetDbl(SID_FW_MINSEG, 20000.0), 0.0, 100000.0);
        double mf = std::clamp(setGetDbl(SID_FW_MINFR, 0.0), 0.0, 100.0);
        double mt = std::clamp(setGetDbl(SID_FW_MINTRV, 0.0), 0.0, 100.0);
        double ej = std::clamp(setGetDbl(SID_FW_EJERK, 5.0), 0.1, 30.0);
        snprintf(cmd, sizeof(cmd), "M205 B%.0f S%.2f T%.2f J%.3f E%.2f", bs, mf, mt, jd, ej);
        enqueueCmd(cmd, true, 3000);
    } else if (tab == 7) {
        double fx = std::clamp(setGetDbl(SID_FW_ISFX, 42.0), 0.0, 150.0);
        double dx = std::clamp(setGetDbl(SID_FW_ISDX, 0.15), 0.0, 1.0);
        double fy = std::clamp(setGetDbl(SID_FW_ISFY, 40.0), 0.0, 150.0);
        double dy = std::clamp(setGetDbl(SID_FW_ISDY, 0.15), 0.0, 1.0);
        snprintf(cmd, sizeof(cmd), "M593 X F%.2f D%.3f", fx, dx);
        enqueueCmd(cmd, true, 3000);
        snprintf(cmd, sizeof(cmd), "M593 Y F%.2f D%.3f", fy, dy);
        enqueueCmd(cmd, true, 3000);

        double k = std::clamp(setGetDbl(SID_FW_LAK, 0.0), 0.0, 1.0);
        snprintf(cmd, sizeof(cmd), "M900 K%.3f", k);
        enqueueCmd(cmd, true, 3000);

        bool vol = setGetChk(SID_CHK_FW_VOL);
        double dia = std::clamp(setGetDbl(SID_FW_FILDIAM, 1.75), 1.0, 3.2);
        snprintf(cmd, sizeof(cmd), "M200 S%d D%.2f", vol ? 1 : 0, dia);
        enqueueCmd(cmd, true, 3000);
    } else if (tab == 8) {
        int cx = std::clamp(setGetInt(SID_FW_CX, 550), 300, 1100);
        int cy = std::clamp(setGetInt(SID_FW_CY, 550), 300, 1100);
        int cz = std::clamp(setGetInt(SID_FW_CZ, 800), 300, 1100);
        int ce = std::clamp(setGetInt(SID_FW_CE, 600), 300, 1100);
        snprintf(cmd, sizeof(cmd), "M906 X%d Y%d Z%d E%d", cx, cy, cz, ce);
        enqueueCmd(cmd, true, 3000);

        snprintf(cmd, sizeof(cmd), "M569 S%d X", setGetChk(SID_CHK_STX) ? 1 : 0); enqueueCmd(cmd, true, 3000);
        snprintf(cmd, sizeof(cmd), "M569 S%d Y", setGetChk(SID_CHK_STY) ? 1 : 0); enqueueCmd(cmd, true, 3000);
        snprintf(cmd, sizeof(cmd), "M569 S%d Z", setGetChk(SID_CHK_STZ) ? 1 : 0); enqueueCmd(cmd, true, 3000);
        snprintf(cmd, sizeof(cmd), "M569 S%d E", setGetChk(SID_CHK_STE) ? 1 : 0); enqueueCmd(cmd, true, 3000);

        int hx = std::clamp(setGetInt(SID_FW_HX, 100), 0, 500);
        int hy = std::clamp(setGetInt(SID_FW_HY, 100), 0, 500);
        int hz = std::clamp(setGetInt(SID_FW_HZ, 3),   0, 50);
        int he = std::clamp(setGetInt(SID_FW_HE, 30),  0, 200);
        snprintf(cmd, sizeof(cmd), "M913 X%d Y%d Z%d E%d", hx, hy, hz, he);
        enqueueCmd(cmd, true, 3000);
    } else if (tab == 9) {
        snprintf(cmd, sizeof(cmd), "M301 P%.2f I%.2f D%.2f",
                 std::clamp(setGetDbl(SID_FW_NKP, 17.1), 0.1, 200.0),
                 std::clamp(setGetDbl(SID_FW_NKI, 1.39), 0.0, 50.0),
                 std::clamp(setGetDbl(SID_FW_NKD, 52.79), 0.0, 500.0));
        enqueueCmd(cmd, true, 3000);

        snprintf(cmd, sizeof(cmd), "M304 P%.2f I%.2f D%.2f",
                 std::clamp(setGetDbl(SID_FW_BKP, 54.86), 0.1, 400.0),
                 std::clamp(setGetDbl(SID_FW_BKI, 10.06), 0.0, 100.0),
                 std::clamp(setGetDbl(SID_FW_BKD, 199.38), 0.0, 1000.0));
        enqueueCmd(cmd, true, 3000);

        snprintf(cmd, sizeof(cmd), "M145 S0 H%d B%d F%d",
                 std::clamp(setGetInt(SID_FW_L0_N, 200), 0, g_cfg.maxNozSafeC),
                 std::clamp(setGetInt(SID_FW_L0_B, 60),  0, g_cfg.maxBedSafeC),
                 std::clamp(setGetInt(SID_FW_L0_F, 0),   0, 255));
        enqueueCmd(cmd, true, 3000);

        snprintf(cmd, sizeof(cmd), "M145 S1 H%d B%d F%d",
                 std::clamp(setGetInt(SID_FW_L1_N, 236), 0, g_cfg.maxNozSafeC),
                 std::clamp(setGetInt(SID_FW_L1_B, 95),  0, g_cfg.maxBedSafeC),
                 std::clamp(setGetInt(SID_FW_L1_F, 0),   0, 255));
        enqueueCmd(cmd, true, 3000);
    } else if (tab == 10) {
        snprintf(cmd, sizeof(cmd), "M851 X%.2f Y%.2f Z%.2f",
                 std::clamp(setGetDbl(SID_FW_PX, -24.25), -60.0, 60.0),
                 std::clamp(setGetDbl(SID_FW_PY, -15.00), -60.0, 60.0),
                 std::clamp(setGetDbl(SID_FW_PZ, 0.0),    -10.0, 10.0));
        enqueueCmd(cmd, true, 3000);

        snprintf(cmd, sizeof(cmd), "M206 X%.2f Y%.2f Z%.2f",
                 std::clamp(setGetDbl(SID_FW_HOX, 0.0), -30.0, 30.0),
                 std::clamp(setGetDbl(SID_FW_HOY, 0.0), -30.0, 30.0),
                 std::clamp(setGetDbl(SID_FW_HOZ, 0.0), -30.0, 30.0));
        enqueueCmd(cmd, true, 3000);

        snprintf(cmd, sizeof(cmd), "M420 S%d Z%.2f",
                 setGetChk(SID_CHK_FW_MESH) ? 1 : 0,
                 std::clamp(setGetDbl(SID_FW_FADE, 10.0), 0.0, 50.0));
        enqueueCmd(cmd, true, 3000);

        snprintf(cmd, sizeof(cmd), "M852 I%.5f J%.5f K%.5f",
                 std::clamp(setGetDbl(SID_FW_SKXY, 0.0), -0.1, 0.1),
                 std::clamp(setGetDbl(SID_FW_SKXZ, 0.0), -0.1, 0.1),
                 std::clamp(setGetDbl(SID_FW_SKYZ, 0.0), -0.1, 0.1));
        enqueueCmd(cmd, true, 3000);
    } else if (tab == 11) {
        snprintf(cmd, sizeof(cmd), "M211 S%d", setGetChk(SID_CHK_FW_SOFTEND) ? 1 : 0);
        enqueueCmd(cmd, true, 3000);

        bool prot = setGetChk(SID_CHK_FW_COLD);
        int minT = std::clamp(setGetInt(SID_FW_COLDMIN, 180), 0, 260);
        snprintf(cmd, sizeof(cmd), "M302 P%d S%d", prot ? 0 : 1, minT);
        enqueueCmd(cmd, true, 3000);

        snprintf(cmd, sizeof(cmd), "M412 S%d", setGetChk(SID_CHK_FW_FILSEN) ? 1 : 0);
        enqueueCmd(cmd, true, 3000);

        snprintf(cmd, sizeof(cmd), "M413 S%d", setGetChk(SID_CHK_FW_PLR) ? 1 : 0);
        enqueueCmd(cmd, true, 3000);

        snprintf(cmd, sizeof(cmd), "M603 L%.1f U%.1f",
                 std::clamp(setGetDbl(SID_FW_LOADLEN, 0.0), 0.0, 300.0),
                 std::clamp(setGetDbl(SID_FW_UNLOADLEN, 100.0), 0.0, 300.0));
        enqueueCmd(cmd, true, 3000);

        snprintf(cmd, sizeof(cmd), "M85 S%d", std::clamp(setGetInt(SID_FW_STPTMO, 0), 0, 7200));
        enqueueCmd(cmd, true, 3000);

        snprintf(cmd, sizeof(cmd), "M113 S%d", std::clamp(setGetInt(SID_FW_KEEPALIVE, 2), 0, 60));
        enqueueCmd(cmd, true, 3000);
    }
    enqueueCmd("M503", false, 6000);
    appendConsoleUI(L"[Ajustes CNC] Parámetros aplicados en RAM. Pulsa 'Guardar en EEPROM (M500)' para conservarlos al apagar.");
}

static void switchSettingsTab(int idx) {
    if (idx < 0 || idx >= kSetTabCount) return;
    g_set.activeTab = idx;
    for (int t = 0; t < kSetTabCount; ++t) {
        int show = (t == idx) ? SW_SHOW : SW_HIDE;
        for (HWND h : g_set.tabCtrls[t]) ShowWindow(h, show);
        if (g_set.hTabBtns[t]) InvalidateRect(g_set.hTabBtns[t], nullptr, TRUE);
    }
    bool isPc    = (idx >= 0 && idx <= 4);
    bool isFw    = (idx >= 5 && idx <= 11);
    ShowWindow(GetDlgItem(g_set.hwnd, SID_BTN_PC_RESET),       isPc ? SW_SHOW : SW_HIDE);
    ShowWindow(GetDlgItem(g_set.hwnd, SID_BTN_PC_APPLY),       isPc ? SW_SHOW : SW_HIDE);
    ShowWindow(GetDlgItem(g_set.hwnd, SID_BTN_PC_SAVE_CLOSE),  isPc ? SW_SHOW : SW_HIDE);
    ShowWindow(GetDlgItem(g_set.hwnd, SID_BTN_FW_READ),        isFw ? SW_SHOW : SW_HIDE);
    ShowWindow(GetDlgItem(g_set.hwnd, SID_BTN_FW_APPLY_TAB),   isFw ? SW_SHOW : SW_HIDE);
    ShowWindow(GetDlgItem(g_set.hwnd, SID_BTN_FW_SAVE_EEPROM), isFw ? SW_SHOW : SW_HIDE);
    if (g_set.hLblFwBanner) ShowWindow(g_set.hLblFwBanner, isFw ? SW_SHOW : SW_HIDE);

    if (idx == 4) refreshSettingsSensorDiagUI();
    if (isFw)     refreshSettingsFirmwareUI();
}

static void buildSettingsControls(HWND hwnd) {
    for (int t = 0; t < kSetTabCount; ++t) g_set.tabCtrls[t].clear();

    auto mk = [&](int tab, const wchar_t* cls, const wchar_t* txt, DWORD st, DWORD ex,
                  int x, int y, int w, int h, int id, HFONT fn = nullptr) -> HWND {
        HWND c = CreateWindowExW(ex, cls, txt, WS_CHILD | WS_VISIBLE | st,
                                 x, y, w, h, hwnd, (HMENU)(intptr_t)id, nullptr, nullptr);
        SendMessageW(c, WM_SETFONT, (WPARAM)(fn ? fn : g_app.hFont), TRUE);
        if (tab >= 0 && tab < kSetTabCount) g_set.tabCtrls[tab].push_back(c);
        return c;
    };
    auto mkEd = [&](int tab, const wchar_t* val, int x, int y, int w, int id) -> HWND {
        return mk(tab, L"EDIT", val, ES_AUTOHSCROLL | WS_TABSTOP, WS_EX_CLIENTEDGE, x, y, w, 23, id, g_app.hFont);
    };

    // ---- LEFT SIDEBAR (13 Ordered Tabs: 5 PC + 7 Firmware CNC + 1 Community/License) ----
    mk(-1, L"STATIC", tr(L"PROGRAMA Y PREFERENCIAS", L"PROGRAM & PREFERENCES"), SS_LEFT, 0, 12, 8, 218, 17, 0, g_app.hFontBold);
    const wchar_t* tabLabels[kSetTabCount] = {
        tr(L"1. General, Idioma y Escalas", L"1. General, Lang & Units"),
        tr(L"2. Preparar y Temps",          L"2. Prepare & Temps"),
        tr(L"3. Colores y Apariencia",      L"3. Colors & Appearance"),
        tr(L"4. Nivelación y Cama",         L"4. Leveling & Bed"),
        tr(L"5. Sensores y Alertas",        L"5. Sensors & Alerts"),
        tr(L"6. Cinemática (M92/201/203)",  L"6. Kinematics (M92/201/203)"),
        tr(L"7. Planificador (M204/205)",   L"7. Planner (M204/205)"),
        tr(L"8. Shaping y LA (M593/900)",   L"8. Shaping & LA (M593/900)"),
        tr(L"9. Drivers TMC2208 (M906)",    L"9. TMC2208 Drivers (M906)"),
        tr(L"10. Térmica y PID (M301/304)", L"10. Thermal & PID (M301/304)"),
        tr(L"11. Sonda y Skew (M851/852)",  L"11. Probe & Skew (M851/852)"),
        tr(L"12. Seguridad y EEPROM",       L"12. Safety & EEPROM"),
        tr(L"13. Acerca de y Licencia",     L"13. About & License")
    };
    for (int i = 0; i < 5; ++i) {
        g_set.hTabBtns[i] = mk(-1, L"BUTTON", tabLabels[i], BS_OWNERDRAW | WS_TABSTOP, 0,
                               10, 26 + i * 35, 222, 31, SID_TAB_BASE + i, g_app.hFontBold);
    }
    mk(-1, L"STATIC", tr(L"FIRMWARE CNC (MARLIN)", L"CNC FIRMWARE (MARLIN)"), SS_LEFT, 0, 12, 206, 218, 17, 0, g_app.hFontBold);
    for (int i = 5; i < 12; ++i) {
        g_set.hTabBtns[i] = mk(-1, L"BUTTON", tabLabels[i], BS_OWNERDRAW | WS_TABSTOP, 0,
                               10, 224 + (i - 5) * 38, 222, 34, SID_TAB_BASE + i, g_app.hFontBold);
    }
    mk(-1, L"STATIC", tr(L"COMUNIDAD Y LICENCIA", L"COMMUNITY & LICENSE"), SS_LEFT, 0, 12, 496, 218, 17, 0, g_app.hFontBold);
    g_set.hTabBtns[12] = mk(-1, L"BUTTON", tabLabels[12], BS_OWNERDRAW | WS_TABSTOP, 0,
                            10, 514, 222, 36, SID_TAB_BASE + 12, g_app.hFontBold);

    int rx = 244, rw = 626;

    // Shared firmware status banner at top of right panel for tabs 5..11
    g_set.hLblFwBanner = mk(-1, L"STATIC", L"", SS_LEFT, 0, rx, 10, rw, 20, SID_LBL_FW_STATUS, g_app.hFontBold);

    // ========================================================================
    // TAB 0: GENERAL, IDIOMA Y ESCALAS
    // ========================================================================
    mk(0, L"BUTTON", tr(L"Idioma y Escalas de Medida (sin valores fijos)", L"Language & Measurement Units (nothing hardcoded)"), BS_GROUPBOX, 0, rx, 10, rw, 132, 0, g_app.hFontBold);
    mk(0, L"STATIC", tr(L"Idioma / Language:", L"Language / Idioma:"), SS_LEFT, 0, rx + 14, 38, 165, 20, 0);
    mk(0, L"BUTTON", L"Español (por defecto)", BS_AUTORADIOBUTTON | WS_GROUP, 0, rx + 185, 36, 170, 22, SID_RAD_LANG_ES);
    mk(0, L"BUTTON", L"English",               BS_AUTORADIOBUTTON,            0, rx + 365, 36, 110, 22, SID_RAD_LANG_EN);

    mk(0, L"STATIC", tr(L"Escala de Temperatura:", L"Temperature Scale:"), SS_LEFT, 0, rx + 14, 70, 165, 20, 0);
    mk(0, L"BUTTON", L"Celsius (°C)",    BS_AUTORADIOBUTTON | WS_GROUP, 0, rx + 185, 68, 120, 22, SID_RAD_TEMP_C);
    mk(0, L"BUTTON", L"Fahrenheit (°F)", BS_AUTORADIOBUTTON,            0, rx + 320, 68, 140, 22, SID_RAD_TEMP_F);

    mk(0, L"STATIC", tr(L"Escala Longitud / 2D:", L"Length / 2D Scale:"), SS_LEFT, 0, rx + 14, 102, 165, 20, 0);
    mk(0, L"BUTTON", tr(L"Milímetros / Centímetros (mm / cm)", L"Millimeters / Centimeters (mm / cm)"), BS_AUTORADIOBUTTON | WS_GROUP, 0, rx + 185, 100, 275, 22, SID_RAD_LEN_MM);
    mk(0, L"BUTTON", tr(L"Pulgadas (in)", L"Inches (in)"), BS_AUTORADIOBUTTON, 0, rx + 470, 100, 130, 22, SID_RAD_LEN_IN);

    mk(0, L"BUTTON", tr(L"Frecuencias de Actualización y Comunicación Serial", L"Refresh Rates (Polling) & Serial Port"), BS_GROUPBOX, 0, rx, 150, rw, 148, 0, g_app.hFontBold);
    mk(0, L"STATIC", tr(L"Polling en reposo (ms, 250..5000):",   L"Idle polling interval (ms, 250..5000):"),     SS_LEFT, 0, rx + 14, 178, 265, 20, 0);
    mkEd(0, L"1000", rx + 286, 175, 85, SID_ED_POLL_IDLE);
    mk(0, L"STATIC", tr(L"Polling imprimiendo (ms, 250..5000):", L"Printing polling interval (ms, 250..5000):"), SS_LEFT, 0, rx + 14, 207, 265, 20, 0);
    mkEd(0, L"1000", rx + 286, 204, 85, SID_ED_POLL_PRINT);
    mk(0, L"STATIC", tr(L"Polling pestaña Sensores HX711 (ms):", L"Sensors / HX711 polling interval (ms):"),     SS_LEFT, 0, rx + 14, 236, 265, 20, 0);
    mkEd(0, L"600",  rx + 286, 233, 85, SID_ED_POLL_SENS);
    mk(0, L"STATIC", tr(L"Velocidad Puerto Serial (Baudios):",   L"Serial Port Baud Rate:"),                     SS_LEFT, 0, rx + 14, 265, 265, 20, 0);
    HWND hBaud = mk(0, WC_COMBOBOXW, L"", CBS_DROPDOWNLIST, 0, rx + 286, 262, 120, 120, SID_CB_BAUD);
    SendMessageW(hBaud, CB_ADDSTRING, 0, (LPARAM)L"57600");
    SendMessageW(hBaud, CB_ADDSTRING, 0, (LPARAM)L"115200");
    SendMessageW(hBaud, CB_ADDSTRING, 0, (LPARAM)L"250000");

    mk(0, L"BUTTON", tr(L"Comportamiento, Consola y Topes de Seguridad PC", L"Behavior, Console & PC Safety Limits"), BS_GROUPBOX, 0, rx, 306, rw, 230, 0, g_app.hFontBold);
    mk(0, L"BUTTON", tr(L"Conectar automáticamente al abrir el programa",                 L"Auto-connect on startup when CH340 printer is detected"), BS_AUTOCHECKBOX, 0, rx + 14, 332, 460, 22, SID_CHK_AUTOCONN);
    mk(0, L"BUTTON", tr(L"Pedir confirmación antes de detener una impresión en curso",    L"Ask confirmation before stopping an active print"),       BS_AUTOCHECKBOX, 0, rx + 14, 358, 460, 22, SID_CHK_CONF_STOP);
    mk(0, L"BUTTON", tr(L"Evitar suspensión del PC al subir archivos o imprimir",         L"Prevent PC sleep during SD upload or printing"),          BS_AUTOCHECKBOX, 0, rx + 14, 384, 460, 22, SID_CHK_KEEPAWAKE);
    mk(0, L"BUTTON", tr(L"Mostrar en consola el código G-code de la capa activa en vivo", L"Stream live current-layer G-code lines in console"),      BS_AUTOCHECKBOX, 0, rx + 14, 410, 480, 22, SID_CHK_STREAM_GC);
    mk(0, L"STATIC", tr(L"Recorte automático de consola (caracteres):", L"Console auto-trim limit (characters):"), SS_LEFT, 0, rx + 14, 444, 275, 20, 0);
    mkEd(0, L"22000", rx + 296, 441, 90, SID_ED_CONSOLE_LIM);
    mk(0, L"STATIC", tr(L"Tope seguridad Boquilla (°C):", L"Nozzle safety max (°C):"), SS_LEFT, 0, rx + 14, 476, 185, 20, 0);
    mkEd(0, L"300",   rx + 204, 473, 70, SID_ED_MAX_NOZ);
    mk(0, L"STATIC", tr(L"Tope seguridad Cama (°C):",     L"Bed safety max (°C):"),    SS_LEFT, 0, rx + 300, 476, 175, 20, 0);
    mkEd(0, L"110",   rx + 480, 473, 70, SID_ED_MAX_BED);

    // ========================================================================
    // TAB 1: PREPARAR Y TEMPERATURAS (ZERO HARDCODING!)
    // ========================================================================
    mk(1, L"BUTTON", L"Los 4 Botones de Precalentamiento en Preparar (100% Editables)", BS_GROUPBOX, 0, rx, 10, rw, 176, 0, g_app.hFontBold);
    mk(1, L"STATIC", L"Etiqueta del botón", SS_LEFT, 0, rx + 14,  34, 230, 18, 0, g_app.hFontBold);
    mk(1, L"STATIC", L"Boq (°C)",           SS_LEFT, 0, rx + 266, 34, 70,  18, 0, g_app.hFontBold);
    mk(1, L"STATIC", L"Cama (°C)",          SS_LEFT, 0, rx + 360, 34, 72,  18, 0, g_app.hFontBold);
    mk(1, L"STATIC", L"Fan (%)",            SS_LEFT, 0, rx + 456, 34, 65,  18, 0, g_app.hFontBold);
    int pIds[4] = { SID_ED_P0_NAME, SID_ED_P1_NAME, SID_ED_P2_NAME, SID_ED_P3_NAME };
    for (int i = 0; i < 4; ++i) {
        int y = 58 + i * 30;
        mkEd(1, L"", rx + 14,  y, 240, pIds[i] + 0);
        mkEd(1, L"", rx + 266, y, 74,  pIds[i] + 1);
        mkEd(1, L"", rx + 360, y, 74,  pIds[i] + 2);
        mkEd(1, L"", rx + 456, y, 74,  pIds[i] + 3);
    }

    mk(1, L"BUTTON", L"Velocidades de Movimiento Manual (Jog CNC) y Extrusor", BS_GROUPBOX, 0, rx, 196, rw, 134, 0, g_app.hFontBold);
    mk(1, L"STATIC", L"Velocidad XY (mm/min):",   SS_LEFT, 0, rx + 14,  226, 165, 20, 0); mkEd(1, L"3600", rx + 185, 223, 85, SID_ED_JOG_XY);
    mk(1, L"STATIC", L"Velocidad Z (mm/min):",    SS_LEFT, 0, rx + 310, 226, 165, 20, 0); mkEd(1, L"600",  rx + 480, 223, 85, SID_ED_JOG_Z);
    mk(1, L"STATIC", L"Vel. Extrusor (mm/min):",  SS_LEFT, 0, rx + 14,  258, 165, 20, 0); mkEd(1, L"240",  rx + 185, 255, 85, SID_ED_EXT_FEED);
    mk(1, L"STATIC", L"Paso Extrusión corta (mm):", SS_LEFT, 0, rx + 14, 290, 175, 20, 0); mkEd(1, L"10.0", rx + 195, 287, 75, SID_ED_EXT_SHORT);
    mk(1, L"STATIC", L"Paso Extrusión larga (mm):", SS_LEFT, 0, rx + 310,290, 175, 20, 0); mkEd(1, L"50.0", rx + 490, 287, 75, SID_ED_EXT_LONG);

    mk(1, L"BUTTON", L"Posición de Servicio (Cambio / Limpieza) y Perfiles Z-Offset", BS_GROUPBOX, 0, rx, 340, rw, 164, 0, g_app.hFontBold);
    mk(1, L"STATIC", L"Servicio X (mm):", SS_LEFT, 0, rx + 14,  370, 110, 20, 0); mkEd(1, L"110.0", rx + 128, 367, 70, SID_ED_SRV_X);
    mk(1, L"STATIC", L"Servicio Y (mm):", SS_LEFT, 0, rx + 218, 370, 110, 20, 0); mkEd(1, L"200.0", rx + 332, 367, 70, SID_ED_SRV_Y);
    mk(1, L"STATIC", L"Servicio Z (mm):", SS_LEFT, 0, rx + 422, 370, 110, 20, 0); mkEd(1, L"100.0", rx + 534, 367, 70, SID_ED_SRV_Z);
    mk(1, L"STATIC", L"Nombre Perfil Z-Offset #1:", SS_LEFT, 0, rx + 14, 412, 180, 20, 0); mkEd(1, L"PLA 60°C", rx + 200, 409, 170, SID_ED_ZPROF1_NAME);
    mk(1, L"STATIC", L"Nombre Perfil Z-Offset #2:", SS_LEFT, 0, rx + 14, 446, 180, 20, 0); mkEd(1, L"ABS 95°C", rx + 200, 443, 170, SID_ED_ZPROF2_NAME);

    // ========================================================================
    // TAB 2: COLORES Y APARIENCIA (Native ChooseColorW Pickers!)
    // ========================================================================
    mk(2, L"BUTTON", L"Paleta de Nivelación 6×6 (haz clic en cualquier color para cambiarlo)", BS_GROUPBOX, 0, rx, 10, rw, 198, 0, g_app.hFontBold);
    const wchar_t* meshColNames[6] = {
        L"Plano (≤ umbral 1)", L"Relat. plano (≤ umbral 2)",
        L"Inclin. leve (≤ umbral 3)", L"Inclin. grande (> umbral 3)",
        L"Celda seleccionada", L"Fondo de la grilla 6×6"
    };
    for (int i = 0; i < 6; ++i) {
        int col = i % 2, row = i / 2;
        int bx = rx + 14 + col * 304;
        int by = 38 + row * 40;
        mk(2, L"STATIC", meshColNames[i], SS_LEFT, 0, bx, by + 4, 172, 20, 0);
        mk(2, L"BUTTON", L"", BS_OWNERDRAW | WS_TABSTOP, 0, bx + 178, by, 112, 28, SID_COL_BASE + i);
    }
    mk(2, L"BUTTON", L"Restaurar Paleta Oficial Creality Ender-3 V3 SE", BS_PUSHBUTTON, 0, rx + 14, 166, 330, 28, SID_BTN_COL_CREALITY, g_app.hFontBold);

    mk(2, L"BUTTON", L"Colores del Visor 2D (Vista de Frente y Vista desde Arriba)", BS_GROUPBOX, 0, rx, 218, rw, 174, 0, g_app.hFontBold);
    const wchar_t* visColNames[5] = {
        L"Fondo planos 2D", L"Capas previas (Frente)",
        L"Capas previas (Arriba)", L"Capa activa actual",
        L"Punto boquilla"
    };
    for (int i = 0; i < 5; ++i) {
        int col = i % 2, row = i / 2;
        int bx = rx + 14 + col * 304;
        int by = 246 + row * 38;
        mk(2, L"STATIC", visColNames[i], SS_LEFT, 0, bx, by + 4, 172, 20, 0);
        mk(2, L"BUTTON", L"", BS_OWNERDRAW | WS_TABSTOP, 0, bx + 178, by, 112, 28, SID_COL_BASE + 6 + i);
    }
    mk(2, L"STATIC", L"Grosor trazo capa activa:", SS_LEFT, 0, rx + 318, 326, 172, 20, 0);
    HWND hW2 = mk(2, WC_COMBOBOXW, L"", CBS_DROPDOWNLIST, 0, rx + 496, 323, 112, 110, SID_CB_2D_WIDTH);
    SendMessageW(hW2, CB_ADDSTRING, 0, (LPARAM)L"1 px (Fino)");
    SendMessageW(hW2, CB_ADDSTRING, 0, (LPARAM)L"2 px (Nítido)");
    SendMessageW(hW2, CB_ADDSTRING, 0, (LPARAM)L"3 px (Grueso)");

    mk(2, L"BUTTON", L"Colores de Interfaz y Botones", BS_GROUPBOX, 0, rx, 402, rw, 98, 0, g_app.hFontBold);
    mk(2, L"STATIC", L"Último botón presionado:", SS_LEFT, 0, rx + 14,  436, 172, 20, 0);
    mk(2, L"BUTTON", L"", BS_OWNERDRAW | WS_TABSTOP, 0, rx + 192, 432, 112, 28, SID_COL_BASE + 11);
    mk(2, L"STATIC", L"Pestaña lateral activa:",  SS_LEFT, 0, rx + 318, 436, 172, 20, 0);
    mk(2, L"BUTTON", L"", BS_OWNERDRAW | WS_TABSTOP, 0, rx + 496, 432, 112, 28, SID_COL_BASE + 12);

    // ========================================================================
    // TAB 3: NIVELACION Y CAMA
    // ========================================================================
    mk(3, L"BUTTON", L"Volumen Físico de la Cama CNC (mm)", BS_GROUPBOX, 0, rx, 10, rw, 74, 0, g_app.hFontBold);
    mk(3, L"STATIC", L"Ancho X (mm):", SS_LEFT, 0, rx + 14,  40, 100, 20, 0); mkEd(3, L"220.0", rx + 118, 37, 74, SID_ED_BED_X);
    mk(3, L"STATIC", L"Fondo Y (mm):", SS_LEFT, 0, rx + 214, 40, 100, 20, 0); mkEd(3, L"220.0", rx + 318, 37, 74, SID_ED_BED_Y);
    mk(3, L"STATIC", L"Alto Z (mm):",  SS_LEFT, 0, rx + 414, 40, 95,  20, 0); mkEd(3, L"250.0", rx + 514, 37, 74, SID_ED_BED_Z);

    mk(3, L"BUTTON", L"Umbrales de Colores de la Malla 6×6 (mm)", BS_GROUPBOX, 0, rx, 94, rw, 74, 0, g_app.hFontBold);
    mk(3, L"STATIC", L"Plano ≤",  SS_LEFT, 0, rx + 14,  124, 65, 20, 0); mkEd(3, L"0.50", rx + 82,  121, 74, SID_ED_THR_FLAT);
    mk(3, L"STATIC", L"Azul ≤",   SS_LEFT, 0, rx + 190, 124, 60, 20, 0); mkEd(3, L"1.00", rx + 252, 121, 74, SID_ED_THR_REL);
    mk(3, L"STATIC", L"Amar. ≤",  SS_LEFT, 0, rx + 360, 124, 65, 20, 0); mkEd(3, L"2.00", rx + 428, 121, 74, SID_ED_THR_BIG);
    mk(3, L"STATIC", L"(> = Rojo)", SS_LEFT, 0, rx + 512, 124, 95, 20, 0);

    mk(3, L"BUTTON", L"Edición Manual de Puntos y Alturas de Seguridad (mm)", BS_GROUPBOX, 0, rx, 178, rw, 152, 0, g_app.hFontBold);
    mk(3, L"STATIC", L"Límite Z mínimo:", SS_LEFT, 0, rx + 14,  208, 130, 20, 0); mkEd(3, L"-1.50", rx + 150, 205, 80, SID_ED_MESH_MINZ);
    mk(3, L"STATIC", L"Límite Z máximo:", SS_LEFT, 0, rx + 280, 208, 130, 20, 0); mkEd(3, L"1.50",  rx + 416, 205, 80, SID_ED_MESH_MAXZ);
    mk(3, L"STATIC", L"Paso fino (±):",   SS_LEFT, 0, rx + 14,  240, 130, 20, 0); mkEd(3, L"0.01",  rx + 150, 237, 80, SID_ED_STEP_FINE);
    mk(3, L"STATIC", L"Paso grueso (±):", SS_LEFT, 0, rx + 280, 240, 130, 20, 0); mkEd(3, L"0.05",  rx + 416, 237, 80, SID_ED_STEP_COARSE);
    mk(3, L"STATIC", L"Z viaje XY:",      SS_LEFT, 0, rx + 14,  274, 85,  20, 0); mkEd(3, L"5.0",   rx + 104, 271, 68, SID_ED_MESH_TRVZ);
    mk(3, L"STATIC", L"Z subir:",         SS_LEFT, 0, rx + 196, 274, 65,  20, 0); mkEd(3, L"10.0",  rx + 266, 271, 68, SID_ED_MESH_LIFTZ);
    mk(3, L"STATIC", L"Z al detener:",    SS_LEFT, 0, rx + 360, 274, 100, 20, 0); mkEd(3, L"15.0",  rx + 464, 271, 68, SID_ED_MESH_ABORTZ);

    mk(3, L"BUTTON", L"Área de Sondeo 6×6 en Vivo (G30)", BS_GROUPBOX, 0, rx, 340, rw, 126, 0, g_app.hFontBold);
    mk(3, L"BUTTON", L"Calcular automáticamente según M851 y márgenes de fábrica (3..195.75 / 3..207)", BS_AUTOCHECKBOX, 0, rx + 14, 368, 595, 22, SID_CHK_LVL_AUTO);
    mk(3, L"STATIC", L"X mín:", SS_LEFT, 0, rx + 14,  404, 52, 20, 0); mkEd(3, L"3.00",   rx + 68,  401, 78, SID_ED_LVL_MINX);
    mk(3, L"STATIC", L"X máx:", SS_LEFT, 0, rx + 162, 404, 52, 20, 0); mkEd(3, L"195.75", rx + 216, 401, 78, SID_ED_LVL_MAXX);
    mk(3, L"STATIC", L"Y mín:", SS_LEFT, 0, rx + 312, 404, 52, 20, 0); mkEd(3, L"3.00",   rx + 366, 401, 78, SID_ED_LVL_MINY);
    mk(3, L"STATIC", L"Y máx:", SS_LEFT, 0, rx + 462, 404, 52, 20, 0); mkEd(3, L"207.00", rx + 516, 401, 78, SID_ED_LVL_MAXY);

    // ========================================================================
    // TAB 4: SENSORES Y ALERTAS
    // ========================================================================
    mk(4, L"BUTTON", L"Diagnóstico Completo de Sensores en Vivo", BS_GROUPBOX, 0, rx, 10, rw, 146, 0, g_app.hFontBold);
    mk(4, L"BUTTON", L"Revisar Todos los Sensores Ahora (M119 + M105 + M114 + HX711)", BS_PUSHBUTTON, 0, rx + 14, 34, 440, 28, SID_BTN_DIAG_RUN, g_app.hFontBold);
    g_set.hLblDiag = mk(4, L"EDIT", L"Pulsa el botón para comprobar termistores, endstops, CR-Touch y HX711.",
                        ES_MULTILINE | ES_READONLY, WS_EX_CLIENTEDGE, rx + 14, 70, rw - 28, 76, SID_LBL_DIAG_BOX, g_app.hFontMono);

    mk(4, L"BUTTON", L"Umbrales de Sensor de Presión HX711 y Seguridad", BS_GROUPBOX, 0, rx, 166, rw, 126, 0, g_app.hFontBold);
    mk(4, L"STATIC", L"Delta Contacto:",    SS_LEFT, 0, rx + 14,  196, 115, 20, 0); mkEd(4, L"1500",    rx + 132, 193, 95, SID_ED_HX_CONTACT);
    mk(4, L"STATIC", L"Delta Sobrepres.:",  SS_LEFT, 0, rx + 250, 196, 125, 20, 0); mkEd(4, L"6000",    rx + 380, 193, 95, SID_ED_HX_OVER);
    mk(4, L"STATIC", L"Saturación (raw):",  SS_LEFT, 0, rx + 14,  228, 125, 20, 0); mkEd(4, L"8388600", rx + 142, 225, 110, SID_ED_HX_SAT);
    mk(4, L"BUTTON", L"Bloquear Auto Z-Offset automáticamente si HX711 está saturado", BS_AUTOCHECKBOX, 0, rx + 14, 258, 560, 22, SID_CHK_HX_GUARD);

    mk(4, L"BUTTON", L"Alertas Sonoras, Barra de Tareas y Vigilancia Térmica", BS_GROUPBOX, 0, rx, 302, rw, 212, 0, g_app.hFontBold);
    mk(4, L"BUTTON", L"Sonido al finalizar impresión (melodía 4 notas)",     BS_AUTOCHECKBOX, 0, rx + 14, 330, 410, 22, SID_CHK_SND_PRINT);
    mk(4, L"BUTTON", L"Probar", BS_PUSHBUTTON, 0, rx + 440, 328, 84, 24, SID_BTN_TEST_SND1);
    mk(4, L"BUTTON", L"Sonido al completar subida SD o nivelación 6×6",      BS_AUTOCHECKBOX, 0, rx + 14, 360, 410, 22, SID_CHK_SND_UPL);
    mk(4, L"BUTTON", L"Probar", BS_PUSHBUTTON, 0, rx + 440, 358, 84, 24, SID_BTN_TEST_SND2);
    mk(4, L"BUTTON", L"Sonido al pausar o detener",                          BS_AUTOCHECKBOX, 0, rx + 14, 390, 410, 22, SID_CHK_SND_STOP);
    mk(4, L"BUTTON", L"Probar", BS_PUSHBUTTON, 0, rx + 440, 388, 84, 24, SID_BTN_TEST_SND3);
    mk(4, L"BUTTON", L"Alarma urgente por caída térmica o desconexión USB",  BS_AUTOCHECKBOX, 0, rx + 14, 420, 410, 22, SID_CHK_SND_ERR);
    mk(4, L"BUTTON", L"Probar", BS_PUSHBUTTON, 0, rx + 440, 418, 84, 24, SID_BTN_TEST_SND4);
    mk(4, L"BUTTON", L"Parpadear icono en barra de tareas al avisar",        BS_AUTOCHECKBOX, 0, rx + 14, 450, 410, 22, SID_CHK_FLASH_TB);
    mk(4, L"STATIC", L"Alarma si boquilla cae más de (°C) imprimiendo:",     SS_LEFT, 0, rx + 14, 482, 315, 20, 0);
    mkEd(4, L"15.0", rx + 336, 479, 75, SID_ED_THERM_DROP);

    // ========================================================================
    // TAB 5: CINEMATICA CNC (M92, M203, M201)
    // ========================================================================
    int fy = 36;
    mk(5, L"BUTTON", L"Pasos por Milímetro — Calibración Dimensional CNC (M92)", BS_GROUPBOX, 0, rx, fy, rw, 118, 0, g_app.hFontBold);
    mk(5, L"STATIC", L"Eje X (pasos/mm):", SS_LEFT, 0, rx + 14,  fy + 32, 130, 20, 0); mkEd(5, L"80.00",  rx + 150, fy + 29, 100, SID_FW_SX);
    mk(5, L"STATIC", L"Eje Y (pasos/mm):", SS_LEFT, 0, rx + 310, fy + 32, 130, 20, 0); mkEd(5, L"80.00",  rx + 446, fy + 29, 100, SID_FW_SY);
    mk(5, L"STATIC", L"Eje Z (pasos/mm):", SS_LEFT, 0, rx + 14,  fy + 68, 130, 20, 0); mkEd(5, L"400.00", rx + 150, fy + 65, 100, SID_FW_SZ);
    mk(5, L"STATIC", L"Extrusor E (p/mm):",SS_LEFT, 0, rx + 310, fy + 68, 130, 20, 0); mkEd(5, L"424.90", rx + 446, fy + 65, 100, SID_FW_SE);

    mk(5, L"BUTTON", L"Velocidades Máximas por Eje — Feedrate Límite (M203, mm/s)", BS_GROUPBOX, 0, rx, fy + 130, rw, 118, 0, g_app.hFontBold);
    mk(5, L"STATIC", L"Máx X (mm/s):", SS_LEFT, 0, rx + 14,  fy + 162, 130, 20, 0); mkEd(5, L"500.0", rx + 150, fy + 159, 100, SID_FW_FX);
    mk(5, L"STATIC", L"Máx Y (mm/s):", SS_LEFT, 0, rx + 310, fy + 162, 130, 20, 0); mkEd(5, L"500.0", rx + 446, fy + 159, 100, SID_FW_FY);
    mk(5, L"STATIC", L"Máx Z (mm/s):", SS_LEFT, 0, rx + 14,  fy + 198, 130, 20, 0); mkEd(5, L"20.0",  rx + 150, fy + 195, 100, SID_FW_FZ);
    mk(5, L"STATIC", L"Máx E (mm/s):", SS_LEFT, 0, rx + 310, fy + 198, 130, 20, 0); mkEd(5, L"30.0",  rx + 446, fy + 195, 100, SID_FW_FE);

    mk(5, L"BUTTON", L"Aceleraciones Máximas por Eje (M201, mm/s²)", BS_GROUPBOX, 0, rx, fy + 260, rw, 118, 0, g_app.hFontBold);
    mk(5, L"STATIC", L"Máx Acel X:", SS_LEFT, 0, rx + 14,  fy + 292, 130, 20, 0); mkEd(5, L"3000", rx + 150, fy + 289, 100, SID_FW_AX);
    mk(5, L"STATIC", L"Máx Acel Y:", SS_LEFT, 0, rx + 310, fy + 292, 130, 20, 0); mkEd(5, L"3000", rx + 446, fy + 289, 100, SID_FW_AY);
    mk(5, L"STATIC", L"Máx Acel Z:", SS_LEFT, 0, rx + 14,  fy + 328, 130, 20, 0); mkEd(5, L"100",  rx + 150, fy + 325, 100, SID_FW_AZ);
    mk(5, L"STATIC", L"Máx Acel E:", SS_LEFT, 0, rx + 310, fy + 328, 130, 20, 0); mkEd(5, L"3000", rx + 446, fy + 325, 100, SID_FW_AE);

    // ========================================================================
    // TAB 6: ACELERACION Y PLANIFICADOR (M204, M205)
    // ========================================================================
    mk(6, L"BUTTON", L"Aceleraciones de Trabajo (M204, mm/s²)", BS_GROUPBOX, 0, rx, fy, rw, 132, 0, g_app.hFontBold);
    mk(6, L"STATIC", L"Aceleración de Impresión (P):",      SS_LEFT, 0, rx + 14, fy + 32, 235, 20, 0); mkEd(6, L"1500", rx + 256, fy + 29, 100, SID_FW_AP);
    mk(6, L"STATIC", L"Aceleración de Retracción (R):",     SS_LEFT, 0, rx + 14, fy + 64, 235, 20, 0); mkEd(6, L"1500", rx + 256, fy + 61, 100, SID_FW_AR);
    mk(6, L"STATIC", L"Aceleración de Desplazamiento (T):", SS_LEFT, 0, rx + 14, fy + 96, 235, 20, 0); mkEd(6, L"1500", rx + 256, fy + 93, 100, SID_FW_AT);

    mk(6, L"BUTTON", L"Planificador CNC Avanzado — Junction Deviation y Segmentos (M205)", BS_GROUPBOX, 0, rx, fy + 144, rw, 208, 0, g_app.hFontBold);
    mk(6, L"STATIC", L"Junction Deviation — Esquinas (J, mm):",      SS_LEFT, 0, rx + 14, fy + 178, 285, 20, 0); mkEd(6, L"0.040", rx + 308, fy + 175, 100, SID_FW_JD);
    mk(6, L"STATIC", L"Tiempo mínimo de segmento (B, µs):",          SS_LEFT, 0, rx + 14, fy + 210, 285, 20, 0); mkEd(6, L"20000", rx + 308, fy + 207, 100, SID_FW_MINSEG);
    mk(6, L"STATIC", L"Velocidad mínima de impresión (S, mm/s):",    SS_LEFT, 0, rx + 14, fy + 242, 285, 20, 0); mkEd(6, L"0.00",  rx + 308, fy + 239, 100, SID_FW_MINFR);
    mk(6, L"STATIC", L"Velocidad mínima de desplazamiento (T, mm/s):",SS_LEFT,0, rx + 14, fy + 274, 285, 20, 0); mkEd(6, L"0.00",  rx + 308, fy + 271, 100, SID_FW_MINTRV);
    mk(6, L"STATIC", L"E-Jerk máximo del extrusor (E, mm/s):",       SS_LEFT, 0, rx + 14, fy + 306, 285, 20, 0); mkEd(6, L"5.00",  rx + 308, fy + 303, 100, SID_FW_EJERK);

    // ========================================================================
    // TAB 7: DINAMICA: INPUT SHAPING, LINEAR ADVANCE Y VOLUMETRICA
    // ========================================================================
    mk(7, L"BUTTON", L"Input Shaping — Cancelación de Resonancia y Ghosting (M593)", BS_GROUPBOX, 0, rx, fy, rw, 152, 0, g_app.hFontBold);
    mk(7, L"STATIC", L"Eje X — Frecuencia F (Hz, 0=OFF):", SS_LEFT, 0, rx + 14,  fy + 36, 215, 20, 0); mkEd(7, L"42.00", rx + 234, fy + 33, 86, SID_FW_ISFX);
    mk(7, L"STATIC", L"Amortiguamiento D (Zeta):",         SS_LEFT, 0, rx + 338, fy + 36, 172, 20, 0); mkEd(7, L"0.150", rx + 514, fy + 33, 86, SID_FW_ISDX);
    mk(7, L"STATIC", L"Eje Y — Frecuencia F (Hz, 0=OFF):", SS_LEFT, 0, rx + 14,  fy + 74, 215, 20, 0); mkEd(7, L"40.00", rx + 234, fy + 71, 86, SID_FW_ISFY);
    mk(7, L"STATIC", L"Amortiguamiento D (Zeta):",         SS_LEFT, 0, rx + 338, fy + 74, 172, 20, 0); mkEd(7, L"0.150", rx + 514, fy + 71, 86, SID_FW_ISDY);
    mk(7, L"STATIC", L"Consejo: F=0 desactiva Input Shaping en ese eje; D típico es 0.10–0.20.", SS_LEFT, 0, rx + 14, fy + 114, 590, 22, 0);

    mk(7, L"BUTTON", L"Linear Advance — Control de Presión en Boquilla (M900)", BS_GROUPBOX, 0, rx, fy + 166, rw, 98, 0, g_app.hFontBold);
    mk(7, L"STATIC", L"Factor K (0.00 = desactivado, típico Direct Drive 0.03–0.08):", SS_LEFT, 0, rx + 14, fy + 204, 415, 20, 0);
    mkEd(7, L"0.000", rx + 436, fy + 201, 95, SID_FW_LAK);

    mk(7, L"BUTTON", L"Extrusión Volumétrica (M200)", BS_GROUPBOX, 0, rx, fy + 278, rw, 108, 0, g_app.hFontBold);
    mk(7, L"BUTTON", L"Activar modo de extrusión volumétrica (mm³ en lugar de mm lineales)", BS_AUTOCHECKBOX, 0, rx + 14, fy + 308, 560, 22, SID_CHK_FW_VOL);
    mk(7, L"STATIC", L"Diámetro nominal del filamento (D, mm):", SS_LEFT, 0, rx + 14, fy + 344, 275, 20, 0);
    mkEd(7, L"1.75", rx + 296, fy + 341, 86, SID_FW_FILDIAM);

    // ========================================================================
    // TAB 8: DRIVERS TMC2208 UART (M906, M569, M913)
    // ========================================================================
    mk(8, L"BUTTON", L"Corriente RMS de Motores Paso a Paso — TMC2208 UART (M906, mA)", BS_GROUPBOX, 0, rx, fy, rw, 136, 0, g_app.hFontBold);
    mk(8, L"STATIC", L"Motor X (mA):", SS_LEFT, 0, rx + 14,  fy + 34, 110, 20, 0); mkEd(8, L"550", rx + 128, fy + 31, 90, SID_FW_CX);
    mk(8, L"STATIC", L"Motor Y (mA):", SS_LEFT, 0, rx + 300, fy + 34, 110, 20, 0); mkEd(8, L"550", rx + 414, fy + 31, 90, SID_FW_CY);
    mk(8, L"STATIC", L"Motor Z (mA):", SS_LEFT, 0, rx + 14,  fy + 68, 110, 20, 0); mkEd(8, L"800", rx + 128, fy + 65, 90, SID_FW_CZ);
    mk(8, L"STATIC", L"Motor E (mA):", SS_LEFT, 0, rx + 300, fy + 68, 110, 20, 0); mkEd(8, L"600", rx + 414, fy + 65, 90, SID_FW_CE);
    mk(8, L"STATIC", L"Rango seguro: 450–950 mA. Más mA = más torque y calor; menos mA = motores más fríos.", SS_LEFT, 0, rx + 14, fy + 102, 598, 20, 0);

    mk(8, L"BUTTON", L"Modo de Conmutación: StealthChop (Silencioso) vs SpreadCycle (Alto Torque) — M569", BS_GROUPBOX, 0, rx, fy + 148, rw, 98, 0, g_app.hFontBold);
    mk(8, L"BUTTON", L"Eje X: StealthChop", BS_AUTOCHECKBOX, 0, rx + 14,  fy + 182, 145, 22, SID_CHK_STX);
    mk(8, L"BUTTON", L"Eje Y: StealthChop", BS_AUTOCHECKBOX, 0, rx + 168, fy + 182, 145, 22, SID_CHK_STY);
    mk(8, L"BUTTON", L"Eje Z: StealthChop", BS_AUTOCHECKBOX, 0, rx + 322, fy + 182, 145, 22, SID_CHK_STZ);
    mk(8, L"BUTTON", L"Eje E: StealthChop", BS_AUTOCHECKBOX, 0, rx + 474, fy + 182, 140, 22, SID_CHK_STE);
    mk(8, L"STATIC", L"(Desmarcar = SpreadCycle puro para máximo par a alta velocidad)", SS_LEFT, 0, rx + 14, fy + 214, 580, 20, 0);

    mk(8, L"BUTTON", L"Umbral Híbrido StealthChop → SpreadCycle (M913, mm/s)", BS_GROUPBOX, 0, rx, fy + 258, rw, 122, 0, g_app.hFontBold);
    mk(8, L"STATIC", L"Umbral X (mm/s):", SS_LEFT, 0, rx + 14,  fy + 292, 125, 20, 0); mkEd(8, L"100", rx + 144, fy + 289, 90, SID_FW_HX);
    mk(8, L"STATIC", L"Umbral Y (mm/s):", SS_LEFT, 0, rx + 300, fy + 292, 125, 20, 0); mkEd(8, L"100", rx + 430, fy + 289, 90, SID_FW_HY);
    mk(8, L"STATIC", L"Umbral Z (mm/s):", SS_LEFT, 0, rx + 14,  fy + 328, 125, 20, 0); mkEd(8, L"3",   rx + 144, fy + 325, 90, SID_FW_HZ);
    mk(8, L"STATIC", L"Umbral E (mm/s):", SS_LEFT, 0, rx + 300, fy + 328, 125, 20, 0); mkEd(8, L"30",  rx + 430, fy + 325, 90, SID_FW_HE);

    // ========================================================================
    // TAB 9: TERMICA, PID Y PRECALENTAMIENTO LCD (M301, M304, M145, M303)
    // ========================================================================
    mk(9, L"BUTTON", L"Control PID de Boquilla (M301) y Autotune (M303 E0)", BS_GROUPBOX, 0, rx, fy, rw, 122, 0, g_app.hFontBold);
    mk(9, L"STATIC", L"Kp:", SS_LEFT, 0, rx + 14,  fy + 34, 30, 20, 0); mkEd(9, L"17.10", rx + 46,  fy + 31, 82, SID_FW_NKP);
    mk(9, L"STATIC", L"Ki:", SS_LEFT, 0, rx + 144, fy + 34, 30, 20, 0); mkEd(9, L"1.39",  rx + 174, fy + 31, 82, SID_FW_NKI);
    mk(9, L"STATIC", L"Kd:", SS_LEFT, 0, rx + 272, fy + 34, 30, 20, 0); mkEd(9, L"52.79", rx + 304, fy + 31, 82, SID_FW_NKD);
    mk(9, L"STATIC", L"Autotune °C:", SS_LEFT, 0, rx + 14,  fy + 74, 88, 20, 0); mkEd(9, L"235", rx + 106, fy + 71, 64, SID_FW_AT_NTEMP);
    mk(9, L"STATIC", L"Ciclos:",      SS_LEFT, 0, rx + 186, fy + 74, 52, 20, 0); mkEd(9, L"8",   rx + 242, fy + 71, 52, SID_FW_AT_NCYC);
    mk(9, L"BUTTON", L"Ejecutar PID Autotune Boquilla", BS_PUSHBUTTON, 0, rx + 316, fy + 68, 260, 28, SID_BTN_AT_NOZ, g_app.hFontBold);

    mk(9, L"BUTTON", L"Control PID de Cama Caliente (M304) y Autotune (M303 E-1)", BS_GROUPBOX, 0, rx, fy + 134, rw, 122, 0, g_app.hFontBold);
    mk(9, L"STATIC", L"Kp:", SS_LEFT, 0, rx + 14,  fy + 168, 30, 20, 0); mkEd(9, L"54.86",  rx + 46,  fy + 165, 82, SID_FW_BKP);
    mk(9, L"STATIC", L"Ki:", SS_LEFT, 0, rx + 144, fy + 168, 30, 20, 0); mkEd(9, L"10.06",  rx + 174, fy + 165, 82, SID_FW_BKI);
    mk(9, L"STATIC", L"Kd:", SS_LEFT, 0, rx + 272, fy + 168, 30, 20, 0); mkEd(9, L"199.38", rx + 304, fy + 165, 82, SID_FW_BKD);
    mk(9, L"STATIC", L"Autotune °C:", SS_LEFT, 0, rx + 14,  fy + 208, 88, 20, 0); mkEd(9, L"90", rx + 106, fy + 205, 64, SID_FW_AT_BTEMP);
    mk(9, L"STATIC", L"Ciclos:",      SS_LEFT, 0, rx + 186, fy + 208, 52, 20, 0); mkEd(9, L"8",  rx + 242, fy + 205, 52, SID_FW_AT_BCYC);
    mk(9, L"BUTTON", L"Ejecutar PID Autotune Cama", BS_PUSHBUTTON, 0, rx + 316, fy + 202, 260, 28, SID_BTN_AT_BED, g_app.hFontBold);

    mk(9, L"BUTTON", L"Perfiles Internos de Precalentamiento en Pantalla LCD (M145)", BS_GROUPBOX, 0, rx, fy + 268, rw, 114, 0, g_app.hFontBold);
    mk(9, L"STATIC", L"LCD Material 0 (PLA):", SS_LEFT, 0, rx + 14, fy + 302, 148, 20, 0);
    mk(9, L"STATIC", L"Boq:", SS_LEFT, 0, rx + 168, fy + 302, 34, 20, 0); mkEd(9, L"200", rx + 204, fy + 299, 64, SID_FW_L0_N);
    mk(9, L"STATIC", L"Cama:",SS_LEFT, 0, rx + 286, fy + 302, 42, 20, 0); mkEd(9, L"60",  rx + 332, fy + 299, 64, SID_FW_L0_B);
    mk(9, L"STATIC", L"Fan(0-255):",SS_LEFT,0,rx+412,fy+302,82,20,0);     mkEd(9, L"0",   rx + 498, fy + 299, 64, SID_FW_L0_F);
    mk(9, L"STATIC", L"LCD Material 1 (ABS):", SS_LEFT, 0, rx + 14, fy + 338, 148, 20, 0);
    mk(9, L"STATIC", L"Boq:", SS_LEFT, 0, rx + 168, fy + 338, 34, 20, 0); mkEd(9, L"236", rx + 204, fy + 335, 64, SID_FW_L1_N);
    mk(9, L"STATIC", L"Cama:",SS_LEFT, 0, rx + 286, fy + 338, 42, 20, 0); mkEd(9, L"95",  rx + 332, fy + 335, 64, SID_FW_L1_B);
    mk(9, L"STATIC", L"Fan(0-255):",SS_LEFT,0,rx+412,fy+338,82,20,0);     mkEd(9, L"0",   rx + 498, fy + 335, 64, SID_FW_L1_F);

    // ========================================================================
    // TAB 10: SONDA, GEOMETRIA, FADE HEIGHT, SKEW Y TEST M48
    // ========================================================================
    mk(10, L"BUTTON", L"Offset de Sonda CR-Touch (M851) y Offsets de Home (M206)", BS_GROUPBOX, 0, rx, fy, rw, 120, 0, g_app.hFontBold);
    mk(10, L"STATIC", L"Sonda M851  X:", SS_LEFT, 0, rx + 14,  fy + 34, 108, 20, 0); mkEd(10, L"-24.25", rx + 126, fy + 31, 80, SID_FW_PX);
    mk(10, L"STATIC", L"Y:",             SS_LEFT, 0, rx + 224, fy + 34, 22,  20, 0); mkEd(10, L"-15.00", rx + 248, fy + 31, 80, SID_FW_PY);
    mk(10, L"STATIC", L"Z:",             SS_LEFT, 0, rx + 346, fy + 34, 22,  20, 0); mkEd(10, L"0.00",   rx + 370, fy + 31, 80, SID_FW_PZ);
    mk(10, L"STATIC", L"Home  M206  X:", SS_LEFT, 0, rx + 14,  fy + 72, 108, 20, 0); mkEd(10, L"0.00",   rx + 126, fy + 69, 80, SID_FW_HOX);
    mk(10, L"STATIC", L"Y:",             SS_LEFT, 0, rx + 224, fy + 72, 22,  20, 0); mkEd(10, L"0.00",   rx + 248, fy + 69, 80, SID_FW_HOY);
    mk(10, L"STATIC", L"Z:",             SS_LEFT, 0, rx + 346, fy + 72, 22,  20, 0); mkEd(10, L"0.00",   rx + 370, fy + 69, 80, SID_FW_HOZ);

    mk(10, L"BUTTON", L"Compensación de Malla (M420) y Escuadra CNC / Skew (M852)", BS_GROUPBOX, 0, rx, fy + 132, rw, 134, 0, g_app.hFontBold);
    mk(10, L"BUTTON", L"Nivelación de malla activa (M420 S1)", BS_AUTOCHECKBOX, 0, rx + 14, fy + 162, 270, 22, SID_CHK_FW_MESH);
    mk(10, L"STATIC", L"Fade Height Z (mm, 0=sin desvanecer):", SS_LEFT, 0, rx + 294, fy + 164, 232, 20, 0);
    mkEd(10, L"10.00", rx + 530, fy + 161, 76, SID_FW_FADE);
    mk(10, L"STATIC", L"Skew XY (I):", SS_LEFT, 0, rx + 14,  fy + 206, 82, 20, 0); mkEd(10, L"0.00000", rx + 98,  fy + 203, 94, SID_FW_SKXY);
    mk(10, L"STATIC", L"Skew XZ (J):", SS_LEFT, 0, rx + 210, fy + 206, 82, 20, 0); mkEd(10, L"0.00000", rx + 294, fy + 203, 94, SID_FW_SKXZ);
    mk(10, L"STATIC", L"Skew YZ (K):", SS_LEFT, 0, rx + 406, fy + 206, 82, 20, 0); mkEd(10, L"0.00000", rx + 490, fy + 203, 94, SID_FW_SKYZ);
    mk(10, L"STATIC", L"Corrección geométrica de ortogonalidad de ejes (industrial CNC).", SS_LEFT, 0, rx + 14, fy + 236, 590, 20, 0);

    mk(10, L"BUTTON", L"Metrología: Test de Repetibilidad CR-Touch (M48)", BS_GROUPBOX, 0, rx, fy + 278, rw, 128, 0, g_app.hFontBold);
    mk(10, L"STATIC", L"Toques (P):", SS_LEFT, 0, rx + 14,  fy + 310, 74, 20, 0); mkEd(10, L"10",  rx + 92,  fy + 307, 52, SID_FW_M48_P);
    mk(10, L"STATIC", L"X:",          SS_LEFT, 0, rx + 158, fy + 310, 20, 20, 0); mkEd(10, L"110", rx + 180, fy + 307, 62, SID_FW_M48_X);
    mk(10, L"STATIC", L"Y:",          SS_LEFT, 0, rx + 256, fy + 310, 20, 20, 0); mkEd(10, L"110", rx + 278, fy + 307, 62, SID_FW_M48_Y);
    mk(10, L"BUTTON", L"Ejecutar Test M48", BS_PUSHBUTTON, 0, rx + 358, fy + 304, 180, 28, SID_BTN_RUN_M48, g_app.hFontBold);
    g_set.hLblM48 = mk(10, L"STATIC", L"Resultado M48: (aún sin ejecutar — ideal sigma < 0.008 mm)", SS_LEFT, 0, rx + 14, fy + 350, 596, 40, SID_LBL_M48_RES, g_app.hFontMono);

    // ========================================================================
    // TAB 11: SEGURIDAD, FILAMENTO, SISTEMA Y EEPROM
    // ========================================================================
    mk(11, L"BUTTON", L"Protecciones de Seguridad y Hardware (M211, M302, M412, M413)", BS_GROUPBOX, 0, rx, fy, rw, 166, 0, g_app.hFontBold);
    mk(11, L"BUTTON", L"Topes de Software Activos — evita chocar fuera de límites (M211 S1)", BS_AUTOCHECKBOX, 0, rx + 14, fy + 30, 560, 22, SID_CHK_FW_SOFTEND);
    mk(11, L"BUTTON", L"Proteger contra extrusión en frío (M302 P0)", BS_AUTOCHECKBOX, 0, rx + 14, fy + 62, 310, 22, SID_CHK_FW_COLD);
    mk(11, L"STATIC", L"Temp mín (°C):", SS_LEFT, 0, rx + 340, fy + 64, 102, 20, 0); mkEd(11, L"180", rx + 448, fy + 61, 70, SID_FW_COLDMIN);
    mk(11, L"BUTTON", L"Sensor de fin de filamento activado (M412 S1)",       BS_AUTOCHECKBOX, 0, rx + 14, fy + 94, 460, 22, SID_CHK_FW_FILSEN);
    mk(11, L"BUTTON", L"Recuperación tras corte de energía — PLR (M413 S1)", BS_AUTOCHECKBOX, 0, rx + 14, fy + 126, 460, 22, SID_CHK_FW_PLR);

    mk(11, L"BUTTON", L"Cambio de Filamento M600 (M603) y Temporizadores (M85 / M113)", BS_GROUPBOX, 0, rx, fy + 178, rw, 128, 0, g_app.hFontBold);
    mk(11, L"STATIC", L"Descarga M603 U (mm):", SS_LEFT, 0, rx + 14,  fy + 210, 165, 20, 0); mkEd(11, L"100.0", rx + 184, fy + 207, 86, SID_FW_UNLOADLEN);
    mk(11, L"STATIC", L"Carga M603 L (mm):",    SS_LEFT, 0, rx + 310, fy + 210, 150, 20, 0); mkEd(11, L"0.0",   rx + 466, fy + 207, 86, SID_FW_LOADLEN);
    mk(11, L"STATIC", L"Apagado inactividad motores M85 (s, 0=nunca):", SS_LEFT, 0, rx + 14, fy + 248, 300, 20, 0); mkEd(11, L"0", rx + 320, fy + 245, 76, SID_FW_STPTMO);
    mk(11, L"STATIC", L"Keepalive M113 (s):", SS_LEFT, 0, rx + 414, fy + 248, 124, 20, 0); mkEd(11, L"2", rx + 542, fy + 245, 56, SID_FW_KEEPALIVE);

    mk(11, L"BUTTON", L"Memoria EEPROM de la Impresora", BS_GROUPBOX, 0, rx, fy + 318, rw, 98, 0, g_app.hFontBold);
    mk(11, L"BUTTON", L"Guardar EEPROM (M500)",  BS_PUSHBUTTON, 0, rx + 14,  fy + 350, 146, 32, SID_BTN_EE_SAVE,  g_app.hFontBold);
    mk(11, L"BUTTON", L"Recargar (M501)",        BS_PUSHBUTTON, 0, rx + 168, fy + 350, 130, 32, SID_BTN_EE_LOAD);
    mk(11, L"BUTTON", L"Fábrica (M502)",         BS_PUSHBUTTON, 0, rx + 306, fy + 350, 130, 32, SID_BTN_EE_RESET);
    mk(11, L"BUTTON", L"Copiar M503",            BS_PUSHBUTTON, 0, rx + 444, fy + 350, 166, 32, SID_BTN_EE_COPY);

    // ========================================================================
    // TAB 12: ACERCA DE, COMUNIDAD GITHUB Y LICENCIA FREEWARE (Camilabs.io)
    // ========================================================================
    mk(12, L"BUTTON", tr(
       L"Camilabs.io — Software Comunitario Freeware para Ender 3 V3 SE",
       L"Camilabs.io — Community Freeware for Creality Ender 3 V3 SE"),
       BS_GROUPBOX, 0, rx, 10, rw, 178, 0, g_app.hFontBold);
    mk(12, L"STATIC", L"Ender 3 V3 SE — Camilabs.io", SS_LEFT, 0, rx + 18, 40, rw - 36, 26, 0, g_app.hFontBig);
    mk(12, L"STATIC", tr(
       L"Este programa es un FREEWARE gratuito, abierto y apoyado por la comunidad de GitHub\n"
       L"para el desarrollo, control avanzado y mejora continua de la impresora Creality Ender 3 V3 SE\n"
       L"y su firmware Marlin CNC.\n\n"
       L"Creado con el propósito de brindar herramientas de nivel industrial accesibles para todos los\n"
       L"makers, entusiastas y usuarios de la comunidad sin barreras ni costos ocultos.",
       L"This program is 100% FREEWARE, open and supported by the GitHub community\n"
       L"for the development, advanced CNC control, and continuous improvement of the Creality\n"
       L"Ender 3 V3 SE (C13 board / CH340 USB) and its Marlin firmware.\n\n"
       L"Built to bring industrial-grade control tools to every maker and community user worldwide,\n"
       L"completely free of charge and with zero hidden fees."),
       SS_LEFT, 0, rx + 18, 74, rw - 36, 104, 0, g_app.hFont);

    mk(12, L"BUTTON", tr(
       L"Licencia de Uso — Para la Gente y Por la Gente (PROHIBIDA SU VENTA)",
       L"Community License — For the People, By the People (NOT FOR SALE)"),
       BS_GROUPBOX, 0, rx, 200, rw, 290, 0, g_app.hFontBold);
    mk(12, L"EDIT", tr(
       L"LICENCIA COMUNITARIA FREEWARE — CAMILABS.IO\r\n"
       L"=====================================================================\r\n\r\n"
       L"1. SOFTWARE 100% GRATUITO (FREEWARE):\r\n"
       L"   Este software es de uso y distribución libre y gratuita, impulsado y apoyado\r\n"
       L"   por la comunidad de GitHub dedicada al desarrollo de la Ender 3 V3 SE.\r\n\r\n"
       L"2. PROHIBIDA SU VENTA O COMERCIALIZACIÓN:\r\n"
       L"   Queda estrictamente PROHIBIDO vender, revender, alquilar, cobrar por la descarga,\r\n"
       L"   incluir en paquetes pagos o lucrar de cualquier forma con este programa.\r\n"
       L"   Si pagaste por este software, solicita tu reembolso de inmediato.\r\n\r\n"
       L"3. PARA LA GENTE Y POR LA GENTE:\r\n"
       L"   Puedes compartirlo libremente con cualquier persona siempre que se entregue\r\n"
       L"   sin costo alguno y conservando este aviso de Camilabs.io y la comunidad de GitHub.",
       L"COMMUNITY FREEWARE LICENSE — CAMILABS.IO\r\n"
       L"=====================================================================\r\n\r\n"
       L"1. 100% FREE SOFTWARE (FREEWARE):\r\n"
       L"   This software is free to use, compile, and share, supported by the GitHub\r\n"
       L"   community dedicated to developing the Creality Ender 3 V3 SE.\r\n\r\n"
       L"2. STRICTLY NOT FOR SALE / NO COMMERCIALIZATION:\r\n"
       L"   It is strictly FORBIDDEN to sell, resell, rent, paywall, charge for downloads,\r\n"
       L"   or bundle this software commercially for profit.\r\n"
       L"   If you paid for this software, demand a refund immediately.\r\n\r\n"
       L"3. FOR THE PEOPLE, BY THE PEOPLE:\r\n"
       L"   You are free to share and build it for anyone at zero cost while keeping\r\n"
       L"   this Camilabs.io & GitHub community credit notice intact."),
       ES_MULTILINE | ES_READONLY | WS_VSCROLL, WS_EX_CLIENTEDGE,
       rx + 16, 228, rw - 32, 210, 0, g_app.hFontMono);
    mk(12, L"BUTTON", tr(L"Copiar Aviso de Licencia y Créditos", L"Copy License & Credits Notice"), BS_PUSHBUTTON, 0, rx + 16, 448, 260, 30, SID_BTN_ABOUT_COPY, g_app.hFontBold);

    // ========================================================================
    // BOTTOM ACTION BAR
    // ========================================================================
    int by = 576;
    mk(-1, L"BUTTON", tr(L"Restaurar Valores PC",   L"Reset PC Defaults"),   BS_PUSHBUTTON, 0, 244, by, 165, 32, SID_BTN_PC_RESET);
    mk(-1, L"BUTTON", tr(L"Aplicar",                L"Apply"),               BS_PUSHBUTTON, 0, 420, by, 110, 32, SID_BTN_PC_APPLY,      g_app.hFontBold);
    mk(-1, L"BUTTON", tr(L"Guardar y Cerrar",       L"Save & Close"),        BS_PUSHBUTTON, 0, 540, by, 180, 32, SID_BTN_PC_SAVE_CLOSE, g_app.hFontBold);

    mk(-1, L"BUTTON", tr(L"Leer Firmware (M503)",   L"Read Firmware (M503)"),BS_PUSHBUTTON, 0, 244, by, 175, 32, SID_BTN_FW_READ,        g_app.hFontBold);
    mk(-1, L"BUTTON", tr(L"Aplicar Pestaña (RAM)",  L"Apply Tab (RAM)"),     BS_PUSHBUTTON, 0, 428, by, 162, 32, SID_BTN_FW_APPLY_TAB,   g_app.hFontBold);
    mk(-1, L"BUTTON", tr(L"Guardar EEPROM (M500)",  L"Save EEPROM (M500)"),  BS_PUSHBUTTON, 0, 598, by, 168, 32, SID_BTN_FW_SAVE_EEPROM, g_app.hFontBold);

    mk(-1, L"BUTTON", tr(L"Cerrar",                 L"Close"),               BS_PUSHBUTTON, 0, 776, by, 94,  32, SID_BTN_CLOSE);
}

static LRESULT CALLBACK SettingsWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE:
        g_set.hwnd = hwnd;
        buildSettingsControls(hwnd);
        if (g_cfg.useEnglish) translateWindowChildren(hwnd);
        populateSettingsPcFieldsFromCfg(g_cfg);
        refreshSettingsFirmwareUI();
        switchSettingsTab(0);
        return 0;

    case WM_DRAWITEM: {
        const DRAWITEMSTRUCT* dis = (const DRAWITEMSTRUCT*)lParam;
        if (dis && dis->CtlID >= SID_TAB_BASE && dis->CtlID < SID_TAB_BASE + kSetTabCount) {
            int idx = (int)dis->CtlID - SID_TAB_BASE;
            bool active = (idx == g_set.activeTab);
            bool pressed = (dis->itemState & ODS_SELECTED) != 0;
            COLORREF bg = active ? g_cfg.colNavActiveBg : (pressed ? RGB(214, 224, 238) : RGB(240, 243, 248));
            COLORREF bd = active ? RGB(20, 82, 185) : RGB(194, 202, 214);
            COLORREF fg = active ? RGB(255, 255, 255) : RGB(32, 40, 52);

            HBRUSH br = CreateSolidBrush(bg);
            HPEN pn = CreatePen(PS_SOLID, 1, bd);
            HGDIOBJ ob = SelectObject(dis->hDC, br);
            HGDIOBJ op = SelectObject(dis->hDC, pn);
            RoundRect(dis->hDC, dis->rcItem.left, dis->rcItem.top, dis->rcItem.right, dis->rcItem.bottom, 5, 5);
            SelectObject(dis->hDC, ob);
            SelectObject(dis->hDC, op);
            DeleteObject(br);
            DeleteObject(pn);

            wchar_t txt[64] = {};
            GetWindowTextW(dis->hwndItem, txt, 64);
            SetBkMode(dis->hDC, TRANSPARENT);
            SetTextColor(dis->hDC, fg);
            HGDIOBJ of = SelectObject(dis->hDC, active ? g_app.hFontBold : g_app.hFont);
            RECT tr = { dis->rcItem.left + 10, dis->rcItem.top, dis->rcItem.right - 6, dis->rcItem.bottom };
            DrawTextW(dis->hDC, txt, -1, &tr, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
            SelectObject(dis->hDC, of);
            return TRUE;
        }
        if (dis && dis->CtlID >= SID_COL_BASE && dis->CtlID < SID_COL_BASE + 13) {
            int ci = (int)dis->CtlID - SID_COL_BASE;
            COLORREF col = g_set.editColors[ci];
            HBRUSH br = CreateSolidBrush(col);
            HPEN pn = CreatePen(PS_SOLID, 1, RGB(60, 68, 80));
            HGDIOBJ ob = SelectObject(dis->hDC, br);
            HGDIOBJ op = SelectObject(dis->hDC, pn);
            RoundRect(dis->hDC, dis->rcItem.left, dis->rcItem.top, dis->rcItem.right, dis->rcItem.bottom, 4, 4);
            SelectObject(dis->hDC, ob);
            SelectObject(dis->hDC, op);
            DeleteObject(br);
            DeleteObject(pn);

            // Auto black/white contrast label showing #RRGGBB
            double lum = 0.299 * GetRValue(col) + 0.587 * GetGValue(col) + 0.114 * GetBValue(col);
            SetBkMode(dis->hDC, TRANSPARENT);
            SetTextColor(dis->hDC, lum > 140.0 ? RGB(18, 22, 28) : RGB(255, 255, 255));
            HGDIOBJ of = SelectObject(dis->hDC, g_app.hFontMono);
            wchar_t hex[16];
            swprintf_s(hex, L"#%02X%02X%02X", GetRValue(col), GetGValue(col), GetBValue(col));
            RECT tr = dis->rcItem;
            DrawTextW(dis->hDC, hex, -1, &tr, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            SelectObject(dis->hDC, of);
            return TRUE;
        }
        break;
    }

    case WM_COMMAND: {
        int id = LOWORD(wParam);
        if (id >= SID_TAB_BASE && id < SID_TAB_BASE + kSetTabCount) {
            switchSettingsTab(id - SID_TAB_BASE);
            return 0;
        }
        if (id >= SID_COL_BASE && id < SID_COL_BASE + 13) {
            int ci = id - SID_COL_BASE;
            CHOOSECOLORW cc = {};
            cc.lStructSize = sizeof(cc);
            cc.hwndOwner = hwnd;
            cc.rgbResult = g_set.editColors[ci];
            cc.lpCustColors = g_set.customPalette;
            cc.Flags = CC_FULLOPEN | CC_RGBINIT;
            if (ChooseColorW(&cc)) {
                g_set.editColors[ci] = cc.rgbResult;
                InvalidateRect(GetDlgItem(hwnd, id), nullptr, TRUE);
            }
            return 0;
        }
        switch (id) {
        case SID_BTN_COL_CREALITY: {
            AppConfig def;
            g_set.editColors[0]  = def.colMeshFlat;
            g_set.editColors[1]  = def.colMeshRelFlat;
            g_set.editColors[2]  = def.colMeshSlopeSmall;
            g_set.editColors[3]  = def.colMeshSlopeBig;
            g_set.editColors[4]  = def.colMeshSel;
            g_set.editColors[5]  = def.colMeshBg;
            for (int i = 0; i < 6; ++i) InvalidateRect(GetDlgItem(hwnd, SID_COL_BASE + i), nullptr, TRUE);
            return 0;
        }
        case SID_BTN_PC_RESET:
            if (MessageBoxW(hwnd, L"¿Restaurar todos los ajustes del programa PC a sus valores iniciales?", APP_TITLE, MB_YESNO | MB_ICONQUESTION) == IDYES) {
                g_cfg = AppConfig();
                saveAppConfig(g_cfg);
                populateSettingsPcFieldsFromCfg(g_cfg);
                applyAppConfigToMainUI();
            }
            return 0;
        case SID_BTN_PC_APPLY: {
            bool oldEn = g_cfg.useEnglish;
            int keepTab = g_set.activeTab;
            readSettingsPcFieldsIntoCfg(g_cfg);
            saveAppConfig(g_cfg);
            applyAppConfigToMainUI();
            appendConsoleUI(tr(L"[Ajustes] Configuración del programa guardada y aplicada al instante.",
                               L"[Settings] Program configuration saved and applied immediately."));
            if (oldEn != g_cfg.useEnglish) {
                HWND parent = GetWindow(hwnd, GW_OWNER);
                DestroyWindow(hwnd);
                openSettingsWindow(parent ? parent : g_app.hwnd);
                if (g_set.hwnd) switchSettingsTab(keepTab);
            }
            return 0;
        }
        case SID_BTN_PC_SAVE_CLOSE:
            readSettingsPcFieldsIntoCfg(g_cfg);
            saveAppConfig(g_cfg);
            applyAppConfigToMainUI();
            appendConsoleUI(tr(L"[Ajustes] Configuración del programa guardada y aplicada.",
                               L"[Settings] Program configuration saved and applied."));
            DestroyWindow(hwnd);
            return 0;
        case SID_BTN_CLOSE:
            DestroyWindow(hwnd);
            return 0;

        case SID_BTN_DIAG_RUN:
            if (!g_app.connected.load()) {
                refreshSettingsSensorDiagUI();
            } else {
                enqueueCmd("M119", true, 3000);
                enqueueCmd("M105", false, 3000);
                enqueueCmd("M114", false, 3000);
                if (!g_app.telemetry.hxUnsupported) enqueueCmd("M8016", false, 2000);
                appendConsoleUI(L"[Sensores] Ejecutando diagnóstico completo (M119 + M105 + M114 + M8016)...");
            }
            return 0;
        case SID_BTN_TEST_SND1: playEventSound(ALERT_PRINT_DONE, false);  return 0;
        case SID_BTN_TEST_SND2: playEventSound(ALERT_UPLOAD_DONE, false); return 0;
        case SID_BTN_TEST_SND3: playEventSound(ALERT_PAUSE_STOP, false);  return 0;
        case SID_BTN_TEST_SND4: playEventSound(ALERT_ERROR_TEMP, false);  return 0;

        case SID_BTN_FW_READ:
            requestReadAllFirmwareParams();
            return 0;
        case SID_BTN_FW_APPLY_TAB:
            applyActiveFirmwareTabToPrinter();
            return 0;
        case SID_BTN_FW_SAVE_EEPROM:
        case SID_BTN_EE_SAVE:
            if (canSendFirmwareConfigNow()) {
                enqueueCmd("M500", true, 5000);
                appendConsoleUI(L"[EEPROM] Parámetros guardados permanentemente en memoria (M500).");
            }
            return 0;
        case SID_BTN_EE_LOAD:
            if (canSendFirmwareConfigNow()) {
                enqueueCmd("M501", true, 5000);
                enqueueCmd("M503", false, 6000);
            }
            return 0;
        case SID_BTN_EE_RESET:
            if (canSendFirmwareConfigNow()) {
                if (MessageBoxW(hwnd, L"¿Restaurar el firmware a valores de fábrica (M502)?\n(Esto NO guarda hasta que pulses M500.)", APP_TITLE, MB_YESNO | MB_ICONWARNING) == IDYES) {
                    enqueueCmd("M502", true, 5000);
                    enqueueCmd("M503", false, 6000);
                }
            }
            return 0;
        case SID_BTN_EE_COPY: {
            std::string rep;
            {
                std::lock_guard<std::mutex> lk(g_app.dataMutex);
                rep = g_fwCfg.rawM503;
            }
            if (rep.empty()) {
                MessageBoxW(hwnd, L"Primero pulsa 'Leer Firmware (M503)'.", APP_TITLE, MB_ICONINFORMATION);
                return 0;
            }
            std::wstring w = utf8ToWide(rep);
            if (OpenClipboard(hwnd)) {
                EmptyClipboard();
                HGLOBAL hg = GlobalAlloc(GMEM_MOVEABLE, (w.size() + 1) * sizeof(wchar_t));
                if (hg) {
                    memcpy(GlobalLock(hg), w.c_str(), (w.size() + 1) * sizeof(wchar_t));
                    GlobalUnlock(hg);
                    SetClipboardData(CF_UNICODETEXT, hg);
                }
                CloseClipboard();
                MessageBoxW(hwnd, L"Reporte completo M503 copiado al portapapeles.", APP_TITLE, MB_ICONINFORMATION);
            }
            return 0;
        }
        case SID_BTN_AT_NOZ:
            if (canSendFirmwareConfigNow()) {
                int tmp = std::clamp(setGetInt(SID_FW_AT_NTEMP, 235), 150, g_cfg.maxNozSafeC);
                int cyc = std::clamp(setGetInt(SID_FW_AT_NCYC, 8), 3, 15);
                wchar_t q[160];
                swprintf_s(q, L"¿Ejecutar PID Autotune Boquilla a %d °C (%d ciclos) y aplicar automáticamente (U1)?", tmp, cyc);
                if (MessageBoxW(hwnd, q, APP_TITLE, MB_YESNO | MB_ICONQUESTION) == IDYES) {
                    char c[64];
                    snprintf(c, sizeof(c), "M303 E0 S%d C%d U1", tmp, cyc);
                    enqueueCmd(c, true, 240000);
                    enqueueCmd("M503", false, 6000);
                }
            }
            return 0;
        case SID_BTN_AT_BED:
            if (canSendFirmwareConfigNow()) {
                int tmp = std::clamp(setGetInt(SID_FW_AT_BTEMP, 90), 40, g_cfg.maxBedSafeC);
                int cyc = std::clamp(setGetInt(SID_FW_AT_BCYC, 8), 3, 15);
                wchar_t q[160];
                swprintf_s(q, L"¿Ejecutar PID Autotune Cama a %d °C (%d ciclos) y aplicar automáticamente (U1)?", tmp, cyc);
                if (MessageBoxW(hwnd, q, APP_TITLE, MB_YESNO | MB_ICONQUESTION) == IDYES) {
                    char c[64];
                    snprintf(c, sizeof(c), "M303 E-1 S%d C%d U1", tmp, cyc);
                    enqueueCmd(c, true, 300000);
                    enqueueCmd("M503", false, 6000);
                }
            }
            return 0;
        case SID_BTN_ABOUT_COPY: {
            const wchar_t* lic =
                L"Ender 3 V3 SE — Camilabs.io\r\n"
                L"Freeware apoyado por la comunidad de GitHub para el desarrollo de la Ender 3 V3 SE.\r\n"
                L"PROHIBIDA SU VENTA: Este software es 100% gratuito, para la gente y por la gente.";
            if (OpenClipboard(hwnd)) {
                EmptyClipboard();
                size_t bytes = (wcslen(lic) + 1) * sizeof(wchar_t);
                HGLOBAL hg = GlobalAlloc(GMEM_MOVEABLE, bytes);
                if (hg) {
                    memcpy(GlobalLock(hg), lic, bytes);
                    GlobalUnlock(hg);
                    SetClipboardData(CF_UNICODETEXT, hg);
                }
                CloseClipboard();
                MessageBoxW(hwnd, L"Información y aviso de licencia de Camilabs.io copiados al portapapeles.", APP_TITLE, MB_ICONINFORMATION);
            }
            return 0;
        }
        case SID_BTN_RUN_M48:
            if (canSendFirmwareConfigNow()) {
                int p = std::clamp(setGetInt(SID_FW_M48_P, 10), 4, 25);
                double x = std::clamp(setGetDbl(SID_FW_M48_X, 110.0), 10.0, 190.0);
                double y = std::clamp(setGetDbl(SID_FW_M48_Y, 110.0), 10.0, 200.0);
                if (!g_app.homed) { enqueueCmd("G28", true, 30000); g_app.homed = true; }
                char c[64];
                snprintf(c, sizeof(c), "M48 P%d X%.1f Y%.1f V2", p, x, y);
                enqueueCmd(c, true, 90000);
                if (g_set.hLblM48) SetWindowTextW(g_set.hLblM48, L"Ejecutando test de repetibilidad M48 en el CR-Touch...");
            }
            return 0;
        }
        break;
    }

    case WM_CLOSE:
        DestroyWindow(hwnd);
        return 0;

    case WM_DESTROY:
        g_set.hwnd = nullptr;
        g_set.hLblFwBanner = nullptr;
        g_set.hLblDiag = nullptr;
        g_set.hLblM48 = nullptr;
        for (int t = 0; t < kSetTabCount; ++t) {
            g_set.hTabBtns[t] = nullptr;
            g_set.tabCtrls[t].clear();
        }
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static void registerSettingsWindowClass(HINSTANCE hInst) {
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = SettingsWndProc;
    wc.hInstance = hInst;
    wc.hIcon = LoadIconW(hInst, MAKEINTRESOURCEW(IDI_APP_ICON));
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    wc.lpszClassName = SETTINGS_WND_CLASS;
    RegisterClassExW(&wc);
}

static void openSettingsWindow(HWND hParent) {
    if (g_set.hwnd && IsWindow(g_set.hwnd)) {
        ShowWindow(g_set.hwnd, SW_RESTORE);
        SetForegroundWindow(g_set.hwnd);
        return;
    }
    RECT pr = {};
    GetWindowRect(hParent, &pr);
    RECT wr = { 0, 0, 882, 622 };
    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_VISIBLE;
    AdjustWindowRectEx(&wr, style, FALSE, 0);
    int w = wr.right - wr.left;
    int h = wr.bottom - wr.top;
    int x = pr.left + ((pr.right - pr.left) - w) / 2;
    int y = pr.top  + ((pr.bottom - pr.top) - h) / 2;
    if (x < 20) x = 20;
    if (y < 20) y = 20;

    CreateWindowExW(0, SETTINGS_WND_CLASS,
                    tr(L"Camilabs.io — Configuración Completa (Programa PC y Firmware CNC)",
                       L"Camilabs.io — Full Settings (PC Program & Marlin CNC Firmware)"),
                    style, x, y, w, h, hParent, nullptr, GetModuleHandleW(nullptr), nullptr);

    // If connected and idle, automatically fetch live M503 values once when opening!
    if (g_app.connected.load() && !g_fwCfg.loaded) {
        bool busy = g_app.uploading.load() || g_app.levelingInProgress.load();
        {
            std::lock_guard<std::mutex> lk(g_app.dataMutex);
            if (g_app.telemetry.printing) busy = true;
        }
        if (!busy) {
            enqueueCmd("M503", false, 6000);
            enqueueCmd("M211", false, 3000);
            enqueueCmd("M302", false, 3000);
        }
    }
}
