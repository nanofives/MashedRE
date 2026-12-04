// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x00407be0 = re/match/s01/00407be0.c
// (L-126 admitted (re/match/ADMITTED.tsv, EQUIV)). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00407be0 PortTop_Bound_00407be0
#define FUN_00426090 GlobalDat0066ce58Get   // exe body (Match/MatchS06_00426090.cpp)
extern "C" {
#include "../../../../re/match/s01/00407be0.c"
}
extern "C" { void *PortTop_Keep_00407be0 = (void *)PortTop_Bound_00407be0; }   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
