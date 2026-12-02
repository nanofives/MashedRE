// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x0048bc20 = re/match/racepath/0048bc20.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_0048bc20 PortTop_Bound_0048bc20
#define FUN_004c0b30 RwCore_004c0b30   // exe body (RwCore/RwCore_004c0b30.cpp)
#define FUN_004e7e30 Orig_004e7e30   // exe body (Match/PortTop_004e7e30.cpp)
#define FUN_004e8090 Orig_004e8090   // exe body (Match/PortTop_004e8090.cpp)
#define FUN_00534b60 RwCore_00534b60   // exe body (RwCore/RwCore_00534b60.cpp)
extern "C" {
#include "../../../../re/match/racepath/0048bc20.c"
}
#endif // MASHED_STANDALONE
