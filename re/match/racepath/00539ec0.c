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
/* The frame (0x2f4 B at esp+0x10 after the four pushes, 0x00539ec0..0x00539ed8) is one struct with the listing's slot
   offsets: callers read slots of it as stale stack (0x004c4a50 copies esp+0xac of its own frame, never written there,
   into a matrix pad; on ref1 that word holds this frame's box), so the slots are placed as the original places them. */
typedef struct {
  BBox_539ec0 box;          /* esp+0x10 */
  BBox_539ec0 box2;         /* esp+0x28 */
  float dist;               /* esp+0x40 */
  Coll_539ec0 *coll;        /* esp+0x44 */
  unsigned int i;           /* esp+0x48 (u16 index in a dword slot, 0x0053a402 / 0x0053a661) */
  Tri_539ec0 *tris;         /* esp+0x4c */
  unsigned int mask;        /* esp+0x50 */
  Hit_539ec0 hit;           /* esp+0x54 */
  float recip;              /* esp+0x7c */
  V3_539ec0 *verts;         /* esp+0x80 */
  int end;                  /* esp+0x84 */
  Sector_539ec0 *sector;    /* esp+0x88 */
  float len2;               /* esp+0x8c */
  float e2x;                /* esp+0x90 */
  float e2y;                /* esp+0x94 */
  int f98;                  /* esp+0x98 (no access in the listing) */
  Coll_539ec0 *bcoll;       /* esp+0x9c */
  BBox_539ec0 outer;        /* esp+0xa0 */
  BBox_539ec0 inner;        /* esp+0xb8 */
  Ref_539ec0 root;          /* esp+0xd0 */
  Ent_539ec0 stack2[33];    /* esp+0xd8 */
  Ent_539ec0 *sp2;          /* esp+0x1e0 */
  BBox_539ec0 wbox;         /* esp+0x1e4 */
  void *stack[65];          /* esp+0x1fc */
  void **sp;                /* esp+0x300 */
} Frame_539ec0;
// MATCH: 0x00539ec0 FUN_00539ec0

void FUN_00539ec0(void *world, Sphere_539ec0 *sphere, void *data, Cb_539ec0 cb, void *data2)
{
  Frame_539ec0 f;
  Coll_539ec0 *coll;
  float k;
  float dx, dy, dz;
  float inv;
  Plane_539ec0 *plane;
  Ref_539ec0 *ref;
  Node_539ec0 *node;
  Node_539ec0 *nodes;
  unsigned int axis;
  int count;
  unsigned int idx;
  V3_539ec0 *v0, *v1, *v2;

  f.recip = DAT_005cc320 / sphere->r;
  f.box.sup = sphere->c;
  f.box.inf = sphere->c;
  f.box2.sup = sphere->c;
  f.box2.inf = sphere->c;
  k = sphere->r * DAT_005e4578;
  f.box.inf.x = f.box.inf.x - sphere->r;
  f.box.inf.y = f.box.inf.y - sphere->r;
  f.box.inf.z = f.box.inf.z - sphere->r;
  f.box.sup.x = f.box.sup.x + sphere->r;
  f.box.sup.y = f.box.sup.y + sphere->r;
  f.box.sup.z = f.box.sup.z + sphere->r;
  f.box2.inf.x = f.box2.inf.x - k;
  f.box2.inf.y = f.box2.inf.y - k;
  f.box2.inf.z = f.box2.inf.z - k;
  f.box2.sup.x = f.box2.sup.x + k;
  f.box2.sup.y = f.box2.sup.y + k;
  f.box2.sup.z = f.box2.sup.z + k;
  f.wbox = f.box;
  f.stack[0] = *(void **)((char *)world + 0x1c);
  f.sp = &f.stack[1];
  do {
    f.sp--;
    plane = (Plane_539ec0 *)*f.sp;
    while (plane->type >= 0) {
      if (*(float *)((char *)&f.wbox.sup + plane->type) < plane->rightValue) {
        *f.sp = plane->left;
      } else {
        *f.sp = plane->right;
        if (*(float *)((char *)&f.wbox.inf + plane->type) <= plane->leftValue) {
          f.sp++;
          *f.sp = plane->left;
        }
      }
      plane = (Plane_539ec0 *)*f.sp;
    }
    f.sector = (Sector_539ec0 *)*f.sp;
    coll = *(Coll_539ec0 **)((char *)f.sector + DAT_007dc5b4);
    f.coll = coll;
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
        f.tris = f.sector->tris;
        f.verts = f.sector->verts;
        f.sp2 = f.stack2;
        if (coll->box.inf.x <= f.box.sup.x && coll->box.inf.y <= f.box.sup.y && coll->box.inf.z <= f.box.sup.z &&
            coll->box.sup.x >= f.box.inf.x && coll->box.sup.y >= f.box.inf.y && coll->box.sup.z >= f.box.inf.z) {
          f.bcoll = coll;
          f.root.index = 0;
          f.root.count = 0xff;
          if (coll->nnode == 0) {
            f.root.count = coll->ntri;
          }
          f.outer = f.box;
          f.inner = f.box2;
          f.sp2->ref = &f.root;
          f.sp2->mask = (coll->box.inf.x < f.box2.inf.x ? 1 : 0) | (coll->box.inf.y < f.box2.inf.y ? 4 : 0) |
                        (coll->box.inf.z < f.box2.inf.z ? 0x10 : 0) | (coll->box.sup.x > f.box2.sup.x ? 2 : 0) |
                        (coll->box.sup.y > f.box2.sup.y ? 8 : 0) | (coll->box.sup.z > f.box2.sup.z ? 0x20 : 0);
          f.sp2++;
        }
        while (f.sp2 > f.stack2) {
          f.sp2--;
          ref = f.sp2->ref;
          for (;;) {
            if (ref->count != 0xff) {
              f.mask = f.sp2->mask;
              f.i = ref->index;
              count = ref->count;
              break;
            }
            nodes = f.bcoll->nodes;
            if (f.sp2->mask == 0) {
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
                f.mask = 0;
                f.i = lo->lo.index;
                count = (unsigned short)(hi->count + hi->index) - f.i;
              }
              break;
            }
            node = &nodes[ref->index];
            axis = node->lo.type & 0xc;
            if (*(float *)((char *)&f.outer.sup + axis) < node->hi.value) {
              f.sp2->ref = &node->lo;
            } else {
              f.sp2->ref = &node->hi;
              if (*(float *)((char *)&f.outer.inf + axis) <= node->lo.value) {
                f.sp2++;
                f.sp2->ref = &node->lo;
                f.sp2->mask = f.sp2[-1].mask;
                if (*(float *)((char *)&f.inner.sup + axis) >= node->lo.value) {
                  f.sp2->mask = f.sp2->mask & ~(2 << (axis >> 1));
                }
                if (*(float *)((char *)&f.inner.inf + axis) <= node->hi.value) {
                  f.sp2[-1].mask = f.sp2[-1].mask & ~(1 << (axis >> 1));
                }
              }
            }
            ref = f.sp2->ref;
          }
          f.end = (count & 0xffff) + (f.i & 0xffff);
          if ((int)(f.i & 0xffff) < f.end) {
            do {
              idx = f.i & 0xffff;
              if (f.coll->remap != 0) {
                idx = f.coll->remap[idx];
              }
              v0 = &f.verts[f.tris[idx].v[0]];
              v1 = &f.verts[f.tris[idx].v[1]];
              v2 = &f.verts[f.tris[idx].v[2]];
              if (f.mask == 0) {
                float e1x = v1->x - v0->x;
                float e1y = v1->y - v0->y;
                float e1z = v1->z - v0->z;
                float e2z;
                f.e2x = v2->x - v0->x;
                f.e2y = v2->y - v0->y;
                e2z = v2->z - v0->z;
                f.hit.n.x = e2z * e1y - f.e2y * e1z;
                f.hit.n.y = f.e2x * e1z - e2z * e1x;
                f.hit.n.z = f.e2y * e1x - f.e2x * e1y;
                f.len2 = f.hit.n.x * f.hit.n.x + f.hit.n.y * f.hit.n.y + f.hit.n.z * f.hit.n.z;
                inv = (float)FUN_004c3b90(f.len2);
                f.hit.n.x = f.hit.n.x * inv;
                f.hit.n.y = f.hit.n.y * inv;
                f.hit.n.z = f.hit.n.z * inv;
                f.dist = (sphere->c.x - v0->x) * f.hit.n.x + (sphere->c.y - v0->y) * f.hit.n.y +
                         (sphere->c.z - v0->z) * f.hit.n.z;
              } else if (FUN_00547450(sphere, v0, v1, v2, &f.hit, &f.dist) == 0) {
                goto next;
              }
              f.dist = f.dist * f.recip;
              f.hit.p = *v0;
              f.hit.index = idx;
              f.hit.v0 = v0;
              f.hit.v1 = v1;
              f.hit.v2 = v2;
              if (cb(data, f.sector, &f.hit, f.dist, data2) == 0) {
                return;
              }
            next:
              f.i++;
            } while ((int)(f.i & 0xffff) < f.end);
          }
        }
      }
    }
  } while (f.sp > f.stack);
}
