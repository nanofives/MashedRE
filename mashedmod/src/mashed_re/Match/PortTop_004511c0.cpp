// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x004511c0 = re/match/racepath/004511c0.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_004511c0 PortTop_Bound_004511c0
#define FUN_004c15c0 RwCore_004c15c0   // exe body (RwCore/RwCore_004c15c0.cpp)
#define FUN_004e6ab0 RwCore_004e6ab0   // exe body (RwCore/RwCore_004e6ab0.cpp)
extern "C" {
#include "../../../../re/match/racepath/004511c0.c"
}
#endif // MASHED_STANDALONE
