// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x0041db90 = re/match/s04/0041db90.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_0041db90 PortTop_Bound_0041db90
#define FUN_0042a5d0 PortTop_Bound_0042a5d0
#define FUN_004b51d0 Orig_004b51d0   // exe body (Match/PortTop_004b51d0.cpp)
#define FUN_004b52f0 RwCore_004b52f0   // exe body (RwCore/RwCore_004b52f0.cpp)
#define FUN_004b6520 Orig_004b6520   // exe body (Match/PortTop_004b6520.cpp)
extern "C" {
#include "../../../../re/match/s04/0041db90.c"
}
#endif // MASHED_STANDALONE
