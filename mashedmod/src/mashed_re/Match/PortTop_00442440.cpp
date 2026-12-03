// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x00442440 = re/match/s08/00442440.c
// (hooks.csv C4 c4=frida-replay (L-128)). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00442440 PortTop_Bound_00442440
#define FUN_0040dc90 PortTop_Bound_0040dc90   // exe body (Match/PortTop_0040dc90.cpp)
#define FUN_0046d4a0 PtrCompute881ec8   // exe body (Vehicle/VehicleRecordPtr.cpp)
#define FUN_004c4d20 RwCore_004c4d20   // exe body (RwCore/RwCore_004c4d20.cpp)
#define FUN_004c51a0 RwCore_004c51a0   // exe body (RwCore/RwCore_004c51a0.cpp)
extern "C" {
#include "../../../../re/match/s08/00442440.c"
}
extern "C" { void *PortTop_Keep_00442440 = (void *)PortTop_Bound_00442440; }   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
