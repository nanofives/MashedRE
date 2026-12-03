// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x004c3c60 = re/match/s19/004c3c60.c
// (hooks.csv C4 c4=frida-replay (L-128)). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_004c3c60 PortTop_Bound_004c3c60
#define FUN_004d7ff0 Orig_004d7ff0   // exe body (Match/PortTop_004d7ff0.cpp)
#define FUN_004d8480 RwCore_004d8480   // exe body (RwCore/RwCore_004d8480.cpp)
extern "C" {
#include "../../../../re/match/s19/004c3c60.c"
}
extern "C" { void *PortTop_Keep_004c3c60 = (void *)PortTop_Bound_004c3c60; }   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
