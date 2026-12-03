// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x00414030 = re/match/s03/h4_00417180.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// C unit (BIND-CUNCLEAN-AS-C, re/tools/bind/porttop_bind.py): as C++ (MATCH_PORT, VS2022) the source fails
// with C2065 (state/bulk/cpp_unclean.txt); cl compiles a .c as C, same exe symbol, C-linkage callees.
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00414030 PortTop_Bound_00414030
#define FUN_00472650 PortTop_Bound_00472650   // exe body (Match/PortTop_00472650.cpp)
#define FUN_00417180 PortTop_Local_00414030_00417180   // file-local in this source
#define FUN_00417180 PortTop_Bound_00417180   // member of this source, its only exe copy
#include "../../../../re/match/s03/h4_00417180.c"
void *PortTop_Keep_00414030 = (void *)PortTop_Bound_00414030;   // anchor: BulkRefs /include
void *PortTop_Keep_00417180 = (void *)PortTop_Bound_00417180;   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
