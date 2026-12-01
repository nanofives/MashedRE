// FLAGS: /O2 /Ob1 /G5
/* RACE-LOAD-WALLS-PHYS-SRC 2026-12-01 0x0055ab30: written from the disassembly. When bit (word param_2+0x20) of
   the array at param_1[0x1a] is set (0x0055ab58) calls 0x00565260(param_1[0], word) (0x0055ab61); when param_3 != 0
   (0x0055ab6f) calls 0x00564c80(param_1[0], word, param_3) (0x0055ab7a) and sets that bit (0x0055ab9d). Returns
   param_1 (0x0055ab9f). */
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
void FUN_00565260(int a,unsigned short b);
void FUN_00564c80(int a,unsigned short b,int c);
// MATCH: 0x0055ab30 FUN_0055ab30
int *FUN_0055ab30(int *param_1,int param_2,int param_3)
{
  unsigned short s;
  unsigned int n;

  s = *(unsigned short *)(param_2 + 0x20);
  n = s;
  if ((((unsigned int *)param_1[0x1a])[n >> 5] & (1 << (n & 0x1f))) != 0) {
    FUN_00565260(*param_1,s);
  }
  if (param_3 != 0) {
    FUN_00564c80(*param_1,*(unsigned short *)(param_2 + 0x20),param_3);
    n = *(unsigned short *)(param_2 + 0x20);
    ((unsigned int *)param_1[0x1a])[n >> 5] |= 1 << (n & 0x1f);
  }
  return param_1;
}
