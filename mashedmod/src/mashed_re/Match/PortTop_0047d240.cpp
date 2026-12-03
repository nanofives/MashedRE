// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x0047d240 = re/match/s13/0047d240.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_0047d240 PortTop_Bound_0047d240
#define FUN_004c0e50 RwCore_004c0e50   // exe body (RwCore/RwCore_004c0e50.cpp)
#define FUN_004c45f0 RwCore_004c45f0   // exe body (RwCore/RwCore_004c45f0.cpp)
#define FUN_004c4d20 RwCore_004c4d20   // exe body (RwCore/RwCore_004c4d20.cpp)
#define FUN_0055ab30 PortTop_Bound_0055ab30   // exe body (Match/PortTop_0055ab30.cpp)
#define FUN_0055ac00 PortTop_Bound_0055ac00   // exe body (Match/PortTop_0055ac00.cpp)
#define FUN_0055ade0 PortTop_Bound_0055ade0   // exe body (Match/PortTop_0055ade0.cpp)
#define FUN_0055dff0 PortTop_Bound_0055dff0   // exe body (Match/PortTop_0055dff0.cpp)
#define FUN_0057c210 PortTop_Bound_0057c210   // exe body (Match/PortTop_0057c210.cpp)
#define FUN_0057c420 PortTop_Bound_0057c420   // exe body (Match/PortTop_0057c420.cpp)
extern "C" {
#include "../../../../re/match/s13/0047d240.c"
}
extern "C" { void *PortTop_Keep_0047d240 = (void *)PortTop_Bound_0047d240; }   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
