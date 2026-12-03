// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x0047e9c0 = re/match/s13/0047e9c0.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_0047e9c0 PortTop_Bound_0047e9c0
#define FUN_0047d640 PortTop_BulkStop_0047d640   // named stop
#define FUN_0047def0 PortTop_BulkStop_0047def0   // named stop
#define FUN_0055e200 PortTop_BulkStop_0055e200   // named stop
#define FUN_0055fe50 PortTop_BulkStop_0055fe50   // named stop
#define FUN_0055fea0 PortTop_BulkStop_0055fea0   // named stop
#define FUN_0055ff70 PortTop_BulkStop_0055ff70   // named stop
#define FUN_0055ff90 PortTop_BulkStop_0055ff90   // named stop
#define FUN_00561040 PortTop_BulkStop_00561040   // named stop
#define FUN_00561390 PortTop_BulkStop_00561390   // named stop
#define FUN_00561c50 PortTop_BulkStop_00561c50   // named stop
#define FUN_00561e60 PortTop_BulkStop_00561e60   // named stop
#define FUN_00561e80 PortTop_BulkStop_00561e80   // named stop
extern "C" {
#include "../../../../re/match/s13/0047e9c0.c"
}
extern "C" { void *PortTop_Keep_0047e9c0 = (void *)PortTop_Bound_0047e9c0; }   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
