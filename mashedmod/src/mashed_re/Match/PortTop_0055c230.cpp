// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x0055c230 = re/match/rwl05/0055c230.c
// (hooks.csv C4 c4=frida-replay (L-128)). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_0055c230 PortTop_Bound_0055c230
#define FUN_0055c0f0 PortTop_BulkStop_0055c0f0   // named stop
extern "C" {
#include "../../../../re/match/rwl05/0055c230.c"
}
extern "C" { void *PortTop_Keep_0055c230 = (void *)PortTop_Bound_0055c230; }   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
