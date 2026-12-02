// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x00412190 = re/match/nsa/00412190.c
// (hooks.csv C4 c4=frida-replay (L-128)). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00412190 PortTop_Bound_00412190
#define FUN_00412130 PortTop_RLStop_00412130   // named stop
#define FUN_00426cf0 GetDat0066d6e4   // exe body (Match/MatchS06_00426cf0.cpp)
#define FUN_00426d00 FrontendArraySlotGet   // exe body (Match/MatchS06_00426d00.cpp)
#define FUN_0045bfe0 PortTop_Bound_0045bfe0   // exe body (Match/PortTop_0045bfe0.cpp)
#define FUN_0047d080 PortTop_Bound_0047d080
#define FUN_0047d100 PortTop_Bound_0047d100
#define FUN_0047d180 PortTop_Bound_0047d180   // exe body (Match/PortTop_0047d180.cpp)
#define FUN_004b42c0 PortTop_RLStop_004b42c0   // named stop
#define FUN_004b4430 PortTop_RLStop_004b4430   // named stop
#define FUN_004b4cd0 PortTop_Bound_004b4cd0
#define FUN_004c1340 PortTop_Bound_004c1340
#define FUN_004c13e0 RwCore_004c13e0   // exe body (RwCore/RwCore_004c13e0.cpp)
#define FUN_004c3ac0 RwCore_004c3ac0   // exe body (RwCore/RwCore_004c3ac0.cpp)
#define FUN_004c51a0 RwCore_004c51a0   // exe body (RwCore/RwCore_004c51a0.cpp)
extern "C" {
#include "../../../../re/match/nsa/00412190.c"
}
#endif // MASHED_STANDALONE
