// FLAGS: /O2 /Ob1 /G5
/* RACE-TICK-SRC-00538D60 (run 61, 2026-12-02): hand source from the listing 0x00538d60..0x005398f0
   (verify/u9755_20261018/disasm_538d60.txt), replacing the raw g2s output of MATCH-RWL03 / RWC-MATCH run 40 /
   MATCH-RWC-NEAR-B (12.8%). Two defects of the g2s body, both read from the listing:
   (1) frame layout: the walk stacks are contiguous 12-byte records in the frame (outer: initial record at
       esp+0x298 = {*(param_1+0x1c), 0, 1.0f} (0x00538f90..0x00538fa2), 64 more up to esp+0x5a4; inner: initial
       record at esp+0xd8 = {&ref at esp+0xd0, rec.tmin, rec.tmax} (0x005392ca..0x005392e5), 32 more up to esp+0x264),
       and the callback's third argument is the 0x28-byte record at esp+0x58 (normal at +0, copy of vertex 0 at +0xc,
       triangle index at +0x18 (0x00539795), vertex pointers at +0x1c/+0x20/+0x24 (0x0053979d..0x005397a5)). The g2s
       body declared each piece as its own local, which no compiler has to place contiguously.
   (2) association of the three-term float sums: the listing computes (Q*B + P*A) + R*C (0x005395f0..0x00539604),
       (T*Q + S*P) + U*R (0x00539660..0x00539678), (Y*dy + X*dx) + Z*dz (0x005396ea..0x0053970d),
       (Y*E + X*D) + Z*F (0x00539737..0x00539751) and (n1*n1 + n0*n0) + n2*n2 (0x0053981f..0x00539839); the g2s body
       printed other trees.
   Literals (anchored image): 0x005d757c 0.0, 0x005cc320 1.0, 0x005ce54c 1e-6, 0x005e4574 1e-8, 0x005cea1c -1e-5. */
/* MATCH-RWL03 0x00538d60: raw g2s.py output (re/tools/match/g2s.py on decomp_pc.py --port --callees), body
   unchanged; globals moved to MGLOBAL. Score: see verify/matchrwl03_20261108/results.tsv. */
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
MGLOBAL(float, DAT_005d757c, 0x005d757c);
MGLOBAL(float, _DAT_005cc320, 0x005cc320);
MGLOBAL(float, _DAT_005ce54c, 0x005ce54c);
MGLOBAL(int, DAT_007dc5b4, 0x007dc5b4);
MGLOBAL(float, _DAT_005e4574, 0x005e4574);
MGLOBAL(float, _DAT_005cea1c, 0x005cea1c);
float10 FUN_004c3b90(float p0);

/* esp+0x268: start (+0), end - start (+0xc), 1/(end - start) or 0 (+0x18), max(|start|,|end|) * 1e-6 (+0x24).
   Indexed by the byte offset an outer node's first dword or an inner node's first byte (& 0xc) holds. */
typedef struct { float start[3]; float delta[3]; float inv[3]; float ext[3]; float pad[4]; } Ray538d60;
typedef struct { int *node; float tmin; float tmax; } ORec538d60;
typedef struct { uchar *ref; float tmin; float tmax; } IRec538d60;
typedef struct { float n[3]; float p[3]; uint idx; float *v0; float *v1; float *v2; } Tri538d60;
typedef int (__cdecl *TriCb538d60)(float *line, int sector, Tri538d60 *tri, float t, undefined4 data);

#define RAYF538(r, part, off) (*(float *)((char *)(r).part + (off)))

// MATCH: 0x00538d60 FUN_00538d60
void FUN_00538d60(int param_1, float *param_2, TriCb538d60 param_3, undefined4 param_4)
{
  Tri538d60 tri;
  Ray538d60 iray;
  uchar ref0[4];
  IRec538d60 istk[32];
  Ray538d60 ray;
  ORec538d60 ostk[64];
  ORec538d60 *rec;
  IRec538d60 *irec;
  int *node;
  uchar *ref;
  uchar *tn;
  int axis;
  int sector;
  int coll;
  int tris;
  int verts;
  uint k;
  uint idx;
  int end;
  ushort *tv;
  float *v0;
  float *v1;
  float *v2;
  float d, s, e, a0, a1, lo, hi, f;
  float mx, my, mz;
  float A, B, C, D, E, F, P, Q, R, S, T, U, X, Y, Z;
  float det, klo, khi, u, v, w, len;
  float10 r;

  ray.delta[0] = param_2[3] - param_2[0];
  ray.start[0] = param_2[0];
  ray.delta[1] = param_2[4] - param_2[1];
  ray.start[1] = param_2[1];
  ray.delta[2] = param_2[5] - param_2[2];
  ray.start[2] = param_2[2];
  if (ray.delta[0] != DAT_005d757c) ray.inv[0] = _DAT_005cc320 / ray.delta[0]; else ray.inv[0] = 0.0f;
  if (ray.delta[1] != DAT_005d757c) ray.inv[1] = _DAT_005cc320 / ray.delta[1]; else ray.inv[1] = 0.0f;
  if (ray.delta[2] != DAT_005d757c) ray.inv[2] = _DAT_005cc320 / ray.delta[2]; else ray.inv[2] = 0.0f;
  /* 0x00538e51..0x00538f6b: per axis the component of start or end with the larger magnitude (start on a tie),
     made positive */
  a0 = param_2[0]; if (a0 < DAT_005d757c) a0 = -a0;
  a1 = param_2[3]; if (a1 < DAT_005d757c) a1 = -a1;
  if (a0 < a1) mx = param_2[3]; else mx = param_2[0];
  if (mx < DAT_005d757c) mx = -mx;
  a0 = param_2[1]; if (a0 < DAT_005d757c) a0 = -a0;
  a1 = param_2[4]; if (a1 < DAT_005d757c) a1 = -a1;
  if (a0 < a1) my = param_2[4]; else my = param_2[1];
  if (my < DAT_005d757c) my = -my;
  a0 = param_2[2]; if (a0 < DAT_005d757c) a0 = -a0;
  a1 = param_2[5]; if (a1 < DAT_005d757c) a1 = -a1;
  if (a0 < a1) mz = param_2[5]; else mz = param_2[2];
  if (mz < DAT_005d757c) mz = -mz;
  ray.ext[0] = mx * _DAT_005ce54c;
  ray.ext[1] = my * _DAT_005ce54c;
  ray.ext[2] = mz * _DAT_005ce54c;
  ostk[0].node = *(int **)(param_1 + 0x1c);
  ostk[0].tmin = 0.0f;
  ostk[0].tmax = 1.0f;
  rec = &ostk[1];
  do {
    rec = rec - 1;
    node = rec->node;
    /* 0x00538fd4: a node whose first dword is negative is a leaf (world sector) */
    while (*node >= 0) {
      axis = *node;
      d = RAYF538(ray, delta, axis);
      s = RAYF538(ray, start, axis);
      e = RAYF538(ray, ext, axis);
      a1 = d * rec->tmax + s;
      a0 = d * rec->tmin + s;
      lo = *(float *)&node[5] - e;
      hi = *(float *)&node[4] + e;
      if (d > DAT_005d757c) {
        if (lo > a1) {
          rec->node = (int *)node[2];
        }
        else if (hi < a0) {
          rec->node = (int *)node[3];
        }
        else {
          f = RAYF538(ray, inv, axis);
          rec[1].node = (int *)node[2];
          rec[1].tmin = rec->tmin;
          rec[1].tmax = rec->tmax;
          if (hi < a1) rec[1].tmax = (hi - a1) * f + rec[1].tmax;
          rec->node = (int *)node[3];
          if (lo > a0) rec->tmin = (lo - a0) * f + rec->tmin;
          rec = rec + 1;
        }
      }
      else {
        if (hi < a1) {
          rec->node = (int *)node[3];
        }
        else if (lo > a0) {
          rec->node = (int *)node[2];
        }
        else {
          f = RAYF538(ray, inv, axis);
          rec[1].node = (int *)node[3];
          rec[1].tmin = rec->tmin;
          rec[1].tmax = rec->tmax;
          if (lo > a1) rec[1].tmax = (lo - a1) * f + rec[1].tmax;
          rec->node = (int *)node[2];
          if (hi < a0) rec->tmin = (hi - a0) * f + rec->tmin;
          rec = rec + 1;
        }
      }
      node = rec->node;
    }
    sector = (int)rec->node;
    coll = *(int *)(sector + DAT_007dc5b4);
    if (coll != 0) {
      tris = *(int *)(sector + 4);
      verts = *(int *)(sector + 8);
      *(ushort *)(ref0 + 2) = 0;
      ref0[1] = 0xff;
      if (*(short *)(coll + 0x1e) == 0) {
        ref0[1] = *(uchar *)(coll + 0x1c);
      }
      iray = ray;
      istk[0].ref = ref0;
      istk[0].tmin = rec->tmin;
      istk[0].tmax = rec->tmax;
      irec = &istk[1];
      do {
        irec = irec - 1;
        ref = irec->ref;
        /* 0x005392f9: a reference whose second byte is 0xff names an inner node (16 bytes: two references) */
        while (ref[1] == 0xff) {
          tn = (uchar *)((uint)*(ushort *)(ref + 2) * 0x10 + *(int *)(coll + 0x20));
          axis = *tn & 0xc;
          d = RAYF538(iray, delta, axis);
          s = RAYF538(iray, start, axis);
          e = RAYF538(iray, ext, axis);
          a1 = d * irec->tmax + s;
          a0 = d * irec->tmin + s;
          lo = *(float *)(tn + 0xc) - e;
          hi = *(float *)(tn + 4) + e;
          if (d > DAT_005d757c) {
            if (lo > a1) {
              irec->ref = tn;
            }
            else if (hi < a0) {
              irec->ref = tn + 8;
            }
            else {
              f = RAYF538(iray, inv, axis);
              irec[1].ref = tn;
              irec[1].tmin = irec->tmin;
              irec[1].tmax = irec->tmax;
              if (hi < a1) irec[1].tmax = (hi - a1) * f + irec[1].tmax;
              irec->ref = tn + 8;
              if (lo > a0) irec->tmin = (lo - a0) * f + irec->tmin;
              irec = irec + 1;
            }
          }
          else {
            if (hi < a1) {
              irec->ref = tn + 8;
            }
            else if (lo > a0) {
              irec->ref = tn;
            }
            else {
              f = RAYF538(iray, inv, axis);
              irec[1].ref = tn + 8;
              irec[1].tmin = irec->tmin;
              irec[1].tmax = irec->tmax;
              if (lo > a1) irec[1].tmax = (lo - a1) * f + irec[1].tmax;
              irec->ref = tn;
              if (hi < a0) irec->tmin = (hi - a0) * f + irec->tmin;
              irec = irec + 1;
            }
          }
          ref = irec->ref;
        }
        /* leaf reference: triangles [start, start + count) through the optional remap at coll+0x24 */
        k = *(ushort *)(ref + 2);
        end = (int)ref[1] + (int)k;
        if ((int)k < end) {
          do {
            idx = k;
            if (*(int *)(coll + 0x24) != 0) {
              idx = *(ushort *)(*(int *)(coll + 0x24) + k * 2);
            }
            tv = (ushort *)(tris + idx * 8);
            v0 = (float *)(verts + (uint)tv[0] * 0xc);
            v1 = (float *)(verts + (uint)tv[1] * 0xc);
            v2 = (float *)(verts + (uint)tv[2] * 0xc);
            A = v1[0] - v0[0];
            B = v1[1] - v0[1];
            C = v1[2] - v0[2];
            D = v2[0] - v0[0];
            E = v2[1] - v0[1];
            F = v2[2] - v0[2];
            P = F * ray.delta[1] - E * ray.delta[2];
            Q = D * ray.delta[2] - F * ray.delta[0];
            R = E * ray.delta[0] - D * ray.delta[1];
            det = (Q * B + P * A) + R * C;
            if (det > _DAT_005e4574) {
              klo = det * _DAT_005cea1c;
              khi = det - klo;
              S = ray.start[0] - v0[0];
              T = ray.start[1] - v0[1];
              U = ray.start[2] - v0[2];
              u = (T * Q + S * P) + U * R;
              if (u >= klo && u <= khi) {
                X = T * C - U * B;
                Y = U * A - S * C;
                Z = S * B - T * A;
                v = (Y * ray.delta[1] + X * ray.delta[0]) + Z * ray.delta[2];
                if (v >= klo && u + v <= khi) {
                  w = (Y * E + X * D) + Z * F;
                  if (w >= klo && w <= khi) {
                    w = w / det;
                    tri.p[0] = v0[0];
                    tri.p[1] = v0[1];
                    tri.p[2] = v0[2];
                    tri.idx = idx;
                    tri.v0 = v0;
                    tri.v1 = v1;
                    tri.v2 = v2;
                    tri.n[0] = F * B - E * C;
                    tri.n[1] = D * C - F * A;
                    tri.n[2] = E * A - D * B;
                    len = (tri.n[1] * tri.n[1] + tri.n[0] * tri.n[0]) + tri.n[2] * tri.n[2];
                    r = FUN_004c3b90(len);
                    tri.n[0] = (float)(tri.n[0] * r);
                    tri.n[1] = (float)(tri.n[1] * r);
                    tri.n[2] = (float)(r * tri.n[2]);
                    if ((*param_3)(param_2, sector, &tri, w, param_4) == 0) {
                      return;
                    }
                  }
                }
              }
            }
            k = (k + 1) & 0xffff;
          } while ((int)k < end);
        }
      } while (irec > istk);
    }
  } while (rec > ostk);
}
