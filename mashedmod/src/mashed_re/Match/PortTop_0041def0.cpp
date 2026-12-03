// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x0041def0 = re/match/s04/0041def0.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_0041def0 PortTop_Bound_0041def0
#define FUN_0042a5d0 PortTop_Bound_0042a5d0
#define FUN_004b51d0 Orig_004b51d0   // exe body (Match/PortTop_004b51d0.cpp)
#define FUN_004b52f0 RwCore_004b52f0   // exe body (RwCore/RwCore_004b52f0.cpp)
#define FUN_004b6520 Orig_004b6520   // exe body (Match/PortTop_004b6520.cpp)
#define FUN_004c0b30 RwCore_004c0b30   // exe body (RwCore/RwCore_004c0b30.cpp)
#define FUN_004c1040 RwCore_004c1040   // exe body (RwCore/RwCore_004c1040.cpp)
#define FUN_004c1340 PortTop_Bound_004c1340
#define FUN_004e69a0 RwCore_004e69a0   // exe body (RwCore/RwCore_004e69a0.cpp)
#define FUN_004e7e30 Orig_004e7e30   // exe body (Match/PortTop_004e7e30.cpp)
extern "C" {
#include "../../../../re/match/s04/0041def0.c"
}
#endif // MASHED_STANDALONE
