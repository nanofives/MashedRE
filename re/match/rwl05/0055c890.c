// FLAGS: /O2 /Ob1 /G5
// TOOLCHAIN rw9044
/* RACE-LOAD-STOP-00563020 0x0055c890 (850 B, .rdata table 0x005e4fd8 type word 5 at +0x08, slot 0x005e4fec): from the listing 0x0055c890..0x0055cbe1 (the decompiler prints void and reassociates 0x005ccac0 * m * m; the listing keeps the box volume in st0 to the ret and multiplies 0x005ccac0 by m*m). Constants: 0x005cc9f4 8.0, 0x005cd10c 0x3faaaaab, 0x005ce2f4 0x40490fdb, 0x005ccac0 0x3ecccccd, 0x005cc32c 0.5, 0x005cc320 1.0, 0x005cc31c 3.0, 0x005cc35c 4.0, 0x005e504c 0x3f060a92, 0x005e4f94 0x40860a92, 0x005cd0a0 6.0, 0x005e5048 0x402aaaab, 0x005cd2c0 0x40c90fdb, 0x005ccac8 0x3eaaaaab, 0x005d757c 0.0. Field names mechanical (+0x40 / +0x44 / +0x48 / +0x4c); out a +0x00..+0x18, out b +0x00..+0x08. Called 13 times in the ref1 race load (census arm s1). */
/* RACE-LOAD-X87-SLOTS 2026-12-01 0x00563090 (169 B, .rdata table 0x005e5330 slot +0x18 at 0x005e5348): hand from the listing 0x00563090..0x00563138, 53.3% under rw9044 (ddk 40.3%); g2s raw 27.8%. Residue: the original holds the matrix pointer in ecx and the shape pointer in eax, loaded per branch; the no-matrix branch copies the margin with fld/fstp where cl uses integer moves. Field names are mechanical (+0x40, +0x4c, matrix rows +0x20 / +0x30, out +0x00 / +0x10); unused third argument. */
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
typedef struct { char pad[0x40]; float x, y, z, m; } Shape;
// MATCH: 0x0055c890 FUN_0055c890
float FUN_0055c890(Shape *s, float *a, float *b)
{
  float x = s->x, z = s->z, y = s->y;
  float m = s->m;
  float zy = z * y;
  float vol = zy * x * 8.0f;
  float zz = z * z, yy = y * y, xx;
  float i0 = yy + zz, i1, i2;
  xx = x * x;
  i1 = xx + zz;
  i2 = xx + yy;
  if (m > 0.0f) {
    float p = z + y;
    float q = y + x;
    float yx = y * x;
    float sx, p3, q3, s3, pm, sm, qm, c1, c2, mm, inv, t;
    vol = vol + (((p + x) * 2.0f + m * 1.3333334f) * m * 3.1415927f + (q * z + yx) * 8.0f) * m;
    q3 = q * q * q;
    p3 = p * p * p;
    sx = z + x;
    s3 = sx * sx * sx;
    pm = p * m;
    mm = m * m;
    c1 = 0.4f * mm;
    c2 = mm * 0.5f;
    inv = 1.0f / vol;
    t = ((m * pm * 3.0f + p3 * 4.0f) * 0.52359879f + (c1 + i0) * m * 4.1887903f) * m;
    t = t + ((zy * 6.0f + pm) * m + p3) * x * 2.6666667f;
    t = (t + (c2 + i0) * m * x * 6.2831855f) * m;
    a[0] = (t + (m + x) * i0 * z * y * 2.6666667f) * inv;
    sm = sx * m;
    t = ((m * sm * 3.0f + s3 * 4.0f) * 0.52359879f + (c1 + i1) * m * 4.1887903f) * m;
    t = t + ((x * z * 6.0f + sm) * m + s3) * y * 2.6666667f;
    t = (t + (c2 + i1) * m * y * 6.2831855f) * m;
    a[1] = (t + (m + y) * i1 * z * x * 2.6666667f) * inv;
    qm = q * m;
    t = ((m * qm * 3.0f + q3 * 4.0f) * 0.52359879f + (c1 + i2) * m * 4.1887903f) * m;
    t = t + ((yx * 6.0f + qm) * m + q3) * z * 2.6666667f;
    t = (t + (c2 + i2) * m * z * 6.2831855f) * m;
    a[2] = (t + (m + z) * i2 * y * x * 2.6666667f) * inv;
  } else {
    a[0] = i0 * 0.33333334f;
    a[1] = i1 * 0.33333334f;
    a[2] = i2 * 0.33333334f;
  }
  a[6] = 1.0f;
  a[3] = 0.0f;
  a[4] = 0.0f;
  a[5] = 0.0f;
  b[0] = b[1] = b[2] = 0.0f;
  return vol;
}
