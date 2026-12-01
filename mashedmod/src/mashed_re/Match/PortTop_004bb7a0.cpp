// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x004bb7a0 = re/match/walls58/004bb7a0.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_004bb7a0 PortTop_Bound_004bb7a0
#define read_string PortTop_Bound_004bb7a0   // the source names 0x004bb7a0 read_string
#define FUN_004b0068 PortTop_RLStop_004b0068   // named stop
#define FUN_004b7d20 PortTop_RLStop_004b7d20   // named stop
#define FUN_004b9950 PortTop_RLStop_004b9950   // named stop
#define FUN_004baa70 PortTop_RLStop_004baa70   // named stop
#define FUN_004bb160 PortTop_RLStop_004bb160   // named stop
extern "C" {
#include "../../../../re/match/walls58/004bb7a0.c"
}
extern "C" { void *PortTop_Keep_004bb7a0 = (void *)PortTop_Bound_004bb7a0; }   // anchor: Match/PortTop_BulkRefs.cpp /include (no bound caller yet)
#endif // MASHED_STANDALONE
