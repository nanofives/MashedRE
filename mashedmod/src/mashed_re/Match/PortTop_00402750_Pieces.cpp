// PORT-TOP-04E (L-96 top-down lane): the callees the matched 0x00402750 AppInitialiseOnBootup (Match/PortTop_00402750.cpp)
// binds that are not matched exe bodies. EXE ONLY, reached only on the MASHED_ORIG_TOP path. Not bodies of these RVAs.
//
//  - hand pieces: HandTop_InitRest (exe_main.cpp) split at 0x00402750's call points. Each original callee doing a job
//    the hand init does is bound to the one piece doing it; the five pieces run in the hand init's order.
//  - piz file system: 0x004b6540 / 0x004b6560 (file system setup) and the mount / unmount wrappers 0x00495280 /
//    0x004952f0 on the exe's piz reader (Piz/PizReader.h). The mount opens the archive the original opens (path
//    "d:\toastart\..." -> "original/toastart/...") and keeps it on a mount stack; the unmount closes the newest one.
//  - stand-ins: the loaders not moved yet. Each logs its first call and returns 0, which leaves the original global
//    it would write at 0, the hand path's value (0x007f09e4, 0x007f0a30, 0x008aa318 / 0x008aa314, 0x00636ac8).
//  - 0x004caea0: a stand-in device whose SetRenderState slot (vtable +0xe4) records the two calls and does not reach
//    the exe's D3D9 device (librw keeps its own render-state cache for that device).
// Evidence: verify/porttop_20261108/RESULT_PORT-TOP-04E.md.
#ifdef MASHED_STANDALONE
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>

#include "../Piz/PizReader.h"

namespace {
void Log04E(const char* fmt, ...) {
    if (std::FILE* f = std::fopen("mashed_re.log", "a")) {
        va_list ap;
        va_start(ap, fmt);
        std::fputs("[ORIG_TOP] ", f);
        std::vfprintf(f, fmt, ap);
        std::fputc('\n', f);
        va_end(ap);
        std::fclose(f);
    }
}
void StandInLog(const char* rva, const char* job, int* once) {
    if (*once) return;
    *once = 1;
    Log04E("rva %s: stand-in, not run (%s) (PORT-TOP-04E)", rva, job);
}
void* Hinst() { return *reinterpret_cast<void* volatile*>(0x007e9580u); }

// ---- piz file system ----
struct Mount {
    char orig[128];
    char path[300];
    std::unique_ptr<mashed_re::Piz::Archive> arc;
};
constexpr int kMaxMounts = 8;
Mount s_mounts[kMaxMounts];
int s_mountTop = 0;
int s_pizMode = -1;
void* s_pizIdle = nullptr;
int s_pizIdleArg = 0;

// "d:\toastart\common\font36.piz" -> "original/toastart/common/font36.piz" (the hand loaders' root, relative to the
// MASHED_ROOT working directory).
void MapPizPath(const char* in, char* out, std::size_t n) {
    const char* p = in;
    if (p[0] && p[1] == ':') p += 2;
    while (*p == '\\' || *p == '/') ++p;
    std::snprintf(out, n, "original/%s", p);
    for (char* c = out; *c; ++c) if (*c == '\\') *c = '/';
}
bool PizNameEq(const char* a, const char* b) {
    if (!a || !b) return false;
    for (;; ++a, ++b) {
        char x = *a, y = *b;
        if (x == '\\') x = '/';
        if (y == '\\') y = '/';
        if (x >= 'A' && x <= 'Z') x = static_cast<char>(x - 'A' + 'a');
        if (y >= 'A' && y <= 'Z') y = static_cast<char>(y - 'A' + 'a');
        if (x != y) return false;
        if (!x) return true;
    }
}
}  // namespace

extern "C" {
void PortTop_HandInit_DataInput(void* h);
int  PortTop_HandInit_Movies(void* h);
void PortTop_MovieBind_SelfTest(void);   // Match/PortTop_MovieBind.cpp
void PortTop_HandInit_Audio(void);
void PortTop_HandInit_Rasters(void);
void PortTop_HandInit_FrontendAssets(void);
int  MashedRw_InstallRwGlobals(void);   // LibRw/RwApiBind.cpp
void Orig_00428390(int state);          // Match/PortTop_00428390.cpp (PORT-OT-FRONTEND)
// RACE-PIZ-DEVICE (run 56): the original piz: file system beside the exe piz reader, on the RW core frame route only
bool RwCore_FrameRoute(void);           // RwCore/RwCore_Knob.cpp (MASHED_RWC_CORE + MASHED_RWC_FRAME, both default OFF)
void PortTop_Bound_004b6640(int flag);  // Match/PortTop_004b6640.cpp, re/match/s18/004b6640.c (provisional)
unsigned char PortTop_Bound_004b6570(unsigned int name);   // Match/PortTop_004b6570.cpp, re/match/s18/004b6570.c (C4)
void PortTop_Bound_004b67a0(void);      // Match/PortTop_004b67a0.cpp, re/match/s18/004b67a0.c (C4), target of the thunk 0x004b6590

// 1 once a piece failed (only piece 2 can: no System32 dsound.dll). Later pieces then do nothing, and the 0x00402750
// wrapper returns 0, as HandTop_InitRest returns false.
int g_PortTop04E_InitFailed = 0;

// STANDIN-CLASS-25 (run 63): the c4=match bodies of the stand-ins below (profile standin25, re/tools/bind/state/standin25).
// Sub-knobs, default OFF, ORIG_TOP only: MASHED_OT_SC25_BOOT=1 runs the matched 0x00403640 in place of piece 4 (and the
// matched 0x004960e0 in Match/PortTop_00499820.cpp); MASHED_OT_SC25_PIZ=1 runs the matched 0x004b6540 / 0x00495280 /
// 0x004952f0 / 0x004b68f0 in place of the exe piz reader. [UNCERTAIN] with the PIZ knob the exe reader mounts nothing, so
// PortTop_PizFs_Find (the matched loaders that read through the exe reader) finds no entry until the RW file opens move to
// the RtFS + piz: device route (REPLAY-RWFS-DEVICE-ROUTE); test: a knob-on race-load arm (UNCERTAIN_REGISTER.md).
unsigned int PortTop_Bound_00403640(unsigned int cam);   // Match/PortTop_00403640.cpp, re/match/s01/raw/00403640.c (C4)
void PortTop_Bound_004b6540(int flag);                     // Match/PortTop_004b6540.cpp, re/match/s18/004b6540.c (C4)
void PortTop_Bound_00495280(char* name);                   // Match/PortTop_00495280.cpp, re/match/s16/00495280.c (C4)
void PortTop_Bound_004952f0(void);                         // Match/PortTop_004952f0.cpp, re/match/s16/004952f0.c (C4)
int  PortTop_Bound_004b68f0(char* name);                   // Match/PortTop_004b68f0.cpp, re/match/s18/004b68f0.c (C4)
int PortTop_SC25Knob(const char* name) {
    const char* const v = std::getenv(name);
    return (v && v[0] == '1') ? 1 : 0;
}
static int SC25Boot(void) { static int k = -1; if (k < 0) k = PortTop_SC25Knob("MASHED_OT_SC25_BOOT"); return k; }
static int SC25Piz(void) { static int k = -1; if (k < 0) k = PortTop_SC25Knob("MASHED_OT_SC25_PIZ"); return k; }

// ---- hand pieces ----
// rva 0x00496e40 PCVS_Init -> piece 1 (data wedge, boot chain, DirectInput keyboard)
void PortTop_Piece_00496e40(void) {
    if (g_PortTop04E_InitFailed) return;
    PortTop_HandInit_DataInput(Hinst());
    Log04E("0x00496e40 PCVS_Init: piece 1 HandTop_InitDataInput (data wedge, boot chain, DirectInput)");
}
// rva 0x00495350 HardwareShowIntroVideo -> piece 2 (dsound.dll guard, boot movies)
void PortTop_Piece_00495350(void) {
    if (g_PortTop04E_InitFailed) return;
    const int ok = PortTop_HandInit_Movies(Hinst());
    if (!ok) g_PortTop04E_InitFailed = 1;
    Log04E("0x00495350 HardwareShowIntroVideo: piece 2 HandTop_InitMovies returned %d", ok);
    if (ok) PortTop_MovieBind_SelfTest();   // PORT-OT-BIND-D3D, MASHED_DBG_MOVIEBIND_SELFTEST=1 only (default off)
}
// rva 0x004669b0 sound engine init hub -> piece 3 (exe audio, permdict.rws bank, menu music)
void PortTop_Piece_004669b0(void) {
    if (g_PortTop04E_InitFailed) return;
    PortTop_HandInit_Audio();
    Log04E("0x004669b0 sound init: piece 3 HandTop_InitAudio");
}
// rva 0x00403640 BackBuffRasterOpen wrapper -> piece 4 (wedge probe, texture upload, B15 bridge, B16 thunks).
// The original returns 1 (re/match/s01/raw/00403640.c), and so does the piece.
int PortTop_Piece_00403640(int cam) {
    if (SC25Boot()) {   // STANDIN-CLASS-25: the matched body, no hand piece 4
        const unsigned int r = PortTop_Bound_00403640(static_cast<unsigned int>(cam));
        Log04E("0x00403640(%08X): matched body (MASHED_OT_SC25_BOOT=1) returned %u", static_cast<unsigned>(cam), r);
        return static_cast<int>(r);
    }
    if (g_PortTop04E_InitFailed) return 1;
    PortTop_HandInit_Rasters();
    Log04E("0x00403640(%08X) BackBuffRasterOpen: piece 4 HandTop_InitRasters", static_cast<unsigned>(cam));
    // [PORT-TOP-04G] the hand init just pointed 0x007d3ff8 at the B15 device again: put the RwGlobals record back (its
    // Im2D fields copied from the device) for the matched loaders after this point (LibRw/RwApiBind.cpp).
    MashedRw_InstallRwGlobals();
    return 1;
}
// rva 0x00428390 FrontendStateSet(3) -> the matched body (Match/PortTop_00428390.cpp, DAT_0067d960 = state, PORT-OT-FRONTEND),
// then piece 5 (frontend assets, settings, save restore, nav init, fonts)
void PortTop_Piece_00428390(int state) {
    Orig_00428390(state);
    if (g_PortTop04E_InitFailed) return;
    PortTop_HandInit_FrontendAssets();
    Log04E("0x00428390 FrontendStateSet(%d): matched body ran (DAT_0067d960 = %d), piece 5 HandTop_InitFrontendAssets",
           state, *reinterpret_cast<volatile int*>(0x0067d960u));
}

// ---- piz file system ----
// rva 0x004b6540 (thunk to 0x004b6640, file system setup with the mode flag 0x00402750 derives from DAT_00773920)
void PortTop_PizFs_Init_004b6540(int flag) {
    if (SC25Piz()) {   // STANDIN-CLASS-25: the matched thunk (jmp 0x004b6640)
        PortTop_Bound_004b6540(flag);
        Log04E("[PIZ_FS] 0x004b6540(%d): matched body (MASHED_OT_SC25_PIZ=1): [0x007d3e54] %08X", flag,
               *reinterpret_cast<volatile unsigned*>(0x007d3e54u));
        return;
    }
    s_pizMode = flag;
    Log04E("[PIZ_FS] 0x004b6540 file system setup, mode flag %d (exe piz reader, Piz/PizReader.h)", flag);
    // RACE-PIZ-DEVICE: on the RW core frame route the original's piz: file system install runs too (0x004b6540 is a
    // jmp to 0x004b6640): RwMalloc 0x58 record, 8 method slots (exe bodies), RtFS init 0x00551330 and register 0x00550430.
    if (RwCore_FrameRoute()) {
        PortTop_Bound_004b6640(flag);
        Log04E("[PIZ_FS] 0x004b6640 piz: file system (provisional body) installed: [0x007d3e54] %08X, [0x007dc75c] %d file "
               "systems", *reinterpret_cast<volatile unsigned*>(0x007d3e54u), *reinterpret_cast<volatile int*>(0x007dc75cu));
    }
}
// rva 0x004b6560 (thunk to 0x004b6610): stores the callback 0x00402750 passes (0x00429290) and its argument. The exe
// reader loads synchronously and has no point to call it, so by default it is recorded only.
// REPLAY-PIZ-PROGRESS-CB-429290: sub-knob MASHED_OT_PIZCB=1 (default OFF) runs the byte-matched 0x004b6610 body
// (Match/PortTop_PizCb_004b6610.cpp: DAT_007d3e5c = fn, DAT_007d3e60 = arg), as the original's jmp 0x004b6610 does. The
// matched reader 0x004b67e0 (the bound mount chain 0x004b6570 -> 0x004b6940 on the RW core frame route) then calls it at
// the original's point 0x004b688f with the original's arguments (0x008ad8a0, 0x008ab6e0, [0x007d3e60]). The pointer is
// the one the matched 0x00402750 passes: PortTop_Sel_00429290 (the bound 0x00429290 under MASHED_OT_TITLETICK=1).
extern "C" void PortTop_PizCb_004b6610(unsigned int param_1, unsigned int param_2);
void PortTop_PizFs_SetIdle_004b6560(void* fn, int arg) {
    s_pizIdle = fn;
    s_pizIdleArg = arg;
    const char* const k = std::getenv("MASHED_OT_PIZCB");
    if (k && k[0] == '1') {
        PortTop_PizCb_004b6610(static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(fn)), static_cast<unsigned int>(arg));
        Log04E("[PIZ_FS] 0x004b6560 -> 0x004b6610 (MASHED_OT_PIZCB=1): callback %p arg %d stored, [0x007d3e5c] %08X "
               "[0x007d3e60] %08X; the matched reader 0x004b67e0 calls it per poll (0x004b688f)", fn, arg,
               *reinterpret_cast<volatile unsigned*>(0x007d3e5cu), *reinterpret_cast<volatile unsigned*>(0x007d3e60u));
        return;
    }
    Log04E("[PIZ_FS] 0x004b6560 callback %p arg %d recorded (not called by the exe reader)", fn, arg);
}
// rva 0x00495280 piz mount wrapper
void PortTop_PizFs_Mount_00495280(const char* name) {
    if (SC25Piz()) {   // STANDIN-CLASS-25: the matched mount (0x00402b70 path, 0x004b6570 mount chain)
        PortTop_Bound_00495280(const_cast<char*>(name));
        Log04E("[PIZ_FS] 0x00495280(%s): matched body (MASHED_OT_SC25_PIZ=1): [0x008ad9a8] %u entries", name ? name : "(null)",
               *reinterpret_cast<volatile unsigned*>(0x008ad9a8u));
        return;
    }
    if (!name) return;
    if (s_mountTop >= kMaxMounts) {
        Log04E("[PIZ_FS] 0x00495280 mount %s: mount stack full (%d)", name, kMaxMounts);
        return;
    }
    Mount& m = s_mounts[s_mountTop++];
    std::snprintf(m.orig, sizeof(m.orig), "%s", name);
    MapPizPath(name, m.path, sizeof(m.path));
    m.arc.reset(new mashed_re::Piz::Archive());
    const bool ok = m.arc->Load(m.path);
    Log04E("[PIZ_FS] 0x00495280 mount %s -> %s: %s, %u entries (depth %d)", name, m.path,
           ok ? "OK" : m.arc->last_error(), ok ? m.arc->count() : 0u, s_mountTop);
    // RACE-PIZ-DEVICE: on the RW core frame route the original mount chain runs after the exe reader (which has read the
    // whole file and closed it): 0x004b6570 -> 0x004b6940 opens the archive (CreateFileA, share 0), fills the entry table
    // 0x0090dac0 / count 0x008ad9a8 and makes the piz: device the default (0x00550790). Its argument is the exe path
    // ("original/..."), not the 0x00402b70 form the original passes, so the name copies at 0x008ab7e0 / 0x008ad8a0 differ.
    if (RwCore_FrameRoute()) {
        const unsigned char r = PortTop_Bound_004b6570(static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(m.path)));
        Log04E("[PIZ_FS] 0x004b6570(%s) original mount chain returned %d: [0x008ad9a8] %u entries, default [0x007dc76c] "
               "%08X, [0x007d3e54] %08X", m.path, r, *reinterpret_cast<volatile unsigned*>(0x008ad9a8u),
               *reinterpret_cast<volatile unsigned*>(0x007dc76cu), *reinterpret_cast<volatile unsigned*>(0x007d3e54u));
    }
}
// rva 0x004952f0 piz unmount wrapper: closes the newest mount
void PortTop_PizFs_Unmount_004952f0(void) {
    if (SC25Piz()) {   // STANDIN-CLASS-25: the matched unmount (0x004b65c0, 0x004b67a0)
        PortTop_Bound_004952f0();
        Log04E("[PIZ_FS] 0x004952f0: matched body (MASHED_OT_SC25_PIZ=1)");
        return;
    }
    // RACE-PIZ-DEVICE: on the RW core frame route the original unmount chain runs first, as 0x004952f0 always calls it
    // (thunk 0x004b6590 -> 0x004b67a0: close 0x004b6770, default device back to [0x007d3e58], clear 0x004b65e0)
    if (RwCore_FrameRoute()) {
        PortTop_Bound_004b67a0();
        Log04E("[PIZ_FS] 0x004b67a0 original unmount chain: default [0x007dc76c] %08X",
               *reinterpret_cast<volatile unsigned*>(0x007dc76cu));
    }
    if (s_mountTop <= 0) {
        Log04E("[PIZ_FS] 0x004952f0 unmount: nothing mounted");
        return;
    }
    Mount& m = s_mounts[--s_mountTop];
    Log04E("[PIZ_FS] 0x004952f0 unmount %s (depth %d)", m.orig, s_mountTop);
    m.arc.reset();
    m.orig[0] = 0;
    m.path[0] = 0;
}
// The mounted archive holding <entry> (newest first), for the matched loaders that move off their stand-ins. Names
// compare case-insensitively with backslash and '/' equal (perm.piz holds "TOASTART/COMMON/PERM/COPTERS/COPTERS.TXD",
// rva 0x00425bc0 asks for "ToastArt/common/perm/Copters/Copters.txd").
const void* PortTop_PizFs_Find(const char* entry, unsigned* len) {
    for (int i = s_mountTop - 1; i >= 0; --i) {
        const mashed_re::Piz::Archive* a = s_mounts[i].arc.get();
        if (!a || !a->valid()) continue;
        for (std::uint32_t k = 0; k < a->count(); ++k) {
            if (PizNameEq(a->entry(k).name, entry)) {
                std::uint32_t n = 0;
                const std::uint8_t* b = a->blob(k, &n);
                if (len) *len = n;
                return b;
            }
        }
    }
    if (len) *len = 0;
    return nullptr;
}

// [POWERUPINIT-A] rva 0x004b68f0 binding (re/match/s18/004b68f0.c: the +0x78 word of the first entry whose name
// rva 0x004b302f compares equal to <name>, in the 0x80-byte directory the original's piz reader copies to 0x0090dac0, count
// 0x008ad9a8, 0x004b6a4a..0x004b6ab0; 0 when none matches). Entry +0x78 is the length (Piz/PizReader.h). The exe's piz
// reader keeps its directories in Piz::Archive and never fills 0x0090dac0, so the binding answers from the mount stack:
// the length of <name> in the newest mount holding it, else 0. The original searches only the directory it loaded last.
// Caller on the MASHED_ORIG_TOP path: the matched 0x004b65b0 (Match/PortTop_004b65b0.cpp), from 0x004587a0 / 0x00411f30.
int PortTop_PizFs_EntryLength_004b68f0(const char* name) {
    if (SC25Piz()) {   // STANDIN-CLASS-25: the matched body (entry table 0x0090dac0, count 0x008ad9a8)
        const int r = PortTop_Bound_004b68f0(const_cast<char*>(name));
        Log04E("[PIZ_FS] 0x004b68f0(\"%s\"): matched body (MASHED_OT_SC25_PIZ=1), length %d", name ? name : "(null)", r);
        return r;
    }
    unsigned n = 0;
    const void* const b = name ? PortTop_PizFs_Find(name, &n) : nullptr;
    Log04E("[PIZ_FS] 0x004b68f0(\"%s\") binding: %s, length %u", name ? name : "(null)", b ? "found" : "not mounted", b ? n : 0u);
    return b ? static_cast<int>(n) : 0;
}

// ---- RACE-PIZ-DEVICE: CRT callees of the piz: device sources, raceload-profile aliases (re/tools/bind/state/raceload/rules.tsv) ----
// CRT: __stricmp (rva 0x004b302f) is C4 libid identical libcmt.lib stricmp.obj (hooks.csv). 0x004b6b10 is `jmp 0x004b302f` (e9 1a c5 ff ff).
// The exe's _stricmp in the C locale. _strncpy (rva 0x004a34b0, C2): libmatch DIFFERS from libcmt.lib strncpy.obj at +0x7 (branch
// displacement after an earlier size difference, verify/racepiz_20261127/), identity not proven: [UNCERTAIN] (re/orchestrator/UNCERTAIN_REGISTER.md).
int PortTop_PizCrt_stricmp_004b302f(const char* a, const char* b) { return _stricmp(a, b); }
int PortTop_PizCrt_stricmp_004b6b10(const char* a, const char* b) { return _stricmp(a, b); }
char* PortTop_PizCrt_strncpy_004a34b0(char* d, const char* s, unsigned int n) { return std::strncpy(d, s, n); }

// ---- 0x004caea0: stand-in device ----
namespace {
long __stdcall FakeDevSetRenderState(void* self, int state, int value) {
    (void)self;
    Log04E("0x004caea0 device stand-in: SetRenderState(0x%x, %d) recorded, not sent to the D3D9 device", state, value);
    return 0;
}
struct FakeDev { void** vt; };
void* s_fakeVt[58] = {};
FakeDev s_fakeDev = {s_fakeVt};
}  // namespace
// rva 0x004caea0 (no source): 0x00402750 stores its result in DAT_00771a0c and calls SetRenderState through vtable
// slot 57 (+0xe4) twice (0x19 = 5, 0x18 = 0).
void* PortTop_StandIn04E_004caea0(void) {
    s_fakeVt[57] = reinterpret_cast<void*>(&FakeDevSetRenderState);
    Log04E("0x004caea0: stand-in device %p (SetRenderState slot +0xe4 records only)", static_cast<void*>(&s_fakeDev));
    return &s_fakeDev;
}

// ---- stand-ins (loaders not moved yet) ----
#define SI(rva, job) int PortTop_StandIn04E_##rva() { static int once; StandInLog("0x" #rva, job, &once); return 0; }
SI(00429290, "title tick, passed to 0x004b6560 as a callback only")
// PORT-TOP-LAND-06-RF checkpoint 3 (PREREG verify/porttopland_20261121/PREREG_PORT-TOP-LAND-06-RF_cp3.md): the pointer the
// matched 0x00402750 passes to 0x004b6560 (re/match/s01/00402750.c:122). Sub-knob MASHED_OT_TITLETICK, default OFF: the
// stand-in above. =1: the byte-matched 0x00429290 (Match/PortTop_00429290.cpp, re/match/s06/00429290.c, renderframe
// profile root). PortTop_PizFs_SetIdle_004b6560 records the pointer and never calls it, so neither path runs on this tree.
// The two int arguments are the bound source's signature (re/match/s06/00429290.c:75); 0x00402750.c declares int(void).
void PortTop_Bound_00429290(int a, int b);
// REPLAY-PIZ-PROGRESS-CB-429290: calls of the selected callback (either path), read by the replay summary and its warp /
// anchor lines (Match/PortTop_Replay.cpp) for the load-window count against ref1's 104.
extern "C" { unsigned g_PortTop_PizCbCalls = 0; }
int PortTop_Sel_00429290(int a, int b) {
    ++g_PortTop_PizCbCalls;
    // one line per call (MASHED_OT_PIZCB=1 only): the count before a named stop that exits inside the callback
    static int lg = -1;
    if (lg < 0) { const char* const k = std::getenv("MASHED_OT_PIZCB"); lg = (k && k[0] == '1') ? 1 : 0; }
    if (lg) Log04E("[PIZ_CB] callback call %u (args %08X %08X), phase %u", g_PortTop_PizCbCalls, static_cast<unsigned>(a),
                   static_cast<unsigned>(b), static_cast<unsigned>(*reinterpret_cast<volatile unsigned char*>(0x00771968u)));
    static int knob = -1;
    if (knob < 0) {
        const char* const v = std::getenv("MASHED_OT_TITLETICK");
        knob = (v && v[0] == '1') ? 1 : 0;
    }
    if (!knob) return PortTop_StandIn04E_00429290();
    PortTop_Bound_00429290(a, b);
    return 0;
}
SI(00494c80, "small.mpg graph setup; piece 2 plays the boot movies")
SI(00427ca0, "fonts family; the exe copy of FontText_HudInit forwards to raw Rt2d font addresses")
SI(004275d0, "fonts family; Rt2d font toolkit callees (0x00552920, 0x00553cf0) have no exe body")
SI(004113b0, "0x24a3c block alloc")
SI(00558240, "RW raster create, no source")
SI(004841d0, "0x006ce840 table init; 0 skips Rec18Create, DAT_007f0a30 stays 0")
SI(00484170, "Rec18Create, unreached")
// RACE-BIND-62 (run 62): the panel / powerups / particle-emitter inits of the boot run their matched bodies (c4=match,
// raceload roots; 0x0041b450 is the raceload C unit's copy) only on the RW core frame route (RwCore_FrameRoute:
// MASHED_RWC_CORE + MASHED_RWC_FRAME, set by every race arm). The race frame reads what they build (RO_RFWA-b1: panel
// records 0x0063c8d0; RO_RFWA-d1: DAT_0063e49c / DAT_0063e4a0 of 0x0041eaa0). On the librw knob path (MASHED_ORIG_TOP=1
// alone) the bodies loaded their dff through librw and the boot faulted after panel0.dff / target.dff (knob-on menu walk,
// verify/raceload_20261203/bind62/RESULT section 0), so that path keeps the stand-in and its captures are unchanged.
#define SEL(rva, body, job)                                                                                           \
    void body(void);                                                                                                  \
    void PortTop_Sel04E_##rva(void) {                                                                                 \
        if (RwCore_FrameRoute()) { body(); return; }                                                                  \
        static int once; StandInLog("0x" #rva, job, &once);                                                           \
    }
SEL(0041b450, PortTop_Local_0041b4d0_0041b450, "Panel family (matched body on the RW core frame route only)")
SEL(00418980, PortTop_Bound_00418980, "powerups family (matched body on the RW core frame route only)")
SEL(0041bec0, PortTop_Bound_0041bec0, "Panel family (matched body on the RW core frame route only)")
SEL(0041cb10, PortTop_Bound_0041cb10, "Panel family (matched body on the RW core frame route only)")
SEL(0041d6e0, PortTop_Bound_0041d6e0, "Panel family (matched body on the RW core frame route only)")
SEL(0041def0, PortTop_Bound_0041def0, "Panel family (matched body on the RW core frame route only)")
SEL(0041c100, PortTop_Bound_0041c100, "Panel family (matched body on the RW core frame route only)")
SEL(0041db90, PortTop_Bound_0041db90, "Panel family (matched body on the RW core frame route only)")
SEL(0041a1e0, PortTop_Bound_0041a1e0, "Panel family (matched body on the RW core frame route only)")
SEL(0041eaa0, PortTop_Bound_0041eaa0, "particle emitters (matched body on the RW core frame route only)")
#undef SEL
#undef SI
}  // extern "C"
#endif  // MASHED_STANDALONE
