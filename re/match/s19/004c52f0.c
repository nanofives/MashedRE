// TOOLCHAIN rw9044
// FLAGS: /O2 /GS /Ob1 /G5
/* RACE-TICK-SRC-004C52F0 (run 61, 2026-12-02): rewritten from the raw g2s.py output (12.6%) on the 0x004c4a50 shape.
   RwMatrixTransform(matrix, transform, combineOp): switch (combineOp) 0 copy (rep movsd at 0x004c5460), 1
   RwMatrixMultiply(mTmp, transform, matrix) (0x004c53b5), 2 RwMatrixMultiply(mTmp, matrix, transform) (0x004c5340),
   both INLINED (identity test on flags +0xc against *(RwEngineInstance 0x007d3ff8 + matrix module offset 0x007d4028
   + 4) & 0x20000, else the multiply at +8, flags = flag1 & flag2) then *matrix = mTmp; default RWERROR (pluginID 1,
   0x80000003, "Invalid combination type" 0x0061811c) through 0x004d7ff0 / 0x004d8480 and NULL. */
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
typedef struct RwV3d { float x; float y; float z; } RwV3d;
typedef struct RwMatrix { RwV3d right; unsigned int flags; RwV3d up; unsigned int pad1; RwV3d at; unsigned int pad2; RwV3d pos; unsigned int pad3; } RwMatrix;
typedef struct RwError { int pluginID; int errorCode; } RwError;
typedef void (*fp_mtxmul)(RwMatrix *, const RwMatrix *, const RwMatrix *);
MGLOBAL(int, DAT_007d3ff8, 0x007d3ff8);
MGLOBAL(int, DAT_007d4028, 0x007d4028);
MGLOBALA(char, s_Invalid_combination_type_0061811c, 25, 0x0061811c);
int FUN_004d7ff0(int code, ...);
RwError *FUN_004d8480(RwError *err);

static __forceinline RwMatrix *MatrixMultiply(RwMatrix *matrixOut, const RwMatrix *matrixIn1, const RwMatrix *matrixIn2)
{
  unsigned int flag1 = matrixIn1->flags;
  unsigned int flag2 = matrixIn2->flags;
  unsigned int ident = *(unsigned int *)(DAT_007d3ff8 + DAT_007d4028 + 4) & 0x20000;
  if (flag1 & ident) {
    *matrixOut = *matrixIn2;
    return matrixOut;
  }
  if (flag2 & ident) {
    *matrixOut = *matrixIn1;
    return matrixOut;
  }
  (*(fp_mtxmul *)(DAT_007d3ff8 + DAT_007d4028 + 8))(matrixOut, matrixIn1, matrixIn2);
  matrixOut->flags = flag1 & flag2;
  return matrixOut;
}

// MATCH: 0x004c52f0 FUN_004c52f0
RwMatrix *FUN_004c52f0(RwMatrix *matrix, const RwMatrix *transform, int combineOp)
{
  RwMatrix mTmp;

  switch (combineOp) {
  case 0:
    *matrix = *transform;
    return matrix;
  case 1:
    MatrixMultiply(&mTmp, transform, matrix);
    *matrix = mTmp;
    return matrix;
  case 2:
    MatrixMultiply(&mTmp, matrix, transform);
    *matrix = mTmp;
    return matrix;
  default:
    {
      RwError err;
      err.pluginID = 1;
      err.errorCode = FUN_004d7ff0(0x80000003, s_Invalid_combination_type_0061811c);
      FUN_004d8480(&err);
    }
    return 0;
  }
}
