// STANDIN-CLASS-25 (2026-12-03): exe-only port body of rva 0x00495280 = re/match/s16/00495280.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP, where the caller selects the matched body over its hand
// stand-in (re/tools/bind/porttop_bind.py --profile standin25). Callees bind to exe bodies by name; a callee with no
// matched or admitted body is a named stop (Match/PortTop_StandinStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00495280 PortTop_Bound_00495280
#define FUN_00402b70 PortTop_Bound_00402b70
#define FUN_004963e0 Orig_004963e0   // exe body (Match/PortTop_004963e0.cpp)
#define FUN_00496400 Orig_00496400   // exe body (Match/PortTop_00496400.cpp)
#define FUN_004b6570 PortTop_Bound_004b6570   // exe body (Match/PortTop_004b6570.cpp)
extern "C" {
#include "../../../../re/match/s16/00495280.c"
}
#endif // MASHED_STANDALONE
