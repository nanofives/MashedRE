// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x00427ad0 = re/match/s06/00427ad0.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00427ad0 PortTop_Bound_00427ad0
#define FUN_00427780 RwCore_00427780   // exe body (RwCore/RwCore_00427780.cpp)
#define FUN_004277a0 RwCore_004277a0   // exe body (RwCore/RwCore_004277a0.cpp)
#define FUN_00552d10 RwCore_00552d10   // exe body (RwCore/RwCore_00552d10.cpp)
#define FUN_00552d70 RwCore_00552d70   // exe body (RwCore/RwCore_00552d70.cpp)
#define FUN_005555b0 RwCore_005555b0   // exe body (RwCore/RwCore_005555b0.cpp)
#define FUN_00556e90 RwCore_00556e90   // exe body (RwCore/RwCore_00556e90.cpp)
extern "C" {
#include "../../../../re/match/s06/00427ad0.c"
}
#endif // MASHED_STANDALONE
