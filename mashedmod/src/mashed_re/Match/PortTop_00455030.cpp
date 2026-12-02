// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x00455030 = re/match/s09/00455030.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00455030 PortTop_Bound_00455030
#define FUN_00453eb0 PortTop_Bound_00453eb0   // exe body (Match/PortTop_00453eb0.cpp)
#define FUN_004661a0 PortTop_Bound_004661a0
#define FUN_00474d60 Orig_00474d60   // exe body (Match/PortTop_00474d60.cpp)
#define FUN_00474de0 PortTop_Bound_00474de0   // exe body (Match/PortTop_00474de0.cpp)
#define FUN_00476880 PortTop_Bound_00476880
#define FUN_004e45b0 RwCore_004e45b0   // exe body (RwCore/RwCore_004e45b0.cpp)
#define FUN_004e4800 RwCore_004e4800   // exe body (RwCore/RwCore_004e4800.cpp)
#define FUN_00454fa0 PortTop_Local_00455030_00454fa0   // file-local in this source
#define FUN_00454ff0 PortTop_Local_00455030_00454ff0   // file-local in this source
#define FUN_00455910 PortTop_Local_00455030_00455910   // file-local in this source
extern "C" {
#include "../../../../re/match/s09/00455030.c"
}
extern "C" { void *PortTop_Keep_00455030 = (void *)PortTop_Bound_00455030; }   // anchor: Match/PortTop_BulkRefs.cpp /include (no bound caller yet)
#endif // MASHED_STANDALONE
