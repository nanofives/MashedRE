// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x00417640 = re/match/s03/h3_00417640.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// C unit (BIND-CUNCLEAN-AS-C, re/tools/bind/porttop_bind.py): as C++ (MATCH_PORT, VS2022) the source fails
// with C3861 (state/bulk/cpp_unclean.txt); cl compiles a .c as C, same exe symbol, C-linkage callees.
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00417640 PortTop_Bound_00417640
#define FUN_00426c00 GameStateFlagGet   // exe body (Match/MatchS06_00426c00.cpp)
#define FUN_00452160 PortTop_Bound_00452160   // exe body (Match/PortTop_00452160.cpp)
#define FUN_00452ea0 PortTop_BulkStop_00452ea0   // named stop
#define FUN_00452eb0 PortTop_BulkStop_00452eb0   // named stop
#define FUN_0046d4a0 PtrCompute881ec8   // exe body (Vehicle/VehicleRecordPtr.cpp)
#define FUN_0046d570 PortTop_Bound_0046d570   // exe body (Match/PortTop_0046d570.cpp)
#define FUN_0046d6d0 PortTop_Bound_0046d6d0   // exe body (Match/PortTop_0046d6d0.cpp)
#define FUN_004c3ac0 RwCore_004c3ac0   // exe body (RwCore/RwCore_004c3ac0.cpp)
#include "../../../../re/match/s03/h3_00417640.c"
void *PortTop_Keep_00417640 = (void *)PortTop_Bound_00417640;   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
