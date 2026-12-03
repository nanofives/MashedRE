// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x005aa180 = re/match/s26/005aa180.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_005aa180 PortTop_Bound_005aa180
#define FUN_005ad320 PortTop_Bound_005ad320   // exe body (Match/PortTop_005ad320.cpp)
#define FUN_005addd0 PortTop_Bound_005addd0   // exe body (Match/PortTop_005addd0.cpp)
#define FUN_005ade90 PortTop_Bound_005ade90   // exe body (Match/PortTop_005ade90.cpp)
extern "C" {
#include "../../../../re/match/s26/005aa180.c"
}
extern "C" { void *PortTop_Keep_005aa180 = (void *)PortTop_Bound_005aa180; }   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
