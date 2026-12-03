// PORT-TOP-06 (2026-11-21): exe-only port body of rva 0x00401da0 = re/match/s01/00401da0.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACEFRAME
// through the race-frame closure of 0x004111c0 (re/tools/bind/porttop_bind.py --profile raceframe). Callees bind to
// exe bodies by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceFrameStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00401da0 PortTop_Bound_00401da0
#define FUN_00426cf0 GetDat0066d6e4   // exe body (Match/MatchS06_00426cf0.cpp)
#define FUN_00467210 PortTop_Bound_00467210
#define FUN_004c1480 PortTop_Bound_004c1480   // exe body (Match/PortTop_004c1480.cpp)
#define FUN_004c4d20 RwCore_004c4d20   // exe body (RwCore/RwCore_004c4d20.cpp)
#define FUN_004c5010 RwCore_004c5010   // exe body (RwCore/RwCore_004c5010.cpp)
#define FUN_004c51a0 RwCore_004c51a0   // exe body (RwCore/RwCore_004c51a0.cpp)
extern "C" {
#include "../../../../re/match/s01/00401da0.c"
}
#endif // MASHED_STANDALONE
