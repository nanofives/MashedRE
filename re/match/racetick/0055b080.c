// FLAGS: /O2 /Ob1 /G5
/* MATCH-RACETICK 0x0055b080 (run 63 RACE-TICK-SRC-0055B080): rewritten from the raw g2s source re/match/rwl05/0055b080.c (14.5%, CXXFAIL). Levers: typed structs for the body / world arrays / descriptor, float literals in place of the 0x005cc320 / 0x005cc558 externs and sqrt(1.0) for the double 1.0 at 0x005cd0c8, (float)sqrt of a float local, an __inline float setter for the +0x34 / +0x38 copies (fld/fstp), a named local for the 0.001f / mass divisor (fdivr), zero RwV3d local. */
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
typedef struct M64 { float m[16]; } M64;
typedef struct E30 { float f[12]; } E30;
typedef struct E20 { V3 a; float pa; V3 b; float pb; } E20;
typedef struct E10 { V3 v; float w; } E10;
typedef struct Arr {
  M64 *mat;      /* +0x00 */
  int pad04;
  E20 *e08;      /* +0x08 */
  int pad0c;
  E10 *e10;      /* +0x10 */
  int pad14;
  int *flags;    /* +0x18 */
  int pad1c;
  E30 *mass;     /* +0x20 */
  int pad24;
  E30 *inv;      /* +0x28 */
  int pad2c;
  E20 *e30;      /* +0x30 */
  int pad34[7];
  E10 *e50;      /* +0x50 */
} Arr;
typedef struct World { int pad[4]; Arr *arr; } World;
typedef struct Body { World *world; int idx; V3 pos; float f14; float f18; float f1c; } Body;
typedef struct Desc { int pad0; V3 pos; float mass; float inertia[7]; float mass2; float f34; float f38; V3 v3c; unsigned int flags; } Desc;
double sqrt(double);
#pragma intrinsic(sqrt)
void FUN_004c51a0(M64 *p0, V3 *p1, int p2);
int FUN_00546b10(E10 *p0, M64 *p1);
int *FUN_0055b4a0(Body *p0, float *p1);
static __inline void SetF(float *d, float v) { *d = v; }
// MATCH: 0x0055b080 FUN_0055b080
Body *FUN_0055b080(Body *param_1, World *param_2, Desc *param_3, M64 *param_4)
{
  V3 zero;
  float inv;
  float m;

  zero.y = 0.0f;
  param_1->world = param_2;
  zero.z = 0.0f;
  zero.x = 0.0f;
  if (param_3 != 0) {
    param_2->arr->flags[param_1->idx] = param_3->flags;
    m = param_3->mass;
    param_1->world->arr->mass[param_1->idx].f[3] = m;
    param_1->world->arr->inv[param_1->idx].f[3] = 1.0f / (float)sqrt(m);
    if ((param_3->flags & 2) == 0) {
      m = param_3->mass2;
      param_1->world->arr->mass[param_1->idx].f[11] = m;
      param_1->world->arr->inv[param_1->idx].f[11] = 1.0f / (float)sqrt(m);
    }
    else {
      FUN_0055b4a0(param_1, param_3->inertia);
    }
    SetF(&param_1->f14, param_3->f34);
    SetF(&param_1->f18, param_3->f38);
    param_1->world->arr->e50[param_1->idx].v = param_3->v3c;
    param_1->pos = param_3->pos;
  }
  else {
    inv = 1.0f / (float)sqrt(1.0);
    param_2->arr->flags[param_1->idx] = 0;
    param_1->world->arr->mass[param_1->idx].f[3] = 1.0f;
    param_1->world->arr->inv[param_1->idx].f[3] = inv;
    param_1->world->arr->mass[param_1->idx].f[11] = 1.0f;
    param_1->world->arr->inv[param_1->idx].f[11] = inv;
    param_1->f14 = 0.01f;
    param_1->f18 = 0.01f;
    param_1->world->arr->e50[param_1->idx].v = zero;
    param_1->pos = zero;
  }
  if (param_4 != 0) {
    param_1->world->arr->mat[param_1->idx] = *param_4;
    FUN_00546b10(&param_1->world->arr->e10[param_1->idx], &param_1->world->arr->mat[param_1->idx]);
  }
  else {
    param_1->world->arr->mat[param_1->idx].m[10] = 1.0f;
    param_1->world->arr->mat[param_1->idx].m[5] = 1.0f;
    param_1->world->arr->mat[param_1->idx].m[0] = 1.0f;
    param_1->world->arr->mat[param_1->idx].m[4] = 0.0f;
    param_1->world->arr->mat[param_1->idx].m[2] = 0.0f;
    param_1->world->arr->mat[param_1->idx].m[1] = 0.0f;
    param_1->world->arr->mat[param_1->idx].m[9] = 0.0f;
    param_1->world->arr->mat[param_1->idx].m[8] = 0.0f;
    param_1->world->arr->mat[param_1->idx].m[6] = 0.0f;
    param_1->world->arr->mat[param_1->idx].m[14] = 0.0f;
    param_1->world->arr->mat[param_1->idx].m[13] = 0.0f;
    param_1->world->arr->mat[param_1->idx].m[12] = 0.0f;
    *(unsigned int *)&param_1->world->arr->mat[param_1->idx].m[3] |= 0x20003;
    param_1->world->arr->e10[param_1->idx].v.x = 0.0f;
    param_1->world->arr->e10[param_1->idx].v.y = 0.0f;
    param_1->world->arr->e10[param_1->idx].v.z = 0.0f;
    param_1->world->arr->e10[param_1->idx].w = 1.0f;
  }
  FUN_004c51a0(&param_1->world->arr->mat[param_1->idx], &param_1->pos, 1);
  m = param_1->world->arr->mass[param_1->idx].f[3];
  param_1->f1c = 0.001f / m;
  param_1->world->arr->e30[param_1->idx].a = zero;
  param_1->world->arr->e30[param_1->idx].b = zero;
  param_1->world->arr->e08[param_1->idx].a = zero;
  param_1->world->arr->e08[param_1->idx].b = zero;
  return param_1;
}
