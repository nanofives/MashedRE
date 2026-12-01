// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x0055ab30 = re/match/rwps/0055ab30.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_0055ab30 PortTop_Bound_0055ab30
#define FUN_00564c80 PortTop_Bound_00564c80
#define FUN_00565260 PortTop_RLStop_00565260   // named stop
extern "C" {
#include "../../../../re/match/rwps/0055ab30.c"
}
#endif // MASHED_STANDALONE
