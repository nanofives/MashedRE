// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x00404320 = re/match/s01/00403fa0.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00404320 PortTop_Bound_00404320
#define FUN_00403c60 PortTop_Bound_00403c60
#define FUN_00403d30 PortTop_Bound_00403d30
#define FUN_00403db0 PortTop_Bound_00403db0
#define FUN_00403ed0 PortTop_Bound_00403ed0
#define FUN_004041c0 PortTop_Bound_004041c0
#define FUN_0040e350 GetRenderSubMode   // exe body (Match/MatchS02_0040e350.cpp)
#define FUN_00427e00 RwCore_00427e00   // exe body (RwCore/RwCore_00427e00.cpp)
#define FUN_004c19f0 RwCore_004c19f0   // exe body (RwCore/RwCore_004c19f0.cpp)
#define FUN_004c1a00 RwCore_004c1a00   // exe body (RwCore/RwCore_004c1a00.cpp)
#define FUN_004c1c80 RwCore_004c1c80   // exe body (RwCore/RwCore_004c1c80.cpp)
#define FUN_00403fa0 PortTop_Local_00404320_00403fa0   // file-local in this source
extern "C" {
#include "../../../../re/match/s01/00403fa0.c"
}
#endif // MASHED_STANDALONE
