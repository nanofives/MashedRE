// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x004568d0 = re/match/s09/004568d0.c
// (hooks.csv C4 c4=frida-replay (L-128)). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_004568d0 PortTop_Bound_004568d0
#define FUN_00459620 PortTop_BulkStop_00459620   // named stop
#define FUN_0045a0f0 PortTop_BulkStop_0045a0f0   // named stop
#define FUN_0045a110 PortTop_BulkStop_0045a110   // named stop
#define FUN_00474d80 PortTop_Bound_00474d80   // exe body (Match/PortTop_00474d80.cpp)
#define FUN_00476df0 PortTop_Bound_00476df0   // exe body (Match/PortTop_00476df0.cpp)
#define FUN_004c0ed0 RwCore_004c0ed0   // exe body (RwCore/RwCore_004c0ed0.cpp)
#define FUN_004c1480 PortTop_Bound_004c1480   // exe body (Match/PortTop_004c1480.cpp)
#define FUN_004c1520 PortTop_Bound_004c1520   // exe body (Match/PortTop_004c1520.cpp)
#define FUN_004c3d90 PortTop_BulkStop_004c3d90   // named stop
#define FUN_004c4dc0 RwCore_004c4dc0   // exe body (RwCore/RwCore_004c4dc0.cpp)
extern "C" {
#include "../../../../re/match/s09/004568d0.c"
}
extern "C" { void *PortTop_Keep_004568d0 = (void *)PortTop_Bound_004568d0; }   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
