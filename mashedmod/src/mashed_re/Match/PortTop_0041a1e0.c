// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x0041a1e0 = re/match/s03/h1_0041a1e0.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// C unit (BIND-CUNCLEAN-AS-C, re/tools/bind/porttop_bind.py): as C++ (MATCH_PORT, VS2022) the source fails
// with C3861 (state/raceload/cpp_unclean.txt); cl compiles a .c as C, same exe symbol, C-linkage callees.
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_0041a1e0 PortTop_Bound_0041a1e0
#define FUN_0042a5d0 PortTop_Bound_0042a5d0
#define FUN_004b51d0 Orig_004b51d0   // exe body (Match/PortTop_004b51d0.cpp)
#define FUN_004b52f0 RwCore_004b52f0   // exe body (RwCore/RwCore_004b52f0.cpp)
#define FUN_004b6520 Orig_004b6520   // exe body (Match/PortTop_004b6520.cpp)
#define FUN_0041a3e0 PortTop_Local_0041a1e0_0041a3e0   // file-local in this source
#define FUN_0041c2d0 PortTop_Local_0041a1e0_0041c2d0   // file-local in this source
#include "../../../../re/match/s03/h1_0041a1e0.c"
#endif // MASHED_STANDALONE
