// STANDIN-CLASS-25 (2026-12-03): exe-only port body of rva 0x004b68f0 = re/match/s18/004b68f0.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP, where the caller selects the matched body over its hand
// stand-in (re/tools/bind/porttop_bind.py --profile standin25). Callees bind to exe bodies by name; a callee with no
// matched or admitted body is a named stop (Match/PortTop_StandinStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_004b68f0 PortTop_Bound_004b68f0
#define FUN_004b302f PortTop_PizCrt_stricmp_004b302f   // exe body (Match/PortTop_00402750_Pieces.cpp)
extern "C" {
#include "../../../../re/match/s18/004b68f0.c"
}
#endif // MASHED_STANDALONE
