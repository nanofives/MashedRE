// FLAGS: /O2
/* RACE-LOAD-WALLS-RW (run 58, 2026-12-01): new source for 0x004222f0 (no_row wall of the race-load cut, 181 B).
   From the g2s.py draft (decomp_pc.py --port --callees, 83.3% at /O2 /Ob1 /G5, EQUIV under equiv.py), two levers:
   /O2 alone (the original has no /GS cookie although it has two 64-byte frame buffers, so its object was built
   without /GS; /O2 /Ob1 /G5 and /O2 /GS /Ob1 score 83.3 / 78.9) and the per-vertex loop as an index loop over
   base + i*0xc (FUN_004c1840 called at 0x0042237b, loop 0x00422372..0x00422387; a pointer IV with a down-counter scheduled the add after the dec).
   Mechanics: n = *(*(p1+0x18)+0x14), src = *(*(*(p1+0x18)+0x5c)+0x14); buf = RwGlobals->+0x108 alloc(n*0xc, 0)
   (call at 0x0042231c); m1 = FUN_004c0ed0(*(p1+4)), m2 = FUN_004c0ed0(*(*(p1+0x3c)+4)); FUN_004c4dc0(a, m2);
   FUN_004c4600(b, m1, a); FUN_004c3d90(buf, src, n, b); FUN_004c1840(param_2, buf + i*0xc) for i < n;
   RwGlobals->+0x10c free(buf); returns param_1. */
/* ---- MATCH-S05 preamble (same text in every re/match/s05 source; not part of any function body) ----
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
MGLOBAL(int, DAT_007d3ff8, 0x007d3ff8);
typedef int (*Fn4222f0Alloc)(int, int);
typedef void (*Fn4222f0Free)(int);
int FUN_004c0ed0(int p0);
float * FUN_004c1840(float * p0, float * p1);
undefined4 FUN_004c3d90(undefined4 p0, undefined4 p1, undefined4 p2, undefined4 p3);
undefined4 * FUN_004c4600(undefined4 * p0, undefined4 * p1, undefined4 * p2);
float * FUN_004c4dc0(float * p0, float * p1);
// MATCH: 0x004222f0 FUN_004222f0
int FUN_004222f0(int param_1,undefined4 param_2)
{
  undefined4 src;
  int buf;
  int m1;
  int m2;
  int n;
  int i;
  float a[16];
  float b[16];

  n = *(int *)(*(int *)(param_1 + 0x18) + 0x14);
  src = *(undefined4 *)(*(int *)(*(int *)(param_1 + 0x18) + 0x5c) + 0x14);
  buf = (*(Fn4222f0Alloc *)(DAT_007d3ff8 + 0x108))(n * 0xc,0);
  m1 = FUN_004c0ed0(*(int *)(param_1 + 4));
  m2 = FUN_004c0ed0(*(int *)(*(int *)(param_1 + 0x3c) + 4));
  FUN_004c4dc0(a,(float *)m2);
  FUN_004c4600((undefined4 *)b,(undefined4 *)m1,(undefined4 *)a);
  FUN_004c3d90(buf,src,n,(undefined4)b);
  for (i = 0; i < n; i++) {
    FUN_004c1840((float *)param_2,(float *)(buf + i * 0xc));
  }
  (*(Fn4222f0Free *)(DAT_007d3ff8 + 0x10c))(buf);
  return param_1;
}
