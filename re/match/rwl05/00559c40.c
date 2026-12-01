// TOOLCHAIN rw9044
// FLAGS: /O2 /Ob1 /G5
/* RACE-LOAD-WALLS-PHYS-CRT-2 2026-12-01: 100% BYTE-IDENTICAL under rw9044 (the RW-Physics objects, neighbours 0x005595d0 /
   0x0055deb0 carry it). Was 66.1% (ddk). Levers: the bit operations as BIT_SET / BIT_CLR expressions (CSE temps, so
   the mask lands in the dead argument slot at [esp+0x34] as at 0x00559cc2), the free-slot search with a separate n,
   and the bit scan as idx = i << 5, w = used[i], while (w & bit) (0x00559c79..0x00559c94). */
/* RACE-LOAD-WALLS-PHYS-CRT 2026-12-01: rewritten from the disassembly (0x00559c40..0x00559ed3) with typed scene/body structs and bit-array macros, in place of the raw Ghidra body. */
/* MATCH-RWL05 0x00559c40 (h2): raw form untouched, 42.4%, class (b). C++ check FAILS (code() arity, int vs float*): not fixed. */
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
MGLOBAL(int, DAT_007dc8c0, 0x007dc8c0);
struct Scene;
struct Body;
typedef struct {
  void *f00, *f04, *f08, *f0c;
  int (*activate)(struct Body *b);                 /* +0x10 */
  void (*deactivate)(struct Body *b);              /* +0x14 */
  int (*shape)(struct Body *b, unsigned char *buf); /* +0x18 */
} BodyVtbl;
typedef struct Body {
  BodyVtbl *vtbl;               /* +0x00 */
  int pad[7];                   /* +0x04 */
  unsigned short index;         /* +0x20 */
  unsigned short pad2;
  struct Scene *scene;          /* +0x24 */
} Body;
typedef struct Scene {
  int handle;                   /* +0x00 */
  unsigned int nwords;          /* +0x04 */
  int pad[15];                  /* +0x08 */
  unsigned int maxBodies;       /* +0x44 */
  unsigned int maxActive;       /* +0x48 */
  unsigned int nActive;         /* +0x4c */
  Body **bodies;                /* +0x50 */
  int pad54;                    /* +0x54 */
  unsigned int *used;           /* +0x58 */
  unsigned int *bitsA;          /* +0x5c */
  unsigned int *active;         /* +0x60 */
  unsigned int *bitsC;          /* +0x64 */
  unsigned int *bitsD;          /* +0x68 */
} Scene;
void FUN_00564c80(int handle, unsigned int idx, int shape);
#define BIT_SET(a, i) ((a)[(i) >> 5] |= 1u << ((i) & 0x1f))
#define BIT_CLR(a, i) ((a)[(i) >> 5] &= ~(1u << ((i) & 0x1f)))
#define BIT_TST(a, i) ((a)[(i) >> 5] & (1u << ((i) & 0x1f)))
// MATCH: 0x00559c40 FUN_00559c40
Scene *FUN_00559c40(Scene *s, Body *b, unsigned int idx, unsigned char flags)
{
  unsigned char buf[32];
  unsigned int i;
  unsigned int w;
  unsigned int bit;
  int sh;

  if (idx == 0xffffffff) {
    unsigned int n = s->nwords;
    for (i = 0; i < n; i++) {
      if (s->used[i] != 0xffffffff) break;
    }
    if (i == n) {
      return 0;
    }
    bit = 1;
    idx = i << 5;
    w = s->used[i];
    while (w & bit) {
      bit <<= 1;
      idx++;
    }
    if (idx >= s->maxBodies) {
      return 0;
    }
  }
  BIT_SET(s->used, idx);
  b->index = (unsigned short)idx;
  b->scene = s;
  s->bodies[idx] = b;
  BIT_CLR(s->bitsA, idx);
  BIT_CLR(s->bitsC, idx);
  BIT_CLR(s->active, idx);
  sh = b->vtbl->shape(b, buf);
  if (sh != 0) {
    FUN_00564c80(s->handle, idx, sh);
    BIT_SET(s->bitsD, idx);
  } else {
    BIT_CLR(s->bitsD, idx);
  }
  if (flags & 1) {
    BIT_SET(s->bitsA, b->index);
  } else {
    BIT_CLR(s->bitsA, b->index);
  }
  if (flags & 2) {
    BIT_SET(s->bitsC, b->index);
  } else {
    if (BIT_TST(s->active, b->index) && b->scene != 0 && BIT_TST(b->scene->active, b->index)) {
      b->vtbl->deactivate(b);
      BIT_CLR(s->active, b->index);
      s->nActive--;
    }
    BIT_CLR(s->bitsC, b->index);
  }
  BIT_CLR(s->active, idx);
  if (flags & 4) {
    if ((b->scene == 0 || !BIT_TST(b->scene->active, b->index)) && s->nActive < s->maxActive) {
      if (b->vtbl->activate(b)) {
        BIT_SET(s->active, b->index);
        DAT_007dc8c0 = 0;
        s->nActive++;
        return s;
      }
      if (DAT_007dc8c0 == 0) {
        DAT_007dc8c0 = 1;
      }
    }
  }
  return s;
}
