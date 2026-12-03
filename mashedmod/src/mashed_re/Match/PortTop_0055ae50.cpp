// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x0055ae50 = re/match/rwl05/0055ae50.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_0055ae50 PortTop_Bound_0055ae50
#define FUN_00565550 PortTop_BulkStop_00565550   // named stop
extern "C" {
#include "../../../../re/match/rwl05/0055ae50.c"
}
extern "C" { void *PortTop_Keep_0055ae50 = (void *)PortTop_Bound_0055ae50; }   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
