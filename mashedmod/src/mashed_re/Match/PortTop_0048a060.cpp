// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x0048a060 = re/match/s14/0048a130.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_0048a060 PortTop_Bound_0048a060
#define FUN_00472650 PortTop_Bound_00472650   // exe body (Match/PortTop_00472650.cpp)
#define FUN_00487e20 PortTop_Bound_00487e20
#define FUN_00487e30 PortTop_Bound_00487e30
#define FUN_004c1b40 PortTop_Bound_004c1b40   // exe body (Match/PortTop_004c1b40.cpp)
#define FUN_004c3ac0 RwCore_004c3ac0   // exe body (RwCore/RwCore_004c3ac0.cpp)
#define FUN_0048a130 PortTop_Local_0048a060_0048a130   // file-local in this source
extern "C" {
#include "../../../../re/match/s14/0048a130.c"
}
extern "C" { void *PortTop_Keep_0048a060 = (void *)PortTop_Bound_0048a060; }   // anchor: BulkRefs /include (the source defines it static)
#endif // MASHED_STANDALONE
