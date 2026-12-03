// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x00456d00 = re/match/s09/00456d00.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00456d00 PortTop_Bound_00456d00
#define FUN_00474d60 Orig_00474d60   // exe body (Match/PortTop_00474d60.cpp)
extern "C" {
#include "../../../../re/match/s09/00456d00.c"
}
extern "C" { void *PortTop_Keep_00456d00 = (void *)PortTop_Bound_00456d00; }   // anchor: BulkRefs /include (the source defines it static)
#endif // MASHED_STANDALONE
