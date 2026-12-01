// FLAGS: /O2 /Ob1 /G5
/* RACE-LOAD-WALLS-PHYS-SRC 2026-12-01 0x00565120: written from the disassembly. Word at
   param_1 + 0x9820 + ((param_2 & 0xffff) * 10 + (param_3 & 0xffff)) * 2 (0x00565128..0x00565145) keeps its
   bits 0xfc00 (0x00565150) and takes param_4 in the low bits (0x00565156, 0x00565158). */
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
// MATCH: 0x00565120 FUN_00565120
void FUN_00565120(int param_1,unsigned int param_2,unsigned int param_3,unsigned int param_4)
{
  unsigned short *p;

  p = (unsigned short *)(param_1 + 0x9820 + ((param_2 & 0xffff) * 10 + (param_3 & 0xffff)) * 2);
  *p = (unsigned short)(*p & 0xfc00 | param_4);
}
