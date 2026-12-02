// B16-GUARD-SECTION-CLASS (run 61): the screen-dimension getters the original reaches at 0x0042b8b0 (width) and
// 0x0042b8c0 (height). In the dev .asi those RVAs are MASHED.exe's own code. In mashed_re.exe they used to carry a B16
// thunk to Standalone_ScreenWidth / Standalone_ScreenHeight (Compat/StandaloneRvaThunks.cpp), which wrote into the
// exe's own sections once the image grew past them (LUA-ERR-STDERR-IOB); the exe now calls those getters directly and
// installs no thunk there. Same values as before (800 / 600 through the thunk). The credits sprite-timeline renderer
// 0x0042d5a0 (thunk to the no-op Standalone_CreditsNoOp) is routed the same way: once the object build's image grew
// past it, its thunk was refused too.
#pragma once
#include <cstdint>
#ifdef MASHED_STANDALONE
extern "C" std::uint16_t __cdecl Standalone_ScreenWidth();
extern "C" std::uint16_t __cdecl Standalone_ScreenHeight();
extern "C" void          __cdecl Standalone_CreditsNoOp(int);
#define MASHED_FN_0042B8B0 (&Standalone_ScreenWidth)
#define MASHED_FN_0042B8C0 (&Standalone_ScreenHeight)
#define MASHED_FN_0042D5A0 (&Standalone_CreditsNoOp)
#else
#define MASHED_FN_0042B8B0 0x0042b8b0u
#define MASHED_FN_0042B8C0 0x0042b8c0u
#define MASHED_FN_0042D5A0 0x0042d5a0u
#endif
