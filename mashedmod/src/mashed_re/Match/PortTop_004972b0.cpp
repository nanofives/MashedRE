// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x004972b0 = re/match/s16/004972b0.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_004972b0 PortTop_Bound_004972b0
#define FUN_00495790 Orig_00495790   // exe body (Match/PortTop_00495790.cpp)
#define FUN_004957a0 PortTop_Bound_004957a0   // exe body (Match/PortTop_004957a0.cpp)
#define FUN_00496100 PortTop_Bound_00496100
#define FUN_004b6520 Orig_004b6520   // exe body (Match/PortTop_004b6520.cpp)
extern "C" {
#include "../../../../re/match/s16/004972b0.c"
}
extern "C" { void *PortTop_Keep_004972b0 = (void *)PortTop_Bound_004972b0; }   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
