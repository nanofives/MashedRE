// TOOLCHAIN rw9044
// FLAGS: /O2 /Ob1 /G5
/* RACE-LOAD-WALLS-RW (run 58, 2026-12-01): new source for 0x0053e6d0 (no_source wall, 27 B, qsort-style compare callback
   whose address is taken by 0x0053dea0). Reads **param_1 + 8 and **param_2 + 8 as float (0x0053e6dc fld / 0x0053e6df fsub),
   subtracts, stores the float to the first arg slot and returns those bits as int (0x0053e6e2 fstp [esp+4],
   0x0053e6e6 mov eax,[esp+4]). */
/* ---- MATCH-S11 preamble (same text in every re/match/s11 source; not part of any function body) ----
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
// MATCH: 0x0053e6d0 FUN_0053e6d0
int FUN_0053e6d0(int *param_1,int *param_2)
{
  float d;
  d = *(float *)(*param_1 + 8) - *(float *)(*param_2 + 8);
  return *(int *)&d;
}
