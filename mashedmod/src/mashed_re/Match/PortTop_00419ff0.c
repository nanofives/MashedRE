// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x00419ff0 = re/match/s03/h1_00419ff0.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// C unit (BIND-CUNCLEAN-AS-C, re/tools/bind/porttop_bind.py): as C++ (MATCH_PORT, VS2022) the source fails
// with C2065 (state/raceload/cpp_unclean.txt); cl compiles a .c as C, same exe symbol, C-linkage callees.
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00419ff0 PortTop_Bound_00419ff0
#define FUN_0040bb30 Search40bb30   // exe body (Match/MatchS02_0040bb30.cpp)
#define FUN_00418e50 PortTop_Bound_00418e50
#define FUN_00476ae0 Batch476ae0   // exe body (Match/MatchS12_00476ae0.cpp)
#define FUN_00476c10 Batch476c10   // exe body (Render/RfxEmitter.cpp)
#define FUN_004770c0 Orig_004770c0   // exe body (Match/PortTop_004770c0.cpp)
#define FUN_004b6520 Orig_004b6520   // exe body (Match/PortTop_004b6520.cpp)
#include "../../../../re/match/s03/h1_00419ff0.c"
#endif // MASHED_STANDALONE
