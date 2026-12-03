// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x0048aa50 = re/match/s14/0048aa50.c
// (hooks.csv C4 c4=frida-replay (L-128)). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_0048aa50 PortTop_Bound_0048aa50
#define FUN_00472650 PortTop_Bound_00472650   // exe body (Match/PortTop_00472650.cpp)
#define FUN_0048a850 PortTop_Bound_0048a850   // exe body (Match/PortTop_0048a850.cpp)
#define FUN_004c39b0 RwCore_004c39b0   // exe body (RwCore/RwCore_004c39b0.cpp)
extern "C" {
#include "../../../../re/match/s14/0048aa50.c"
}
extern "C" { void *PortTop_Keep_0048aa50 = (void *)PortTop_Bound_0048aa50; }   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
