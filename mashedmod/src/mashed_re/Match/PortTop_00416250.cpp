// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x00416250 = re/match/t01g/00416250.c
// (hooks.csv C4 c4=frida-replay (L-128)). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00416250 PortTop_Bound_00416250
#define FUN_00408af0 AiVehicleFieldPtrGet   // exe body (Ai/AiVehicleFieldGetters.cpp)
#define FUN_0040e350 GetRenderSubMode   // exe body (Match/MatchS02_0040e350.cpp)
#define FUN_00414570 PortTop_BulkStop_00414570   // named stop
#define FUN_004148b0 PortTop_BulkStop_004148b0   // named stop
#define FUN_00414a70 PortTop_BulkStop_00414a70   // named stop
#define FUN_00414c30 PortTop_BulkStop_00414c30   // named stop
#define FUN_00414f00 PortTop_BulkStop_00414f00   // named stop
#define FUN_00415020 PortTop_BulkStop_00415020   // named stop
#define FUN_004150e0 PortTop_BulkStop_004150e0   // named stop
#define FUN_00415220 PortTop_BulkStop_00415220   // named stop
#define FUN_00415880 PortTop_Bound_00415880
#define FUN_00415d00 PortTop_BulkStop_00415d00   // named stop
#define FUN_00415e20 PortTop_BulkStop_00415e20   // named stop
#define FUN_00416060 PortTop_BulkStop_00416060   // named stop
#define FUN_004161e0 PortTop_BulkStop_004161e0   // named stop
#define FUN_00426c00 GameStateFlagGet   // exe body (Match/MatchS06_00426c00.cpp)
#define FUN_00443080 PortTop_Bound_00443080   // exe body (Match/PortTop_00443080.cpp)
#define FUN_00443440 PortTop_BulkStop_00443440   // named stop
#define FUN_0046d4a0 PtrCompute881ec8   // exe body (Vehicle/VehicleRecordPtr.cpp)
#define FUN_0046d510 PortTop_Bound_0046d510   // exe body (Match/PortTop_0046d510.cpp)
#define FUN_0046d6a0 PortTop_Bound_0046d6a0   // exe body (Match/PortTop_0046d6a0.cpp)
#define FUN_0046d6d0 PortTop_Bound_0046d6d0   // exe body (Match/PortTop_0046d6d0.cpp)
extern "C" {
#include "../../../../re/match/t01g/00416250.c"
}
extern "C" { void *PortTop_Keep_00416250 = (void *)PortTop_Bound_00416250; }   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
