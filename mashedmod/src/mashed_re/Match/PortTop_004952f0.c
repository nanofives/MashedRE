// STANDIN-CLASS-25 (2026-12-03): exe-only port body of rva 0x004952f0 = re/match/s16/004952f0.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP, where the caller selects the matched body over its hand
// stand-in (re/tools/bind/porttop_bind.py --profile standin25). Callees bind to exe bodies by name; a callee with no
// matched or admitted body is a named stop (Match/PortTop_StandinStops.cpp).
// C unit (BIND-CUNCLEAN-AS-C, re/tools/bind/porttop_bind.py): as C++ (MATCH_PORT, VS2022) the source fails
// with C2664 (state/standin25/cpp_unclean.txt); cl compiles a .c as C, same exe symbol, C-linkage callees.
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_004952f0 PortTop_Bound_004952f0
#define FUN_00496400(a0, ...) Orig_00496400(a0)   // exe body (Match/PortTop_00496400.cpp); the source passes 2 argument(s), its prototype declares 1
#define FUN_004b65c0 PortTop_Bound_004b65c0
#define FUN_004b67a0 PortTop_Bound_004b67a0   // exe body (Match/PortTop_004b67a0.cpp)
#define thunk_FUN_004b67a0 PortTop_Bound_004b67a0   // Ghidra thunk name of the jump to 0x004b67a0: the port calls its exe body
#define MATCH_PREAMBLE 1   // C unit (BIND-C-EMIT-MGLOBAL): the source preamble is replaced by these lines (its MGLOBAL is `extern T n` in C, unresolved in the exe)
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned __int64 undefined8;
typedef unsigned int uint; typedef unsigned short ushort; typedef unsigned char uchar; typedef unsigned char byte;
typedef unsigned long ulong; typedef __int64 longlong; typedef unsigned __int64 ulonglong; typedef signed char sbyte;
typedef unsigned short word; typedef unsigned int dword; typedef long double float10;
typedef unsigned char bool;
#define MGLOBAL(T, n, a) enum { mglobal_##n }   // the name is a #define at its original address below
#define MGLOBALA(T, n, N, a) enum { mglobala_##n }
#define DAT_00616038 (*(uint *)0x00616038u)   // MGLOBAL re/match/s16/004952f0.c:29
#include "../../../../re/match/s16/004952f0.c"
#endif // MASHED_STANDALONE
