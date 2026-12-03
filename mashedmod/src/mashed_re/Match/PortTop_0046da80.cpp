// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x0046da80 = re/match/s11/0046da80.c
// (hooks.csv C4 c4=frida-replay (L-128)). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_0046da80 PortTop_Bound_0046da80
#define FUN_00468b80 PortTop_BulkStop_00468b80   // named stop
#define FUN_0046d880 PortTop_Bound_0046d880
#define FUN_00480d60 PortTop_RFStop_00480d60   // named stop
#define FUN_004c3b30 RwCore_004c3b30   // exe body (RwCore/RwCore_004c3b30.cpp)
#define FUN_004c3d90 PortTop_BulkStop_004c3d90   // named stop
#define FUN_00538c80 PortTop_Bound_00538c80   // exe body (Match/PortTop_00538c80.cpp)
#define FUN_0046c5f0 PortTop_Local_0046da80_0046c5f0   // file-local in this source
extern "C" {
#include "../../../../re/match/s11/0046da80.c"
}
extern "C" { void *PortTop_Keep_0046da80 = (void *)PortTop_Bound_0046da80; }   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
