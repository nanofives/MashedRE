// PORT-TOP-06 (2026-11-21): exe-only port body of rva 0x00476df0 = re/match/s12/00476df0.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACEFRAME
// through the race-frame closure of 0x004111c0 (re/tools/bind/porttop_bind.py --profile raceframe). Callees bind to
// exe bodies by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceFrameStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00476df0 PortTop_Bound_00476df0
#define FUN_00535700 PortTop_Bound_00535700   // exe body (Match/PortTop_00535700.cpp)
#define FUN_00535910 PortTop_Bound_00535910
extern "C" {
#include "../../../../re/match/s12/00476df0.c"
}
#endif // MASHED_STANDALONE
