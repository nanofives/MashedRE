// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x0045abb0 = re/match/racepath/0045abb0.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_0045abb0 PortTop_Bound_0045abb0
#define FUN_00489910 PortTop_Bound_00489910   // exe body (Match/PortTop_00489910.cpp)
extern "C" {
#include "../../../../re/match/racepath/0045abb0.c"
}
extern "C" { void *PortTop_Keep_0045abb0 = (void *)PortTop_Bound_0045abb0; }   // anchor: Match/PortTop_BulkRefs.cpp /include (no bound caller yet)
#endif // MASHED_STANDALONE
