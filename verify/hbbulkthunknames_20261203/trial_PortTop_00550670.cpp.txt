// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x00550670 = re/match/rwl04/00550670.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00550670 PortTop_Bound_00550670
#define FUN_00550580 RwCore_00550580   // exe body (RwCore/RwCore_00550580.cpp)
#define _strncpy strncpy   // Ghidra CRT name: the exe links the CRT strncpy
extern "C" {
#include "../../../../re/match/rwl04/00550670.c"
}
extern "C" { void *PortTop_Keep_00550670 = (void *)PortTop_Bound_00550670; }   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
