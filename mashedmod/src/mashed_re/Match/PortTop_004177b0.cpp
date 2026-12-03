// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x004177b0 = re/match/racepath/004177b0.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_004177b0 PortTop_Bound_004177b0
#define FUN_00407a20 GetAiLapCounter   // exe body (Match/MatchS01_00407a20.cpp)
#define FUN_00408ad0 RaceScoreFloatGetBySlot   // exe body (Match/MatchS01.cpp)
#define FUN_0040e350 GetRenderSubMode   // exe body (Match/MatchS02_0040e350.cpp)
#define FUN_0040e470 CarSlotStateGet   // exe body (Match/MatchS02_0040e470.cpp)
#define FUN_00417730 VehicleRaceAngleGet   // exe body (Vehicle/VehicleState.cpp)
#define FUN_00443080 PortTop_Bound_00443080   // exe body (Match/PortTop_00443080.cpp)
#define FUN_00454a30 PortTop_Bound_00454a30
#define FUN_0046dd80 Float61313cGet   // exe body (Match/MatchS11_0046dd80.cpp)
#define FUN_0046dd90 PortTop_Bound_0046dd90
#define FUN_00472650 PortTop_Bound_00472650   // exe body (Match/PortTop_00472650.cpp)
extern "C" {
#include "../../../../re/match/racepath/004177b0.c"
}
extern "C" { void *PortTop_Keep_004177b0 = (void *)PortTop_Bound_004177b0; }   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
