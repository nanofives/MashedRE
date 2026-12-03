// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x005a9ff0 = re/match/s25/005a9ff0.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_005a9ff0 PortTop_Bound_005a9ff0
#define FUN_005aa0c0 PortTop_Bound_005aa0c0   // exe body (Match/PortTop_005aa0c0.cpp)
#define FUN_005aa180 PortTop_BulkStop_005aa180   // named stop
extern "C" {
#include "../../../../re/match/s25/005a9ff0.c"
}
extern "C" { void *PortTop_Keep_005a9ff0 = (void *)PortTop_Bound_005a9ff0; }   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
