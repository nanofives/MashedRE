// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x004588c0 = re/match/s09/004588c0.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_004588c0 PortTop_Bound_004588c0
#define FUN_00458630 PortTop_Bound_00458630   // exe body (Match/PortTop_00458630.cpp)
#define FUN_00490020 PortTop_RFStop_00490020   // named stop
extern "C" {
#include "../../../../re/match/s09/004588c0.c"
}
extern "C" { void *PortTop_Keep_004588c0 = (void *)PortTop_Bound_004588c0; }   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
