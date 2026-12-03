// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x00418560 = re/match/racepath/00418560.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00418560 PortTop_Bound_00418560
#define FUN_00407a40 PortTop_RFStop_00407a40   // named stop
#define FUN_0040e350 GetRenderSubMode   // exe body (Match/MatchS02_0040e350.cpp)
#define FUN_0040e4a0 PortTop_Bound_0040e4a0   // exe body (Match/PortTop_0040e4a0.cpp)
#define FUN_00413fe0 PortTop_BulkStop_00413fe0   // named stop
#define FUN_00416250 PortTop_Bound_00416250
#define FUN_00416a30 PortTop_BulkStop_00416a30   // named stop
#define FUN_00417180 PortTop_BulkStop_00417180   // named stop
#define FUN_00417640 PortTop_BulkStop_00417640   // named stop
#define FUN_00417da0 PortTop_BulkStop_00417da0   // named stop
#define FUN_00426c00 GameStateFlagGet   // exe body (Match/MatchS06_00426c00.cpp)
extern "C" {
#include "../../../../re/match/racepath/00418560.c"
}
extern "C" { void *PortTop_Keep_00418560 = (void *)PortTop_Bound_00418560; }   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
