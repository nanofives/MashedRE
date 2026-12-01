// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x0053d400 = re/match/rwl03/0053d400.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_0053d400 PortTop_Bound_0053d400
#define FUN_004522d0 RwCore_004522d0   // exe body (RwCore/RwCore_004522d0.cpp)
#define FUN_0053d040 PortTop_Bound_0053d040
#define FUN_0053d460 PortTop_Bound_0053d460   // exe body (Match/PortTop_0053d460.cpp)
extern "C" {
#include "../../../../re/match/rwl03/0053d400.c"
}
extern "C" { void *PortTop_Keep_0053d400 = (void *)PortTop_Bound_0053d400; }   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
