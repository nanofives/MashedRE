// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x00418860 = re/match/s03/h3_00418860.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// C unit (BIND-CUNCLEAN-AS-C, re/tools/bind/porttop_bind.py): as C++ (MATCH_PORT, VS2022) the source fails
// with C2065 (state/bulk/cpp_unclean.txt); cl compiles a .c as C, same exe symbol, C-linkage callees.
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00418860 PortTop_Bound_00418860
#define FUN_0040e470 CarSlotStateGet   // exe body (Match/MatchS02_0040e470.cpp)
#define FUN_0040e480 CarSlotStateSet   // exe body (Match/MatchS02_0040e480.cpp)
#define FUN_004177b0 PortTop_Bound_004177b0
#define FUN_00418560 PortTop_Bound_00418560
#define FUN_0042f6a0 GetRaceSubMode   // exe body (Match/MatchS07_0042f6a0.cpp)
#define FUN_00443080 PortTop_Bound_00443080   // exe body (Match/PortTop_00443080.cpp)
#define FUN_0046c7b0 PortTop_Bound_0046c7b0   // exe body (Match/PortTop_0046c7b0.cpp)
#include "../../../../re/match/s03/h3_00418860.c"
void *PortTop_Keep_00418860 = (void *)PortTop_Bound_00418860;   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
