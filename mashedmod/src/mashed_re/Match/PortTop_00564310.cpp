// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x00564310 = re/match/rwl05/00564310.c
// (hooks.csv C4 c4=frida-replay (L-128)). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00564310 PortTop_Bound_00564310
#define _rand ddkcrt_rand   // the libcmt rand 0x005c229b: DDK libcmt rand.obj _rand renamed _ddkcrt_rand (ddkcrt route, BIND-DDKCRT-ROUTE); source calls it as _rand
extern "C" {
#include "../../../../re/match/rwl05/00564310.c"
}
#endif // MASHED_STANDALONE
