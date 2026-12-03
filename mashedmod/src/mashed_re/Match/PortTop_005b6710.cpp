// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x005b6710 = re/match/s27/005b6710.c
// (hooks.csv C4 c4=frida-replay (L-128)). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_005b6710 PortTop_Bound_005b6710
#define FUN_005b6760 PortTop_Bound_005b6760
#define FUN_005b6910 PortTop_BulkStop_005b6910   // named stop
extern "C" {
#include "../../../../re/match/s27/005b6710.c"
}
extern "C" { void *PortTop_Keep_005b6710 = (void *)PortTop_Bound_005b6710; }   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
