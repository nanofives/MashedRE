// FLAGS: /O2 /GS /Ob1
/* RACE-TICK-SRC-SLOT0038-6 0x00457b70: +0x38 slot target of record 2 of the slot table 0x005f99c0 (slot
   0x005f9a78), no Ghidra function before this row (decomp_pc.py --create, transient). Body: RwGlobals
   (DAT_007d3ff8) slot +0x20 called (8,0), FUN_004770a0(&DAT_0068b090), slot +0x20 called (8,1). Same shape
   as re/match/s09/00457610.c. Names are addresses only. */
/* ---- MATCH-S09 preamble (same text in every re/match/s09 source; not part of any function body) ----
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
typedef int code();
MGLOBAL(int, DAT_007d3ff8, 0x007d3ff8);
MGLOBAL(undefined1, DAT_0068b090, 0x0068b090);
void FUN_004770a0(int p0);
// MATCH: 0x00457b70 FUN_00457b70
void FUN_00457b70(void)

{
  (**(code **)(DAT_007d3ff8 + 0x20))(8,0);
  FUN_004770a0(&DAT_0068b090);
  (**(code **)(DAT_007d3ff8 + 0x20))(8,1);
  return;
}
