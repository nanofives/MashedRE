// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x0053dea0 = re/match/rwl03/0053dea0.c
// (L-126 provisional (re/match/PROVISIONAL.tsv), knob path only, not C4). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_0053dea0 PortTop_Bound_0053dea0
#define FUN_004d7ff0 Orig_004d7ff0   // exe body (Match/PortTop_004d7ff0.cpp)
#define FUN_004d8480 RwCore_004d8480   // exe body (RwCore/RwCore_004d8480.cpp)
#define FUN_0053de50 PortTop_Bound_0053de50   // exe body (Match/PortTop_0053de50.cpp)
#define FUN_0053e430 PortTop_Bound_0053e430
#define FUN_0053e5d0 PortTop_Bound_0053e5d0
#define FUN_0053e690 PortTop_Bound_0053e690   // exe body (Match/PortTop_0053e690.cpp)
#define FUN_0053e6d0 PortTop_Bound_0053e6d0
#define FUN_0053e6f0 PortTop_Bound_0053e6f0   // exe body (Match/PortTop_0053e6f0.cpp)
#define FUN_0053e730 PortTop_Bound_0053e730   // exe body (Match/PortTop_0053e730.cpp)
#define FUN_0053e760 PortTop_Bound_0053e760   // exe body (Match/PortTop_0053e760.cpp)
#define FUN_005c24e0 ddkcrt_qsort   // exe body (ddkcrt:qsort.obj:_qsort)
extern "C" {
#include "../../../../re/match/rwl03/0053dea0.c"
}
#endif // MASHED_STANDALONE
