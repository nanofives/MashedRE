// Mashed RE — D-11073 leg 1a: exe-side substrate for the race sub-state machine's
// pre-race phases (FUN_004111c0 states 4 -> 5). Brief: re/BRIEF_D11073.md §2 "Leg 1a";
// pre-registration: verify/d3_gatefire_20261008/PREREG_LEG1A.md.
//
// Anchored to MASHED.exe SHA-256:
//   BDCAE093A30FBF226BDD852B9C36798A987AEE33B3AE82BF7404B0336EFD3C0E
//   (preserved in original\MASHED.exe.unpatched)
//
// Listed in BOTH exe_sources.rsp and asi_sources.rsp. Before 2026-10-09 every body below
// lived in an asi-only TU, so mashed_re.exe could not call any of them. They were MOVED
// here, not copied: one body per RVA, one RH_ScopedInstall per RVA, same export names
// (so hooks_registry.py keys and the installed copies keep their identity).
//   0x0041d910  Clear63d584Pair           from Util/PromoLoop_round39.cpp
//   0x0041da90  DeltaTimeOutGet           from Util/PromoLoop_round20.cpp
//   0x0041ae20  Copy41ae20                from Util/PromoLoop_sessionB.cpp
//   0x0041b520  Update41b520              from Util/PromoLoop_sessionB.cpp (was naked asm
//                                         calling the RAW address 0x0041ae20, which the exe
//                                         cannot execute: text is mapped only
//                                         0x00420000..0x0047ffff, exe_main.cpp:8346)
//   0x0046baa0  VehiclePhysicsStateReset  from Util/PromoLoop_round80.cpp
//   0x0046c750  EntityVelocityCounterGet  from Util/PromoLoop_round10.cpp (the INSTALLED copy;
//   0x0046c730  EntityDamageStateGet        round38's Table882194Get/Table882198Get were
//                                           semantically identical and refused at install,
//                                           hooks.csv dual-install audit 2026-09-09; deleted)
//
// Plus two PARTIALS (not function entries, so no RH_ScopedInstall), behind MASHED_SUBSTATE:
//   SubState_StoreStep         = FUN_0040fc00's step store, 0x0040fc09..0x0040fc57
//   HudSlideBillboardTimerTail = FUN_0041d930's tail, 0x0041da5f..0x0041da76. The RW billboard
//                                half (raw calls to 0x004c1480 / 0x004c13e0) is NOT here; the
//                                whole body HudSlideBillboardTick (HUD/ScenarioLeaves_sa2.cpp)
//                                calls this tail as its last statement.
//
// In leg 1a nothing in the exe calls the seven moved bodies, and nothing in the exe reads
// 0x007f100c / 0x0063d584 / 0x0063d588 (census in PREREG_LEG1A.md §2), so the default build
// and the MASHED_SUBSTATE arm are both predicted byte-identical on the dumps.

#include "SubStateCallees.h"
#include "../Core/HookSystem.h"
#include "../Vehicle/VehicleRecordBase.h"

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>


// ===========================================================================
// SubState_Enabled + the two timer partials
// ===========================================================================

// [D5-KNOBS-E5-REST 2026-10-31] MASHED_SUBSTATE and its opt-out MASHED_NO_SUBSTATE were deleted. The standalone seeded it
// ON (Core/FaithDefaults.cpp), so it is true there; the .asi never seeded it, so it stays false there. No env read.
bool SubState_Enabled()
{
#ifdef MASHED_STANDALONE
    static const bool s_on = [] {
        if (std::FILE* lf = std::fopen("mashed_re.log", "a")) {
            std::fprintf(lf, "[substate] on: step store 0x0040fc57 + "
                             "FUN_0041d930 tail 0x0041da5f..0x0041da76 live\n");
            std::fclose(lf);
        }
        return true;
    }();
    return s_on;
#else
    return false;
#endif
}

// PARTIAL of FUN_0040fc00 (0x0040fc00), step store only:
//   0x0040fc05  mov [esp+4],esi            (units)
//   0x0040fc09  fild dword [esp+4]
//   0x0040fc0d  jge  0x40fc15              (negative: fadd [0x5cc94c] = 2^32, 0x0040fc0f)
//   0x0040fc1b  fmul dword [0x5cc948]      (_DAT_005cc948 = 0x39aec33e, 1/3000)
//   0x0040fc21  fstp dword [esp+8]  ...  0x0040fc57  mov [0x7f100c],eax
// The units of the port are (int)(dt*3000+0.5) (TrackRenderer.cpp, the Ai_AdvanceClock call),
// never negative, so the 2^32 fixup arm is unreachable here and is not transcribed.
// The product of two floats is exact in x87 extended precision, so the single rounding at the
// fstp equals the SSE single-precision multiply.
void SubState_StoreStep(int units)
{
    if (!SubState_Enabled()) return;
    std::uint32_t kbits = 0x39aec33eu;                      // _DAT_005cc948 (.rdata)
    float k;
    std::memcpy(&k, &kbits, sizeof k);
    *reinterpret_cast<float*>(0x007f100cu) = static_cast<float>(units) * k;   // 0x0040fc57
}

// PARTIAL of FUN_0041d930 (0x0041d930), tail only:
//   0x0041da5f  fld  dword [0x63d588]
//   0x0041da65  mov  eax,[0x63d584]
//   0x0041da6a  fadd dword [0x7f100c]
//   0x0041da70  inc  eax
//   0x0041da71  mov  [0x63d584],eax
//   0x0041da76  fstp dword [0x63d588]
// Nothing in the tail depends on the billboard half above it (the instruction before is
// `call 0x4c13e0` at 0x0041da5a, whose return is unused).
extern "C" void __cdecl HudSlideBillboardTimerTail(void)
{
    *reinterpret_cast<std::int32_t*>(0x0063d584u) =
        *reinterpret_cast<std::int32_t*>(0x0063d584u) + 1;                       // 0x0041da71
    *reinterpret_cast<float*>(0x0063d588u) =
        *reinterpret_cast<float*>(0x0063d588u) + *reinterpret_cast<float*>(0x007f100cu); // 0x0041da76
}

// ===========================================================================
// 0x0041d910  Clear63d584Pair  (FUN_0041d910, 21 B; caller FUN_0040dbd0, first statement)
// C7 05 84 D5 63 00 00 00 00 00 C7 05 88 D5 63 00 00 00 00 00 C3
// ===========================================================================

// MATCH-S04: the body of 0x0041d910 (Clear63d584Pair) moved to Match/MatchS04_0041d910.cpp,
// which compiles the byte-matched source re/match/s04/0041d910.c.

// ===========================================================================
// 0x0041da90  DeltaTimeOutGet  (FUN_0041da90, 17 B; caller FUN_004103a0)
// 8B 44 24 04 / 85 C0 / 74 08 / 8B 0D 88 D5 63 00 / 89 08 / C3
//   (mov eax,[esp+4]; test eax,eax; jz +8; mov ecx,[0x0063d588]; mov [eax],ecx; ret)
// Null-guarded: if param_1 != NULL, copies DAT_0063d588 to *param_1.
// DAT_0063d588 is the timer FUN_0041d930's tail advances (above) and FUN_004103a0 compares
// against _DAT_005ccdf4 (1.86f). U-3585 (data semantics) answered by RESULT_LEG0.md.
// ===========================================================================

// MATCH-S04: the body of 0x0041da90 (DeltaTimeOutGet) moved to Match/MatchS04_0041da90.cpp,
// which compiles the byte-matched source re/match/s04/0041da90.c.

// ===========================================================================
// 0x0041ae20  Copy41ae20  (FUN_0041ae20, 52 B, __thiscall; caller FUN_0041b520)
//   0x0041ae20  mov edx,[ecx+0x64]           i = this[0x64]
//   0x0041ae24  lea edx,[edx+edx*2]
//   0x0041ae2b  lea edx,[edx*4+0x5f3304]     row = 0x005f3304 + i*12
//   0x0041ae32..0x0041ae41                   this[0x50..0x58] = row[0..2]
//   0x0041ae44  fld [eax] / 0x0041ae46 fadd st0,st0 / 0x0041ae51 fstp [eax]   this[0x50] *= 2
//   0x0041ae49  mov dword [ecx+0x70],0
// Declared __fastcall (this in ECX) so the ABI matches the original; export @Copy41ae20@4.
// Doubling a float is exact in both x87 and SSE.
// ===========================================================================

// Both bodies = the matched source re/match/s03/h1_0041ae20.c (byte-identical under
// re/tools/match/match.py, cl 13.00.9176 / c2 13.00.9178, /O2 /GS /Ob1; MATCH-S03). In it
// FUN_0041ae20 is a file-static callee (the period compiler passes its record in ECX); Copy41ae20
// below is only the exported __fastcall entry the .asi installs at 0x0041ae20, forwarding ECX.
#define MATCH_PORT 1
#define DAT_005f3304 (reinterpret_cast<Vec3_41ae20*>(0x005f3304u))
#define DAT_0063c8d0 (reinterpret_cast<Rec41ae20*>(0x0063c8d0u))
#define FUN_0041b520 Update41b520
extern "C" __declspec(dllexport) void __cdecl Update41b520(void);
extern "C" {
// 0x0041ae20  FUN_0041ae20
// 0x0041b520  Update41b520
#include "../../../../re/match/s03/h1_0041ae20.c"
}
#undef FUN_0041b520
#undef DAT_0063c8d0
#undef DAT_005f3304
#undef MATCH_PORT

extern "C" __declspec(dllexport) void __fastcall Copy41ae20(char* self) {
    FUN_0041ae20(reinterpret_cast<Rec41ae20*>(self));
}
RH_ScopedInstall(Copy41ae20, 0x0041ae20);

// ===========================================================================
// 0x0041b520  Update41b520  (FUN_0041b520, 22 B; caller FUN_0040dbd0)
//   0x0041b520  mov ecx,0x63c8d0
//   0x0041b525  call 0x41ae20
//   0x0041b52a  add ecx,0x74
//   0x0041b52d  cmp ecx,0x63caa0
//   0x0041b533  jl 0x41b525                  (4 records, stride 0x74)
//   0x0041b535  ret
// Calls the C body Copy41ae20 directly (the exe cannot execute the raw 0x0041ae20). The
// original clobbers EAX/ECX/EDX; so does this (all caller-saved).
// ===========================================================================

// (0x0041b520 Update41b520: body is the matched source included above.)
RH_ScopedInstall(Update41b520, 0x0041b520);

// MATCH-S11-FU-VEHBASE: the bodies of 0x0046c750 (EntityVelocityCounterGet), 0x0046c730 (EntityDamageStateGet) and
// 0x0046baa0 (VehiclePhysicsStateReset) moved to Match/MatchS11_<rva>.cpp, which compile the byte-matched sources
// re/match/s11/<rva>.c. With them went the CAR-RECORD ROUTING helper (SscRecBase / SSC_REC): since L-88 the
// exe records are at 0x008815a0, the address the matched sources use.




// ===========================================================================
// [D-11073 leg 1b step 2] SubState_InputsDump -- MEASUREMENT ONLY (see the header).
// ===========================================================================
void SubState_InputsDump(float countdown, const int alive[4], const float pos[4][3])
{
#ifdef MASHED_STANDALONE
    static const char* s_path = std::getenv("MASHED_L1B_INPUTS");
    if (!s_path) return;
    static std::FILE* s_f = nullptr;
    static int s_frame = 0;
    if (!s_f) {
        s_f = std::fopen(s_path, "w");
        if (!s_f) { s_path = nullptr; return; }
        std::fprintf(s_f, "frame,countdown,ba8c,e9fc,ea64,fd0,f1018,ff4,f1014,cd29b8,ba78,d7e4,"
                          "d584,d588,step100c");
        for (int k = 0; k < 4; ++k) std::fprintf(s_f, ",r%d_i64,r%d_f50", k, k);
        for (int v = 0; v < 4; ++v)
            std::fprintf(s_f, ",alive%d,e470_%d,bf4g%d,bf4r%d,bf8g%d,bf8r%d,cd%d,acc%d,px%d,py%d,pz%d,"
                              "tx%d,ty%d,tz%d", v, v, v, v, v, v, v, v, v, v, v, v, v, v);
        std::fprintf(s_f, "\n");
        if (std::FILE* lf = std::fopen("mashed_re.log", "a")) {
            std::fprintf(lf, "[l1b-inputs] MASHED_L1B_INPUTS=%s armed\n", s_path);
            std::fclose(lf);
        }
    }
    auto I = [](std::uintptr_t a) { return *reinterpret_cast<const std::int32_t*>(a); };
    auto F = [](std::uintptr_t a) { return *reinterpret_cast<const float*>(a); };
    std::fprintf(s_f, "%d,%.9g,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%.9g,%.9g", s_frame++, countdown,
                 I(0x0063ba8cu), I(0x0067e9fcu), I(0x0067ea64u), I(0x007f0fd0u), I(0x007f1018u),
                 I(0x007f0ff4u), I(0x007f1014u), I(0x005f29b8u), I(0x0063ba78u), I(0x0063d7e4u),
                 I(0x0063d584u), F(0x0063d588u), F(0x007f100cu));
    for (int k = 0; k < 4; ++k)
        std::fprintf(s_f, ",%d,%.9g", I(0x0063c8d0u + k * 0x74u + 0x64u),
                     F(0x0063c8d0u + k * 0x74u + 0x50u));
    const std::uintptr_t slotp = static_cast<std::uintptr_t>(I(0x005f2770u));
    for (int v = 0; v < 4; ++v) {
        const char* rec = mashed_re::Vehicle::VehRecord(static_cast<std::uint32_t>(v));
        const int slot = I(0x007f1a14u + v * 0x10u);
        const unsigned acc = (slot >= 0 && slot < 16)
            ? *reinterpret_cast<const unsigned char*>(0x007f103cu + slot * 0x4cu) : 999u;
        std::fprintf(s_f, ",%d,%d,%d,%d,%d,%d,%d,%u,%.9g,%.9g,%.9g", alive[v],
                     slotp ? I(slotp + 0x34u + v * 4u) : -999,
                     static_cast<int>(EntityVelocityCounterGet(v)),
                     rec ? *reinterpret_cast<const std::int32_t*>(rec + 0xbf4) : -999,
                     static_cast<int>(EntityDamageStateGet(v)),
                     rec ? *reinterpret_cast<const std::int32_t*>(rec + 0xbf8) : -999,
                     I(0x0089a4f8u + v * 0x74u), acc,
                     rec ? *reinterpret_cast<const float*>(rec + 0x958) : 0.f,
                     rec ? *reinterpret_cast<const float*>(rec + 0x95c) : 0.f,
                     rec ? *reinterpret_cast<const float*>(rec + 0x960) : 0.f);
        std::fprintf(s_f, ",%.9g,%.9g,%.9g", pos[v][0], pos[v][1], pos[v][2]);
    }
    std::fprintf(s_f, "\n");
    std::fflush(s_f);
#else
    (void)countdown; (void)alive; (void)pos;
#endif
}

void SubState_SeedCd()
{
    if (!SubState_Enabled()) return;
    static const char* s_cd = std::getenv("MASHED_SUBSTATE_CD");
    if (!s_cd || !s_cd[0]) return;
    const int n = std::atoi(s_cd);
    for (int v = 0; v < 4; ++v)
        *reinterpret_cast<std::int32_t*>(0x0089a4f8u + static_cast<std::uintptr_t>(v) * 0x74u) = n;
    if (std::FILE* lf = std::fopen("mashed_re.log", "a")) {
        std::fprintf(lf, "[substate] MASHED_SUBSTATE_CD=%d seeded 0x0089a4f8+v*0x74 (v=0..3); "
                         "FUN_00414180 stand-in, measurement only\n", n);
        std::fclose(lf);
    }
}
