// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x0045b9d0 = re/match/s10/0045b9d0.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// C unit (BIND-CUNCLEAN-AS-C, re/tools/bind/porttop_bind.py): as C++ (MATCH_PORT, VS2022) the source fails
// with C2440 (state/bulk/cpp_unclean.txt); cl compiles a .c as C, same exe symbol, C-linkage callees.
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_0045b9d0 PortTop_Bound_0045b9d0
#define FUN_00456c70 PortTop_BulkStop_00456c70   // named stop
#define FUN_0045b350 RwInitNullStub   // exe body (Match/MatchS09_0045b350.cpp)
#define thunk_FUN_00456c70 PortTop_BulkStop_00456c70   // Ghidra thunk name of the jump to 0x00456c70: the port calls its exe body
#define MATCH_PREAMBLE 1   // C unit (BIND-C-EMIT-MGLOBAL): the source preamble is replaced by these lines (its MGLOBAL is `extern T n` in C, unresolved in the exe)
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned __int64 undefined8;
typedef unsigned int uint; typedef unsigned short ushort; typedef unsigned char uchar; typedef unsigned char byte;
typedef unsigned long ulong; typedef __int64 longlong; typedef unsigned __int64 ulonglong; typedef signed char sbyte;
typedef unsigned short word; typedef unsigned int dword; typedef long double float10;
typedef unsigned char bool;
#define MGLOBAL(T, n, a) enum { mglobal_##n }   // the name is a #define at its original address below
#define MGLOBALA(T, n, N, a) enum { mglobala_##n }
#define DAT_005f9bd8 (*(int *)0x005f9bd8u)   // MGLOBAL re/match/s10/0045b9d0.c:28
#define PTR_thunk_FUN_00456c70_005f99bc (*(void * *)0x005f99bcu)   // MGLOBAL re/match/s10/0045b9d0.c:29
#include "../../../../re/match/s10/0045b9d0.c"
void *PortTop_Keep_0045b9d0 = (void *)PortTop_Bound_0045b9d0;   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
