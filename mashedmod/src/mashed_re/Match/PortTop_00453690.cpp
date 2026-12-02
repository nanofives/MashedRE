// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x00453690 = re/match/racepath/00453690.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00453690 PortTop_Bound_00453690
#define FUN_00474d60 Orig_00474d60   // exe body (Match/PortTop_00474d60.cpp)
#define FUN_00489910 PortTop_Bound_00489910   // exe body (Match/PortTop_00489910.cpp)
#define FUN_004e6680 PortTop_Bound_004e6680   // exe body (Match/PortTop_004e6680.cpp)
extern "C" {
#include "../../../../re/match/racepath/00453690.c"
}
extern "C" { void *PortTop_Keep_00453690 = (void *)PortTop_Bound_00453690; }   // anchor: Match/PortTop_BulkRefs.cpp /include (no bound caller yet)
#endif // MASHED_STANDALONE
