// STANDIN-CLASS-25 (2026-12-03): exe-only port body of rva 0x00498be0 = re/match/s16/00498be0.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP, where the caller selects the matched body over its hand
// stand-in (re/tools/bind/porttop_bind.py --profile standin25). Callees bind to exe bodies by name; a callee with no
// matched or admitted body is a named stop (Match/PortTop_StandinStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00498be0 PortTop_Bound_00498be0
extern "C" {
#include "../../../../re/match/s16/00498be0.c"
}
#endif // MASHED_STANDALONE
