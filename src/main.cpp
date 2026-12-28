// Sonic 4 Physics Fix: runtime-only patch for Sonic the Hedgehog 4 Episode 1 (Steam).
// Loaded as a dinput8.dll proxy. Addresses and how they were found: docs/RESEARCH.md
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <d3d9.h>
#include <cstdint>
#include <cstdio>
#include <cstdarg>
#include <cstdlib>
#include <cstring>
#include <cmath>

// ---------------------------------------------------------------- game builds

struct Build {
    const char* name;
    uint8_t sha[32];
    // All values are virtual addresses for the preferred base 0x400000.
    uint32_t walkCall, walk;        // GmPlySeqMoveFunc -> GmPlySeqMoveWalk   (esi = player)
    uint32_t airCall, air;          //                  -> GmPlySeqMoveJump   (esi = player)
    uint32_t spinCall, spin;        //                  -> GmPlySeqMoveSpin   (esi = player)
    uint32_t inputJmp, input;       // tail jump to the user input check      (eax = player)
    uint32_t homingCall, homing;    // gmPlySeqCheckHoming                    (eax = player)
    uint32_t fallSlot[2], fall;     // GmPlySeqInitFall in the state tables   (cdecl)
    uint32_t homingSpeed;           // double 61440.0, read only by gmPlySeqHomingMain
    uint32_t params;                // g_gm_player_parameter
    uint32_t keyRight, keyLeft;     // GmPlayerKeyCheckWalkRight/Left         (eax = player)
    uint32_t actionChange, setAtk;  // (eax = player, stack = action), (eax = player)
    uint32_t presentCall, present;  // the single call that presents a frame  (cdecl)
    uint32_t device;                // IDirect3DDevice9*
};

static const Build kBuilds[] = {
    { "Sonic_vis.exe",
      { 0x0F,0x3E,0x88,0xA2,0x1F,0x6A,0xF4,0xB9,0x77,0xB1,0x82,0x5E,0x1D,0xAD,0x1B,0x25,
        0x08,0x67,0x37,0xA9,0x69,0xDE,0xF1,0xEE,0x03,0x09,0x4A,0x2A,0x40,0xC9,0xAF,0x2B },
      0x4EB806,0x4E9370, 0x4EB840,0x4E8B80, 0x4EB89E,0x4E8420, 0x4EC211,0x4EBF80, 0x4EC07E,0x4E7250,
      { 0x580278,0x5803A0 },0x4EAD70, 0x594918, 0x580DB0, 0x4F18E0,0x4F1940, 0x4F2650,0x4F38B0,
      0x4AEBBB,0x452A60, 0x5CFF3C },
    { "Sonic_xp.exe",
      { 0x4E,0x17,0x87,0x43,0xFC,0x7F,0x8A,0xFB,0x99,0x1E,0x87,0xF6,0x01,0xAE,0x84,0x0F,
        0xB9,0xDF,0x5F,0xC9,0x4C,0xD8,0x27,0x53,0x86,0x57,0x98,0x9C,0xA6,0xA5,0xF2,0xC6 },
      0x4EB6C6,0x4E9230, 0x4EB700,0x4E8A40, 0x4EB75E,0x4E82E0, 0x4EC0D1,0x4EBE40, 0x4EBF3E,0x4E7110,
      { 0x580268,0x580390 },0x4EAC30, 0x594908, 0x580DA0, 0x4F17B0,0x4F1810, 0x4F2520,0x4F3780,
      0x4AEAFB,0x452A60, 0x5CFF3C },
};

static const Build* gB;
static uintptr_t gDelta;      // ASLR slide
static char gDir[MAX_PATH];

template <class T = void*> static T At(uint32_t va) { return (T)(va + gDelta); }

static void Log(const char* fmt, ...) {
    char path[MAX_PATH];
    _snprintf_s(path, _TRUNCATE, "%sS4PhysicsFix.log", gDir);
    static bool started;
    FILE* f = nullptr;
    if (fopen_s(&f, path, started ? "a" : "w") || !f) return;
    started = true;
    va_list a; va_start(a, fmt); vfprintf(f, fmt, a); va_end(a);
    fputc('\n', f); fclose(f);
}

// -------------------------------------------------------------------- player

// 4096 = 1 pixel per frame
static int Fx(double v) { return (int)lround(v * 4096.0); }
struct Player { uint8_t raw[0x18C0]; };
template <class T = int> static T& F(Player* p, int off) { return *(T*)(p->raw + off); }

enum {
    oDirZ = 0x58, oDisp = 0x3C, oPosX = 0x68, oPosY = 0x6C, oSpdX = 0xB0, oSpdY = 0xB4, oSpdM = 0xE0,
    oSlope = 0xE8, oSlopeMax = 0xEC, oChar = 0x1660, oState = 0x166C, oPrevState = 0x1670,
    oFlag = 0x1678, oSpdMax = 0x16EC, oSpdDec = 0x16F0, oNoDecel = 0x16E4, oSpinDec = 0x1700,
    oAirMax = 0x1728, oTarget = 0x17C0, oKeys = 0x18AC
};
enum { stSpin = 10, stHoming = 19, stSpipe = 37 };
static const uint32_t kPinball = 0x20000;

// -------------------------------------------------------------------- config

enum HomingMode { HomingNormal, HomingWeak, HomingOff };
struct Config {
    bool inertia, keepSpeed, rolling, runSlope, rollFall, airDash, overlay;
    int airDecel, friction, rollFriction, rollBrake, slopeDown, slopeUp, rollMax, slopeRun;
    double weakSpeed, weakRange;
    HomingMode homing;
    int keyOverlay, keyReload;
};
static Config gC;

static double IniD(const char* s, const char* k, double def, double lo, double hi) {
    char path[MAX_PATH], buf[64];
    _snprintf_s(path, _TRUNCATE, "%sS4PhysicsFix.ini", gDir);
    GetPrivateProfileStringA(s, k, "", buf, sizeof buf, path);
    char* end; double v = strtod(buf, &end);
    if (end == buf) return def;
    if (!(v >= lo && v <= hi)) { Log("config: [%s] %s=%s out of range, using %g", s, k, buf, def); return def; }
    return v;
}
static bool IniB(const char* s, const char* k, bool def) { return IniD(s, k, def, 0, 1) != 0; }

static bool Write(void* dst, const void* src, size_t n) {
    DWORD old;
    if (!VirtualProtect(dst, n, PAGE_EXECUTE_READWRITE, &old)) return false;
    memcpy(dst, src, n);
    VirtualProtect(dst, n, old, &old);
    FlushInstructionCache(GetCurrentProcess(), dst, n);
    return true;
}

static void LoadConfig() {
    Config c{};
    bool on = IniB("Mod", "Enabled", true);
    c.inertia    = on && IniB("Inertia", "Enabled", true);
    c.keepSpeed  = c.inertia && IniB("Inertia", "KeepSpeedAboveMax", true);
    c.airDecel   = Fx(IniD("Inertia", "AirReleaseDecel", 0, 0, 4));
    c.friction   = Fx(IniD("Inertia", "GroundFriction", 0.046875, 0, 4));
    c.rolling    = on && IniB("Rolling", "Enabled", true);
    c.rollFriction = Fx(IniD("Rolling", "Friction", 0.0234375, 0, 4));
    c.rollBrake  = Fx(IniD("Rolling", "Brake", 0.125, 0, 4));
    c.slopeDown  = Fx(IniD("Rolling", "SlopeDown", 0.3125, 0, 4));
    c.slopeUp    = Fx(IniD("Rolling", "SlopeUp", 0.078125, 0, 4));
    c.rollMax    = Fx(IniD("Rolling", "MaxSpeed", 15, 1, 15));
    c.runSlope   = on && IniB("RunSlope", "Enabled", true);
    c.slopeRun   = Fx(IniD("RunSlope", "Slope", 0.125, 0, 4));
    c.rollFall   = on && IniB("RollOffLedge", "Enabled", true);
    c.weakSpeed  = IniD("Homing", "WeakSpeed", 9, 1, 15);
    c.weakRange  = IniD("Homing", "WeakRange", 96, 0, 192);
    c.airDash    = !on || IniB("Homing", "AirDash", true);
    c.overlay    = IniB("Overlay", "Visible", false);
    c.keyOverlay = (int)IniD("Keys", "Overlay", VK_F8, 1, 254);
    c.keyReload  = (int)IniD("Keys", "Reload", VK_F9, 1, 254);

    char path[MAX_PATH], m[16];
    _snprintf_s(path, _TRUNCATE, "%sS4PhysicsFix.ini", gDir);
    GetPrivateProfileStringA("Homing", "Mode", "normal", m, sizeof m, path);
    c.homing = HomingNormal;
    if (on) {
        if (!_stricmp(m, "weak")) c.homing = HomingWeak;
        else if (!_stricmp(m, "off")) c.homing = HomingOff;
        else if (_stricmp(m, "normal")) Log("config: unknown [Homing] Mode=%s, using normal", m);
    }
    gC = c;

    double speed = c.homing == HomingWeak ? c.weakSpeed * 4096.0 : 61440.0;
    if (*At<double*>(gB->homingSpeed) != speed) Write(At(gB->homingSpeed), &speed, sizeof speed);
    Log("config: inertia=%d rolling=%d runSlope=%d rollFall=%d homing=%d airDash=%d",
        c.inertia, c.rolling, c.runSlope, c.rollFall, c.homing, c.airDash);
}

// ------------------------------------------------- calls with game conventions

static void CallEsi(uint32_t va, Player* p) {
    void* fn = At(va);
    __asm { pushad
            mov esi, p
            call fn
            popad }
}
static int CallEax(uint32_t va, Player* p) {
    void* fn = At(va); int r;
    __asm { pushad
            mov eax, p
            call fn
            mov r, eax
            popad }
    return r;
}
static void ActionChange(Player* p, int act) {
    void* fn = At(gB->actionChange);
    __asm { pushad
            push act
            mov eax, p
            call fn
            add esp, 4
            popad }
}

static int Down(int v, int d) { return v > 0 ? (v > d ? v - d : 0) : (v < -d ? v + d : 0); }
// Characters 0/1 are Sonic/Super Sonic, 3/4 the same in pinball areas. 2 is the special stage, 5/6 the mine cart.
static bool Normal(Player* p) { int c = F<uint8_t>(p, oChar); return c == 0 || c == 1 || c == 3 || c == 4; }
static const int32_t* Param(Player* p) { return At<const int32_t*>(gB->params + F<uint8_t>(p, oChar) * 0x68); }

// ------------------------------------------------------------------ movement

static void __cdecl OnWalk(Player* p) {
    if (!Normal(p)) { CallEsi(gB->walk, p); return; }

    // Replace the slope factor only when it holds the stock value or the one set here.
    static int applied = -1;
    int stock = Param(p)[10];                    // spd_slope at +0x28
    int& slope = F(p, oSlope);
    if (slope == applied) slope = stock;
    // Downhill only: the game's running acceleration (0.035) is too low to climb against a stronger slope.
    int m = F(p, oSpdM), dir = F<int16_t>(p, oDirZ);
    if (gC.runSlope && slope == stock && ((m > 0 && dir > 0) || (m < 0 && dir < 0)))
        slope = applied = max(stock, gC.slopeRun);

    if (!gC.inertia) { CallEsi(gB->walk, p); return; }

    bool held = CallEax(gB->keyRight, p) || CallEax(gB->keyLeft, p);
    int before = F(p, oSpdM), dec = F(p, oSpdDec);
    int fr = MulDiv(dec, gC.friction, 1024);     // keeps the game's own scaling (Super Sonic, speed shoes)
    if (!held) F(p, oSpdDec) = fr;
    CallEsi(gB->walk, p);
    F(p, oSpdDec) = dec;

    if (!gC.keepSpeed || abs(before) <= F(p, oSpdMax)) return;
    int after = F(p, oSpdM);
    if (held) {
        bool forward = before > 0 ? CallEax(gB->keyRight, p) != 0 : CallEax(gB->keyLeft, p) != 0;
        if (forward && abs(after) < abs(before)) F(p, oSpdM) = before;
    } else {
        bool steep = ((F<uint16_t>(p, oDirZ) + 0x2000) & 0xFF00) > 0x4000;  // the game skips friction here
        int want = steep || F(p, oNoDecel) ? before : Down(before, fr);
        if (abs(after) < abs(want)) F(p, oSpdM) = want;
    }
}

static void __cdecl OnAir(Player* p) {
    int before = F(p, oSpdX);
    CallEsi(gB->air, p);
    if (!gC.inertia || !Normal(p)) return;
    bool right = CallEax(gB->keyRight, p) != 0, left = CallEax(gB->keyLeft, p) != 0;
    int after = F(p, oSpdX);
    if (!right && !left) {
        int start = gC.keepSpeed ? before : max(-F(p, oAirMax), min(F(p, oAirMax), before));
        F(p, oSpdX) = F(p, oNoDecel) ? start : Down(start, gC.airDecel);
    } else if (gC.keepSpeed && abs(before) > F(p, oAirMax) && (before > 0 ? right : !right)) {
        if (abs(after) < abs(before)) F(p, oSpdX) = before;
    }
}

static void __cdecl OnSpin(Player* p) {
    if (!gC.rolling || !Normal(p) || F(p, oState) == stSpipe) { CallEsi(gB->spin, p); return; }
    int v = F(p, oSpdM), dec = F(p, oSpinDec);
    int keys = F<uint8_t>(p, oKeys);
    bool with = (v > 0 && keys & 8) || (v < 0 && keys & 4);
    bool against = !with && ((v > 0 && keys & 4) || (v < 0 && keys & 8));
    // The game halves the value when holding forward and doubles it with no input.
    F(p, oSpinDec) = with ? gC.rollFriction * 2 : against ? gC.rollFriction + gC.rollBrake : gC.rollFriction / 2;
    CallEsi(gB->spin, p);
    F(p, oSpinDec) = dec;
    if (F(p, oNoDecel)) return;                  // the game turned slopes off for this frame
    v = F(p, oSpdM);
    bool slopeRight = F<int16_t>(p, oDirZ) > 0;  // positive angle accelerates to the right
    F(p, oSlope) = (v > 0) == slopeRight ? gC.slopeDown : gC.slopeUp;
    F(p, oSlopeMax) = max(gC.rollMax, Param(p)[11]);
}

static void __cdecl OnInitFall(Player* p) {
    At<void(__cdecl*)(Player*)>(gB->fall)(p);
    if (!gC.rollFall || F(p, oPrevState) != stSpin || F<uint32_t>(p, oFlag) & kPinball) return;
    ActionChange(p, 39);                         // same ball action the jump uses
    F(p, oDisp) |= 4;
    CallEax(gB->setAtk, p);
}

// -------------------------------------------------------------------- homing

static struct { int spdM, spdX, spdY, state; uint16_t dir; DWORD tick; } gSnap;

static void __cdecl OnInput(Player* p) {
    gSnap = { F(p, oSpdM), F(p, oSpdX), F(p, oSpdY), F(p, oState), F<uint16_t>(p, oDirZ), GetTickCount() };
    Player*& t = F<Player*>(p, oTarget);
    if (!t || F(p, oState) == stHoming) return;
    if (gC.homing == HomingOff) t = nullptr;
    else if (gC.homing == HomingWeak) {
        double dx = (F(t, oPosX) - F(p, oPosX)) / 4096.0, dy = (F(t, oPosY) - F(p, oPosY)) / 4096.0;
        if (dx * dx + dy * dy > gC.weakRange * gC.weakRange) t = nullptr;
    }
}
static int __cdecl OnCheckHoming(Player* p) {
    if (!gC.airDash && !F<Player*>(p, oTarget)) return 0;
    return CallEax(gB->homing, p);
}

static void* gInputOrig;
static __declspec(naked) void WalkThunk() { __asm { push esi
    call OnWalk
    add esp, 4
    ret } }
static __declspec(naked) void AirThunk() { __asm { push esi
    call OnAir
    add esp, 4
    ret } }
static __declspec(naked) void SpinThunk() { __asm { push esi
    call OnSpin
    add esp, 4
    ret } }
static __declspec(naked) void HomingThunk() { __asm { push eax
    call OnCheckHoming
    add esp, 4
    ret } }
static __declspec(naked) void InputThunk() { __asm { push eax
    push eax
    call OnInput
    add esp, 4
    pop eax
    jmp gInputOrig } }

// ------------------------------------------------------------------- overlay

struct Font : IUnknown {  // the start of ID3DXFont, in d3dx9core.h order
    virtual HRESULT __stdcall GetDevice(void**) = 0;
    virtual HRESULT __stdcall GetDescA(void*) = 0;
    virtual HRESULT __stdcall GetDescW(void*) = 0;
    virtual BOOL __stdcall GetTextMetricsA_(void*) = 0;
    virtual BOOL __stdcall GetTextMetricsW_(void*) = 0;
    virtual HDC __stdcall GetDC_() = 0;
    virtual HRESULT __stdcall GetGlyphData(UINT, void**, RECT*, POINT*) = 0;
    virtual HRESULT __stdcall PreloadCharacters(UINT, UINT) = 0;
    virtual HRESULT __stdcall PreloadGlyphs(UINT, UINT) = 0;
    virtual HRESULT __stdcall PreloadTextA(LPCSTR, INT) = 0;
    virtual HRESULT __stdcall PreloadTextW(LPCWSTR, INT) = 0;
    virtual INT __stdcall TextA_(void*, LPCSTR, INT, RECT*, DWORD, D3DCOLOR) = 0;
    virtual INT __stdcall TextW_(void*, LPCWSTR, INT, RECT*, DWORD, D3DCOLOR) = 0;
    virtual HRESULT __stdcall OnLostDevice() = 0;
    virtual HRESULT __stdcall OnResetDevice() = 0;
};
static Font* gFont;
static DWORD gReloadTick;

static const char* StateName(int s) {
    static const char* n[] = { "stand","walk","turn","look up","look up","look up","crouch","crouch","crouch","brake",
        "ROLL","spindash charge","spindash","stagger","stagger","stagger","fall","JUMP","push","HOMING","homing bounce",
        "air dash","damage","death" };
    return s >= 0 && s < (int)_countof(n) ? n[s] : "gimmick";
}

static bool Pressed(int vk, bool& was) {
    bool d = (GetAsyncKeyState(vk) & 0x8000) != 0, hit = d && !was;
    was = d; return hit;
}

static void Frame(IDirect3DDevice9* d) {
    DWORD pid = 0; GetWindowThreadProcessId(GetForegroundWindow(), &pid);
    if (pid == GetCurrentProcessId()) {
        static bool k1, k2;
        if (Pressed(gC.keyReload, k1)) { bool o = gC.overlay; LoadConfig(); gC.overlay = o; gReloadTick = GetTickCount(); }
        if (Pressed(gC.keyOverlay, k2)) gC.overlay = !gC.overlay;
    }
    bool note = gReloadTick && GetTickCount() - gReloadTick < 1500;
    if (!gC.overlay && !note) return;
    if (!gFont) {
        static bool tried; if (tried) return; tried = true;
        typedef HRESULT(__stdcall* Create)(void*, INT, UINT, UINT, UINT, BOOL, DWORD, DWORD, DWORD, DWORD, LPCSTR, Font**);
        HMODULE m = GetModuleHandleA("d3dx9_41.dll");
        Create c = m ? (Create)GetProcAddress(m, "D3DXCreateFontA") : nullptr;
        if (!c || FAILED(c(d, 20, 0, FW_BOLD, 1, FALSE, DEFAULT_CHARSET, 0, ANTIALIASED_QUALITY, 0, "Consolas", &gFont))) {
            Log("overlay: cannot create font"); gFont = nullptr; return;
        }
    }
    char t[400]; int n = 0;
    if (gC.overlay) {
        static const char* hm[] = { "normal", "weak", "off" };
        bool live = GetTickCount() - gSnap.tick < 250;
        if (live) n = _snprintf_s(t, _TRUNCATE,
            "ground %6.2f\nair x  %6.2f\nair y  %6.2f\nangle  %6.1f\nstate  %s (%d)\n",
            gSnap.spdM / 4096.0, gSnap.spdX / 4096.0, gSnap.spdY / 4096.0,
            (int16_t)gSnap.dir * 360.0 / 65536.0, StateName(gSnap.state), gSnap.state);
        else n = _snprintf_s(t, _TRUNCATE, "player inactive\n");
        n += _snprintf_s(t + n, sizeof t - n, _TRUNCATE, "inertia %d roll %d slope %d ball %d homing %s dash %d\n",
            gC.inertia, gC.rolling, gC.runSlope, gC.rollFall, hm[gC.homing], gC.airDash);
    }
    if (note) _snprintf_s(t + n, sizeof t - n, _TRUNCATE, "config reloaded");

    // The game may leave another render target or viewport bound when it presents.
    IDirect3DSurface9 *back = nullptr, *prev = nullptr;
    D3DVIEWPORT9 vp;
    HRESULT hb = d->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &back);
    if (FAILED(hb)) return;
    d->GetViewport(&vp);
    d->GetRenderTarget(0, &prev);
    bool other = prev != back;
    if (other) d->SetRenderTarget(0, back);
    D3DSURFACE_DESC bd; back->GetDesc(&bd);
    D3DVIEWPORT9 full = { 0, 0, bd.Width, bd.Height, 0, 1 };
    IDirect3DStateBlock9* saved = nullptr;
    d->CreateStateBlock(D3DSBT_ALL, &saved);
    d->SetViewport(&full);
    // ID3DXFont leaves these alone, so the game's values would clip or hide the text.
    d->SetRenderState(D3DRS_ZENABLE, D3DZB_FALSE);
    d->SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE);
    HRESULT hs = d->BeginScene();
    gFont->OnResetDevice();
    RECT box = { 0, 0, 0, 0 };
    gFont->TextA_(nullptr, t, -1, &box, DT_CALCRECT, 0);
    D3DRECT panel = { 8, 114, 24 + box.right, 126 + box.bottom };
    d->Clear(1, &panel, D3DCLEAR_TARGET, 0xFF101820, 1, 0);
    RECT s = { 17, 121, 900, 500 }, r = { 16, 120, 900, 500 };
    gFont->TextA_(nullptr, t, -1, &s, DT_NOCLIP, 0xFF000000);
    gFont->TextA_(nullptr, t, -1, &r, DT_NOCLIP, 0xFFFFFFFF);
    if (SUCCEEDED(hs)) d->EndScene();
    gFont->OnLostDevice();  // hold nothing between frames, so the game can reset the device freely
    if (saved) { saved->Apply(); saved->Release(); }
    if (other) d->SetRenderTarget(0, prev);
    d->SetViewport(&vp);
    back->Release(); if (prev) prev->Release();
}

static void __cdecl OnPresent() {
    if (IDirect3DDevice9* d = *At<IDirect3DDevice9**>(gB->device)) Frame(d);
    At<void(__cdecl*)()>(gB->present)();
}

// ------------------------------------------------------------- version check

static bool Sha256File(const wchar_t* path, uint8_t out[32]) {
    static const uint32_t K[64] = {
        0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
        0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
        0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
        0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2 };
    uint32_t h[8] = { 0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19 };
    HANDLE f = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    if (f == INVALID_HANDLE_VALUE) return false;
    DWORD n = GetFileSize(f, nullptr), got = 0;
    if (n == INVALID_FILE_SIZE || n > 64u << 20) { CloseHandle(f); return false; }
    size_t total = ((size_t)n + 9 + 63) / 64 * 64;
    uint8_t* b = (uint8_t*)calloc(total, 1);
    bool ok = b && ReadFile(f, b, n, &got, nullptr) && got == n;
    CloseHandle(f);
    if (!ok) { free(b); return false; }
    b[n] = 0x80;
    for (int i = 0; i < 8; i++) b[total - 1 - i] = (uint8_t)(((uint64_t)n * 8) >> (8 * i));
    for (size_t o = 0; o < total; o += 64) {
        uint32_t w[64], s[8];
        for (int i = 0; i < 16; i++) w[i] = _byteswap_ulong(*(uint32_t*)(b + o + i * 4));
        for (int i = 16; i < 64; i++) w[i] = w[i-16] + w[i-7] + (_rotr(w[i-15],7) ^ _rotr(w[i-15],18) ^ (w[i-15] >> 3))
                                                   + (_rotr(w[i-2],17) ^ _rotr(w[i-2],19) ^ (w[i-2] >> 10));
        memcpy(s, h, sizeof s);
        for (int i = 0; i < 64; i++) {
            uint32_t t1 = s[7] + (_rotr(s[4],6) ^ _rotr(s[4],11) ^ _rotr(s[4],25)) + ((s[4] & s[5]) ^ (~s[4] & s[6])) + K[i] + w[i];
            uint32_t t2 = (_rotr(s[0],2) ^ _rotr(s[0],13) ^ _rotr(s[0],22)) + ((s[0] & s[1]) ^ (s[0] & s[2]) ^ (s[1] & s[2]));
            memmove(s + 1, s, 28); s[4] += t1; s[0] = t1 + t2;
        }
        for (int i = 0; i < 8; i++) h[i] += s[i];
    }
    free(b);
    for (int i = 0; i < 8; i++) *(uint32_t*)(out + i * 4) = _byteswap_ulong(h[i]);
    return true;
}

static bool SiteOk(uint32_t site, uint8_t op, uint32_t target) {
    uint8_t* s = At<uint8_t*>(site);
    if (*s == op && s + 5 + *(int32_t*)(s + 1) == At<uint8_t*>(target)) return true;
    Log("check: unexpected code at %08X (another mod?)", site);
    return false;
}
static bool Redirect(uint32_t site, void* to) {
    uint8_t* s = At<uint8_t*>(site);
    int32_t rel = (int32_t)((uint8_t*)to - (s + 5));
    return Write(s + 1, &rel, 4);
}

static void Install() {
    wchar_t exe[MAX_PATH]; GetModuleFileNameW(nullptr, exe, MAX_PATH);
    uint8_t sha[32];
    if (!Sha256File(exe, sha)) { Log("cannot read the exe, changing nothing"); return; }
    for (const Build& b : kBuilds) if (!memcmp(b.sha, sha, 32)) gB = &b;
    if (!gB) {
        char hex[65]; for (int i = 0; i < 32; i++) sprintf_s(hex + i * 2, 3, "%02X", sha[i]);
        Log("unknown game version, changing nothing. SHA-256 %s", hex); return;
    }
    gDelta = (uintptr_t)GetModuleHandleW(nullptr) - 0x400000;

    // Check every site first so that a mismatch leaves the game completely untouched.
    bool ok = SiteOk(gB->walkCall, 0xE8, gB->walk) & SiteOk(gB->airCall, 0xE8, gB->air)
            & SiteOk(gB->spinCall, 0xE8, gB->spin) & SiteOk(gB->homingCall, 0xE8, gB->homing)
            & SiteOk(gB->inputJmp, 0xE9, gB->input) & SiteOk(gB->presentCall, 0xE8, gB->present);
    for (uint32_t s : gB->fallSlot) ok &= *At<void**>(s) == At(gB->fall);
    const int32_t* t = At<const int32_t*>(gB->params);
    ok &= *At<double*>(gB->homingSpeed) == 61440.0 && t[0] == 145 && t[1] == 36864 && t[10] == 192 && t[11] == 53248;
    if (!ok) { Log("game memory does not match, changing nothing"); gB = nullptr; return; }

    LoadConfig();
    gInputOrig = At(gB->input);
    void* fall = (void*)&OnInitFall;
    ok = Redirect(gB->walkCall, (void*)&WalkThunk) & Redirect(gB->airCall, (void*)&AirThunk)
       & Redirect(gB->spinCall, (void*)&SpinThunk) & Redirect(gB->homingCall, (void*)&HomingThunk)
       & Redirect(gB->inputJmp, (void*)&InputThunk) & Redirect(gB->presentCall, (void*)&OnPresent)
       & Write(At(gB->fallSlot[0]), &fall, 4) & Write(At(gB->fallSlot[1]), &fall, 4);

    Log("%s recognized, slide %08X, patch %s", gB->name, (unsigned)gDelta, ok ? "active" : "FAILED (some writes did not go through)");
}

// -------------------------------------------------------------- dinput8 proxy

extern "C" HRESULT WINAPI Proxy_DirectInput8Create(HINSTANCE inst, DWORD ver, REFIID iid, void** out, IUnknown* outer) {
    typedef HRESULT(WINAPI* Fn)(HINSTANCE, DWORD, REFIID, void**, IUnknown*);
    static Fn real;
    if (!real) {
        wchar_t path[MAX_PATH]; UINT n = GetSystemDirectoryW(path, MAX_PATH);
        if (n && n < MAX_PATH - 16) {
            wcscat_s(path, L"\\dinput8.dll");
            if (HMODULE m = LoadLibraryW(path)) real = (Fn)GetProcAddress(m, "DirectInput8Create");
        }
        if (!real) return E_FAIL;
    }
    return real(inst, ver, iid, out, outer);
}

BOOL WINAPI DllMain(HINSTANCE inst, DWORD reason, void*) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(inst);
        GetModuleFileNameA(inst, gDir, MAX_PATH);
        if (char* s = strrchr(gDir, '\\')) s[1] = 0;
        Install();
    }
    return TRUE;
}
