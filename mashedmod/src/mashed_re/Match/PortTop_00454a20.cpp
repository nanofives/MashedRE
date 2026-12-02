// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x00454a20 = re/match/s09/00454a20.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00454a20 PortTop_Bound_00454a20
#define FUN_004548a0 Orig_004548a0   // exe body (Match/PortTop_004548a0.cpp)
#define thunk_FUN_004548a0 PortTop_Bound_00454a20   // re/match/s09/00454a20.c names its body after the jump target (Ghidra thunk name)
extern "C" {
#include "../../../../re/match/s09/00454a20.c"
}
extern "C" { void *PortTop_Keep_00454a20 = (void *)PortTop_Bound_00454a20; }   // anchor: Match/PortTop_BulkRefs.cpp /include (no bound caller yet)
#endif // MASHED_STANDALONE
