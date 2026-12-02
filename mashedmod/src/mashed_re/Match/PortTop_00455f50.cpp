// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x00455f50 = re/match/racepath/00455f50.c
// (L-126 provisional (re/match/PROVISIONAL.tsv), knob path only, not C4). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00455f50 PortTop_Bound_00455f50
#define FUN_0040e350 GetRenderSubMode   // exe body (Match/MatchS02_0040e350.cpp)
#define FUN_00489c30 PortTop_Bound_00489c30
extern "C" {
#include "../../../../re/match/racepath/00455f50.c"
}
extern "C" { void *PortTop_Keep_00455f50 = (void *)PortTop_Bound_00455f50; }   // anchor: Match/PortTop_BulkRefs.cpp /include (no bound caller yet)
#endif // MASHED_STANDALONE
