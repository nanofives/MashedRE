// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x004809e0 = re/match/s13/004809e0.c
// (hooks.csv C4 c4=frida-replay (L-128)). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_004809e0 PortTop_Bound_004809e0
#define FUN_00426c00 GameStateFlagGet   // exe body (Match/MatchS06_00426c00.cpp)
#define FUN_0046d4a0 PtrCompute881ec8   // exe body (Vehicle/VehicleRecordPtr.cpp)
#define FUN_004c0e50 RwCore_004c0e50   // exe body (RwCore/RwCore_004c0e50.cpp)
#define FUN_004c3df0 RwV3dTransformPoints   // exe body (Match/MatchS19_004c3df0.cpp)
#define FUN_004c45f0 RwCore_004c45f0   // exe body (RwCore/RwCore_004c45f0.cpp)
#define FUN_0055ac00 PortTop_Bound_0055ac00   // exe body (Match/PortTop_0055ac00.cpp)
#define FUN_0055ae70 PortTop_Bound_0055ae70   // exe body (Match/PortTop_0055ae70.cpp)
#define FUN_0055dff0 PortTop_Bound_0055dff0   // exe body (Match/PortTop_0055dff0.cpp)
#define FUN_0057c210 PortTop_Bound_0057c210   // exe body (Match/PortTop_0057c210.cpp)
extern "C" {
#include "../../../../re/match/s13/004809e0.c"
}
extern "C" { void *PortTop_Keep_004809e0 = (void *)PortTop_Bound_004809e0; }   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
