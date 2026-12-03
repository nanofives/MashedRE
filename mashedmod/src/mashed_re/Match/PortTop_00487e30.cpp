// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x00487e30 = re/match/s14/00487e30.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00487e30 PortTop_Bound_00487e30
#define FUN_00535910 PortTop_Bound_00535910   // exe body (Match/PortTop_00535910.cpp)
extern "C" {
#include "../../../../re/match/s14/00487e30.c"
}
extern "C" { void *PortTop_Keep_00487e30 = (void *)PortTop_Bound_00487e30; }   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
