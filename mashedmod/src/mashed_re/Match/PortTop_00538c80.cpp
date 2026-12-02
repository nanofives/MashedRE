// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x00538c80 = re/match/rwl03/00538c80.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00538c80 PortTop_Bound_00538c80
#define FUN_00538d60 PortTop_RLStop_00538d60   // named stop
#define FUN_00539900 PortTop_RLStop_00539900   // named stop
#define FUN_00539ec0 PortTop_RLStop_00539ec0   // named stop
#define RpAtomicGetWorldBoundingSphere RwCore_004e6100   // exe body of 0x004e6100 (RwCore/RwCore_004e6100.cpp)
extern "C" {
#include "../../../../re/match/rwl03/00538c80.c"
}
#endif // MASHED_STANDALONE
