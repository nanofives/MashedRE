// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x00487de0 = re/match/s14/00487de0.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// C unit (BIND-CUNCLEAN-AS-C, re/tools/bind/porttop_bind.py): as C++ (MATCH_PORT, VS2022) the source fails
// with C2660 (state/raceload/cpp_unclean.txt); cl compiles a .c as C, same exe symbol, C-linkage callees.
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00487de0 PortTop_Bound_00487de0
#define FUN_00487d70(...) PortTop_RLStop_00487d70()   // named stop; the source passes 1 argument(s), its prototype declares 0
#include "../../../../re/match/s14/00487de0.c"
void *PortTop_Keep_00487de0 = (void *)PortTop_Bound_00487de0;   // anchor: Match/PortTop_BulkRefs.cpp /include (no bound caller yet)
#endif // MASHED_STANDALONE
