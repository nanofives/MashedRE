// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x00499d90 = re/match/s16/00499d90.c
// (hooks.csv C4 c4=frida-replay (L-128)). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00499d90 PortTop_Bound_00499d90
#define FUN_004cb130 RwCore_004cb130   // exe body (RwCore/RwCore_004cb130.cpp)
#define FUN_004cb330 RwCore_004cb330   // exe body (RwCore/RwCore_004cb330.cpp)
#define FUN_004d53b0 RwCore_004d53b0   // exe body (RwCore/RwCore_004d53b0.cpp)
#define FUN_004d5480 RwCore_004d5480   // exe body (RwCore/RwCore_004d5480.cpp)
extern "C" {
#include "../../../../re/match/s16/00499d90.c"
}
#endif // MASHED_STANDALONE
