// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x0055b080 = re/match/racetick/0055b080.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_0055b080 PortTop_Bound_0055b080
#define FUN_004c51a0 RwCore_004c51a0   // exe body (RwCore/RwCore_004c51a0.cpp)
#define FUN_00546b10 PortTop_Bound_00546b10   // exe body (Match/PortTop_00546b10.cpp)
#define FUN_0055b4a0 PortTop_BulkStop_0055b4a0   // named stop
extern "C" {
#include "../../../../re/match/racetick/0055b080.c"
}
extern "C" { void *PortTop_Keep_0055b080 = (void *)PortTop_Bound_0055b080; }   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
