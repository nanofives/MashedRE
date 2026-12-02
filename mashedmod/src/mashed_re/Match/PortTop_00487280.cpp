// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x00487280 = re/match/racepath/00487280.c
// (L-126 provisional (re/match/PROVISIONAL.tsv), knob path only, not C4). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00487280 PortTop_Bound_00487280
#define FUN_004260b0 GetDat0065743c   // exe body (Match/MatchS06_004260b0.cpp)
#define FUN_0045c030 PortTop_Bound_0045c030
#define FUN_0045c110 PortTop_Bound_0045c110   // exe body (Match/PortTop_0045c110.cpp)
#define FUN_004726f0 PortTop_Bound_004726f0   // exe body (Match/PortTop_004726f0.cpp)
#define FUN_00487180 PortTop_Bound_00487180
#define FUN_004a3384 MashedCrt_acos_004a3384   // exe body (Match/PortTop_CrtMath.cpp)
#define FUN_004c0ed0 RwCore_004c0ed0   // exe body (RwCore/RwCore_004c0ed0.cpp)
#define FUN_004c39b0 RwCore_004c39b0   // exe body (RwCore/RwCore_004c39b0.cpp)
#define FUN_004c3df0 RwV3dTransformPoints   // exe body (Match/MatchS19_004c3df0.cpp)
#define FUN_004c45f0 RwCore_004c45f0   // exe body (RwCore/RwCore_004c45f0.cpp)
#define FUN_004c4dc0 RwCore_004c4dc0   // exe body (RwCore/RwCore_004c4dc0.cpp)
#define FUN_004c5010 RwCore_004c5010   // exe body (RwCore/RwCore_004c5010.cpp)
#define FUN_004c51a0 RwCore_004c51a0   // exe body (RwCore/RwCore_004c51a0.cpp)
#define FUN_00538c80 PortTop_Bound_00538c80
#define FUN_00547230 PortTop_RLStop_00547230   // named stop
extern "C" {
#include "../../../../re/match/racepath/00487280.c"
}
#endif // MASHED_STANDALONE
