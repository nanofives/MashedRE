// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x00414a70 = re/match/s03/h4_00414300.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// C unit (BIND-CUNCLEAN-AS-C, re/tools/bind/porttop_bind.py): as C++ (MATCH_PORT, VS2022) the source fails
// with C2065 (state/bulk/cpp_unclean.txt); cl compiles a .c as C, same exe symbol, C-linkage callees.
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00414a70 PortTop_Bound_00414a70
#define FUN_00408a50 PerCarRaceProgressGet   // exe body (Match/MatchS01.cpp)
#define FUN_0040e370 IsCarSlotActive   // exe body (Match/MatchS02_0040e370.cpp)
#define FUN_0040e470 CarSlotStateGet   // exe body (Match/MatchS02_0040e470.cpp)
#define FUN_00426bb0 Global66d6d8Get   // exe body (Match/MatchS06_00426bb0.cpp)
#define FUN_0046d4a0 PtrCompute881ec8   // exe body (Vehicle/VehicleRecordPtr.cpp)
#define FUN_0046d510 PortTop_Bound_0046d510   // exe body (Match/PortTop_0046d510.cpp)
#define FUN_0046d6d0 PortTop_Bound_0046d6d0   // exe body (Match/PortTop_0046d6d0.cpp)
#define FUN_004c3ac0 RwCore_004c3ac0   // exe body (RwCore/RwCore_004c3ac0.cpp)
#define FUN_004c3b30 RwCore_004c3b30   // exe body (RwCore/RwCore_004c3b30.cpp)
#define FUN_00414300 PortTop_Local_00414a70_00414300   // file-local in this source
#include "../../../../re/match/s03/h4_00414300.c"
void *PortTop_Keep_00414a70 = (void *)PortTop_Bound_00414a70;   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
