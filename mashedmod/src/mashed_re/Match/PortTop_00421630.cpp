// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x00421630 = re/match/s05/00421630.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00421630 PortTop_Bound_00421630
#define FUN_0041f220 PortTop_Bound_0041f220
#define FUN_004215e0 PortTop_BulkStop_004215e0   // named stop
#define FUN_004c3d90 PortTop_BulkStop_004c3d90   // named stop
#define FUN_004c4dc0 RwCore_004c4dc0   // exe body (RwCore/RwCore_004c4dc0.cpp)
extern "C" {
#include "../../../../re/match/s05/00421630.c"
}
extern "C" { void *PortTop_Keep_00421630 = (void *)PortTop_Bound_00421630; }   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
