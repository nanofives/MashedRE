// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x00455fe0 = re/match/s09/00455fe0.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00455fe0 PortTop_Bound_00455fe0
#define FUN_0045bfd0 PortTop_Bound_0045bfd0
#define FUN_00474d60 Orig_00474d60   // exe body (Match/PortTop_00474d60.cpp)
#define FUN_004e45b0 RwCore_004e45b0   // exe body (RwCore/RwCore_004e45b0.cpp)
#define FUN_004e4800 RwCore_004e4800   // exe body (RwCore/RwCore_004e4800.cpp)
extern "C" {
#include "../../../../re/match/s09/00455fe0.c"
}
extern "C" { void *PortTop_Keep_00455fe0 = (void *)PortTop_Bound_00455fe0; }   // anchor: BulkRefs /include (the source defines it static)
#endif // MASHED_STANDALONE
