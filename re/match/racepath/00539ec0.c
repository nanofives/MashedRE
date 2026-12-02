// FLAGS: /O2 /Ob1 /G5
/* RACE-TICK-SRC-00539EC0 0x00539ec0 (2033 B, body 0x00539ec0..0x0053a6b0). Hand source from the listing (Ghidra
   Mashed_pool10, read only) and the decomp. Replaces the raw g2s source re/match/rwl03/00539ec0.c, whose ref1 replay
   crashed 2 of 2 (verify/provinsitu_ref1_20261121/VERDICTS.tsv:29, read 0x35f6fc at body+0xc1): g2s split one frame
   array into separate locals in three places, so pointer walks read past them:
     - the world-sector stack: root at esp+0x1fc, 64 more slots to esp+0x2fc, stack pointer at esp+0x300
       (Ghidra local_108 / local_104[64] / local_4);
     - the collision-tree stack: 33 (ref, mask) pairs at esp+0xd8..0x1df, pointer at esp+0x1e0
       (Ghidra local_22c / local_228[65] / local_124);
     - the 6-float boxes (esp+0x10, esp+0x28) and the 0x28-byte record handed to the callback (esp+0x54..0x7b:
       normal, point, index, three vertex pointers; stored at 0x0053a5f3..0x0053a63c).
   Literals read from the anchored image through their globals (the DDK compiles 1.0 / 0.0 to fld1 / fldz): 1.0
   (0x005cc320), 0.57 (0x005e4578), 0.0 (0x005d757c). Plugin offset of the sector collision data: DAT_007dc5b4
   (0x0053a058). Float sums keep the listing's association: sphere-box distance (dx*dx + dy*dy) + dz*dz
   (0x0053a0a5..0x0053a124), squared normal length (nx*nx + ny*ny) + nz*nz (0x0053a542..0x0053a55c), plane distance
   (dx*nx + dy*ny) + dz*nz (0x0053a598..0x0053a5bc). */
/* ---- MATCH-S07 preamble (same text in every re/match/s07 source; not part of any function body) ----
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
typedef struct { float x, y, z; } V3_539ec0;
typedef struct { V3_539ec0 sup; V3_539ec0 inf; } BBox_539ec0;
/* param 2: centre + radius (radius at +0xc, 0x00539ed9) */
typedef struct { V3_539ec0 c; float r; } Sphere_539ec0;
/* world BSP node: type = byte offset of the split axis (0/4/8) or < 0 for a world sector (0x00539ff5); left +8,
   right +0xc, left value +0x10, right value +0x14 (0x00539ffc..0x0053a041) */
typedef struct { int type; float value; void *left; void *right; float leftValue; float rightValue; } Plane_539ec0;
/* world sector: triangles +4 (8 B each, 3 u16 vertex indices), vertices +8 (12 B each) (0x0053a146, 0x0053a149) */
typedef struct { unsigned short v[3]; unsigned short mat; } Tri_539ec0;
typedef struct { int type; Tri_539ec0 *tris; V3_539ec0 *verts; } Sector_539ec0;
/* collision-tree reference (8 B): byte 0 & 0xc = split axis of the node it opens (0x0053a307), byte 1 = triangle
   count or 0xff for a node (0x0053a2da), u16 2 = first triangle or node index (0x0053a2e9), float 4 = split value */
typedef struct { unsigned char type; unsigned char count; unsigned short index; float value; } Ref_539ec0;
/* collision-tree node (16 B, 0x0053a2fc): low reference +0, high reference +8 */
typedef struct { Ref_539ec0 lo; Ref_539ec0 hi; } Node_539ec0;
/* sector collision data (DAT_007dc5b4 plugin): box +4 (sup) / +0x10 (inf), count byte +0x1c, node count u16 +0x1e,
   nodes +0x20, triangle remap +0x24 (0x0053a073..0x0053a41b) */
typedef struct { int f00; BBox_539ec0 box; unsigned char ntri; unsigned char f1d; unsigned short nnode;
  Node_539ec0 *nodes; unsigned short *remap; } Coll_539ec0;
/* 0x28-byte record handed to the callback (esp+0x54) */
typedef struct { V3_539ec0 n; V3_539ec0 p; unsigned int index; V3_539ec0 *v0; V3_539ec0 *v1; V3_539ec0 *v2; } Hit_539ec0;
typedef struct { Ref_539ec0 *ref; unsigned int mask; } Ent_539ec0;
typedef int (*Cb_539ec0)(void *data, Sector_539ec0 *sector, Hit_539ec0 *hit, float dist, void *data2);
MGLOBAL(float, DAT_005cc320, 0x005cc320);
MGLOBAL(float, DAT_005e4578, 0x005e4578);
MGLOBAL(float, DAT_005d757c, 0x005d757c);
MGLOBAL(int, DAT_007dc5b4, 0x007dc5b4);
float10 FUN_004c3b90(float p0);
int FUN_00547450(Sphere_539ec0 *p0, V3_539ec0 *p1, V3_539ec0 *p2, V3_539ec0 *p3, Hit_539ec0 *p4, float *p5);
// MATCH: 0x00539ec0 FUN_00539ec0

void FUN_00539ec0(void *world, Sphere_539ec0 *sphere, void *data, Cb_539ec0 cb, void *data2)
{
  BBox_539ec0 box;
  BBox_539ec0 box2;
  BBox_539ec0 wbox;
  float recip;
  float k;
  float dx, dy, dz;
  float dist;
  float len2;
  float e2x, e2y;
  float inv;
  void *stack[65];
  void **sp;
  Plane_539ec0 *plane;
  Sector_539ec0 *sector;
  Coll_539ec0 *coll;
  Tri_539ec0 *tris;
  V3_539ec0 *verts;
  Hit_539ec0 hit;
  struct { Coll_539ec0 *coll; BBox_539ec0 outer; BBox_539ec0 inner; } bounds;
  Ref_539ec0 root;
  Ent_539ec0 stack2[33];
  Ent_539ec0 *sp2;
  Ref_539ec0 *ref;
  Node_539ec0 *node;
  Node_539ec0 *nodes;
  unsigned int axis;
  unsigned int mask;
  unsigned short i;
  int end;
  int count;
  unsigned int idx;
  V3_539ec0 *v0, *v1, *v2;

  recip = DAT_005cc320 / sphere->r;
  box.sup = sphere->c;
  box.inf = sphere->c;
  box2.sup = sphere->c;
  box2.inf = sphere->c;
  k = sphere->r * DAT_005e4578;
  box.inf.x = box.inf.x - sphere->r;
  box.inf.y = box.inf.y - sphere->r;
  box.inf.z = box.inf.z - sphere->r;
  box.sup.x = box.sup.x + sphere->r;
  box.sup.y = box.sup.y + sphere->r;
  box.sup.z = box.sup.z + sphere->r;
  box2.inf.x = box2.inf.x - k;
  box2.inf.y = box2.inf.y - k;
  box2.inf.z = box2.inf.z - k;
  box2.sup.x = box2.sup.x + k;
  box2.sup.y = box2.sup.y + k;
  box2.sup.z = box2.sup.z + k;
  wbox = box;
  stack[0] = *(void **)((char *)world + 0x1c);
  sp = &stack[1];
  do {
    sp--;
    plane = (Plane_539ec0 *)*sp;
    while (plane->type >= 0) {
      if (*(float *)((char *)&wbox.sup + plane->type) < plane->rightValue) {
        *sp = plane->left;
      } else {
        *sp = plane->right;
        if (*(float *)((char *)&wbox.inf + plane->type) <= plane->leftValue) {
          sp++;
          *sp = plane->left;
        }
      }
      plane = (Plane_539ec0 *)*sp;
    }
    sector = (Sector_539ec0 *)*sp;
    coll = *(Coll_539ec0 **)((char *)sector + DAT_007dc5b4);
    if (coll != 0) {
      if (coll->box.inf.x > sphere->c.x) {
        dx = coll->box.inf.x - sphere->c.x;
      } else if (coll->box.sup.x < sphere->c.x) {
        dx = sphere->c.x - coll->box.sup.x;
      } else {
        dx = DAT_005d757c;
      }
      if (coll->box.inf.y > sphere->c.y) {
        dy = coll->box.inf.y - sphere->c.y;
      } else if (coll->box.sup.y < sphere->c.y) {
        dy = sphere->c.y - coll->box.sup.y;
      } else {
        dy = DAT_005d757c;
      }
      if (coll->box.inf.z > sphere->c.z) {
        dz = coll->box.inf.z - sphere->c.z;
      } else if (coll->box.sup.z < sphere->c.z) {
        dz = sphere->c.z - coll->box.sup.z;
      } else {
        dz = DAT_005d757c;
      }
      if (dx * dx + dy * dy + dz * dz <= sphere->r * sphere->r) {
        tris = sector->tris;
        verts = sector->verts;
        sp2 = stack2;
        if (coll->box.inf.x <= box.sup.x && coll->box.inf.y <= box.sup.y && coll->box.inf.z <= box.sup.z &&
            coll->box.sup.x >= box.inf.x && coll->box.sup.y >= box.inf.y && coll->box.sup.z >= box.inf.z) {
          bounds.coll = coll;
          root.index = 0;
          root.count = 0xff;
          if (coll->nnode == 0) {
            root.count = coll->ntri;
          }
          bounds.outer = box;
          bounds.inner = box2;
          sp2->ref = &root;
          sp2->mask = (coll->box.inf.x < box2.inf.x ? 1 : 0) | (coll->box.inf.y < box2.inf.y ? 4 : 0) |
                      (coll->box.inf.z < box2.inf.z ? 0x10 : 0) | (coll->box.sup.x > box2.sup.x ? 2 : 0) |
                      (coll->box.sup.y > box2.sup.y ? 8 : 0) | (coll->box.sup.z > box2.sup.z ? 0x20 : 0);
          sp2++;
        }
        while (sp2 > stack2) {
          sp2--;
          ref = sp2->ref;
          for (;;) {
            if (ref->count != 0xff) {
              mask = sp2->mask;
              i = ref->index;
              count = ref->count;
              break;
            }
            nodes = bounds.coll->nodes;
            if (sp2->mask == 0) {
              /* whole subtree inside the inner box: its triangles are one index range */
              node = &nodes[ref->index];
              {
                Node_539ec0 *lo = node;
                Ref_539ec0 *hi = &node->hi;
                while (lo->lo.count == 0xff) {
                  lo = &nodes[lo->lo.index];
                }
                while (hi->count == 0xff) {
                  hi = &nodes[hi->index].hi;
                }
                mask = 0;
                i = lo->lo.index;
                count = (unsigned short)(hi->count + hi->index) - i;
              }
              break;
            }
            node = &nodes[ref->index];
            axis = node->lo.type & 0xc;
            if (*(float *)((char *)&bounds.outer.sup + axis) < node->hi.value) {
              sp2->ref = &node->lo;
            } else {
              sp2->ref = &node->hi;
              if (*(float *)((char *)&bounds.outer.inf + axis) <= node->lo.value) {
                sp2++;
                sp2->ref = &node->lo;
                sp2->mask = sp2[-1].mask;
                if (*(float *)((char *)&bounds.inner.sup + axis) >= node->lo.value) {
                  sp2->mask = sp2->mask & ~(2 << (axis >> 1));
                }
                if (*(float *)((char *)&bounds.inner.inf + axis) <= node->hi.value) {
                  sp2[-1].mask = sp2[-1].mask & ~(1 << (axis >> 1));
                }
              }
            }
            ref = sp2->ref;
          }
          end = (count & 0xffff) + i;
          if ((int)i < end) {
            do {
              idx = i;
              if (coll->remap != 0) {
                idx = coll->remap[idx];
              }
              v0 = &verts[tris[idx].v[0]];
              v1 = &verts[tris[idx].v[1]];
              v2 = &verts[tris[idx].v[2]];
              if (mask == 0) {
                float e1x = v1->x - v0->x;
                float e1y = v1->y - v0->y;
                float e1z = v1->z - v0->z;
                float e2z;
                e2x = v2->x - v0->x;
                e2y = v2->y - v0->y;
                e2z = v2->z - v0->z;
                hit.n.x = e2z * e1y - e2y * e1z;
                hit.n.y = e2x * e1z - e2z * e1x;
                hit.n.z = e2y * e1x - e2x * e1y;
                len2 = hit.n.x * hit.n.x + hit.n.y * hit.n.y + hit.n.z * hit.n.z;
                inv = (float)FUN_004c3b90(len2);
                hit.n.x = hit.n.x * inv;
                hit.n.y = hit.n.y * inv;
                hit.n.z = hit.n.z * inv;
                dist = (sphere->c.x - v0->x) * hit.n.x + (sphere->c.y - v0->y) * hit.n.y +
                       (sphere->c.z - v0->z) * hit.n.z;
              } else if (FUN_00547450(sphere, v0, v1, v2, &hit, &dist) == 0) {
                goto next;
              }
              dist = dist * recip;
              hit.p = *v0;
              hit.index = idx;
              hit.v0 = v0;
              hit.v1 = v1;
              hit.v2 = v2;
              if (cb(data, sector, &hit, dist, data2) == 0) {
                return;
              }
            next:
              i++;
            } while ((int)i < end);
          }
        }
      }
    }
  } while (sp > stack);
}
