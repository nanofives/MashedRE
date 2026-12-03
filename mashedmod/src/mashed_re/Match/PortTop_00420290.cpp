// PORT-TOP-06 (2026-11-21): exe-only port body of rva 0x00420290 = re/match/s05/00420290.c
// (L-126 admitted (re/match/ADMITTED.tsv, EQUIV)). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACEFRAME
// through the race-frame closure of 0x004111c0 (re/tools/bind/porttop_bind.py --profile raceframe). Callees bind to
// exe bodies by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceFrameStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00420290 PortTop_Bound_00420290
#define FUN_0041f120 PortTop_Bound_0041f120   // exe body (Match/PortTop_0041f120.cpp)
#define FUN_00426de0 FrontendFloatGet426de0   // exe body (Match/MatchS06_00426de0.cpp)
#define FUN_00426df0 FrontendFloatGet426df0   // exe body (Match/MatchS06_00426df0.cpp)
extern "C" {
#include "../../../../re/match/s05/00420290.c"
}
#endif // MASHED_STANDALONE
