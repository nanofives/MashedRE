// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x00441820 = re/match/s08/00441820.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00441820 PortTop_Bound_00441820
#define FUN_00409790 PortTop_Bound_00409790
#define FUN_004098a0 PortTop_BulkStop_004098a0   // named stop
#define FUN_00426cc0 VehicleTable4cPtrGet   // exe body (Match/MatchS06_00426cc0.cpp)
#define FUN_00426d00 FrontendArraySlotGet   // exe body (Match/MatchS06_00426d00.cpp)
#define FUN_004c3df0 RwV3dTransformPoints   // exe body (Match/MatchS19_004c3df0.cpp)
#define FUN_004c4d20 RwCore_004c4d20   // exe body (RwCore/RwCore_004c4d20.cpp)
extern "C" {
#include "../../../../re/match/s08/00441820.c"
}
extern "C" { void *PortTop_Keep_00441820 = (void *)PortTop_Bound_00441820; }   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
