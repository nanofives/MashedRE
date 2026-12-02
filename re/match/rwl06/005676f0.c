// TOOLCHAIN rw9044
// FLAGS: /O2 /Ob1 /G5
/* RACE-LOAD-SRC-005676F0 2026-12-01: rewritten from the raw g2s body (4.0%). Block sizes are aligned to 16
   (add 0xf / and ~0xf), the total is a sum of struct members (members keep the 32-term add chain unfolded,
   0x005677c6..0x0056780e), each carve is off+size<=total ? base+off : 0 with one store after the join
   (0x00567819..0x00567b71). See verify/race-load-src-005676f0_20261201/RESULT_RACE-LOAD-SRC-005676F0.md. */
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
typedef struct Desc76f0 { int data; int zero; int n; } Desc76f0;                 /* 12-byte descriptor */
typedef struct Set2_76f0 { Desc76f0 d[9]; } Set2_76f0;                             /* param_2, 0x00..0x6b */
typedef struct Set3_76f0 { int m; int pad4; int pad8; int mn; Desc76f0 d[23]; } Set3_76f0; /* param_3, 0x00..0x123 */
typedef struct Arena76f0 { int f0; int f4; int cur; } Arena76f0;                   /* cursor at +8 */

#define ALIGN16_76F0(x) (((x) + 0xf) & ~0xf)
#define CARVE_76F0(dst, sz) \
  { int p_ = 0, n_ = off + (sz); if (n_ <= total) { p_ = *base + off; off = n_; } (dst) = p_; }

// MATCH: 0x005676f0 FUN_005676f0
void FUN_005676f0(Arena76f0 *arena, Set2_76f0 *s2, Set3_76f0 *s3, int *base, int n5, int n6, int n7, int n8)
{
  int sz6x32 = ALIGN16_76F0(n6 * 32);
  int sz6x48 = ALIGN16_76F0(n6 * 48);
  int sz5x4 = ALIGN16_76F0(n5 * 4);
  int szq = ALIGN16_76F0((n5 / 4) * 16);
  int sz8x4 = ALIGN16_76F0(n8 * 4);
  int sz7x4 = ALIGN16_76F0(n7 * 4);
  int sz7x64 = ALIGN16_76F0(n7 * 64);
  int sz5x64 = ALIGN16_76F0(n5 * 64);
  int third = n5 / 3;
  int sz3 = ALIGN16_76F0(third * 4);
  int sz7x8 = ALIGN16_76F0(n7 * 8);
  int total, off;
  struct { int f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10, f11, f12, f13, f14, f15, f16, f17, f18, f19, f20, f21, f22, f23, f24, f25, f26, f27; } ts;

  ts.f0 = ALIGN16_76F0(n5 * 4);
  ts.f1 = ALIGN16_76F0(n5 * 4);
  ts.f2 = ALIGN16_76F0(n6 * 32);
  ts.f3 = ALIGN16_76F0(n7 * 64);
  ts.f4 = ALIGN16_76F0(n7 * 4);
  ts.f5 = ALIGN16_76F0(n6 * 48);
  ts.f6 = ALIGN16_76F0(n6 * 32);
  ts.f7 = ALIGN16_76F0(n5 * 64);
  ts.f8 = ALIGN16_76F0(n5 * 4);
  ts.f9 = ALIGN16_76F0(n5 * 4);
  ts.f10 = ALIGN16_76F0(n5 * 4);
  ts.f11 = ALIGN16_76F0(n5 * 4);
  ts.f12 = ALIGN16_76F0(n5 * 4);
  ts.f13 = ALIGN16_76F0(n5 * 4);
  ts.f14 = ALIGN16_76F0(n5 * 4);
  ts.f15 = ALIGN16_76F0(n5 * 4);
  ts.f16 = ALIGN16_76F0(n5 * 4);
  ts.f17 = ALIGN16_76F0(n5 * 4);
  ts.f18 = ALIGN16_76F0(n5 * 4);
  ts.f19 = ALIGN16_76F0(n5 * 4);
  ts.f20 = ALIGN16_76F0(third * 4);
  ts.f21 = ALIGN16_76F0(n7 * 8);
  ts.f22 = ALIGN16_76F0(n7 * 4);
  ts.f23 = ALIGN16_76F0(n8 * 4);
  ts.f24 = ALIGN16_76F0(n8 * 4);
  ts.f25 = ALIGN16_76F0(n8 * 4);
  ts.f26 = ALIGN16_76F0(n8 * 4);
  ts.f27 = ALIGN16_76F0(n6 * 48);
  total = ts.f0 + ts.f1 + ts.f2 + ts.f3 + ts.f4 + ts.f5 + ts.f6 + ts.f7 + ts.f8 + ts.f9 + ts.f10 + ts.f11 + ts.f12 + ts.f13 + ts.f14 + ts.f15 + ts.f16 + ts.f17 + ts.f18 + ts.f19 + ts.f20 + ts.f21 + ts.f22 + ts.f23 + ts.f24 + ts.f25 + ts.f26 + ts.f27 + szq + szq + sz8x4 + sz8x4;

  arena->cur = ALIGN16_76F0(arena->cur);
  *base = arena->cur;
  arena->cur = ALIGN16_76F0(arena->cur + total);

  off = 0;
  CARVE_76F0(s2->d[2].data, sz5x4);
  CARVE_76F0(s2->d[3].data, sz5x4);
  CARVE_76F0(s2->d[4].data, sz6x32);
  CARVE_76F0(s2->d[6].data, sz7x64);
  CARVE_76F0(s2->d[5].data, sz7x4);
  CARVE_76F0(s2->d[1].data, szq);
  CARVE_76F0(s2->d[0].data, szq);
  CARVE_76F0(s2->d[7].data, sz8x4);
  CARVE_76F0(s2->d[8].data, sz8x4);
  s2->d[3].n = ALIGN16_76F0(n5);
  s2->d[4].n = n6;
  s2->d[6].n = n7;
  s2->d[2].n = ALIGN16_76F0(n5);
  s2->d[1].n = ALIGN16_76F0(n5);
  s2->d[0].n = ALIGN16_76F0(n5);
  s2->d[5].n = n7;
  s2->d[7].n = n8;
  s2->d[8].n = n8;
  s2->d[3].zero = 0;
  s2->d[2].zero = 0;
  s2->d[4].zero = 0;
  s2->d[6].zero = 0;
  s2->d[5].zero = 0;
  s2->d[1].zero = 0;
  s2->d[0].zero = 0;
  s2->d[7].zero = 0;
  s2->d[8].zero = 0;

  CARVE_76F0(s3->d[22].data, sz6x48);
  CARVE_76F0(s3->d[21].data, sz6x32);
  CARVE_76F0(s3->m, sz5x64);
  CARVE_76F0(s3->d[0].data, sz5x4);
  CARVE_76F0(s3->d[1].data, sz5x4);
  CARVE_76F0(s3->d[2].data, sz5x4);
  CARVE_76F0(s3->d[3].data, sz5x4);
  CARVE_76F0(s3->d[4].data, sz5x4);
  CARVE_76F0(s3->d[5].data, sz5x4);
  CARVE_76F0(s3->d[6].data, sz5x4);
  CARVE_76F0(s3->d[10].data, sz5x4);
  CARVE_76F0(s3->d[7].data, sz5x4);
  CARVE_76F0(s3->d[8].data, sz5x4);
  CARVE_76F0(s3->d[9].data, sz5x4);
  CARVE_76F0(s3->d[11].data, sz5x4);
  CARVE_76F0(s3->d[12].data, sz3);
  CARVE_76F0(s3->d[13].data, sz7x8);
  CARVE_76F0(s3->d[14].data, sz7x4);
  CARVE_76F0(s3->d[15].data, sz8x4);
  CARVE_76F0(s3->d[16].data, sz8x4);
  CARVE_76F0(s3->d[17].data, sz8x4);
  CARVE_76F0(s3->d[18].data, sz8x4);
  s3->d[22].n = n6;
  s3->d[21].n = n6;
  s3->mn = n5;
  s3->d[0].n = n5;
  s3->d[1].n = n5;
  s3->d[2].n = n5;
  s3->d[3].n = n5;
  s3->d[4].n = n5;
  s3->d[5].n = n5;
  s3->d[6].n = n5;
  s3->d[10].n = n5;
  s3->d[7].n = n5;
  s3->d[8].n = n5;
  s3->d[9].n = n5;
  s3->d[11].n = n5;
  s3->d[12].n = third;
  s3->d[13].n = n7;
  s3->d[14].n = n7;
  s3->d[15].n = n8;
  s3->d[16].n = n8;
  s3->d[17].n = n8;
  s3->d[18].n = n8;
}
