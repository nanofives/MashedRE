// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x00567c40 = re/match/rwl06/00567c40.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00567c40 PortTop_Bound_00567c40
#define FUN_00574a20 PortTop_RLStop_00574a20   // named stop
#define FUN_00574ac0 PortTop_Bound_00574ac0
extern "C" {
#include "../../../../re/match/rwl06/00567c40.c"
}
extern "C" { void *PortTop_Keep_00567c40 = (void *)PortTop_Bound_00567c40; }   // anchor: Match/PortTop_BulkRefs.cpp /include (no bound caller yet)
#endif // MASHED_STANDALONE
