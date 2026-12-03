// FLAGS: /O2 /Ob1 /G5
/* best 51.6% (regs 22.3% renamed, ops ~73%), 179 vs 186 insns: struct V typed from offsets (score at +0x58, list links +0/+4, sentinel
   &DAT_007dca18), FastSqrt-table path through a float/uint/ushort union, permuter swap/commute applied. Residual: x87 operand order and
   fcomp/fnstsw flag-test forms, register use; not tuned further for budget. Class (a)/(b): x87 compare+order residuals. */
/* PROV-FIX-9 2026-11-12 (verify/provfix9_20261112/RESULT_PROV-FIX-9.md, diagnosis verify/provcrash_20261112/RESULT_PROV-CRASH-12.md): three statement orders follow the original: exponent read after u.f = fVar11 (0x005a7655..0x005a7664); node->prev takes the old prev first (0x005a777b..0x005a7788); old tail linked before DAT_007dca1c moves (0x005a77e6..0x005a77ee). Best now 43.5%. */
/* RACE-TICK-SRC-005A75B0 2026-12-03 (run 62): rewritten, 43.5% -> 65.1% under both ddk and rw9044 /O2 /Ob1 /G5 (verify/match_20261203/src5a75b0/RESULT_RACE-TICK-SRC-005A75B0.md). Distance held in the union u (the original keeps it in u's stack slot, 0x005a7600), sum order dz*dz + (dy*dy + dx*dx) gives the original's x87 sequence (dy*dy, dx*dx, add, dz*dz, add at 0x005a75e6..0x005a760a), the far/near arm as d / n locals, near test as !(near*near > dist), loop as for(;;) with the two continue arms (0x005a7714..0x005a7765). Residual: ebx = 1 held in a register in the original (0x005a75cb; test bl,al 0x005a7670; test [ecx+0xc],bl 0x005a7705; or eax,ebx), dx/dy/dz as fsubr against fsub here (same squares), the gain = 1 block placement (0x005a76af), stack slot offsets. */
/* MATCH-S25 0x005a75b0: hand-matched (h1). */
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

typedef struct V {
  struct V *next; struct V *prev; int p2; uint flags; int p4; int p5; float vol; int p7; int p8; int p9;
  byte *obj; int p11; float x0; float x1; float x2; int p15; int p16; int p17; float far_; float near_;
  float a; float b; float score;
} V;
typedef union { float f; uint u; ushort s[2]; } FU;
MGLOBAL(float, DAT_005d757c, 0x005d757c);
MGLOBAL(float, DAT_005cc320, 0x005cc320);
MGLOBAL(float, DAT_005cc574, 0x005cc574);
MGLOBAL(float, DAT_007dca44, 0x007dca44);
MGLOBAL(float, DAT_007dca48, 0x007dca48);
MGLOBAL(float, DAT_007dca4c, 0x007dca4c);
MGLOBAL(float, DAT_00632f08, 0x00632f08);
MGLOBALA(short, DAT_00633b48, 256, 0x00633b48);
MGLOBAL(V *, DAT_007dca18, 0x007dca18);
MGLOBAL(V *, DAT_007dca1c, 0x007dca1c);
// MATCH: 0x005a75b0 FUN_005a75b0
void FUN_005a75b0(V *param_1)
{
  V *node;
  V *next;
  V *prev;
  V *pos;
  FU u;
  float d, n, dx, dy, dz, dist, fFar, fNear, gain, s, nextS, prevS;
  uint e;
  param_1->score = 0;
  if (param_1->vol > DAT_005d757c) {
    if ((param_1->obj[0x54] & 2) != 0) {
      fNear = param_1->near_;
      fFar = param_1->far_;
      dx = param_1->x0 - DAT_007dca44;
      dy = param_1->x1 - DAT_007dca48;
      dz = param_1->x2 - DAT_007dca4c;
      u.f = dz * dz + (dy * dy + dx * dx);
      if (!(fNear * fNear > u.f)) goto LAB_end;
      if (u.f != DAT_005d757c) {
        e = (u.u >> 0x17) - 0x7f;
        u.u = u.u & 0x7fffff;
        if ((e & 1) != 0) {
          u.u = u.u | 0x800000;
        }
        u.u = ((int)DAT_00633b48[u.s[1]] << 0x10) | ((short)((short)e >> 1) + 0x7f) * 0x800000;
      }
      if (u.f < fFar) {
        gain = DAT_005cc320;
      }
      else {
        d = u.f - fFar;
        n = fNear - fFar;
        gain = ((n - d) / (DAT_00632f08 * d + n)) * param_1->vol;
        if (gain <= DAT_005d757c) goto LAB_end;
      }
    }
    else {
      gain = DAT_005cc320;
    }
    param_1->score = param_1->a * param_1->b + gain * (DAT_005cc320 - param_1->b);
  }
LAB_end:
  if ((param_1->flags & 1) != 0) {
    s = param_1->score;
    node = param_1;
    for (;;) {
      next = node->next;
      prev = node->prev;
      nextS = (next == (V *)&DAT_007dca18) ? DAT_005cc574 : next->score;
      prevS = (prev == (V *)&DAT_007dca18) ? -1.0f : prev->score;
      if (s > nextS) { node = next; continue; }
      if (s < prevS) { node = prev; continue; }
      break;
    }
    if (node == param_1) {
      param_1->flags = param_1->flags | 1;
      return;
    }
    *(V **)param_1->prev = param_1->next;
    param_1->next->prev = param_1->prev;
    pos = node;
  }
  else {
    *(V **)param_1->prev = param_1->next;
    param_1->next->prev = param_1->prev;
    for (pos = DAT_007dca18; pos != (V *)&DAT_007dca18; pos = pos->next) {
      if (param_1->score < pos->score) break;
    }
    if (pos == (V *)&DAT_007dca18) {
      param_1->next = (V *)&DAT_007dca18;
      param_1->prev = DAT_007dca1c;
      *(V **)DAT_007dca1c = param_1;
      DAT_007dca1c = param_1;
      param_1->flags = param_1->flags | 1;
      return;
    }
  }
  param_1->next = pos;
  param_1->prev = pos->prev;
  *(V **)pos->prev = param_1;
  pos->prev = param_1;
  param_1->flags = param_1->flags | 1;
}
