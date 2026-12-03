// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x00412cf0 = re/match/s03/h2_00412cf0.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// C unit (BIND-CUNCLEAN-AS-C, re/tools/bind/porttop_bind.py): as C++ (MATCH_PORT, VS2022) the source fails
// with C3861 (state/bulk/cpp_unclean.txt); cl compiles a .c as C, same exe symbol, C-linkage callees.
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00412cf0 PortTop_Bound_00412cf0
#define FUN_004726f0 PortTop_Bound_004726f0   // exe body (Match/PortTop_004726f0.cpp)
#define FUN_004c3ac0 RwCore_004c3ac0   // exe body (RwCore/RwCore_004c3ac0.cpp)
#include "../../../../re/match/s03/h2_00412cf0.c"
void *PortTop_Keep_00412cf0 = (void *)PortTop_Bound_00412cf0;   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
