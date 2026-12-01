// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x00574a20 = re/match/rwl06/00574a20.c
// (L-126 provisional (re/match/PROVISIONAL.tsv), knob path only, not C4). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00574a20 PortTop_Bound_00574a20
#define FUN_004a3a90 MashedCrt_strncmp_004a3a90   // exe body (Match/PortTop_CrtString.cpp)
#define FUN_00574920 PortTop_Bound_00574920
#define FUN_005749b0 PortTop_Bound_005749b0
extern "C" {
#include "../../../../re/match/rwl06/00574a20.c"
}
#endif // MASHED_STANDALONE
