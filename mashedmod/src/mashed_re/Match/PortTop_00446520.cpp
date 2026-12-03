// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x00446520 = re/match/s08/00446520.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00446520 PortTop_Bound_00446520
#define FUN_00405890 Pred405890   // exe body (Match/MatchS01.cpp)
#define FUN_00407600 PortTop_Bound_00407600   // exe body (Match/PortTop_00407600.cpp)
#define FUN_00408a50 PerCarRaceProgressGet   // exe body (Match/MatchS01.cpp)
#define FUN_0040e180 PortTop_RFStop_0040e180   // named stop
#define FUN_0040e350 GetRenderSubMode   // exe body (Match/MatchS02_0040e350.cpp)
#define FUN_0040e370 IsCarSlotActive   // exe body (Match/MatchS02_0040e370.cpp)
#define FUN_00417730 VehicleRaceAngleGet   // exe body (Vehicle/VehicleState.cpp)
#define FUN_0041ef60 PortTop_Bound_0041ef60
#define FUN_0041f120 PortTop_Bound_0041f120
#define FUN_00426bb0 Global66d6d8Get   // exe body (Match/MatchS06_00426bb0.cpp)
#define FUN_00426c00 GameStateFlagGet   // exe body (Match/MatchS06_00426c00.cpp)
#define FUN_0042f6a0 GetRaceSubMode   // exe body (Match/MatchS07_0042f6a0.cpp)
#define FUN_00441700 PortTop_Bound_00441700
#define FUN_00441760 PortTop_Bound_00441760
#define FUN_00441820 PortTop_Bound_00441820
#define FUN_00442600 PortTop_Bound_00442600
#define FUN_004427c0 PortTop_BulkStop_004427c0   // named stop
#define FUN_00442a20 PortTop_Bound_00442a20
#define FUN_00442a60 PortTop_Bound_00442a60
#define FUN_004464c0 PortTop_RFStop_004464c0   // named stop
#define FUN_0045bfe0 PortTop_Bound_0045bfe0   // exe body (Match/PortTop_0045bfe0.cpp)
#define FUN_0045c350 PortTop_Bound_0045c350   // exe body (Match/PortTop_0045c350.cpp)
#define FUN_004671a0 RwCore_004671a0   // exe body (RwCore/RwCore_004671a0.cpp)
#define FUN_00467210 PortTop_Bound_00467210   // exe body (Match/PortTop_00467210.cpp)
#define FUN_0046c7b0 PortTop_Bound_0046c7b0   // exe body (Match/PortTop_0046c7b0.cpp)
#define FUN_0046cb30 PortTop_Bound_0046cb30   // exe body (Match/PortTop_0046cb30.cpp)
#define FUN_0046cbb0 PortTop_Bound_0046cbb0   // exe body (Match/PortTop_0046cbb0.cpp)
#define FUN_0046d4a0 PtrCompute881ec8   // exe body (Vehicle/VehicleRecordPtr.cpp)
#define FUN_00472650 PortTop_Bound_00472650   // exe body (Match/PortTop_00472650.cpp)
#define FUN_004b4430 PortTop_RLStop_004b4430   // named stop
#define FUN_004b4cd0 PortTop_Bound_004b4cd0   // exe body (Match/PortTop_004b4cd0.cpp)
#define FUN_004c39b0 RwCore_004c39b0   // exe body (RwCore/RwCore_004c39b0.cpp)
#define FUN_004c3ac0 RwCore_004c3ac0   // exe body (RwCore/RwCore_004c3ac0.cpp)
#define FUN_004c3b30 RwCore_004c3b30   // exe body (RwCore/RwCore_004c3b30.cpp)
#define FUN_004c3df0 RwV3dTransformPoints   // exe body (Match/MatchS19_004c3df0.cpp)
#define FUN_004c4d20 RwCore_004c4d20   // exe body (RwCore/RwCore_004c4d20.cpp)
#define FUN_004c51a0 RwCore_004c51a0   // exe body (RwCore/RwCore_004c51a0.cpp)
extern "C" {
#include "../../../../re/match/s08/00446520.c"
}
extern "C" { void *PortTop_Keep_00446520 = (void *)PortTop_Bound_00446520; }   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
