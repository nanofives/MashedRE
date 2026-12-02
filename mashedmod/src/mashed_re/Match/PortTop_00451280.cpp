// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x00451280 = re/match/racepath/00451280.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00451280 PortTop_Bound_00451280
#define FUN_0040bb30 Search40bb30   // exe body (Match/MatchS02_0040bb30.cpp)
#define FUN_004511c0 PortTop_Bound_004511c0
#define FUN_00475090 PortTop_Bound_00475090
#define FUN_004758f0 PortTop_RLStop_004758f0   // named stop
#define FUN_00489ce0 PortTop_Bound_00489ce0   // exe body (Match/PortTop_00489ce0.cpp)
#define FUN_00489dc0 PortTop_Bound_00489dc0
#define FUN_0048bd90 PortTop_Bound_0048bd90
#define FUN_00558ca0 PortTop_Bound_00558ca0
extern "C" {
#include "../../../../re/match/racepath/00451280.c"
}
extern "C" { void *PortTop_Keep_00451280 = (void *)PortTop_Bound_00451280; }   // anchor: Match/PortTop_BulkRefs.cpp /include (no bound caller yet)
#endif // MASHED_STANDALONE
