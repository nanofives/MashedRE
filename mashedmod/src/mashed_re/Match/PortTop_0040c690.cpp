// PORT-TOP-06 (2026-11-21): exe-only port body of rva 0x0040c690 = re/match/racepath/0040c690.c
// (hooks.csv C4 c4=frida-replay (L-128)). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACEFRAME
// through the race-frame closure of 0x004111c0 (re/tools/bind/porttop_bind.py --profile raceframe). Callees bind to
// exe bodies by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceFrameStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_0040c690 PortTop_Bound_0040c690
#define FUN_0041f100 PortTop_Bound_0041f100
#define FUN_00426c00 GameStateFlagGet   // exe body (Match/MatchS06_00426c00.cpp)
#define FUN_0046d6a0 PortTop_Bound_0046d6a0   // exe body (Match/PortTop_0046d6a0.cpp)
#define FUN_00472650 PortTop_Bound_00472650   // exe body (Match/PortTop_00472650.cpp)
#define FUN_0048cf90 PortTop_Bound_0048cf90
#define FUN_004c3d90 RwCoreLift_004c3d90   // exe body (RwCore/RwCore_Lifted_00.cpp)
extern "C" {
#include "../../../../re/match/racepath/0040c690.c"
}
#endif // MASHED_STANDALONE
