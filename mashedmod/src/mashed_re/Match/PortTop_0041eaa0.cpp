// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x0041eaa0 = re/match/s04/0041eaa0.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_0041eaa0 PortTop_Bound_0041eaa0
#define FUN_0040bb30 Search40bb30   // exe body (Match/MatchS02_0040bb30.cpp)
#define FUN_00476cb0 Batch476cb0   // exe body (Match/MatchS12_00476cb0.cpp)
#define FUN_004770c0 Orig_004770c0   // exe body (Match/PortTop_004770c0.cpp)
#define FUN_004b48e0 PortTop_Bound_004b48e0
#define FUN_004c0b30 RwCore_004c0b30   // exe body (RwCore/RwCore_004c0b30.cpp)
#define FUN_004c1c10 RwCore_004c1c10   // exe body (RwCore/RwCore_004c1c10.cpp)
#define FUN_004c1c80 RwCore_004c1c80   // exe body (RwCore/RwCore_004c1c80.cpp)
extern "C" {
#include "../../../../re/match/s04/0041eaa0.c"
}
#endif // MASHED_STANDALONE
