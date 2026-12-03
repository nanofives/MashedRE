// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x0041cb10 = re/match/s04/0041c320.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_0041cb10 PortTop_Bound_0041cb10
#define FUN_0042a5d0 PortTop_Bound_0042a5d0
#define FUN_0042a6b0 PortTop_Bound_0042a6b0
#define FUN_004b3fc0 Orig_004b3fc0   // exe body (Match/PortTop_004b3fc0.cpp)
#define FUN_004b5190 RwCore_004b5190   // exe body (RwCore/RwCore_004b5190.cpp)
#define FUN_004b6520 Orig_004b6520   // exe body (Match/PortTop_004b6520.cpp)
#define FUN_004c5c80 RwCore_004c5c80   // exe body (RwCore/RwCore_004c5c80.cpp)
#define FUN_004e6ab0 RwCore_004e6ab0   // exe body (RwCore/RwCore_004e6ab0.cpp)
#define FUN_0041c320 PortTop_Local_0041cb10_0041c320   // file-local in this source
extern "C" {
#include "../../../../re/match/s04/0041c320.c"
}
#endif // MASHED_STANDALONE
