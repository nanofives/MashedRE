// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x0045a130 = re/match/s09/0045a130.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_0045a130 PortTop_Bound_0045a130
#define FUN_004770a0 PortTop_Bound_004770a0   // exe body (Match/PortTop_004770a0.cpp)
#define FUN_004e6680 PortTop_Bound_004e6680   // exe body (Match/PortTop_004e6680.cpp)
extern "C" {
#include "../../../../re/match/s09/0045a130.c"
}
#endif // MASHED_STANDALONE
