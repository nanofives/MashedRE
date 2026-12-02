// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x00539ec0 = re/match/racepath/00539ec0.c
// (L-126 provisional (re/match/PROVISIONAL.tsv), knob path only, not C4). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00539ec0 PortTop_Bound_00539ec0
#define FUN_004c3b90 RwCore_004c3b90   // exe body (RwCore/RwCore_004c3b90.cpp)
#define FUN_00547450 PortTop_Bound_00547450
extern "C" {
#include "../../../../re/match/racepath/00539ec0.c"
}
#endif // MASHED_STANDALONE
