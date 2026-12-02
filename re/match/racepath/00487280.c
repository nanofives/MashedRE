// FLAGS: /O2 /GS /Ob1
/* RACE-TICK-SRC-00487280 0x00487280 (2679 B; raw g2s did not compile). Hand source from the decomp and the listing
   0x00487280..0x00487cf6 (re/tools/match/odis.py). Literals read from the anchored image: 2.0 (0x005cf47c), 0.02
   (0x005ce18c), 0.01 (0x005cc328), 0.0 (0x005d757c), -1000.0 (0x005cda84), 1000.0 (0x005cc9fc), 1.4 (0x005cc9ac),
   0.1 (0x005cc56c). Struct layouts from the frame offsets of the listing: the 0x1c-byte line record whose dword at
   +0x18 is set to 1 (0x00487373) is handed to 0x00538c80 with the callback 0x00487180 and a 0x50-byte record
   (frame -0xa8); the 0x28-byte record at param 5 is copied into that record at +0x24 (rep movsd ecx=0xa). */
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
typedef struct { float x, y, z; } RwV3d;
typedef struct { RwV3d right; unsigned int flags; RwV3d up; unsigned int pad1; RwV3d at; unsigned int pad2;
  RwV3d pos; unsigned int pad3; } RwMatrix;
typedef struct { RwV3d sup; RwV3d inf; } RwBBox;
/* 0x28 B: param 5 of 0x00487280 and the record the callback 0x00487180 copies (rep movsd, 10 dwords) */
typedef struct { RwV3d a; RwV3d b; int f18; RwV3d *v[3]; } Rec28;
/* 0x1c B: two RwV3d and a dword (set to 1 at 0x00487373) */
typedef struct { RwV3d start; RwV3d end; int type; } Line1c;
/* 0x50 B: the record handed to 0x00538c80 (frame -0xa8) */
typedef struct { int f00; int f04; RwV3d a; RwV3d b; int found; Rec28 rec; float f4c; } Hit50;
MGLOBAL(RwV3d, DAT_0070305c, 0x0070305c);
MGLOBAL(float, DAT_005cf47c, 0x005cf47c);
int   FUN_004260b0(void);
RwMatrix *FUN_004c0ed0(int frame);
RwMatrix *FUN_004c4dc0(RwMatrix *out, RwMatrix *in);
int   FUN_00547230(RwV3d *p0, RwV3d *p1, RwV3d *v0, RwV3d *v1, RwV3d *v2, float *t);
int   FUN_00538c80(int world, Line1c *line, void *cb, Hit50 *data);
int   FUN_00487180(Line1c *line, int sector, Rec28 *tri, float t, Hit50 *data);
int   FUN_0045c110(int p0);
void  FUN_0045c030(RwMatrix *m, RwV3d *v, int p2);
float FUN_004726f0(RwV3d *a, RwV3d *b);
float FUN_004c39b0(RwV3d *out, RwV3d *in);
void  FUN_004c45f0(RwMatrix *m);
RwV3d *FUN_004c3df0(RwV3d *out, RwV3d *in, int n, RwMatrix *m);
double FUN_004a3384(double x);  /* acos, CRT stack entry */
double tan(double x);
void  FUN_004c5010(RwMatrix *m, RwV3d *v, int op);
void  FUN_004c51a0(RwMatrix *m, RwV3d *v, int op);

// MATCH: 0x00487280 _FUN_00487280
int FUN_00487280(int world, RwMatrix *obj, RwBBox *box, RwMatrix *m, Rec28 *rec)
{
  RwV3d delta = {0.0f, 0.0f, 0.0f};
  int cam;
  RwMatrix *ltm;
  RwMatrix inv;
  Line1c line;
  Hit50 data;
  struct { RwV3d q; RwV3d r; } qr;
  RwV3d e;
  RwV3d c[8];
  RwV3d scale;
  float a;
  float b;
  float s;
  float w;
  float w2;
  float minX, minY;
  float mx[2];

  cam = FUN_004260b0();
  if (cam == 0) {
    return 0;
  }
  if (world == 0) {
    return 0;
  }
  ltm = FUN_004c0ed0(*(int *)(cam + 4));
  FUN_004c4dc0(&inv, ltm);
  DAT_0070305c = ltm->at;
  delta.x = DAT_0070305c.x * (0, DAT_005cf47c);
  delta.y = DAT_0070305c.y * DAT_005cf47c;
  delta.z = DAT_0070305c.z * DAT_005cf47c;
  line.start = obj->pos;
  line.end = delta;
  line.end.x = delta.x + obj->pos.x;
  line.end.y = line.end.y + (0, obj->pos.y);
  line.end.z = line.end.z + (0, obj->pos.z);
  line.type = 1;
  data.found = 0;
  if (rec != 0) {
    float t;
    t = 0.0f;
    if (rec->f18 >= 0 && rec->v[0] != 0 && rec->v[1] != 0 && rec->v[2] != 0) {
      if (FUN_00547230(&line.start, &delta, rec->v[0], rec->v[1], rec->v[2], &t) != 0) {
        qr.r.x = line.end.x - line.start.x;
        qr.r.y = line.end.y - line.start.y;
        qr.r.z = line.end.z - line.start.z;
        data.a = rec->a;
        qr.r.x = qr.r.x * t;
        qr.r.y = qr.r.y * t;
        qr.r.z = qr.r.z * t;
        data.found = 1;
        data.b.x = qr.r.x + line.start.x;
        data.b.y = qr.r.y + line.start.y;
        data.b.z = qr.r.z + line.start.z;
        e.x = rec->a.x * 0.02f;
        e.y = rec->a.y * 0.02f;
        e.z = rec->a.z * 0.02f;
        e.y = e.y + 0.01f;
        data.b.x = e.x + data.b.x;
        data.b.y = e.y + data.b.y;
        data.b.z = e.z + data.b.z;
        data.f4c = t * DAT_005cf47c;
        data.rec = *rec;
      }
    }
  }
  if (data.found == 0) {
    FUN_00538c80(world, &line, (void *)FUN_00487180, &data);
    if (data.found == 0) {
      return 0;
    }
    if (FUN_0045c110(data.f04) != 0) {
      return 0;
    }
    if (rec != 0) {
      rec->f18 = data.rec.f18;
      rec->a = data.rec.a;
      rec->b = data.rec.b;
      rec->v[0] = data.rec.v[0];
      rec->v[1] = data.rec.v[1];
      rec->v[2] = data.rec.v[2];
    }
  }
  m->at.z = 1.0f;
  m->up.y = 1.0f;
  m->right.x = 1.0f;
  m->up.x = 0;
  m->right.z = 0;
  m->right.y = 0;
  m->at.y = 0;
  m->at.x = 0;
  m->up.z = 0;
  m->pos.z = 0;
  m->pos.y = 0;
  m->pos.x = 0;
  m->flags |= 0x20003;
  FUN_0045c030(m, &data.rec.a, 0);
  qr.q = data.b;
  qr.q.x = qr.q.x + (0, ltm->up.x);
  qr.q.y = qr.q.y + (0, ltm->up.y);
  qr.q.z = qr.q.z + (0, ltm->up.z);
  {
  RwV3d d;
  d.x = data.rec.v[0]->x - qr.q.x;
  d.y = data.rec.v[0]->y - qr.q.y;
  d.z = data.rec.v[0]->z - qr.q.z;
  a = FUN_004726f0(&data.rec.a, &d);
  }
  b = FUN_004726f0(&data.rec.a, &DAT_0070305c);
  if (b == 0.0f) {
    b = 0.01f;
  }
  s = a / b;
  qr.r = qr.q;
  qr.r.x = DAT_0070305c.x * s + qr.r.x;
  qr.r.y = DAT_0070305c.y * s + qr.r.y;
  qr.r.z = DAT_0070305c.z * s + qr.r.z;
  {
  RwV3d n;
  n.x = qr.r.x - data.b.x;
  n.y = qr.r.y - data.b.y;
  n.z = qr.r.z - data.b.z;
  FUN_004c39b0(&m->right, &n);
  }
  m->up.x = m->at.y * m->right.z - m->at.z * m->right.y;
  m->up.y = m->at.z * m->right.x - m->at.x * m->right.z;
  m->up.z = m->at.x * m->right.y - m->at.y * m->right.x;
  FUN_004c45f0(m);
  mx[0] = -1000.0f;
  minY = 1000.0f;
  mx[1] = -1000.0f;
  minX = 1000.0f;
  c[0].x = box->inf.x; c[0].y = box->inf.y; c[0].z = box->inf.z;
  c[1].x = box->sup.x; c[1].y = box->inf.y; c[1].z = box->inf.z;
  c[2].x = box->sup.x; c[2].y = box->sup.y; c[2].z = box->inf.z;
  c[3].x = box->inf.x; c[3].y = box->sup.y; c[3].z = box->inf.z;
  c[4].x = box->inf.x; c[4].y = box->inf.y; c[4].z = box->sup.z;
  c[5].x = box->sup.x; c[5].y = box->inf.y; c[5].z = box->sup.z;
  c[6].x = box->sup.x; c[6].y = box->sup.y; c[6].z = box->sup.z;
  c[7].x = box->inf.x; c[7].y = box->sup.y; c[7].z = box->sup.z;
  FUN_004c3df0(c, c, 8, obj);
  FUN_004c3df0(c, c, 8, &inv);
#define MINMAX(i) \
  if (c[i].y > mx[0]) mx[0] = c[i].y; \
  if (c[i].y < minY) minY = c[i].y; \
  if (c[i].x > mx[1]) mx[1] = c[i].x; \
  if (c[i].x < minX) minX = c[i].x;
  MINMAX(0) MINMAX(1) MINMAX(2) MINMAX(3) MINMAX(4) MINMAX(5) MINMAX(6) MINMAX(7)
  w = (DAT_0070305c.x * m->right.x + DAT_0070305c.y * m->right.y) + DAT_0070305c.z * m->right.z;
  mx[0] = mx[0] - minY;
  w2 = (float)(mx[0] / tan(FUN_004a3384(w)));
  scale.x = w2;
  scale.y = (mx[1] - minX) * 1.4f;
  scale.z = 1.0f;
  FUN_004c5010(m, &scale, 1);
  w2 = w2 * 0.1f;
  e.x = w2 * m->right.x;
  e.y = w2 * m->right.y;
  e.z = w2 * m->right.z;
  data.b.x = data.b.x + e.x;
  data.b.y = data.b.y + e.y;
  data.b.z = data.b.z + e.z;
  FUN_004c51a0(m, &data.b, 2);
  return 1;
}
