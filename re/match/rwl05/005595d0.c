// TOOLCHAIN rw9044
// FLAGS: /O2 /Ob1 /G5
/* MATCH-RWL05 0x005595d0, rewritten by RACE-LOAD-005595D0 (run 57, 2026-11-28) from the disassembly of
   0x005595d0..0x00559b43 (Ghidra pool slot Mashed_pool0, read-only). The earlier raw g2s.py body (57.5%) stored the float
   param_4 into a dword slot by value conversion (C: float -> unsigned), multiplied it by an int-typed _DAT_005cc328 and
   passed the product converted to an integer, and did not compile as C++ (pointer / int mixes). Mechanical facts:
     param_1: arena record, cursor at +8 (every read / write of [esi+8])
     param_2: count record, fields +0x08 +0x0c +0x10 +0x14 +0x18 +0x1c read (ebx, 0x005595df)
     param_4: raw dword, copied to obj+0x0c (0x005595d8 mov ecx,[esp+0x20] / 0x005595f8 mov [edi+0xc],ecx), and read as
              float at 0x005597b1 (fld dword [esp+0x2c]) times the float at 0x005cc328 (0x005597b5 fmul dword [0x5cc328],
              bits 0x3c23d70a), stored as the 5th argument of 0x005645b0 (0x005597c8 fstp dword [esp])
     obj  = (cursor + 0xf) & ~0xf, cursor = (obj + 0x93) & ~0xf (0x005595e3..0x005595f1)
     sub  = (cursor + 0xf) & ~0xf, cursor = (sub + 0x73) & ~0xf (0x0055960a..0x0055961f); obj+0x10 = sub (0x005597a0)
     memset callee 0x00564100(dst, 0, size), arena callee 0x00563df0(arena, p2+8, p2+0x1c) (0x005597ac)
   Return: obj (0x00559b3d mov eax,edi). Branch layout: the n18 / nC blocks come first, their zero arms after
   (0x00559994 jz 0x00559a1c, 0x00559a30 jz 0x00559ad6). match.py rw9044 89.9% (ddk 89.2%): register allocation residue in the
   first nine arena carves (original keeps the count in edx, ours in ebp) and the fld operand order at 0x005597b1. */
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
typedef struct { unsigned int w[11]; } RwlE2c;
typedef struct { unsigned int w[39]; } RwlE9c;
typedef struct { int m0; int m4; unsigned int cur; } RwlArena;
typedef struct { int m0; int m4; unsigned int n8; unsigned int nC; unsigned int n10; unsigned int n14; unsigned int n18; unsigned int n1C; } RwlCounts;
MGLOBAL(float, _DAT_005cc328, 0x005cc328);
unsigned int FUN_00563df0(RwlArena *p0, unsigned int p1, unsigned int p2);
void FUN_00564100(void *p0, int p1, unsigned int p2);
unsigned int FUN_005645b0(RwlArena *p0, unsigned int p1, unsigned int p2, void *p3, float p4);

#define RWL_ALIGN(x) (((x) + 0xfU) & 0xfffffff0U)

// MATCH: 0x005595d0 FUN_005595d0
unsigned int *FUN_005595d0(RwlArena *a, RwlCounts *c, void *param_3, float param_4, unsigned int param_5)
{
  unsigned int *o;
  unsigned int *s;
  unsigned int *link;
  unsigned int n;
  unsigned int i;
  unsigned int r;
  unsigned int sz;

  o = (unsigned int *)RWL_ALIGN(a->cur);
  a->cur = RWL_ALIGN((unsigned int)o + 0x84);
  o[1] = (c->n8 + 0x1f) >> 5;
  o[3] = *(unsigned int *)&param_4;
  o[2] = param_5;
  n = c->n14;
  s = (unsigned int *)RWL_ALIGN(a->cur);
  a->cur = RWL_ALIGN((unsigned int)s + 0x64);
  s[0xe] = n;
  s[0xf] = n;
  link = s + 0x16;
  a->cur = RWL_ALIGN(a->cur); s[0] = a->cur; a->cur = RWL_ALIGN(a->cur + n * 0x40); s[1] = (unsigned int)link;
  a->cur = RWL_ALIGN(a->cur); s[2] = a->cur; a->cur = RWL_ALIGN(a->cur + n * 0x20); s[3] = (unsigned int)link;
  a->cur = RWL_ALIGN(a->cur); s[4] = a->cur; a->cur = RWL_ALIGN(a->cur + n * 0x10); s[5] = (unsigned int)link;
  a->cur = RWL_ALIGN(a->cur); s[0x10] = a->cur; a->cur = RWL_ALIGN(a->cur + n * 0x20); s[0x11] = (unsigned int)link;
  a->cur = RWL_ALIGN(a->cur); s[0x14] = a->cur; a->cur = RWL_ALIGN(a->cur + n * 0x10); s[0x15] = (unsigned int)link;
  a->cur = RWL_ALIGN(a->cur); s[0xc] = a->cur; a->cur = RWL_ALIGN(a->cur + n * 0x20); s[0xd] = (unsigned int)link;
  a->cur = RWL_ALIGN(a->cur); s[0x12] = a->cur; a->cur = RWL_ALIGN(a->cur + n * 0x20); s[0x13] = (unsigned int)link;
  a->cur = RWL_ALIGN(a->cur); s[8] = a->cur; a->cur = RWL_ALIGN(a->cur + n * 0x30); s[9] = (unsigned int)link;
  a->cur = RWL_ALIGN(a->cur); s[10] = a->cur; a->cur = RWL_ALIGN(a->cur + n * 0x30); s[0xb] = (unsigned int)link;
  s[6] = a->cur; a->cur = a->cur + n * 4; s[7] = (unsigned int)link;
  *link = a->cur; a->cur = a->cur + n * 4;
  s[0x17] = 0;
  s[0x18] = n;
  o[4] = (unsigned int)s;

  r = FUN_00563df0(a, c->n8, c->n1C);
  o[0x15] = r;
  o[0] = FUN_005645b0(a, r, c->n8, param_3, param_4 * _DAT_005cc328);

  o[0x16] = a->cur; FUN_00564100((void *)a->cur, 0, o[1] << 2); a->cur = a->cur + o[1] * 4;
  o[0x17] = a->cur; FUN_00564100((void *)a->cur, 0, o[1] << 2); a->cur = a->cur + o[1] * 4;
  o[0x19] = a->cur; FUN_00564100((void *)a->cur, 0, o[1] << 2); a->cur = a->cur + o[1] * 4;
  o[0x18] = a->cur; FUN_00564100((void *)a->cur, 0, o[1] << 2); a->cur = a->cur + o[1] * 4;
  o[0x1a] = a->cur; FUN_00564100((void *)a->cur, 0, o[1] << 2); a->cur = a->cur + o[1] * 4;
  for (i = 0; i < o[1]; i++) {
    ((unsigned int *)o[0x16])[i] = 0;
    ((unsigned int *)o[0x17])[i] = 0;
    ((unsigned int *)o[0x19])[i] = 0;
    ((unsigned int *)o[0x18])[i] = 0;
    ((unsigned int *)o[0x1a])[i] = 0;
  }
  o[0x1c] = a->cur; a->cur = a->cur + o[1] * 4;
  o[0x1d] = a->cur; a->cur = a->cur + o[1] * 4;
  o[0x1e] = a->cur; a->cur = a->cur + o[1] * 4;

  o[9] = a->cur;
  FUN_00564100((void *)a->cur, 0, c->n14 * 0x2c);
  a->cur = a->cur + c->n14 * 0x2c;
  o[10] = a->cur;
  a->cur = a->cur + c->n14 * 4;
  for (i = 0; i < c->n14; i++)
    ((RwlE2c **)o[10])[i] = &((RwlE2c *)o[9])[c->n14 - i - 1];
  o[0xb] = c->n14;
  o[0xc] = c->n14;
  for (i = 0; i < c->n14; i++)
    ((RwlE2c *)o[9])[i].w[1] = i;

  if (c->n18 != 0) {
    o[0xd] = a->cur;
    FUN_00564100((void *)a->cur, 0, c->n18 * 0x9c);
    a->cur = a->cur + c->n18 * 0x9c;
    o[0xe] = a->cur;
    a->cur = a->cur + c->n18 * 4;
    for (i = 0; i < c->n18; i++)
      ((RwlE9c **)o[0xe])[i] = &((RwlE9c *)o[0xd])[c->n18 - i - 1];
    o[0xf] = c->n18;
    o[0x10] = c->n18;
  } else {
    o[0x10] = 0;
    o[0xf] = 0;
    o[0xd] = 0;
    o[0xe] = 0;
  }

  o[5] = c->nC;
  if (c->nC != 0) {
    o[0x1b] = a->cur;
    sz = ((c->nC + 0x1f) >> 5) * 4;
    FUN_00564100((void *)a->cur, 0, sz);
    a->cur = a->cur + sz;
    o[6] = a->cur;
    a->cur = a->cur + c->nC * 0x10;
    for (i = 0; i < c->nC * 2 - 1; i++)
      *(unsigned int *)(o[6] + i * 8 + 4) = o[6] + i * 8 + 8;
    *(unsigned int *)(o[6] + i * 8 + 4) = 0;
    o[7] = o[6];
    o[8] = a->cur;
    FUN_00564100((void *)a->cur, 0, c->n8 << 2);
    a->cur = a->cur + c->n8 * 4;
  } else {
    o[0x1b] = 0;
    o[8] = 0;
    o[6] = 0;
  }

  o[0x11] = c->n8;
  o[0x12] = c->n10;
  o[0x13] = 0;
  o[0x14] = a->cur;
  FUN_00564100((void *)a->cur, 0, c->n8 << 2);
  a->cur = a->cur + c->n8 * 4;
  o[0x1f] = a->cur;
  a->cur = a->cur + c->n8 * 2;
  o[0x20] = a->cur;
  a->cur = a->cur + c->n8 * 2;
  return o;
}
