// TOOLCHAIN rw9044
// FLAGS: /O2 /Ob1 /G5
/* MATCH-DRIVER-RESID 0x005405c0 (2026-11-12): rewritten from the disassembly (was raw g2s output, 23.8%).
   rw9044 81.2%, ddk 78.2% (same source). Five-argument body: arg 5 texture with a raster, else tail call to
   0x00540340 (0x005412bf). Material data = *(material + DAT_007dc5dc); flags +0x30 == 6 puts the uv block at
   +0x00 (two matrix pointers) and the dual block at +0x18, else the dual block is at +0x00 (+4 / +8 compared
   against 9,1 / 1,3 / 5,6 / 9,3 / 2,2 / 1,5 at 0x0054073f..0x00540e38). Each branch writes texture-stage states
   through 0x004d54f0 and clears ebx; when ebx stays 1 the body draws twice with the render states saved and
   restored through DAT_007d3ff8 +0x24 / +0x20 (0x00541093 / 0x005411d4).
   Residual (class b): the original keeps the constant 3 of the blend tests in edx (0x0054074d) and pushes 3 as an
   immediate in every branch, ours keeps it in esi and pushes esi, which needs a landing pad in the 9,1 / 1,3 arm and
   changes the block layout of the chain. On the 69.0% form an experiment with every pushed 3 renamed scored 85.6%
   (+16.6 points from this one register choice). Tried with no change: unsigned / enum / char prototypes for 0x004d54f0, unsigned blend
   fields, signed DAT_007dc624, an __inline wrapper for 0x004d54f0, the DDK compiler. Block-scoped address-taken
   locals give the original's 0x10 frame (65.9 -> 68.9). The 5,6 and 9,3 arms test `baseTexture == 0` first
   (permuter find, 69.3 -> 81.2, branch contents unchanged); the same inversion on the 9,1 / 2,2 / 1,5 arms, the
   DAT_007dc624 == 3 tests or the 0x84 test scores lower. */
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
typedef struct RwRasterM { unsigned char pad[0x23]; unsigned char cFormat; } RwRasterM;
typedef struct RwTextureM { RwRasterM *raster; } RwTextureM;
typedef struct RwMatrixM {
  float rx, ry, rz; unsigned int flags;
  float ux, uy, uz; unsigned int pad1;
  float ax, ay, az; unsigned int pad2;
  float px, py, pz; unsigned int pad3;
} RwMatrixM;
typedef struct DualM { RwTextureM *texture; int srcBlend; int dstBlend; } DualM;
typedef struct UvM { RwMatrixM *baseTransform; RwMatrixM *dualTransform; } UvM;
typedef struct EffectM { int d[6]; } EffectM;
typedef struct MatFXM { EffectM data[2]; int flags; } MatFXM;
typedef struct MaterialM { int pad; } MaterialM;
typedef struct InstM { int pad0; int pad1; char *material; int pad3; int vertexShader; int minVert;
  int numVertices; int startIndex; int numPrimitives; } InstM;
typedef struct HeaderM { int pad0; int pad1; void *indexBuffer; int primType; } HeaderM;
typedef struct DevM { void **v; } DevM;
typedef long (__stdcall *ValidateFn)(DevM *self, unsigned int *passes);
typedef long (__stdcall *SetShaderFn)(DevM *self, int shader);
typedef long (__stdcall *DrawIdxFn)(DevM *self, int type, int base, unsigned int minIdx, unsigned int numV,
  unsigned int start, unsigned int count);
typedef long (__stdcall *DrawFn)(DevM *self, int type, unsigned int start, unsigned int count);
typedef int (*RsFn)(int state, void *value);
MGLOBAL(int, DAT_007dc5dc, 0x007dc5dc);
MGLOBAL(float, DAT_00623d38, 0x00623d38);
MGLOBAL(float, DAT_00623d3c, 0x00623d3c);
MGLOBAL(float, DAT_00623d48, 0x00623d48);
MGLOBAL(float, DAT_00623d4c, 0x00623d4c);
MGLOBAL(float, DAT_00623d58, 0x00623d58);
MGLOBAL(float, DAT_00623d5c, 0x00623d5c);
MGLOBAL(int, DAT_007dc614, 0x007dc614);
MGLOBAL(unsigned int, DAT_007dc624, 0x007dc624);
MGLOBAL(int, DAT_006181d4, 0x006181d4);
MGLOBAL(DevM *, DAT_007d4110, 0x007d4110);
MGLOBAL(int, DAT_006181d0, 0x006181d0);
MGLOBAL(char *, DAT_007d3ff8, 0x007d3ff8);
MGLOBAL(int, DAT_007dc61c, 0x007dc61c);
MGLOBAL(int, DAT_00623d30, 0x00623d30);
MGLOBAL(int, DAT_007dc618, 0x007dc618);
int FUN_004cb330(int type, void *matrix);
void FUN_004d3b00(RwRasterM *raster);
void FUN_004d53b0(void);
void FUN_004d5480(int state, int value);
void FUN_004d54d0(int state, void *value);
void FUN_004d54f0(int stage, int type, int value);
int FUN_004d6c40(int blend);
int FUN_004d6c90(int blend);
int FUN_004d6e70(RwTextureM *texture, int stage);
void FUN_004d7100(int enable);
int FUN_004d71f0(void);
void FUN_00540340(HeaderM *header, InstM *inst, unsigned char flags, RwTextureM *texture);
// MATCH: 0x005405c0 FUN_005405c0
void FUN_005405c0(HeaderM *header, InstM *inst, unsigned char flags, RwTextureM *baseTexture,
                  RwTextureM *dualTexture)
{
  MatFXM *matfx;
  DualM *dual;
  UvM *uv;
  RwMatrixM *m;
  int dualPass;

  if (dualTexture == 0 || dualTexture->raster == 0) {
    FUN_00540340(header, inst, flags, baseTexture);
    return;
  }
  uv = 0;
  matfx = *(MatFXM **)(inst->material + DAT_007dc5dc);
  dualPass = 1;
  if (matfx->flags == 6) {
    uv = (UvM *)&matfx->data[0];
  }
  dual = (DualM *)&matfx->data[matfx->flags == 6 ? 1 : 0];
  if (flags & 0x84) {
    FUN_004d6e70(baseTexture, 0);
    FUN_004d54f0(0, 1, 4);
    FUN_004d54f0(0, 2, 2);
    FUN_004d54f0(0, 3, 0);
    FUN_004d54f0(0, 4, 4);
    FUN_004d54f0(0, 5, 2);
    FUN_004d54f0(0, 6, 0);
  }
  else {
    FUN_004d6e70(0, 0);
    FUN_004d54f0(0, 1, 3);
    FUN_004d54f0(0, 3, 0);
    FUN_004d54f0(0, 4, 3);
    FUN_004d54f0(0, 6, 0);
  }
  if (uv != 0 && (m = uv->baseTransform) != 0 && (m->flags & 0x20000) == 0) {
    FUN_004d54f0(0, 0x18, 2);
    DAT_00623d38 = m->rx;
    DAT_00623d3c = m->ry;
    DAT_00623d48 = m->ux;
    DAT_00623d4c = m->uy;
    DAT_00623d58 = m->px;
    DAT_00623d5c = m->py;
    FUN_004cb330(0x10, &DAT_00623d38);
  }
  if (baseTexture != 0 && (baseTexture->raster->cFormat & 0x20) && (dualTexture->raster->cFormat & 0x20) &&
      baseTexture != dualTexture) {
    FUN_004d3b00(dualTexture->raster);
  }
  if (DAT_007dc614 != 0) {
    if ((dual->srcBlend == 9 && dual->dstBlend == 1) || (dual->srcBlend == 1 && dual->dstBlend == 3)) {
      if (baseTexture != 0) {
        FUN_004d6e70(dualTexture, 1);
        if (DAT_007dc624 == 3) {
          FUN_004d54f0(0, 1, 2);
          FUN_004d54f0(0, 2, 2);
          FUN_004d54f0(0, 4, 2);
          FUN_004d54f0(0, 5, 2);
          FUN_004d54f0(1, 1, 4);
          FUN_004d54f0(1, 2, 2);
          FUN_004d54f0(1, 3, 1);
          FUN_004d54f0(1, 4, 3);
          FUN_004d54f0(1, 6, 1);
          FUN_004d54f0(2, 1, 4);
          FUN_004d54f0(2, 2, 0);
          FUN_004d54f0(2, 3, 1);
          FUN_004d54f0(2, 4, 4);
          FUN_004d54f0(2, 5, 0);
          FUN_004d54f0(2, 6, 1);
        }
        else {
          FUN_004d54f0(1, 1, 4);
          FUN_004d54f0(1, 2, 2);
          FUN_004d54f0(1, 3, 1);
          FUN_004d54f0(1, 4, 3);
          FUN_004d54f0(1, 6, 1);
        }
      }
      else {
        FUN_004d6e70(dualTexture, 0);
        FUN_004d54f0(0, 1, 4);
        FUN_004d54f0(0, 2, 2);
        FUN_004d54f0(0, 3, 0);
        FUN_004d54f0(0, 4, 4);
        FUN_004d54f0(0, 5, 2);
        FUN_004d54f0(0, 6, 0);
      }
      dualPass = 0;
    }
    else if (dual->srcBlend == 5 && dual->dstBlend == 6) {
      if (baseTexture == 0) {
        FUN_004d5480(0x3c, -1);
        FUN_004d6e70(dualTexture, 0);
        FUN_004d54f0(0, 1, 0xd);
        FUN_004d54f0(0, 2, 2);
        FUN_004d54f0(0, 3, 3);
        FUN_004d54f0(0, 4, 3);
        FUN_004d54f0(0, 5, 2);
        FUN_004d54f0(0, 6, 3);
        FUN_004d54f0(1, 1, 4);
        FUN_004d54f0(1, 2, 0);
        FUN_004d54f0(1, 3, 1);
        FUN_004d54f0(1, 4, 4);
        FUN_004d54f0(1, 5, 0);
        FUN_004d54f0(1, 6, 1);
        dualPass = 0;
      }
      else {
        if (DAT_007dc624 >= 3) {
          FUN_004d6e70(dualTexture, 1);
          FUN_004d54f0(0, 1, 2);
          FUN_004d54f0(0, 2, 2);
          FUN_004d54f0(0, 4, 2);
          FUN_004d54f0(0, 5, 2);
          FUN_004d54f0(1, 1, 0xd);
          FUN_004d54f0(1, 2, 2);
          FUN_004d54f0(1, 3, 1);
          FUN_004d54f0(1, 4, 0xd);
          FUN_004d54f0(1, 5, 2);
          FUN_004d54f0(1, 6, 1);
          FUN_004d54f0(2, 1, 4);
          FUN_004d54f0(2, 2, 0);
          FUN_004d54f0(2, 3, 1);
          FUN_004d54f0(2, 4, 4);
          FUN_004d54f0(2, 5, 0);
          FUN_004d54f0(2, 6, 1);
          dualPass = 0;
        }
      }
    }
    else if (dual->srcBlend == 9 && dual->dstBlend == 3) {
      if (DAT_007dc61c != 0) {
        if (baseTexture == 0) {
          FUN_004d6e70(dualTexture, 0);
          FUN_004d54f0(0, 1, 5);
          FUN_004d54f0(0, 4, 3);
          FUN_004d54f0(0, 6, 0);
        }
        else {
          FUN_004d6e70(dualTexture, 1);
          FUN_004d54f0(1, 1, 5);
          FUN_004d54f0(1, 2, 2);
          FUN_004d54f0(1, 3, 1);
          if (DAT_007dc624 == 3) {
            FUN_004d54f0(0, 1, 2);
            FUN_004d54f0(0, 2, 2);
            FUN_004d54f0(0, 4, 2);
            FUN_004d54f0(0, 5, 2);
            FUN_004d54f0(1, 4, 3);
            FUN_004d54f0(1, 6, 1);
            FUN_004d54f0(2, 1, 4);
            FUN_004d54f0(2, 2, 0);
            FUN_004d54f0(2, 3, 1);
            FUN_004d54f0(2, 4, 4);
            FUN_004d54f0(2, 5, 0);
            FUN_004d54f0(2, 6, 1);
          }
          else {
            FUN_004d54f0(1, 4, 3);
            FUN_004d54f0(1, 6, 1);
          }
        }
        if (DAT_00623d30 != 0) {
          unsigned int passes;
          passes = 0;
          FUN_004d53b0();
          if (((ValidateFn)DAT_007d4110->v[0x118 / 4])(DAT_007d4110, &passes) >= 0 && passes == 1) {
              dualPass = 0;
            }
            else {
            DAT_007dc61c = 0;
            FUN_004d6e70(baseTexture, 0);
            FUN_004d54f0(0, 1, 4);
            FUN_004d54f0(0, 2, 2);
            FUN_004d54f0(0, 3, 0);
            FUN_004d54f0(0, 4, 4);
            FUN_004d54f0(0, 5, 2);
            FUN_004d54f0(0, 6, 0);
            FUN_004d54f0(1, 1, 1);
            FUN_004d54f0(1, 4, 1);
            FUN_004d54f0(2, 1, 1);
            FUN_004d54f0(2, 4, 1);
            FUN_004d6e70(0, 1);
          }
          DAT_00623d30 = 0;
        }
        else {
          dualPass = 0;
        }
      }
    }
    else if (dual->srcBlend == 2 && dual->dstBlend == 2) {
      if (baseTexture != 0) {
        if (DAT_007dc618 != 0) {
          FUN_004d6e70(dualTexture, 1);
          FUN_004d54f0(1, 1, 0x19);
          FUN_004d54f0(1, 0x1a, 1);
          FUN_004d54f0(1, 2, 2);
          FUN_004d54f0(1, 3, 0);
          FUN_004d54f0(1, 4, 3);
          FUN_004d54f0(1, 6, 1);
          dualPass = 0;
        }
      }
      else {
        FUN_004d6e70(dualTexture, 0);
        FUN_004d54f0(0, 4, 3);
        FUN_004d54f0(0, 6, 0);
        FUN_004d54f0(1, 1, 7);
        FUN_004d54f0(1, 2, 0);
        FUN_004d54f0(1, 3, 1);
        FUN_004d54f0(1, 4, 3);
        FUN_004d54f0(1, 6, 1);
        dualPass = 0;
      }
    }
    else if (dual->srcBlend == 1 && dual->dstBlend == 5) {
      if (baseTexture != 0) {
        FUN_004d6e70(dualTexture, 1);
        if (DAT_007dc624 == 3) {
          FUN_004d54f0(0, 1, 2);
          FUN_004d54f0(0, 2, 2);
          FUN_004d54f0(0, 4, 2);
          FUN_004d54f0(0, 5, 2);
          FUN_004d54f0(1, 1, 4);
          FUN_004d54f0(1, 2, 0x22);
          FUN_004d54f0(1, 3, 1);
          FUN_004d54f0(1, 4, 3);
          FUN_004d54f0(1, 6, 1);
          FUN_004d54f0(2, 1, 4);
          FUN_004d54f0(2, 2, 0);
          FUN_004d54f0(2, 3, 1);
          FUN_004d54f0(2, 4, 4);
          FUN_004d54f0(2, 5, 0);
          FUN_004d54f0(2, 6, 1);
        }
        else {
          FUN_004d54f0(1, 1, 4);
          FUN_004d54f0(1, 2, 0x22);
          FUN_004d54f0(1, 3, 1);
          FUN_004d54f0(1, 4, 3);
          FUN_004d54f0(1, 6, 1);
        }
      }
      else {
        FUN_004d6e70(dualTexture, 0);
        FUN_004d54f0(0, 1, 4);
        FUN_004d54f0(0, 2, 0x22);
        FUN_004d54f0(0, 3, 0);
        FUN_004d54f0(0, 4, 3);
        FUN_004d54f0(0, 6, 0);
      }
      dualPass = 0;
    }
    if (!dualPass) {
      if (!(flags & 0x80)) {
        FUN_004d54f0(1, 0xb, 0);
      }
      if (uv != 0 && (m = uv->dualTransform) != 0 && (m->flags & 0x20000) == 0) {
        FUN_004d54f0(1, 0x18, 2);
        DAT_00623d38 = m->rx;
        DAT_00623d3c = m->ry;
        DAT_00623d48 = m->ux;
        DAT_00623d4c = m->uy;
        DAT_00623d58 = m->px;
        DAT_00623d5c = m->py;
        FUN_004cb330(0x11, &DAT_00623d38);
      }
    }
  }
  if (DAT_006181d4 != 0) {
    DAT_006181d4 = 0;
    ((SetShaderFn)DAT_007d4110->v[0x1ac / 4])(DAT_007d4110, 0);
  }
  if (DAT_006181d0 != inst->vertexShader) {
    DAT_006181d0 = inst->vertexShader;
    ((SetShaderFn)DAT_007d4110->v[0x170 / 4])(DAT_007d4110, inst->vertexShader);
  }
  if (header->indexBuffer != 0) {
    FUN_004d53b0();
    ((DrawIdxFn)DAT_007d4110->v[0x148 / 4])(DAT_007d4110, header->primType, inst->minVert, 0, inst->numVertices,
                                            inst->startIndex, inst->numPrimitives);
  }
  else {
    FUN_004d53b0();
    ((DrawFn)DAT_007d4110->v[0x144 / 4])(DAT_007d4110, header->primType, inst->minVert, inst->numPrimitives);
  }
  if (dualPass) {
    int srcBlend, dstBlend, zWrite, fog, fogColor;
    int texCoord;
    FUN_004d6e70(dualTexture, 0);
    if (uv != 0 && (m = uv->dualTransform) != 0 && (m->flags & 0x20000) == 0) {
      FUN_004d54f0(0, 0x18, 2);
      DAT_00623d38 = m->rx;
      DAT_00623d3c = m->ry;
      DAT_00623d48 = m->ux;
      DAT_00623d4c = m->uy;
      DAT_00623d58 = m->px;
      DAT_00623d5c = m->py;
      FUN_004cb330(0x10, &DAT_00623d38);
    }
    if (!FUN_004d71f0()) {
      FUN_004d7100(1);
    }
    if ((dual->srcBlend == 9 && dual->dstBlend == 1) || (dual->srcBlend == 1 && dual->dstBlend == 3) ||
        (dual->srcBlend == 9 && dual->dstBlend == 3)) {
      FUN_004d5480(0xf, 0);
    }
    (*(RsFn *)(DAT_007d3ff8 + 0x24))(0xa, &srcBlend);
    (*(RsFn *)(DAT_007d3ff8 + 0x24))(0xb, &dstBlend);
    FUN_004d6c40(dual->srcBlend);
    FUN_004d6c90(dual->dstBlend);
    FUN_004d54d0(0xe, &zWrite);
    FUN_004d5480(0xe, 0);
    FUN_004d54d0(0x1c, &fog);
    if (fog) {
      FUN_004d54d0(0x22, &fogColor);
      if (dual->dstBlend == 2) {
        FUN_004d5480(0x22, 0);
      }
      else if (dual->srcBlend == 9 || dual->dstBlend == 3) {
        FUN_004d5480(0x22, -1);
      }
    }
    texCoord = flags & 0x80;
    if (texCoord) {
      FUN_004d54f0(0, 0xb, 1);
    }
    if (header->indexBuffer != 0) {
      FUN_004d53b0();
      ((DrawIdxFn)DAT_007d4110->v[0x148 / 4])(DAT_007d4110, header->primType, inst->minVert, 0, inst->numVertices,
                                              inst->startIndex, inst->numPrimitives);
    }
    else {
      FUN_004d53b0();
      ((DrawFn)DAT_007d4110->v[0x144 / 4])(DAT_007d4110, header->primType, inst->minVert, inst->numPrimitives);
    }
    FUN_004d5480(0xe, zWrite);
    if (fog) {
      FUN_004d5480(0x22, fogColor);
    }
    if (texCoord) {
      FUN_004d54f0(0, 0xb, 0);
    }
    FUN_004d7100(0);
    (*(RsFn *)(DAT_007d3ff8 + 0x20))(0xa, (void *)srcBlend);
    (*(RsFn *)(DAT_007d3ff8 + 0x20))(0xb, (void *)dstBlend);
  }
  else {
    FUN_004d6e70(0, 1);
    FUN_004d54f0(0, 1, 4);
    FUN_004d54f0(0, 2, 2);
    FUN_004d54f0(0, 3, 0);
    FUN_004d54f0(0, 4, 4);
    FUN_004d54f0(0, 5, 2);
    FUN_004d54f0(0, 6, 0);
    FUN_004d54f0(1, 1, 1);
    FUN_004d54f0(1, 4, 1);
    FUN_004d54f0(2, 1, 1);
    FUN_004d54f0(2, 4, 1);
    if (!(flags & 0x80)) {
      FUN_004d54f0(1, 0xb, 1);
    }
  }
  if (uv != 0) {
    FUN_004d54f0(0, 0x18, 0);
    FUN_004d54f0(1, 0x18, 0);
  }
}
