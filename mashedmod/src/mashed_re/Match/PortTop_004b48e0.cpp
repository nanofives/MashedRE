// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x004b48e0 = re/match/s18/004b48e0.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_004b48e0 PortTop_Bound_004b48e0
#define FUN_004c0740 RwCore_004c0740   // exe body (RwCore/RwCore_004c0740.cpp)
#define FUN_004c0b30 RwCore_004c0b30   // exe body (RwCore/RwCore_004c0b30.cpp)
#define FUN_004c0c20 RwCore_004c0c20   // exe body (RwCore/RwCore_004c0c20.cpp)
#define FUN_004c15c0 RwCore_004c15c0   // exe body (RwCore/RwCore_004c15c0.cpp)
#define FUN_004c1c10 RwCore_004c1c10   // exe body (RwCore/RwCore_004c1c10.cpp)
#define FUN_004c1d30 RwCore_004c1d30   // exe body (RwCore/RwCore_004c1d30.cpp)
#define FUN_004c5a00 RwCore_004c5a00   // exe body (RwCore/RwCore_004c5a00.cpp)
#define FUN_004c7650 RwCore_004c7650   // exe body (RwCore/RwCore_004c7650.cpp)
#define FUN_004c77c0 RwCore_004c77c0   // exe body (RwCore/RwCore_004c77c0.cpp)
extern "C" {
#include "../../../../re/match/s18/004b48e0.c"
}
#endif // MASHED_STANDALONE
