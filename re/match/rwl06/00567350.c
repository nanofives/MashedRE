// TOOLCHAIN rw9044
// FLAGS: /O2 /Ob1 /G5
/* RACE-LOAD-SRC-00567350 2026-12-01: 83.2% (regs 87.9%, ops 94.8%, 228/232) under rw9044, was 8.2% under the DDK default.
   Semantics exact per term (each sub-block size aligned on its own, as at 0x005673b1..0x00567416); equiv.py EQUIV.
   Levers: one size variable per sub-allocation keeps the total an add chain (0x005673d0..0x00567410); the C and E
   allocations sharing one variable each put C in ebx (0x0056755a). Residual: the five C terms of the total recombine
   (lea x*2/x*4 in place of 0x005673d0..0x005673d6), the m load at 0x00567357 and the A/q/B spill slots.
   verify/race-load-src-00567350_20261201/RESULT_RACE-LOAD-SRC-00567350.md */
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
typedef struct Arena7350 { int f0; int f4; int cur; } Arena7350;
#define ALIGN16(x) (((x) + 0xf) & ~0xf)
// MATCH: 0x00567350 FUN_00567350
void FUN_00567350(Arena7350 *ar, int *p2, int *p3, int *base, int n, int m, int k)
{
  int q;
  int q2;
  int s_g0;
  int s_f0;
  int s_f1;
  int s_c0;
  int s_c1;
  int s_c2;
  int s_c3;
  int s_c4;
  int s_b0;
  int s_d0;
  int s_d1;
  int s_a0;
  int s_a1;
  int s_e0;
  int s_e1;
  int s_e2;
  int s_e3;
  int total;
  int off;

  q = n / 4;
  q2 = q * 2;
  s_g0 = ALIGN16(q2 * 96);
  s_f0 = ALIGN16(q2 * 4);
  s_f1 = ALIGN16(q2 * 4);
  s_c0 = ALIGN16(q * 16);
  s_c1 = ALIGN16(q * 16);
  s_c2 = ALIGN16(q * 16);
  s_c3 = ALIGN16(q * 16);
  s_c4 = ALIGN16(q * 16);
  s_b0 = ALIGN16(k * 4);
  s_d0 = ALIGN16(n / 3 * 64);
  s_d1 = ALIGN16(n / 3 * 64);
  s_a0 = ALIGN16(q * 8);
  s_a1 = ALIGN16(q * 8);
  s_e0 = ALIGN16(m * 4);
  s_e1 = ALIGN16(m * 4);
  s_e2 = ALIGN16(m * 4);
  s_e3 = ALIGN16(m * 4);
  total = s_c4 + s_d0 + s_d1 + s_g0 + s_f1 + s_f0 + s_e3 + s_e2 + s_e1 + s_e0 + s_b0 + s_a1 + s_a0 + s_c3 + s_c2 + s_c1 + s_c0;
  ar->cur = ALIGN16(ar->cur);
  *base = ar->cur;
  ar->cur = ALIGN16(ar->cur + total);
  off = 0;
  { int ptr0 = 0; if (off + s_g0 <= total) { ptr0 = *base + off; off += s_g0; } p3[0] = ptr0; }
  { int ptr1 = 0; if (off + s_f0 <= total) { ptr1 = *base + off; off += s_f0; } p3[7] = ptr1; }
  { int ptr2 = 0; if (off + s_f1 <= total) { ptr2 = *base + off; off += s_f1; } p3[10] = ptr2; }
  { int ptr3 = 0; if (off + s_e0 <= total) { ptr3 = *base + off; off += s_e0; } p3[13] = ptr3; }
  { int ptr4 = 0; if (off + s_e0 <= total) { ptr4 = *base + off; off += s_e0; } p3[4] = ptr4; }
  { int ptr5 = 0; if (off + s_e0 <= total) { ptr5 = *base + off; off += s_e0; } p3[16] = ptr5; }
  { int ptr6 = 0; if (off + s_e0 <= total) { ptr6 = *base + off; off += s_e0; } p3[1] = ptr6; }
  { int ptr7 = 0; if (off + s_b0 <= total) { ptr7 = *base + off; off += s_b0; } p3[19] = ptr7; }
  { int ptr8 = 0; if (off + s_a0 <= total) { ptr8 = *base + off; off += s_a0; } p3[28] = ptr8; }
  { int ptr9 = 0; if (off + s_a1 <= total) { ptr9 = *base + off; off += s_a1; } p3[25] = ptr9; }
  { int ptr10 = 0; if (off + s_c0 <= total) { ptr10 = *base + off; off += s_c0; } p3[34] = ptr10; }
  { int ptr11 = 0; if (off + s_c0 <= total) { ptr11 = *base + off; off += s_c0; } p3[37] = ptr11; }
  { int ptr12 = 0; if (off + s_c0 <= total) { ptr12 = *base + off; off += s_c0; } p2[0] = ptr12; }
  { int ptr13 = 0; if (off + s_c0 <= total) { ptr13 = *base + off; off += s_c0; } p2[3] = ptr13; }
  p3[9] = ALIGN16(q * 2);
  p3[12] = ALIGN16(q * 2);
  p3[15] = ALIGN16(m);
  p3[6] = ALIGN16(m);
  p3[18] = ALIGN16(m);
  p3[3] = ALIGN16(m);
  p3[21] = ALIGN16(k);
  p3[30] = ALIGN16(q);
  p3[27] = ALIGN16(q);
  p3[36] = ALIGN16(n);
  p3[39] = ALIGN16(n);
  p2[2] = ALIGN16(n);
  p2[5] = ALIGN16(n);
}
