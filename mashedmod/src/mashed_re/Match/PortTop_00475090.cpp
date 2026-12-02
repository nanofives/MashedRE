// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x00475090 = re/match/racepath/00475090.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00475090 PortTop_Bound_00475090
#define FUN_004a2b60 MashedCrt_sprintf_004a2b60   // exe body (Match/PortTop_CrtStdio.cpp)
#define FUN_004c5c00 RwCore_004c5c00   // exe body (RwCore/RwCore_004c5c00.cpp)
extern "C" {
#include "../../../../re/match/racepath/00475090.c"
}
#endif // MASHED_STANDALONE
