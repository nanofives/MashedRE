// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x0045b360 = re/match/s09/0045b360.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_0045b360 PortTop_Bound_0045b360
#define FUN_004e45b0 RwCore_004e45b0   // exe body (RwCore/RwCore_004e45b0.cpp)
#define FUN_004e4800 RwCore_004e4800   // exe body (RwCore/RwCore_004e4800.cpp)
#define FUN_0045b810 PortTop_Local_0045b360_0045b810   // file-local in this source
extern "C" {
#include "../../../../re/match/s09/0045b360.c"
}
extern "C" { void *PortTop_Keep_0045b360 = (void *)PortTop_Bound_0045b360; }   // anchor: BulkRefs /include (the source defines it static)
#endif // MASHED_STANDALONE
