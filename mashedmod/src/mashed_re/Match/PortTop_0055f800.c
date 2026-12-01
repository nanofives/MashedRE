// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x0055f800 = re/match/rwl05/0055f800.c
// (L-126 provisional (re/match/PROVISIONAL.tsv), knob path only, not C4). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// C unit (BIND-CUNCLEAN-AS-C, re/tools/bind/porttop_bind.py): as C++ (MATCH_PORT, VS2022) the source fails
// with C2664 (state/raceload/cpp_unclean.txt); cl compiles a .c as C, same exe symbol, C-linkage callees.
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_0055f800 PortTop_Bound_0055f800
#define FUN_0055f480 PortTop_Bound_0055f480
#define FUN_0055f520 PortTop_Bound_0055f520
#define FUN_0055f670 PortTop_Bound_0055f670
#define FUN_00564100 PortTop_Bound_00564100
#define FUN_00564130 PortTop_Bound_00564130
#define FUN_00567350 PortTop_RLStop_00567350   // named stop
#define FUN_005676f0 PortTop_RLStop_005676f0   // named stop
#define FUN_00567c40 PortTop_Bound_00567c40
#define FUN_00568860 PortTop_Bound_00568860
#define FUN_00568c80 PortTop_Bound_00568c80
#define FUN_00568d20 PortTop_RLStop_00568d20   // named stop
#define FUN_00569140 PortTop_RLStop_00569140   // named stop
#define FUN_005697f0 PortTop_RLStop_005697f0   // named stop
#define FUN_0056a450 PortTop_RLStop_0056a450   // named stop
#define FUN_0056adb0 PortTop_RLStop_0056adb0   // named stop
#define FUN_0056b310 PortTop_RLStop_0056b310   // named stop
#define MATCH_PREAMBLE 1   // C unit: the source preamble is replaced by these lines (its MGLOBAL is `extern T n` in C, unresolved in the exe)
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned __int64 undefined8;
typedef unsigned int uint; typedef unsigned short ushort; typedef unsigned char uchar; typedef unsigned char byte;
typedef unsigned long ulong; typedef __int64 longlong; typedef unsigned __int64 ulonglong; typedef signed char sbyte;
typedef unsigned short word; typedef unsigned int dword; typedef long double float10; typedef unsigned char bool;
#define MGLOBAL(T, n, a) enum { mglobal_##n }   // the name is a #define at its original address below
#define MGLOBALA(T, n, N, a) enum { mglobala_##n }
#define _DAT_005cc56c (*(float *)0x005cc56cu)   // MGLOBAL re/match/rwl05/0055f800.c:47
#include "../../../../re/match/rwl05/0055f800.c"
#endif // MASHED_STANDALONE
