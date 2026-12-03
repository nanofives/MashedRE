// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x00415880 = re/match/racepath/00415880.c
// (hooks.csv C4 c4=frida-replay (L-128)). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00415880 PortTop_Bound_00415880
#define FUN_00408a50 PerCarRaceProgressGet   // exe body (Match/MatchS01.cpp)
#define FUN_00408af0 AiVehicleFieldPtrGet   // exe body (Ai/AiVehicleFieldGetters.cpp)
#define FUN_0040e470 CarSlotStateGet   // exe body (Match/MatchS02_0040e470.cpp)
#define FUN_00426bb0 Global66d6d8Get   // exe body (Match/MatchS06_00426bb0.cpp)
#define FUN_0046c7b0 PortTop_Bound_0046c7b0   // exe body (Match/PortTop_0046c7b0.cpp)
#define FUN_0046cbb0 PortTop_Bound_0046cbb0   // exe body (Match/PortTop_0046cbb0.cpp)
#define FUN_0046cc10 VehicleFloatFieldAsInt   // exe body (Match/MatchS11_0046cc10.cpp)
#define FUN_0046d4a0 PtrCompute881ec8   // exe body (Vehicle/VehicleRecordPtr.cpp)
#define FUN_0046d510 PortTop_Bound_0046d510   // exe body (Match/PortTop_0046d510.cpp)
#define FUN_0046d6d0 PortTop_Bound_0046d6d0   // exe body (Match/PortTop_0046d6d0.cpp)
#define FUN_004c39b0 RwCore_004c39b0   // exe body (RwCore/RwCore_004c39b0.cpp)
#define FUN_004c3ac0 RwCore_004c3ac0   // exe body (RwCore/RwCore_004c3ac0.cpp)
extern "C" {
#include "../../../../re/match/racepath/00415880.c"
}
extern "C" { void *PortTop_Keep_00415880 = (void *)PortTop_Bound_00415880; }   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
