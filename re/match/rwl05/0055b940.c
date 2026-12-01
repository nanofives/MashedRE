// FLAGS: /O2 /Ob1 /G5
/* RACE-LOAD-WALLS-PHYS-CRT 2026-12-01: rewritten from the disassembly (0x0055b940..0x0055ba88). The raw body below passed &local_1c to FUN_0055bbf0, which writes 7 floats (inertia + axes quaternion), while the compiler laid the 7 scalars out freely: the replay CRASH in verify/provinsitu_ref1_20261121/VERDICTS.tsv (eip 0, no body address on the stack). Struct locals now. */
/* MATCH-RWL05 0x0055b940: hand-matched (h3). 23.4% (nosize). float10 return, x87-heavy. Raw form with PTR_DAT_005ceabc retyped as float so it compiles. class (b), not worked. */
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
typedef struct { float x, y, z; } V3;
typedef struct { V3 imag; float real; } Quat;
typedef struct { V3 inertia; Quat axes; } Principal;   /* filled by FUN_0055bbf0 through its second argument */
typedef struct {
  void *shape;          /* +0x00 passed to FUN_0055bbf0 */
  V3 com;               /* +0x04 */
  float mass;           /* +0x10 */
  V3 inertia;           /* +0x14 */
  Quat axes;            /* +0x20 */
  float maxInertia;     /* +0x30 */
  int pad[5];           /* +0x34 */
  unsigned int flags;   /* +0x48 bit 1: full tensor */
} MassBody;
float FUN_0055bbf0(void *b, Principal *q, V3 *out);
// MATCH: 0x0055b940 FUN_0055b940
float FUN_0055b940(MassBody *p, float mass, int full)
{
  V3 com;
  Principal pr;
  float vol;
  float m;

  vol = FUN_0055bbf0(p->shape, &pr, &com);                   /* 0x0055b955 */
  if (mass < 0.0f) {                                         /* 0x0055b95e: 0.0f at 0x005d757c */
    mass = -(mass * vol);
  }
  p->mass = mass;
  p->com = com;
  if (full != 0) {
    if (mass > 1.17549435e-38f) {                            /* 0x0055b986: FLT_MIN at 0x005ceabc */
      pr.inertia.x *= mass;
      pr.inertia.y *= mass;
      pr.inertia.z *= mass;
    }
    p->inertia = pr.inertia;
    p->axes = pr.axes;
    p->flags |= 2;
  } else {
    if (mass > 1.17549435e-38f) {
      if (pr.inertia.x < pr.inertia.y) {
        m = (pr.inertia.z < pr.inertia.y) ? pr.inertia.y : pr.inertia.z;
      } else {
        m = (pr.inertia.x < pr.inertia.z) ? pr.inertia.z : pr.inertia.x;
      }
      p->maxInertia = m * mass;
      p->flags &= ~2u;
    }
  }
  if (vol < 1.17549435e-38f) {                               /* 0x0055ba67 */
    return 3.402823466e+38f;                                 /* FLT_MAX at 0x005ceac0 */
  }
  return mass / vol;
}
