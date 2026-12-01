// TOOLCHAIN rw9044
// FLAGS: /O2 /Ob1 /G5
/* MATCH-WALLS58-2 2026-12-01: 100% BYTE-IDENTICAL under rw9044 (the object of its neighbour 0x0055deb0; also under ddk). The SIB residual ([eax+edx-0xc] at 0x0055df3d) was the loop shape: a 12-byte
   struct array indexed by an unsigned short counter gives the original's tree for the field-0 store. */
/* MATCH-RWR04 2026-11-08: 98.4% (regs 100%), was 70.3%. Separate loop counter k fixes the ebx/edi swap. Remaining: one store keeps [edx+eax-0xc] where the original has [eax+edx-0xc] (8 spellings, pointer temp, permuter 711 compiles). Class (b). */
/* MATCH-RWL05 0x0055ded0 (h2): hand, 70.3%, class (b): only the register swap ebx<->edi (original ebx=count, edi=zero) and one store operand order remain; permuter 200 s no gain. */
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
MGLOBAL(int, DAT_007d3ff8, 0x007d3ff8);
typedef int (*AL)(unsigned int,int);
/* 12-byte entry at list+0x10 (three dwords zeroed at 0x0055df2f / 0x0055df36 / 0x0055df3d) */
typedef struct Ent55ded0 { int a; int b; int c; } Ent55ded0;
/* layout from the stores of 0x0055ded0 */
typedef struct List55ded0 {
  int f0; int f4; int f8; unsigned short fc; unsigned short fe; Ent55ded0 *e; unsigned short f14; unsigned short f16;
  int *f18; int f1c; unsigned short f20; unsigned short f22; int f24; int f28; int f2c;
} List55ded0;
// MATCH: 0x0055ded0 FUN_0055ded0
List55ded0 *FUN_0055ded0(List55ded0 *l,unsigned short n,unsigned short m)
{
  unsigned short i;

  l->f20 = 0xffff;
  l->f4 = 0;
  l->f24 = 0;
  l->f8 = 0;
  l->f2c = 0;
  l->fe = n;
  l->e = (Ent55ded0 *)(*(AL *)(DAT_007d3ff8 + 0x108))(n * sizeof(Ent55ded0),0x30900);
  l->fc = 0;
  l->f1c = 0;
  for (i = 0; i < n; i++) {
    l->e[i].b = 0;
    l->e[i].c = 0;
    l->e[i].a = 0;
  }
  l->f14 = 0;
  l->f16 = m;
  l->f28 = 0;
  if (m != 0) {
    l->f18 = (int *)(*(AL *)(DAT_007d3ff8 + 0x108))((unsigned int)m << 2,0x30900);
    return l;
  }
  l->f18 = 0;
  return l;
}
