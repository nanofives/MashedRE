// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x00564c80 = re/match/rwps/00564c80.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00564c80 PortTop_Bound_00564c80
#define FUN_005641b0 PortTop_Bound_005641b0
#define FUN_00564310 PortTop_Bound_00564310
#define FUN_005646c0 PortTop_RLStop_005646c0   // named stop
#define FUN_00565120 PortTop_Bound_00565120
#define FUN_00565160 FUN_00565160   // exe body (Collision/RwpSolverLeaves1.cpp)
#define FUN_005651b0 PortTop_Bound_005651b0
extern "C" {
#include "../../../../re/match/rwps/00564c80.c"
}
#endif // MASHED_STANDALONE
