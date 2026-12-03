// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x0046cc40 = re/match/s11/0046cc40.c
// (hooks.csv C4 c4=frida-replay (L-128)). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_0046cc40 PortTop_Bound_0046cc40
#define FUN_0040e350 GetRenderSubMode   // exe body (Match/MatchS02_0040e350.cpp)
#define FUN_00468b40 VehicleContactHistoryLookup   // exe body (Match/MatchS11_00468b40.cpp)
extern "C" {
#include "../../../../re/match/s11/0046cc40.c"
}
extern "C" { void *PortTop_Keep_0046cc40 = (void *)PortTop_Bound_0046cc40; }   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
