// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x0040cd90 = re/match/s02/0040cd90.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_0040cd90 PortTop_Bound_0040cd90
#define FUN_00425ef0 ActiveSlotCount   // exe body (Match/MatchS05_00425ef0.cpp)
#define thunk_FUN_00425ef0 ActiveSlotCount   // Ghidra thunk name of the jump to 0x00425ef0: the port calls its exe body
extern "C" {
#include "../../../../re/match/s02/0040cd90.c"
}
extern "C" { void *PortTop_Keep_0040cd90 = (void *)PortTop_Bound_0040cd90; }   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
