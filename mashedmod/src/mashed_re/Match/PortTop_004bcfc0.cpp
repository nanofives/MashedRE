// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x004bcfc0 = re/match/walls58/004bcfc0.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_004bcfc0 PortTop_Bound_004bcfc0
#define code_string PortTop_Bound_004bcfc0   // the source names 0x004bcfc0 code_string
#define FUN_004bcfe0 PortTop_RLStop_004bcfe0   // named stop
#define FUN_004bf0f0 luaK_kstr   // exe body (lib:lua-4.0:src/lcode.c:97)
extern "C" {
#include "../../../../re/match/walls58/004bcfc0.c"
}
extern "C" { void *PortTop_Keep_004bcfc0 = (void *)PortTop_Bound_004bcfc0; }   // anchor: Match/PortTop_BulkRefs.cpp /include (no bound caller yet)
#endif // MASHED_STANDALONE
