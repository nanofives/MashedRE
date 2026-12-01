// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x0055f670 = re/match/rwl05/0055f670.c
// (L-126 provisional (re/match/PROVISIONAL.tsv), knob path only, not C4). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// C unit (BIND-CUNCLEAN-AS-C, re/tools/bind/porttop_bind.py): as C++ (MATCH_PORT, VS2022) the source fails
// with C2664 (state/raceload/cpp_unclean.txt); cl compiles a .c as C, same exe symbol, C-linkage callees.
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_0055f670 PortTop_Bound_0055f670
#define FUN_0055f520 PortTop_Bound_0055f520
#define FUN_005672c0 PortTop_Bound_005672c0
#define FUN_00567630 PortTop_Bound_00567630
#define FUN_005687a0 PortTop_Bound_005687a0
#define FUN_005687d0 PortTop_Bound_005687d0
#define FUN_00568c40 PortTop_Bound_00568c40
#define FUN_00568cf0 PortTop_Bound_00568cf0
#include "../../../../re/match/rwl05/0055f670.c"
#endif // MASHED_STANDALONE
