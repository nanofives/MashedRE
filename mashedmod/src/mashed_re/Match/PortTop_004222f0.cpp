// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x004222f0 = re/match/s05/004222f0.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_004222f0 PortTop_Bound_004222f0
#define FUN_004c0ed0 RwCore_004c0ed0   // exe body (RwCore/RwCore_004c0ed0.cpp)
#define FUN_004c1840 Orig_004c1840   // exe body (Match/PortTop_004c1840.cpp)
#define FUN_004c3d90 RwCoreLift_004c3d90   // exe body (RwCore/RwCore_Lifted_00.cpp)
#define FUN_004c4600 RwCore_004c4600   // exe body (RwCore/RwCore_004c4600.cpp)
#define FUN_004c4dc0 RwCore_004c4dc0   // exe body (RwCore/RwCore_004c4dc0.cpp)
extern "C" {
#include "../../../../re/match/s05/004222f0.c"
}
extern "C" { void *PortTop_Keep_004222f0 = (void *)PortTop_Bound_004222f0; }   // anchor: Match/PortTop_BulkRefs.cpp /include (no bound caller yet)
#endif // MASHED_STANDALONE
