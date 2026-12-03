// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x0040b290 = re/match/s02/0040b290.c
// (hooks.csv C4 c4=frida-replay (L-128)). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_0040b290 PortTop_Bound_0040b290
#define FUN_0040e340 GetLiveCarCount   // exe body (Match/MatchS02_0040e340.cpp)
#define FUN_0040e350 GetRenderSubMode   // exe body (Match/MatchS02_0040e350.cpp)
#define FUN_0040e370 IsCarSlotActive   // exe body (Match/MatchS02_0040e370.cpp)
#define FUN_0042f500 GetDat0067ea64   // exe body (Match/MatchS07_0042f500.cpp)
extern "C" {
#include "../../../../re/match/s02/0040b290.c"
}
extern "C" { void *PortTop_Keep_0040b290 = (void *)PortTop_Bound_0040b290; }   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
