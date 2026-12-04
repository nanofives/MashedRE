// FLAGS: /O2 /Ob1 /G5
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
typedef struct V3_538 { float x, y, z; } V3_538;
/* the line: start, end - start, 1/(end - start) or 0, max(|start|,|end|) * 1e-6 */
typedef struct Ray538 { V3_538 start; V3_538 delta; V3_538 inv; V3_538 ext; } Ray538;
typedef struct ORec538 { int *node; float tmin; float tmax; } ORec538;
typedef struct IRec538 { uchar *ref; float tmin; float tmax; } IRec538;
/* outer (world BSP) walk state, frame +0x258..+0x598 */
typedef struct OIt538 { Ray538 ray; ORec538 stk[65]; ORec538 *top; } OIt538;
/* inner (collision tree) walk state, frame +0x8c..+0x258 */
typedef struct IIt538 { int coll; Ray538 ray; uchar root[8]; IRec538 stk[33]; IRec538 *top; } IIt538;
typedef struct Tri538 { V3_538 n; V3_538 p; uint idx; V3_538 *v0; V3_538 *v1; V3_538 *v2; } Tri538;
typedef int (__cdecl *TriCb538)(V3_538 *line, int sector, Tri538 *tri, float t, undefined4 data);
MGLOBAL(int, DAT_007dc5b4, 0x007dc5b4);
float10 FUN_004c3b90(float p0);

#define RABS538(a) (((a) >= 0.0f) ? (a) : -(a))
#define RMAX538(a, b) (((a) >= (b)) ? (a) : (b))
#define RAYF538(r, part, off) (*(float *)((char *)&(r).part + (off)))

// MATCH: 0x00538d60 FUN_00538d60
void FUN_00538d60(int param_1, V3_538 *param_2, TriCb538 param_3, undefined4 param_4)
{
  OIt538 it;
  IIt538 jt;
  Tri538 tri;
  V3_538 *line;
  int *node;
  uchar *ref;
  uchar *tn;
  int axis;
  int sector;
  int coll;
  int tris;
  int verts;
  ushort k;
  ushort st0, cnt;
  int end;
  uint idx;
  ushort *tv;
  V3_538 *v0;
  V3_538 *v1;
  V3_538 *v2;
  float d, s, a0, a1, lo, hi, f;
  double e;
  float bd, bs, b0, b1, blo, bhi, bf;
  double be;
  float A, B, C, D, E, F, P, Q, R, S, T, U, X, Y, Z;
  float det, klo, khi, u, v, w, len;
  int res;
  float rf;
  V3_538 e1, e2, tv3, qv, n1, n2;
  float10 r;
  float mx, my, mz;

  it.ray.start = *param_2;
  it.ray.delta.x = param_2[1].x - param_2[0].x;
  it.ray.delta.y = param_2[1].y - param_2[0].y;
  it.ray.delta.z = param_2[1].z - param_2[0].z;
  if (it.ray.delta.x != 0.0f) it.ray.inv.x = 1.0f / it.ray.delta.x; else it.ray.inv.x = 0.0f;
  if (it.ray.delta.y != 0.0f) it.ray.inv.y = 1.0f / it.ray.delta.y; else it.ray.inv.y = 0.0f;
  if (it.ray.delta.z != 0.0f) it.ray.inv.z = 1.0f / it.ray.delta.z; else it.ray.inv.z = 0.0f;
  mx = RMAX538(RABS538(param_2[0].x), RABS538(param_2[1].x));
  my = RMAX538(RABS538(param_2[0].y), RABS538(param_2[1].y));
  mz = RMAX538(RABS538(param_2[0].z), RABS538(param_2[1].z));
  it.ray.ext.x = mx * 1e-6f;
  it.ray.ext.y = my * 1e-6f;
  it.ray.ext.z = mz * 1e-6f;
  it.stk[0].node = *(int **)(param_1 + 0x1c);
  it.stk[0].tmin = 0.0f;
  it.stk[0].tmax = 1.0f;
  it.top = &it.stk[1];
  do {
    it.top--;
    while (*it.top->node >= 0) {
      node = it.top->node;
      axis = *node;
      d = RAYF538(it.ray, delta, axis);
      s = RAYF538(it.ray, start, axis);
      e = RAYF538(it.ray, ext, axis);
      a1 = d * it.top->tmax + s;
      a0 = d * it.top->tmin + s;
      lo = *(float *)&node[5] - e;
      hi = *(float *)&node[4] + e;
      if (d > 0.0f) {
        if (lo > a1) {
          it.top->node = (int *)node[2];
        }
        else if (hi < a0) {
          it.top->node = (int *)node[3];
        }
        else {
          it.top++;
          f = RAYF538(it.ray, inv, *node);
          it.top->node = (int *)node[2];
          it.top->tmin = it.top[-1].tmin;
          it.top->tmax = it.top[-1].tmax;
          if (hi < a1) it.top->tmax = (hi - a1) * f + it.top->tmax;
          it.top[-1].node = (int *)node[3];
          if (lo > a0) it.top[-1].tmin = (lo - a0) * f + it.top[-1].tmin;
        }
      }
      else {
        if (hi < a1) {
          it.top->node = (int *)node[3];
        }
        else if (lo > a0) {
          it.top->node = (int *)node[2];
        }
        else {
          it.top++;
          f = RAYF538(it.ray, inv, *node);
          it.top->node = (int *)node[3];
          it.top->tmin = it.top[-1].tmin;
          it.top->tmax = it.top[-1].tmax;
          if (lo > a1) it.top->tmax = (lo - a1) * f + it.top->tmax;
          it.top[-1].node = (int *)node[2];
          if (hi < a0) it.top[-1].tmin = (hi - a0) * f + it.top[-1].tmin;
        }
      }
    }
    sector = (int)it.top->node;
    coll = *(int *)(sector + DAT_007dc5b4);
    if (coll != 0) {
      tris = *(int *)(sector + 4);
      verts = *(int *)(sector + 8);
      jt.coll = coll;
      *(ushort *)(jt.root + 2) = 0;
      jt.root[1] = 0xff;
      if (*(short *)(coll + 0x1e) == 0) {
        jt.root[1] = *(uchar *)(coll + 0x1c);
      }
      jt.ray.start = it.ray.start;
      jt.ray.delta = it.ray.delta;
      jt.ray.inv = it.ray.inv;
      jt.ray.ext = it.ray.ext;
      jt.stk[0].ref = jt.root;
      jt.stk[0].tmin = it.top->tmin;
      jt.stk[0].tmax = it.top->tmax;
      jt.top = &jt.stk[1];
      do {
        jt.top--;
        while (jt.top->ref[1] == 0xff) {
          tn = (uchar *)((uint)*(ushort *)(jt.top->ref + 2) * 0x10 + *(int *)(jt.coll + 0x20));
          axis = *tn & 0xc;
          bd = RAYF538(jt.ray, delta, axis);
          bs = RAYF538(jt.ray, start, axis);
          be = RAYF538(jt.ray, ext, axis);
          b1 = bd * jt.top->tmax + bs;
          b0 = bd * jt.top->tmin + bs;
          blo = *(float *)(tn + 0xc) - be;
          bhi = *(float *)(tn + 4) + be;
          if (bd > 0.0f) {
            if (blo > b1) {
              jt.top->ref = tn;
            }
            else if (bhi < b0) {
              jt.top->ref = tn + 8;
            }
            else {
              jt.top++;
              bf = RAYF538(jt.ray, inv, axis);
              jt.top->ref = tn;
              jt.top->tmin = jt.top[-1].tmin;
              jt.top->tmax = jt.top[-1].tmax;
              if (bhi < b1) jt.top->tmax = (bhi - b1) * bf + jt.top->tmax;
              jt.top[-1].ref = tn + 8;
              if (blo > b0) jt.top[-1].tmin = (blo - b0) * bf + jt.top[-1].tmin;
            }
          }
          else {
            if (bhi < b1) {
              jt.top->ref = tn + 8;
            }
            else if (blo > b0) {
              jt.top->ref = tn;
            }
            else {
              jt.top++;
              bf = RAYF538(jt.ray, inv, axis);
              jt.top->ref = tn + 8;
              jt.top->tmin = jt.top[-1].tmin;
              jt.top->tmax = jt.top[-1].tmax;
              if (blo > b1) jt.top->tmax = (blo - b1) * bf + jt.top->tmax;
              jt.top[-1].ref = tn;
              if (bhi < b0) jt.top[-1].tmin = (bhi - b0) * bf + jt.top[-1].tmin;
            }
          }
        }
        ref = jt.top->ref;
        st0 = *(ushort *)(ref + 2);
        cnt = ref[1];
        for (k = st0; k < st0 + cnt; k++) {
          if (*(ushort **)(coll + 0x24) != 0) idx = (*(ushort **)(coll + 0x24))[k]; else idx = k;
          tv = (ushort *)(tris + idx * 8);
          v0 = (V3_538 *)(verts + (uint)tv[0] * 0xc);
          v1 = (V3_538 *)(verts + (uint)tv[1] * 0xc);
          v2 = (V3_538 *)(verts + (uint)tv[2] * 0xc);
          e1.x = v1->x - v0->x;
          e1.y = v1->y - v0->y;
          e1.z = v1->z - v0->z;
          e2.x = v2->x - v0->x;
          e2.y = v2->y - v0->y;
          e2.z = v2->z - v0->z;
          P = e2.z * it.ray.delta.y - e2.y * it.ray.delta.z;
          Q = e2.x * it.ray.delta.z - e2.z * it.ray.delta.x;
          R = e2.y * it.ray.delta.x - e2.x * it.ray.delta.y;
          det = (Q * e1.y + P * e1.x) + R * e1.z;
          res = det > 1e-8f;
          if (res) {
            klo = det * -1e-5f;
            khi = det - klo;
            tv3.x = it.ray.start.x - v0->x;
            tv3.y = it.ray.start.y - v0->y;
            tv3.z = it.ray.start.z - v0->z;
            u = (tv3.y * Q + tv3.x * P) + tv3.z * R;
            res = (u >= klo && u <= khi);
            if (res) {
              qv.x = tv3.y * e1.z - tv3.z * e1.y;
              qv.y = tv3.z * e1.x - tv3.x * e1.z;
              qv.z = tv3.x * e1.y - tv3.y * e1.x;
              v = (qv.y * it.ray.delta.y + qv.x * it.ray.delta.x) + qv.z * it.ray.delta.z;
              res = (v >= klo && u + v <= khi);
              if (res) {
                (*(&w)) = (qv.y * e2.y + qv.x * e2.x) + qv.z * e2.z;
                res = ((*(&w)) >= klo && (*(&w)) <= khi);
                if (res) {
                  (*(&w)) /= det;
                }
              }
            }
          }
          if (res) {
            {
              {
                {
                  tri.p = *v0;
                  tri.idx = idx;
                  tri.v0 = v0;
                  tri.v1 = v1;
                  tri.v2 = v2;
                  n1.x = v1->x - v0->x;
                  n1.y = v1->y - v0->y;
                  n1.z = v1->z - v0->z;
                  n2.x = v2->x - v0->x;
                  n2.y = v2->y - v0->y;
                  n2.z = v2->z - v0->z;
                  tri.n.x = n1.y * n2.z - n1.z * n2.y;
                  tri.n.y = n1.z * n2.x - n1.x * n2.z;
                  tri.n.z = n1.x * n2.y - n1.y * n2.x;
                  len = (tri.n.y * tri.n.y + tri.n.x * tri.n.x) + tri.n.z * tri.n.z;
                  rf = (float)FUN_004c3b90(len);
                  tri.n.x = tri.n.x * rf;
                  tri.n.y = tri.n.y * rf;
                  tri.n.z = rf * tri.n.z;
                  if ((*param_3)(param_2, sector, &tri, w, param_4) == 0) {
                    return;
                  }
                }
              }
            }
          }
        }
      } while (jt.top > jt.stk);
    }
  } while (it.top > it.stk);
}
