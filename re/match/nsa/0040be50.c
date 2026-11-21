// FLAGS: /O2 /GS /Ob1
/* 0x0040be50 (1850 B), MATCH-NOSRC-A. Register-arg static: EAX = slot index s (mov esi,eax at 0x0040be57). Its two
   call sites are both in 0x0040c5b0 (0x0040c64d, 0x0040c65a; mov eax,esi before each), so that caller is in this file.
   Switch on [0x007e9de4 + 4*s] - 3, 6 entries (cmp 5 at 0x0040be71, table 0x0040c58c): bodies in address order
   8, 3, 4, 5, 6; entry 7 = exit 0x0040c580. Per-slot arrays: 0x007ea5e4 (word - 0xff00 = car index), 0x007ea9e4
   stride 0x20, 0x007ec9e4 stride 0x40. Local {0, 0xba03126f, 0} built at 0x0040be74..0x0040be84. */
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
#define MGLOBAL(T, n, a) static T &n = *(T *)(a)
#define MGLOBALA(T, n, N, a) static T (&n)[N] = *(T (*)[N])(a)
#else
#define MGLOBAL(T, n, a) extern T n
#define MGLOBALA(T, n, N, a) extern T n[N]
#endif
#endif
typedef struct { float x, y, z; } V3_40be50;
typedef struct { V3_40be50 c; float r; } Sph_40be50;
typedef struct {
    V3_40be50 right; uint flags; V3_40be50 up; uint pad1; V3_40be50 at; uint pad2; V3_40be50 pos; uint pad3;
} Mat_40be50;
typedef struct { int a; int b; int c; int pad[5]; } Rec7ea9e4;
typedef struct {
    float f0, f1, f2, f3;      /* +0x00 0x007ec9e4 */
    V3_40be50 dir;             /* +0x10 0x007ec9f4 */
    int pad1c[2];              /* +0x1c */
    V3_40be50 p;               /* +0x24 0x007eca08 */
    V3_40be50 q;               /* +0x30 0x007eca14 */
    int pad3c;
} Rec7ec9e4;
MGLOBAL(int, DAT_007e9de0, 0x007e9de0);
MGLOBALA(int, DAT_007e9de4, 256, 0x007e9de4);
MGLOBALA(int, DAT_007ea1e4, 256, 0x007ea1e4);
MGLOBALA(int, DAT_007ea5e4, 256, 0x007ea5e4);
MGLOBALA(Rec7ea9e4, DAT_007ea9e4, 256, 0x007ea9e4);
MGLOBALA(Rec7ec9e4, DAT_007ec9e4, 256, 0x007ec9e4);
MGLOBAL(int, DAT_007f1030, 0x007f1030);
MGLOBAL(float, _DAT_007f0f94, 0x007f0f94);
MGLOBAL(float, _DAT_007f0f98, 0x007f0f98);
extern float _DAT_005ccd0c;
extern float _DAT_005cc990;
extern float _DAT_005cc9fc;
extern float _DAT_005ccd08;
extern float _DAT_005cc32c;
extern float _DAT_005ccd04;
extern float _DAT_005ccd00;
extern float _DAT_005ccd10;
extern char DAT_006146fc[];
float FUN_00472650(float lo, float hi);
void FUN_0046d660(V3_40be50 *out, int car);
void FUN_004c39b0(V3_40be50 *out, V3_40be50 *in);
void FUN_0048aa50(V3_40be50 *pos, int n, float a, V3_40be50 *dir, float b, int c, V3_40be50 *vel, float d);
void FUN_00456140(V3_40be50 *pos, float a);
int FUN_00475210(Sph_40be50 *s, Mat_40be50 *m);
void FUN_00486610(Mat_40be50 *m, float a);
float FUN_004c3ac0(V3_40be50 *v);
void FUN_00487020(V3_40be50 *pos, float a);
void FUN_0046cc10(int *out, int car);
void FUN_0046d4a0(char **out, int car);
char *FUN_00467210(int k);
void FUN_00476860(V3_40be50 *v, void *axis, float a);
void FUN_0041ede0(int car, int a, int b);
void FUN_004215c0(int car, float a, int b);
void FUN_0048b230(V3_40be50 *pos, float a, int b);
void FUN_0041eda0(int car, int a);
void FUN_0045ba00(int car, int a);
void FUN_0047d150(int h);
void FUN_004922e0(int car, int a, int b, int c);

// MATCH: 0x0040be50 FUN_0040be50
static void FUN_0040be50(int s)
{
    int car;
    V3_40be50 vel;

    car = DAT_007ea5e4[s] - 0xff00;
    vel.x = 0.0f;
    vel.y = -0.0005f;
    vel.z = 0.0f;
    switch (DAT_007e9de4[s]) {
    case 8: {
        int k;
        float t;
        V3_40be50 p;
        V3_40be50 q;
        k = DAT_007ea9e4[s].c;
        t = DAT_007ec9e4[s].f1;
        FUN_0047d150(DAT_007ea9e4[s].b);
        p.x = DAT_007ec9e4[s].p.x;
        p.y = DAT_007ec9e4[s].p.y;
        p.z = DAT_007ec9e4[s].p.z;
        q.x = DAT_007ec9e4[s].q.x;
        q.y = DAT_007ec9e4[s].q.y;
        q.z = DAT_007ec9e4[s].q.z;
        if (k != 0) {
            if (k == 3 && t > _DAT_005ccd10) {
                FUN_0048aa50(&p, 10, 0.014f, &q, 50.0f, 0, &vel, 2.5f);
                return;
            }
        } else if (t > _DAT_005ccd10) {
            FUN_004922e0(car, 1, 2, 0xff);
            return;
        }
        break;
    }
    case 3: {
        V3_40be50 dir;
        V3_40be50 pos;
        V3_40be50 n;
        V3_40be50 v;
        Sph_40be50 sph;
        Mat_40be50 m;
        pos.x = FUN_00472650(-0.05f, 0.05f) + DAT_007ec9e4[s].f1;
        pos.y = FUN_00472650(-0.05f, 0.05f) + DAT_007ec9e4[s].f2;
        pos.z = FUN_00472650(-0.05f, 0.05f) + DAT_007ec9e4[s].f3;
        dir.z = DAT_007ec9e4[s].dir.z;
        dir.x = DAT_007ec9e4[s].dir.x;
        dir.y = DAT_007ec9e4[s].dir.y;
        if (DAT_007ec9e4[s].f0 > _DAT_005ccd0c) {
            FUN_0046d660(&v, car);
            if (v.z * v.z + v.x * v.x + v.y * v.y > _DAT_005cc990)
                FUN_004c39b0(&n, &v);
            if (dir.z * dir.z + dir.x * dir.x + dir.y * dir.y > _DAT_005cc990)
                FUN_004c39b0(&dir, &dir);
            n.x = n.x + dir.x;
            n.y = n.y + dir.y;
            n.z = n.z + dir.z;
            if (n.z * n.z + n.x * n.x + n.y * n.y > _DAT_005cc990)
                FUN_004c39b0(&n, &n);
            n.y = 1.0f;
            FUN_0048aa50(&pos, 0x14, 0.014f, &n, 89.0f, 0, &vel, 2.5f);
            if (DAT_007ec9e4[s].f0 > _DAT_005cc9fc)
                FUN_00456140(&pos, 0.1f);
        }
        if (DAT_007ec9e4[s].f0 > _DAT_005ccd08) {
            m.right.x = m.up.y = m.at.z = 1.0f;
            m.right.y = m.right.z = m.up.x = 0.0f;
            m.up.z = m.at.x = m.at.y = 0.0f;
            m.pos.x = m.pos.y = m.pos.z = 0.0f;
            m.flags = m.flags | 0x20003;
            sph.c.x = pos.x;
            sph.c.y = pos.y;
            sph.c.z = pos.z;
            sph.r = 0.5f;
            if (FUN_00475210(&sph, &m)) {
                FUN_00486610(&m, 1.2f);
                return;
            }
        }
        break;
    }
    case 4: {
        int k;
        float a;
        float b;
        V3_40be50 pos;
        V3_40be50 n;
        V3_40be50 v;
        V3_40be50 p;
        V3_40be50 q;
        if (FUN_00472650(0.0f, 1.0f) > _DAT_005cc32c)
            k = DAT_007ea9e4[s].a;
        else
            k = DAT_007ea9e4[s].b;
        FUN_0046d660(&v, k);
        FUN_004c39b0(&n, &v);
        pos.y = DAT_007ec9e4[s].f1;
        pos.z = DAT_007ec9e4[s].f2;
        pos.x = DAT_007ec9e4[s].f0;
        n.y = 1.0f;
        FUN_0048aa50(&pos, 0x14, 0.013f, &n, 100.0f, 0, &vel, 2.5f);
        p.y = DAT_007ec9e4[s].p.y;
        p.z = DAT_007ec9e4[s].p.z;
        p.x = DAT_007ec9e4[s].p.x;
        q.y = DAT_007ec9e4[s].q.y;
        q.z = DAT_007ec9e4[s].q.z;
        q.x = DAT_007ec9e4[s].q.x;
        a = FUN_004c3ac0(&p);
        b = FUN_004c3ac0(&q);
        _DAT_007f0f94 = a;
        _DAT_007f0f98 = b;
        if (a > _DAT_005ccd04 || b > _DAT_005ccd04)
            FUN_00456140(&pos, 0.1f);
        if (a > _DAT_005ccd00 || b > _DAT_005ccd00) {
            FUN_00487020(&pos, 1.2f);
            return;
        }
        break;
    }
    case 5: {
        char *ptr;
        int cnt;
        char *c;
        V3_40be50 d;
        V3_40be50 o;
        ptr = 0;
        cnt = 4;
        FUN_0046cc10(&cnt, car);
        if (cnt >= 3) {
            FUN_0046d4a0(&ptr, car);
            d.x = *(float *)(ptr + 0x30);
            d.y = *(float *)(ptr + 0x34);
            d.z = *(float *)(ptr + 0x38);
            c = FUN_00467210(0);
            d.x = d.x - o.x;
            o.x = *(float *)(c + 0x20);
            o.y = *(float *)(c + 0x24);
            o.z = *(float *)(c + 0x28);
            d.y = d.y - o.y;
            d.z = d.z - o.z;
            FUN_00476860(&d, DAT_006146fc, 360.0f);
            FUN_0041ede0(car, 1, 0);
            return;
        }
        break;
    }
    case 6: {
        char *ptr;
        char *c;
        V3_40be50 d;
        V3_40be50 o;
        ptr = 0;
        if (DAT_007ea9e4[s].a == (int)0xff0000ff) {
            FUN_0046d4a0(&ptr, car);
            d.x = *(float *)(ptr + 0x30);
            o.x = *(float *)(c + 0x20);
            d.y = *(float *)(ptr + 0x34);
            c = FUN_00467210(0);
            o.y = *(float *)(c + 0x24);
            o.z = *(float *)(c + 0x28);
            d.z = *(float *)(ptr + 0x38);
            d.x = d.x - o.x;
            d.y = d.y - o.y;
            d.z = d.z - o.z;
            FUN_00476860(&d, DAT_006146fc, 360.0f);
            FUN_004215c0(car, 50.0f, 0);
            FUN_004215c0(car, 50.0f, 1);
        }
        if (DAT_007ea9e4[s].a == (int)0xffff0080) {
            o.x = DAT_007ec9e4[s].f0;
            o.y = DAT_007ec9e4[s].f1;
            o.z = DAT_007ec9e4[s].f2;
            FUN_0048b230(&o, 2.2f, 2);
            FUN_0041eda0(car, 0);
            FUN_0045ba00(car, 2);
        }
        break;
    }
    case 7:
        break;
    }
}

// MATCH: 0x0040c5b0 FUN_0040c5b0
void FUN_0040c5b0(void)
{
    int seen[4];
    int i;
    int key;
    int n;
    int done;
    int t;
    int idx;
    int cls;

    seen[0] = 0;
    seen[1] = 0;
    seen[2] = 0;
    seen[3] = 0;
    i = DAT_007e9de0 - 1;
    if (i < 0)
        i = 0xff;
    key = DAT_007f1030;
    n = 0x100;
    done = 0;
    for (; n > 0; n--) {
        if (done)
            break;
        if (DAT_007ea1e4[i] == key) {
            t = DAT_007e9de4[i];
            if ((uint)t >= 1 && (uint)t <= 0xb) {
                if (t == 6) {
                    cls = DAT_007ea9e4[i].a;
                    idx = DAT_007ea5e4[i] - 0xff00;
                    if ((cls == (int)0xff0000ff || cls == (int)0xffff0080) && seen[idx] == 0) {
                        FUN_0040be50(i);
                        seen[idx] = 1;
                    }
                } else {
                    FUN_0040be50(i);
                }
            }
        } else {
            done = 1;
        }
        i--;
        if (i < 0)
            i = 0xff;
    }
}
