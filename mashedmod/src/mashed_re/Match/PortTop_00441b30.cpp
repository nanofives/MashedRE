// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x00441b30 = re/match/s08/00441b30.c
// (hooks.csv C4 c4=frida-replay (L-128)). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00441b30 PortTop_Bound_00441b30
#define FUN_004a2c48 MashedCrt_ftol2_004a2c48   // exe body (Match/PortTop_CrtHelpers.cpp)
#define FUN_004c51a0 RwCore_004c51a0   // exe body (RwCore/RwCore_004c51a0.cpp)
extern "C" {
#include "../../../../re/match/s08/00441b30.c"
}
extern "C" { void *PortTop_Keep_00441b30 = (void *)PortTop_Bound_00441b30; }   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
