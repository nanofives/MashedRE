// FLAGS: /O2 /Ob1 /G5
/* MATCH-S28 0x005c70d0: RO-AUDIOINIT-45D460-REACH-7, see below. */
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
/* RO-AUDIOINIT-45D460-REACH-7 (2026-12-01): new source from the listing of MASHED.exe (pool clone of the master project,
   function 0x005c70d0..0x005c732b, 604 B). 0x005c6cc0 stores its address at param_1+0x2c (re/match/s28/005c6cc0.c:56).
   Mechanical reading, every line from the listing:
   - flags = [p+0xcc] (0x005c70db). With flags 0 and [p+0x28] not 2, 4 or 1 it returns p (0x005c70e1..0x005c70f5).
   - flags bit 1 (0x005c70fd): with [p+0x98] non-zero, zeroes p+0x88..0x94 unless flags bit 0x20 (0x005c7110..0x005c7127),
     [p+0x2c] = 0 (0x005c712f), [p+0x30] = [s+0x34] / ([s+0x38] byte >> 3) / [s+0x39] byte, two 32-bit unsigned DIVs
     (0x005c713f, 0x005c7148), [p+0x78] = [s+0x4c] (0x005c7159). The block 0x005c715e..0x005c717b is unreachable in the
     original: it is guarded by SETZ AL; TEST AL,4 (0x005c7154 / 0x005c7157), i.e. (flags == 0) & 4, always 0. It is
     written here in that form. Then clears bit 1 of [p+0xcc] (0x005c7184).
   - bit 4: calls 0x005c7500(p), clears bit 4 (0x005c718c..0x005c71a6). bit 2: calls 0x005c7330(p) (0x005c71ac..0x005c71bb).
   - [p+0x98] non-zero, h = [p+0x9c], [h+0xc] non-zero, byte [[p+0x98]+0x54] bit 2 (0x005c71be..0x005c71e9): copies the 8
     dwords p+0x4c..p+0x68 to a local (0x005c71ef..0x005c7229), calls 0x005a9280(h+0xc, 1, &copy, &out, [h+0x10])
     (0x005c722d..0x005c723e), [p+0x44] = out[0], [p+0x38] = out[1] (dword moves, 0x005c7247..0x005c7255),
     [p+0x48] = (out[2] + out[2]) - [0x005cc320] (0x005c7243 / 0x005c724f / 0x005c7258), calls 0x005c7500(p), sets bit
     0x10 (0x005c726f).
   - bit 0x10: calls 0x005c7330(p), clears bit 0x10 (0x005c7277..0x005c7290).
   - [p+0x28] == 2 (0x005c7299): [p+0x38] = [p+0x44] = 0x3f800000, 0x005c6b40(p+0xa4), 0x005c6b40(p+0xb8),
     0x005c6b60(p+0xa4, [p+0x6c], [p+0x70]) (EDX still p+0xa4 from 0x005c729e; Ghidra's extraout_EDX), 0x005c6b60(p+0xb8,
     [p+0x74], [p+0x74]), [p+0x28] = 4 (0x005c72dd). [p+0x28] == 1 (0x005c72e6): [p+0x28] = 3, zeroes p+0x88..0x94 unless
     flags bit 0x20 (0x005c72eb..0x005c730e).
   - clears bit 0x20 of [p+0xcc] (0x005c731b), returns p (0x005c7324). cdecl, one argument. */

MGLOBAL(float, DAT_005cc320, 0x005cc320);

void FUN_005a9280(int *param_1, undefined4 param_2, float *param_3, float *param_4, int param_5);
void FUN_005c6b40(undefined4 *param_1);
void FUN_005c6b60(int *param_1, int param_2, int param_3);
void FUN_005c7330(int param_1);
void FUN_005c7500(int param_1);

typedef struct { undefined4 x; undefined4 y; undefined4 z; } V3W_005c70d0;
typedef struct { V3W_005c70d0 a; V3W_005c70d0 b; undefined4 c; undefined4 d; } SEG_005c70d0;

// MATCH: 0x005c70d0 FUN_005c70d0
int FUN_005c70d0(int param_1)
{
  uint flags;
  int s;
  int h;
  int st;
  float out[6];
  SEG_005c70d0 seg;

  flags = *(uint *)(param_1 + 0xcc);
  if (flags == 0) {
    st = *(int *)(param_1 + 0x28);
    if (st != 2 && st != 4 && st != 1) {
      return param_1;
    }
  }
  if (flags & 1) {
    s = *(int *)(param_1 + 0x98);
    if (s != 0) {
      if ((flags & 0x20) == 0) {
        *(undefined4 *)(param_1 + 0x88) = 0;
        *(undefined4 *)(param_1 + 0x8c) = 0;
        *(undefined4 *)(param_1 + 0x90) = 0;
        *(undefined4 *)(param_1 + 0x94) = 0;
      }
      *(undefined4 *)(param_1 + 0x2c) = 0;
      *(uint *)(param_1 + 0x30) =
          *(uint *)(s + 0x34) / (uint)(*(byte *)(s + 0x38) >> 3) / (uint)*(byte *)(s + 0x39);
      *(undefined4 *)(param_1 + 0x78) = *(undefined4 *)(s + 0x4c);
      if ((*(uint *)(param_1 + 0xcc) == 0) & 4) {
        *(float *)(param_1 + 0x34) = (float)*(uint *)(s + 0x2c);
        *(uint *)(param_1 + 0xcc) = *(uint *)(param_1 + 0xcc) | 4;
      }
    }
    *(uint *)(param_1 + 0xcc) = *(uint *)(param_1 + 0xcc) & 0xfffffffe;
  }
  if (*(byte *)(param_1 + 0xcc) & 4) {
    FUN_005c7500(param_1);
    *(uint *)(param_1 + 0xcc) = *(uint *)(param_1 + 0xcc) & 0xfffffffb;
  }
  if (*(byte *)(param_1 + 0xcc) & 2) {
    FUN_005c7330(param_1);
  }
  if (*(int *)(param_1 + 0x98) != 0) {
    h = *(int *)(param_1 + 0x9c);
    if (*(int *)(h + 0xc) != 0 && (*(byte *)(*(int *)(param_1 + 0x98) + 0x54) & 2) != 0) {
      seg.a = *(V3W_005c70d0 *)(param_1 + 0x4c);
      seg.b = *(V3W_005c70d0 *)(param_1 + 0x58);
      seg.c = *(undefined4 *)(param_1 + 0x64);
      seg.d = *(undefined4 *)(param_1 + 0x68);
      FUN_005a9280((int *)(h + 0xc), 1, (float *)&seg, out, *(int *)(h + 0x10));
      *(undefined4 *)(param_1 + 0x44) = *(undefined4 *)&out[0];
      *(undefined4 *)(param_1 + 0x38) = *(undefined4 *)&out[1];
      *(float *)(param_1 + 0x48) = (out[2] + out[2]) - DAT_005cc320;
      FUN_005c7500(param_1);
      *(uint *)(param_1 + 0xcc) = *(uint *)(param_1 + 0xcc) | 0x10;
    }
  }
  if (*(byte *)(param_1 + 0xcc) & 0x10) {
    FUN_005c7330(param_1);
    *(uint *)(param_1 + 0xcc) = *(uint *)(param_1 + 0xcc) & 0xffffffef;
  }
  if (*(int *)(param_1 + 0x28) == 2) {
    *(undefined4 *)(param_1 + 0x38) = 0x3f800000;
    *(undefined4 *)(param_1 + 0x44) = 0x3f800000;
    FUN_005c6b40((undefined4 *)(param_1 + 0xa4));
    FUN_005c6b40((undefined4 *)(param_1 + 0xb8));
    FUN_005c6b60((int *)(param_1 + 0xa4), *(int *)(param_1 + 0x6c), *(int *)(param_1 + 0x70));
    FUN_005c6b60((int *)(param_1 + 0xb8), *(int *)(param_1 + 0x74), *(int *)(param_1 + 0x74));
    *(undefined4 *)(param_1 + 0x28) = 4;
  }
  else if (*(int *)(param_1 + 0x28) == 1) {
    *(undefined4 *)(param_1 + 0x28) = 3;
    if ((*(byte *)(param_1 + 0xcc) & 0x20) == 0) {
      *(undefined4 *)(param_1 + 0x88) = 0;
      *(undefined4 *)(param_1 + 0x8c) = 0;
      *(undefined4 *)(param_1 + 0x90) = 0;
      *(undefined4 *)(param_1 + 0x94) = 0;
    }
  }
  *(uint *)(param_1 + 0xcc) = *(uint *)(param_1 + 0xcc) & 0xffffffdf;
  return param_1;
}
