// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x004c2bb0 = re/match/rwta/004c2bb0.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// C unit (BIND-CUNCLEAN-AS-C, re/tools/bind/porttop_bind.py): as C++ (MATCH_PORT, VS2022) the source fails
// with C2632 (state/bulk/cpp_unclean.txt); cl compiles a .c as C, same exe symbol, C-linkage callees.
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_004c2bb0 PortTop_Bound_004c2bb0
#define FUN_0045b350(...) RwInitNullStub()   // exe body (Match/MatchS09_0045b350.cpp); the source passes 1 argument(s), its prototype declares 0
#define FUN_004d80d0 RwCore_004d80d0   // exe body (RwCore/RwCore_004d80d0.cpp)
#include "../../../../re/match/rwta/004c2bb0.c"
void *PortTop_Keep_004c2bb0 = (void *)PortTop_Bound_004c2bb0;   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
