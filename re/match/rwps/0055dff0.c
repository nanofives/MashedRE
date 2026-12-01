// FLAGS: /O2 /Ob1 /G5
/* RACE-LOAD-WALLS-PHYS-SRC 2026-12-01 0x0055dff0 (RwpBodyRefreshGate): written from the disassembly. Returns when
   *(param_1+0x24) is 0 (0x0055dff9) or bit (word param_1+0x20) of the array at *(owner+0x60) is clear
   (0x0055e015, 0x0055e01a); else entry e = *(param_1+0x10) + (param_2 & 0xffff) * 0xc and a tail jump to
   0x0055b800 with e[1], e[2] (0x0055e020..0x0055e03d). */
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
void FUN_0055b800(int a,int b);
// MATCH: 0x0055dff0 FUN_0055dff0
void FUN_0055dff0(int param_1,unsigned int param_2)
{
  int o;
  unsigned int n;
  int *e;

  o = *(int *)(param_1 + 0x24);
  if (o != 0) {
    n = *(unsigned short *)(param_1 + 0x20);
    if ((*(unsigned int *)(*(int *)(o + 0x60) + (n >> 5) * 4) & (1 << (n & 0x1f))) != 0) {
      e = (int *)(*(int *)(param_1 + 0x10) + (param_2 & 0xffff) * 0xc);
      FUN_0055b800(e[1],e[2]);
    }
  }
}
