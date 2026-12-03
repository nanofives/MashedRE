// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x004721e0 = re/match/racepath/004721e0.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_004721e0 PortTop_Bound_004721e0
#define FUN_004721b0 PortTop_Bound_004721b0
#define FUN_004c3b30 RwCore_004c3b30   // exe body (RwCore/RwCore_004c3b30.cpp)
#define FUN_004e5fc0 RwCore_004e5fc0   // exe body (RwCore/RwCore_004e5fc0.cpp)
#define FUN_004e6100 RwCore_004e6100   // exe body (RwCore/RwCore_004e6100.cpp)
#define FUN_004e68a0 RwCore_004e68a0   // exe body (RwCore/RwCore_004e68a0.cpp)
extern "C" {
#include "../../../../re/match/racepath/004721e0.c"
}
#endif // MASHED_STANDALONE
