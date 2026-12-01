// RACE-LOAD-004E99B0 (run 57, L-184): CRT math entry points of the race load on the MASHED_ORIG_TOP path, bound by name
// (re/tools/bind/porttop_bind.py crt route: MashedCrt_<name>_<rva> in Match/PortTop_Crt*.cpp).
//   _acos  rva 004a3384  hooks.csv C2 "CRT::acos". Called by 0x004783f0 (re/match/s12/004783f0.c:88). The original, for
//          |x| < 1 (high dword of |x| below 0x3ff00000, 0x004a33a1), sets the x87 control word to 0x027f (53-bit, 0x004a3394 /
//          0x004a70a5) and computes fpatan(fsqrt((1 + x) * (1 - x)), x) (0x004a33a8..0x004a33b6). This body runs that sequence
//          under the same control word. |x| >= 1 and NaN go to the exe CRT's acos: [UNCERTAIN] that its results there equal
//          the original's 0x004a33d5.. path (test: re/orchestrator/UNCERTAIN_REGISTER.md, RACE-LOAD-004E99B0 acos line).
//   _finite  rva 004a3907  hooks.csv C4 (libid __finite, libcmt ieeemisc.obj). Added by RO-AUDIOINIT-45D460-REACH-8: called by
//          0x00472820 (3 calls), which 0x0045d7a0 calls on the knob-on audio tick; it was the bulk profile's named stop
//          PortTop_BulkStop_004a3907. The listing 0x004a3907..0x004a391b: mov ax,[esp+0xa] (bytes 6..7 of the double
//          argument); and ax,0x7ff0; xor ecx,ecx; cmp ax,0x7ff0; setnz cl; mov eax,ecx; ret. One exe body: this name forwards
//          to the verbatim hand lift RwCoreLift_004a3907 (RwCore/RwCore_Lifted_00.cpp:191, the 7 instructions above), which
//          reads the double from the caller's stack, so it is called through an int (__cdecl *)(double) pointer.
// EXE-ONLY: the .asi runs inside MASHED.exe and calls the originals directly.
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#include <cmath>

extern "C" {
// 0x004a3384
double __cdecl MashedCrt_acos_004a3384(double x)
{
    if (!(std::fabs(x) < 1.0)) {
        return std::acos(x);
    }
    double r;
    unsigned short cw;
    unsigned short cw53 = 0x027f;
    __asm {
        fnstcw cw
        fldcw cw53
        fld x
        fld1
        fadd st(0), st(1)
        fld1
        fsub st(0), st(2)
        fmulp st(1), st(0)
        fsqrt
        fxch st(1)
        fpatan
        fstp r
        fldcw cw
    }
    return r;
}

int RwCoreLift_004a3907(void);
// 0x004a3907
int __cdecl MashedCrt_finite_004a3907(double x)
{
    return reinterpret_cast<int(__cdecl *)(double)>(&RwCoreLift_004a3907)(x);
}
}
#endif // MASHED_STANDALONE
