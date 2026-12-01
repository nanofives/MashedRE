// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x00546b10 = re/match/s24/00546b10.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00546b10 PortTop_Bound_00546b10
#define FUN_004c3b30 RwCore_004c3b30   // exe body (RwCore/RwCore_004c3b30.cpp)
#define FUN_00546bf0 PortTop_Bound_00546bf0
#define FUN_00546c50 PortTop_Bound_00546c50
#define FUN_00546cb0 PortTop_Bound_00546cb0
extern "C" {
#include "../../../../re/match/s24/00546b10.c"
}
#endif // MASHED_STANDALONE
