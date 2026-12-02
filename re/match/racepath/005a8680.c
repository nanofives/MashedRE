// FLAGS: /O2 /Ob1 /G5
/* RACE-TICK-SRC-SMALL3-61 0x005a8680 (run 61): hand source from the original disassembly (19 B, 0x005a8680..0x005a8692,
   re/console/pc_funcs.csv) and the Ghidra decompilation (pool slot Mashed_pool11). Flags of the neighbouring RW-audio units
   (re/match/s25/005a8060.c, 005a8560.c, 005a86a0.c). Only reference: 0x005a8060 stores it as a code pointer at [p+0x3c]
   (DATA xref 0x005a82b6); 4 calls in the ref1 race window (census_norow n1, aa1257f50).
   Mechanical: stores 0 to [arg2], [arg2+4], [arg2+8] (0x005a8686..0x005a868b) and returns arg1 (0x005a868e). */
/* ---- MATCH-S07 preamble (same text in every re/match/s07 source; not part of any function body) ----
   C under the DDK (match.py), C++ under VS2022 when the port includes this file (MATCH_PORT). */
#ifndef MATCH_PREAMBLE
#define MATCH_PREAMBLE
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned __int64 undefined8;
typedef unsigned int uint; typedef unsigned short ushort; typedef unsigned char uchar; typedef unsigned char byte;
typedef unsigned long ulong; typedef __int64 longlong; typedef unsigned __int64 ulonglong; typedef signed char sbyte;
typedef unsigned short word; typedef unsigned int dword; typedef long double float10;
#ifndef __cplusplus
typedef unsigned char bool;
#endif
#ifdef __cplusplus
/* port: a global is a reference to its original address (the exe maps the original data range) */
#define MGLOBAL(T, n, a) static T &n = *(T *)(a)
#define MGLOBALA(T, n, N, a) static T (&n)[N] = *(T (*)[N])(a)
#else
#define MGLOBAL(T, n, a) extern T n
#define MGLOBALA(T, n, N, a) extern T n[N]
#endif
#endif
/* ---- end preamble ---- */

// MATCH: 0x005a8680 FUN_005a8680
undefined4 FUN_005a8680(undefined4 param_1, undefined4 *param_2)
{
  *param_2 = 0;
  param_2[1] = 0;
  param_2[2] = 0;
  return param_1;
}
