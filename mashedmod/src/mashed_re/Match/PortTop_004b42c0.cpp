// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x004b42c0 = re/match/s18/004b42c0.c
// (L-126 provisional (re/match/PROVISIONAL.tsv), knob path only, not C4). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_004b42c0 PortTop_Bound_004b42c0
#define FUN_004c0ed0 RwCore_004c0ed0   // exe body (RwCore/RwCore_004c0ed0.cpp)
#define FUN_004c1480 PortTop_Bound_004c1480
#define FUN_004c39b0 RwCore_004c39b0   // exe body (RwCore/RwCore_004c39b0.cpp)
#define FUN_004c45f0 RwCore_004c45f0   // exe body (RwCore/RwCore_004c45f0.cpp)
#define FUN_004c4600 RwCore_004c4600   // exe body (RwCore/RwCore_004c4600.cpp)
#define FUN_004c4dc0 RwCore_004c4dc0   // exe body (RwCore/RwCore_004c4dc0.cpp)
extern "C" {
#include "../../../../re/match/s18/004b42c0.c"
}
#endif // MASHED_STANDALONE
