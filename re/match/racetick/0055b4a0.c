// FLAGS: /O2 /Ob1 /G5
/* MATCH-RACETICK 0x0055b4a0 (run 63 RACE-TICK-SRC-0055B4A0): 99.2% (132/132 ins, 425 B, 9 differing bytes at +0x12e..+0x136: the load of arr+0x28 (0x0055b5d4 in the original) is scheduled before the lea/shl pair here, after it in the original). Rewritten from the 50.8% raw g2s source re/match/rwl05/0055b4a0.c. NOT a byte match: not bindable. Residue and every form tried: verify/racetick_20261203/src0055b4a0/RESULT_RACE-TICK-SRC-0055B4A0.md. */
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
typedef struct V3 { float x, y, z; } V3;
typedef struct E30 { V3 r0; float p0; V3 r1; float p1; V3 r2; float p2; } E30;
typedef struct Arr {
  int pad00[8];
  E30 *mass;     /* +0x20 */
  int pad24;
  E30 *inv;      /* +0x28 */
} Arr;
typedef struct World { int pad[4]; Arr *arr; } World;
typedef struct Body { World *world; int idx; } Body;
typedef struct Inertia { V3 d; float q[4]; } Inertia;
typedef struct Q4 { float q[4]; } Q4;
typedef struct M9 { V3 r[3]; } M9;
double sqrt(double);
#pragma intrinsic(sqrt)
void FUN_005655a0(M9 *p0, Inertia *p1);
// MATCH: 0x0055b4a0 FUN_0055b4a0
Body *FUN_0055b4a0(Body *param_1, Inertia *param_2)
{
  Inertia inv;
  M9 m;
  M9 mi;

  if (param_2->d.x != 0.0f && param_2->d.y != 0.0f && param_2->d.z != 0.0f) {
    inv.d.x = 1.0f / (float)sqrt(param_2->d.x);
    inv.d.y = 1.0f / (float)sqrt(param_2->d.y);
    inv.d.z = 1.0f / (float)sqrt(param_2->d.z);
    *(Q4 *)inv.q = *(Q4 *)param_2->q;
    FUN_005655a0(&m, param_2);
    FUN_005655a0(&mi, &inv);
    param_1->world->arr->mass[param_1->idx].r0 = m.r[0];
    param_1->world->arr->mass[param_1->idx].r1 = m.r[1];
    param_1->world->arr->mass[param_1->idx].r2 = m.r[2];
    param_1->world->arr->inv[param_1->idx].r0 = mi.r[0];
    param_1->world->arr->inv[param_1->idx].r1 = mi.r[1];
    param_1->world->arr->inv[param_1->idx].r2 = mi.r[2];
    return param_1;
  }
  return 0;
}
