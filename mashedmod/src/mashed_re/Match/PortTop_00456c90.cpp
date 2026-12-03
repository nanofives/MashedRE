// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x00456c90 = re/match/s09/00456c90.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00456c90 PortTop_Bound_00456c90
#define FUN_00456c70 PortTop_BulkStop_00456c70   // named stop
#define thunk_FUN_00456c70 PortTop_Bound_00456c90   // the source names this body thunk_FUN_00456c70 (a jump thunk)
extern "C" {
#include "../../../../re/match/s09/00456c90.c"
}
extern "C" { void *PortTop_Keep_00456c90 = (void *)PortTop_Bound_00456c90; }   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
