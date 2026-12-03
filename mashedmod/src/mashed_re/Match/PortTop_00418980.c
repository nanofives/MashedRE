// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x00418980 = re/match/s03/h1_00418980.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// C unit (BIND-CUNCLEAN-AS-C, re/tools/bind/porttop_bind.py): as C++ (MATCH_PORT, VS2022) the source fails
// with C3861 (state/raceload/cpp_unclean.txt); cl compiles a .c as C, same exe symbol, C-linkage callees.
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00418980 PortTop_Bound_00418980
#define FUN_0041a060 PortTop_Local_004194f0_0041a060   // exe body (Match/PortTop_004194f0.c)
#include "../../../../re/match/s03/h1_00418980.c"
#endif // MASHED_STANDALONE
