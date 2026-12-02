// MATCH-S11: port body of 0x004730b0 = the byte-matched source re/match/s11/004730b0.c
// (XP DDK cl 13.00.9176 / c2 13.00.9178, /O2 /GS /Ob1, as C; re/tools/match/match.py = 100%).
// The same source text is this RVA's only body in the targets that compile this TU (moved out of Frontend/DrawQuadPrimitives.cpp).
// Compiled here as C++ with MATCH_PORT; globals bind to their original addresses (preamble MGLOBAL).
#include "../Core/HookSystem.h"
#include "../Compat/ScreenDimRoute.h"   // B16-GUARD-SECTION-CLASS: 0x0042b8b0 / 0x0042b8c0 getters

#define MATCH_PORT 1
#define FUN_004730b0 TextGradientV2V3Override
#define FUN_0042b8b0 MatchS11_004730b0_Call0042b8b0
#define FUN_0042b8c0 MatchS11_004730b0_Call0042b8c0
// Callees: the old Frontend/DrawQuadPrimitives.cpp body called the screen-dim getters through their original addresses
// (0x0042b8b0 / 0x0042b8c0; in mashed_re.exe those addresses carry exe_main.cpp's StandaloneThunks to
// Standalone_ScreenWidth / Standalone_ScreenHeight), so each forwarder makes that same call.
extern "C" short MatchS11_004730b0_Call0042b8b0(void) {
    return reinterpret_cast<short (__cdecl*)()>(MASHED_FN_0042B8B0)();
}
extern "C" short MatchS11_004730b0_Call0042b8c0(void) {
    return reinterpret_cast<short (__cdecl*)()>(MASHED_FN_0042B8C0)();
}
#pragma comment(linker, "/EXPORT:TextGradientV2V3Override=_TextGradientV2V3Override")
extern "C" {
#include "../../../../re/match/s11/004730b0.c"
}
RH_ScopedInstall(TextGradientV2V3Override, 0x004730b0);
