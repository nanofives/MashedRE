// FLAGS: /O2 /Ob1 /G5
// TOOLCHAIN rw9044
/* MATCH-S28 0x005c7330, RACE-TICK-SRC-AUDIO-62 (2026-12-03): 29.3% -> 100% BYTE-IDENTICAL under rw9044.
   - The three float -> int conversions are the inline-asm truncating sequence of the original (fnstcw / fld / or ah,0xc /
     fldcw / fistp / fldcw, 0x005c742d.., 0x005c7467.., 0x005c749c..): an __inline helper with that __asm block, its
     float parameter spilled to a stack slot (fstp [esp+0xc]), the work control word in the dead param_1 slot.
   - The table sqrt works on the float's bits in memory: a float / uint / ushort[2] union; the masked mantissa is written
     back (0x005c7392) and the high word read at +2 (0x005c73a0) as the table index (0x00633b48, signed shorts).
   - x * 0.5f + 0.5f as in the original (fmul / fadd dword [0x5cc32c], 0x005c7353 / 0x005c7359): the multiply as a
     literal, the add through DAT_005cc32c. With the extern on both, cl factored it to (x + 1.0f) * 0.5f (the
     previous source); literals give the original operand order (x first). 1.0f and 255.0f are literals too
     (0x5cc320, 0x5cd04c hold those values; relocheck checks literal bytes against the original operands). */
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
MGLOBAL(float, DAT_005cc32c, 0x005cc32c);
MGLOBAL(float, DAT_005d757c, 0x005d757c);
MGLOBALA(short, DAT_00633b48, 256, 0x00633b48);
void FUN_005c6b60(int *p0, int p1, int p2);
typedef union { float f; unsigned int i; unsigned short s[2]; } FU_5c7330;
static __inline int I32FromReal_5c7330(float x)
{
  short save;
  short work;
  int res;
  __asm {
    fnstcw save
    fld x
    mov ax, save
    or ah, 0x0c
    mov work, ax
    fldcw work
    fistp res
    fldcw save
  }
  return res;
}
// MATCH: 0x005c7330 FUN_005c7330
void FUN_005c7330(int param_1)
{
  float f1;
  float f4;
  FU_5c7330 a;
  FU_5c7330 b;
  int e;

  f1 = *(float *)(*(int *)(param_1 + 0x9c) + 8) * *(float *)(param_1 + 0x44) * *(float *)(param_1 + 0x3c);
  f4 = *(float *)(param_1 + 0x48) * 0.5f + DAT_005cc32c;
  a.f = 1.0f - f4;
  b.f = f4;
  if (a.f != DAT_005d757c) {
    e = (int)(a.i >> 0x17) - 0x7f;
    a.i = a.i & 0x7fffff;
    if ((e & 1) != 0) {
      a.i = a.i | 0x800000;
    }
    a.i = ((unsigned int)(int)DAT_00633b48[a.s[1]] << 16) | ((unsigned int)((short)((short)e >> 1) + 0x7f) << 0x17);
  }
  if (b.f != DAT_005d757c) {
    e = (int)(b.i >> 0x17) - 0x7f;
    b.i = b.i & 0x7fffff;
    if ((e & 1) != 0) {
      b.i = b.i | 0x800000;
    }
    b.i = ((unsigned int)(int)DAT_00633b48[b.s[1]] << 16) | ((unsigned int)((short)((short)e >> 1) + 0x7f) << 0x17);
  }
  *(int *)(param_1 + 0x6c) = I32FromReal_5c7330(a.f * f1 * 255.0f);
  *(int *)(param_1 + 0x70) = I32FromReal_5c7330(b.f * f1 * 255.0f);
  *(int *)(param_1 + 0x74) = I32FromReal_5c7330(*(float *)(param_1 + 0x40) * 255.0f);
  FUN_005c6b60((int *)(param_1 + 0xa4), *(int *)(param_1 + 0x6c), *(int *)(param_1 + 0x70));
  FUN_005c6b60((int *)(param_1 + 0xb8), *(int *)(param_1 + 0x74), *(int *)(param_1 + 0x74));
}
