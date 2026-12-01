// FLAGS: /O2 /Ob1 /G5
/* RACE-LOAD-WALLS-PHYS-SRC 2026-12-01 0x0055ac00 (RwpShapeActiveBitSet): written from the disassembly. Bit
   (word param_2+0x20) of the dword array at *(param_1+0x5c) (0x0055ac0d, 0x0055ac17) is set when param_3 != 0
   (0x0055ac2e) and cleared otherwise (0x0055ac46, 0x0055ac48). EAX holds param_1 from 0x0055ac11 to both RETs
   (0x0055ac33, 0x0055ac4d), so the source returns param_1 (the hand port Collision/RwpIntegrator.cpp declares void). */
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
// MATCH: 0x0055ac00 FUN_0055ac00
int FUN_0055ac00(int param_1,int param_2,int param_3)
{
  if (param_3 != 0) {
    (*(unsigned int **)(param_1 + 0x5c))[*(unsigned short *)(param_2 + 0x20) >> 5] |=
         1 << (*(unsigned short *)(param_2 + 0x20) & 0x1f);
  }
  else {
    (*(unsigned int **)(param_1 + 0x5c))[*(unsigned short *)(param_2 + 0x20) >> 5] &=
         ~(1 << (*(unsigned short *)(param_2 + 0x20) & 0x1f));
  }
  return param_1;
}
