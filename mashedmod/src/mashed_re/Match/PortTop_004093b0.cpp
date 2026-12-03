// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x004093b0 = re/match/s01/004093b0.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_004093b0 PortTop_Bound_004093b0
#define FUN_00409330 PortTop_Bound_00409330   // exe body (Match/PortTop_00409330.cpp)
#define FUN_00426cc0 VehicleTable4cPtrGet   // exe body (Match/MatchS06_00426cc0.cpp)
#define FUN_004a3384 MashedCrt_acos_004a3384   // exe body (Match/PortTop_CrtMath.cpp)
#define FUN_004c39b0 RwCore_004c39b0   // exe body (RwCore/RwCore_004c39b0.cpp)
extern "C" {
#include "../../../../re/match/s01/004093b0.c"
}
extern "C" { void *PortTop_Keep_004093b0 = (void *)PortTop_Bound_004093b0; }   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
