// TOOLCHAIN rw9044
// FLAGS: /O2 /Ob1 /G5
/* MATCH-RWL05 0x005645b0, rewritten by RACE-LOAD-005595D0 (run 57, 2026-11-28) from the disassembly of
   0x005645b0..0x005646ba (Ghidra pool slot Mashed_pool0, read-only); was the raw g2s.py body (27.5% ddk), values unchanged.
   base = arena cursor (+8, 0x005645b6), cursor += 0xc01c (0x005645c5); base +0x7ff0 = param_4 +0x10..+0x18, base +0x7fe0 =
   param_4 +0x00..+0x08; base +0xc010 = param_2, +0x801c = param_3; 20-byte link words base +0x981c + i*0x14 = i+1
   (i 1..0x197, loop 0x00564619), 0x3ff at i 0x198 (0x00564639) and at i 0 (0x00564669); word base +0xc00e = 1; words
   base +0x8820 + i*4 = i+1 (i 0..0x3fd), 0x3ff at i 0x3fe (0x00564658); word +0x981a = 0; 8 words +0x9820 = 0x83ff;
   param_3 words at +0xb810 zeroed (rep stosd / stosw, 0x0056469b); +0xc018 = 0, +0xc014 = param_5 (raw dword, the float
   0x005595d0 stores at 0x005597c8). Returns base. match.py rw9044 100%. */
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
typedef struct { int m0; int m4; unsigned int cur; } RwlArena;
typedef struct { unsigned int x; unsigned int y; unsigned int z; } RwlV3;
typedef struct { RwlV3 r; unsigned int f; RwlV3 u; } RwlM;
// MATCH: 0x005645b0 FUN_005645b0
unsigned int FUN_005645b0(RwlArena *a, unsigned int p2, unsigned int p3, RwlM *p4, unsigned int p5)
{
  unsigned int b;
  unsigned int i;
  int k;

  b = a->cur;
  a->cur = b + 0xc01c;
  *(RwlV3 *)(b + 0x7ff0) = p4->u;
  *(RwlV3 *)(b + 0x7fe0) = p4->r;
  *(unsigned int *)(b + 0xc010) = p2;
  *(unsigned int *)(b + 0x801c) = p3;
  for (i = 1; i < 0x198; i++)
    *(unsigned int *)(b + 0x981c + i * 0x14) = i + 1;
  *(unsigned int *)(b + 0x981c + i * 0x14) = 0x3ff;
  *(unsigned short *)(b + 0xc00e) = 1;
  for (i = 0; i < 0x3fe; i++)
    *(unsigned short *)(b + 0x8820 + i * 4) = (unsigned short)(i + 1);
  *(unsigned short *)(b + 0x8820 + i * 4) = 0x3ff;
  *(unsigned short *)(b + 0x981a) = 0;
  *(unsigned int *)(b + 0x981c) = 0x3ff;
  for (k = 0; k < 8; k++)
    *(unsigned short *)(b + 0x9820 + (unsigned short)k * 2) = 0x83ff;
  for (i = 0; i < p3; i++) ((unsigned short *)(b + 0xb810))[i] = 0;
  *(unsigned int *)(b + 0xc018) = 0;
  *(unsigned int *)(b + 0xc014) = p5;
  return b;
}
