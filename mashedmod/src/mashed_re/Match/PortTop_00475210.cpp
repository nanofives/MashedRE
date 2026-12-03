// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x00475210 = re/match/s12/00475210.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00475210 PortTop_Bound_00475210
#define FUN_0045bfe0 PortTop_Bound_0045bfe0   // exe body (Match/PortTop_0045bfe0.cpp)
#define FUN_004b4b60 PortTop_Bound_004b4b60   // exe body (Match/PortTop_004b4b60.cpp)
#define FUN_004b5080 PortTop_RFStop_004b5080   // named stop
extern "C" {
#include "../../../../re/match/s12/00475210.c"
}
extern "C" { void *PortTop_Keep_00475210 = (void *)PortTop_Bound_00475210; }   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
