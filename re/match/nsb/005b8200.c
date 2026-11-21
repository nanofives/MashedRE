// FLAGS: /O2 /Ob1 /G5
// TOOLCHAIN rw9044
/* MATCH-NOSRC-B best bounded score (2026-11-21): 83.7% (regs 85.2%, ops 99.7%), 338/338 ins, --bytes 594/874 differ. Toolchain rw9044 /O2 /Ob1 /G5 (ddk /O2 /GS /Ob1 gave 43.3%). Residue: nested-loop slots (original: outer index in the argument slot [esp+0x1c], outer offset [esp+0x10], inner index [esp+0x14], 0x005b8406..0x005b841d, ours swap them) and the third loop addressing (lea eax,[ebx+ecx] / mov ecx,[ebx+ecx+4] at 0x005b82b9). Not semantics-checked beyond reading. */
/* 0x005b8200 (877 B), MATCH-NOSRC-B. cdecl (block), returns block or 0. Lays out the arrays of a loaded block
   after its header (+0x2c, lea edi,[esi+0x2c] at 0x005b820d): pointer fix-ups and string copies, each string
   advanced by (RwGlobals+0xf4)(s) + A rounded down to a multiple of A, A = DAT_00914700 (0x005b823d..0x005b824c).
   Element sizes: 0x20 (count +0xc, array +0x10), 0x14 (per 0x20 element: count +0x10, array +0x14),
   0x28 (count +0x14, array +0x18). */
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

typedef struct { int a0; int a4; int a8; int ac; int a10; } E14_5b8200;
typedef struct { int a0; int a4; int a8; int *ac; uint n; E14_5b8200 *e; int a18; int a1c; } E20_5b8200;
typedef struct { int a0; int a4; int a8; int ac; int a10; int *a14; short a18; short a1a; int a1c; int a20; int a24; } E28_5b8200;
typedef struct {
    int a0; int a4; int a8; uint n20; E20_5b8200 *e20; uint n28; E28_5b8200 *e28;
    int a1c; int a20; int a24; int a28;
} Blk_5b8200;

typedef struct { char pad[0xf4]; int (*strlen_f4)(const void *); } RwGlobals_5b8200;
MGLOBAL(RwGlobals_5b8200 *, DAT_007d3ff8, 0x007d3ff8);
MGLOBAL(uint, DAT_00914700, 0x00914700);
MGLOBALA(char, DAT_005e6454, 1, 0x005e6454);
MGLOBALA(char, DAT_005e64b4, 1, 0x005e64b4);

void FUN_005ae010(void *src, void *dst);
void FUN_005adfe0(void *src, void *dst);
int FUN_005acaa0(void *a, void *b, int c, int d);
int FUN_005aca80(void *a);
int FUN_005adf30(int a, const char *s);

// MATCH: 0x005b8200 FUN_005b8200
Blk_5b8200 *FUN_005b8200(Blk_5b8200 *b)
{
    int *p;
    uint i;
    uint j;
    uint k;
    int n;
    E20_5b8200 *e;

    p = (int *)&b[1];
    if (b->a0 != 0) {
        FUN_005ae010(b, p);
        p += 4;
    }
    if (b->a4 != 0) {
        FUN_005adfe0(b, p);
        p = (int *)((char *)p + ((DAT_007d3ff8->strlen_f4(p) + DAT_00914700) & ~(DAT_00914700 - 1)));
    }
    n = b->n28 * sizeof(int);
    b->e20 = (E20_5b8200 *)p;
    p = (int *)((char *)p + b->n20 * sizeof(E20_5b8200));
    for (i = 0; i < b->n20; i++) {
        e = &b->e20[i];
        if (e->ac != 0) {
            e->ac = p;
            p = (int *)((char *)p + n);
        }
    }
    for (i = 0; i < b->n20; i++) {
        e = &b->e20[i];
        if (e->a0 != 0) {
            FUN_005ae010(e, p);
            p += 4;
        }
    }
    for (i = 0; i < b->n20; i++) {
        e = &b->e20[i];
        if (e->a4 != 0) {
            FUN_005adfe0(e, p);
            p = (int *)((char *)p + ((DAT_007d3ff8->strlen_f4(p) + DAT_00914700) & ~(DAT_00914700 - 1)));
        }
    }
    for (i = 0; i < b->n20; i++) {
        e = &b->e20[i];
        if (e->e != 0) {
            e->e = (E14_5b8200 *)p;
            p += e->n * 5;
        }
    }
    for (j = 0; j < b->n20; j++) {
        e = &b->e20[j];
        for (k = 0; k < e->n; k++) {
            if (e->e[k].a0 != 0) {
                FUN_005ae010(&e->e[k], p);
                p += 4;
            }
        }
    }
    for (j = 0; j < b->n20; j++) {
        e = &b->e20[j];
        for (k = 0; k < e->n; k++) {
            if (e->e[k].a4 != 0) {
                FUN_005adfe0(&e->e[k], p);
                p = (int *)((char *)p + ((DAT_007d3ff8->strlen_f4(p) + DAT_00914700) & ~(DAT_00914700 - 1)));
            }
        }
    }
    b->e28 = (E28_5b8200 *)p;
    p += b->n28 * 10;
    for (i = 0; i < b->n28; i++) {
        if (b->e28[i].a14 != 0) {
            b->e28[i].a14 = p;
            if (FUN_005acaa0(p, p, 0, 0) == 0)
                return 0;
            p = (int *)((char *)p + ((FUN_005aca80(p) - 1 + DAT_00914700) & ~(DAT_00914700 - 1)));
        }
    }
    if ((FUN_005adf30(b->e28->a14[1], DAT_005e6454) == 0 || FUN_005adf30(b->e28->a14[1], DAT_005e64b4) == 0)
        && ((char *)b->e28->a14)[0xd] == 2) {
        b->e28->ac = 0x40;
        b->e28->a1a = 0x24;
        b->e28->a18 = 4;
    }
    for (i = 0; i < b->n28; i++) {
        if (b->e28[i].a0 != 0) {
            FUN_005ae010(&b->e28[i], p);
            p += 4;
        }
    }
    for (i = 0; i < b->n28; i++) {
        if (b->e28[i].a4 != 0) {
            FUN_005adfe0(&b->e28[i], p);
            p = (int *)((char *)p + ((DAT_007d3ff8->strlen_f4(p) + DAT_00914700) & ~(DAT_00914700 - 1)));
        }
    }
    return b;
}
