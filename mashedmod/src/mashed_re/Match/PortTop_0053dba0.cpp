// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x0053dba0 = re/match/rwl03/0053dba0.c
// (L-126 provisional (re/match/PROVISIONAL.tsv), knob path only, not C4). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_0053dba0 PortTop_Bound_0053dba0
#define FUN_004c1800 Orig_004c1800   // exe body (Match/PortTop_004c1800.cpp)
#define FUN_004c1840 Orig_004c1840   // exe body (Match/PortTop_004c1840.cpp)
#define FUN_0053d5a0 RwCore_0053d5a0   // exe body (RwCore/RwCore_0053d5a0.cpp)
#define FUN_0053de50 PortTop_Bound_0053de50   // exe body (Match/PortTop_0053de50.cpp)
#define FUN_0053dea0 PortTop_RLStop_0053dea0   // named stop
#define FUN_0053e790 PortTop_Bound_0053e790   // exe body (Match/PortTop_0053e790.cpp)
#define FUN_0053e7f0 PortTop_Bound_0053e7f0   // exe body (Match/PortTop_0053e7f0.cpp)
extern "C" {
#include "../../../../re/match/rwl03/0053dba0.c"
}
#endif // MASHED_STANDALONE
