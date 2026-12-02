// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x00454b30 = re/match/racepath/00454b30.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00454b30 PortTop_Bound_00454b30
#define FUN_004770a0 PortTop_Bound_004770a0   // exe body (Match/PortTop_004770a0.cpp)
#define FUN_004a2c48 MashedCrt_ftol2_004a2c48   // exe body (Match/PortTop_CrtHelpers.cpp)
#define FUN_004b5750 PortTop_RLStop_004b5750   // named stop
#define FUN_004c3b30 RwCore_004c3b30   // exe body (RwCore/RwCore_004c3b30.cpp)
extern "C" {
#include "../../../../re/match/racepath/00454b30.c"
}
extern "C" { void *PortTop_Keep_00454b30 = (void *)PortTop_Bound_00454b30; }   // anchor: Match/PortTop_BulkRefs.cpp /include (no bound caller yet)
#endif // MASHED_STANDALONE
