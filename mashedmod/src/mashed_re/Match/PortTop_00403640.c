// STANDIN-CLASS-25 (2026-12-03): exe-only port body of rva 0x00403640 = re/match/s01/raw/00403640.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP, where the caller selects the matched body over its hand
// stand-in (re/tools/bind/porttop_bind.py --profile standin25). Callees bind to exe bodies by name; a callee with no
// matched or admitted body is a named stop (Match/PortTop_StandinStops.cpp).
// C unit (BIND-CUNCLEAN-AS-C, re/tools/bind/porttop_bind.py): as C++ (MATCH_PORT, VS2022) the source fails
// with C2632 (state/standin25/cpp_unclean.txt); cl compiles a .c as C, same exe symbol, C-linkage callees.
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00403640 PortTop_Bound_00403640
#define FUN_004034a0(...) PortTop_Bound_004034a0()   // the source passes 1 argument(s), its prototype declares 0
#include "../../../../re/match/s01/raw/00403640.c"
#endif // MASHED_STANDALONE
