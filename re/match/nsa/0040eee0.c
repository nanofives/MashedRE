// FLAGS: /O2 /GS /Ob1
/* 0x0040eee0 (3337 B), MATCH-NOSRC-A. Args (car, score) on the stack ([esp+0x28]/[esp+0x2c] after the 0x14 frame and
   4 pushes, 0x0040eef2/0x0040eefa). Slot words at *(0x005f2770)+0x34+4*i (i = 0..3, loop bound 0x44 at 0x0040ef3f).
   Records 0x007f1a14 stride 0x10 (+0 word compared with -1, +4 word compared between cars; bound 0x007f1a58).
   0x004a2cbd is the printf-style call (format strings 0x005ccdcc, 0x005ccdb4, ...). */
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
typedef struct { int a; int team; int c; int d; } Rec7f1a14;
MGLOBAL(char *, PTR_PTR_005f2770, 0x005f2770);
MGLOBALA(int, DAT_008a94c0, 4, 0x008a94c0);
MGLOBAL(int, DAT_008a94d0, 0x008a94d0);
MGLOBAL(int, DAT_007f0fd0, 0x007f0fd0);
MGLOBAL(int, DAT_007f0fd8, 0x007f0fd8);
MGLOBALA(Rec7f1a14, DAT_007f1a14, 4, 0x007f1a14);
extern float _DAT_005cc730;
extern float _DAT_005ccd6c;
extern float _DAT_005cc568;
int FUN_004a2cbd(const char *fmt, ...);
int FUN_0042f6a0(void);
int FUN_0042f500(void);
int FUN_00431d80(void);
int FUN_0046c7b0(int i);
void FUN_0046c700(int i, int v);
int FUN_0040e470(int i);
void FUN_0040b290(int i, int v);
int FUN_0040b6d0(int i);
void FUN_00422fd0(int i);
float FUN_00408ad0(int i);
float FUN_00408a50(int i);
void FUN_00408a70(int i, float v);
void FUN_0040d590(int a, int b, int c, int d);

#define SLOT_40eee0(i) (*(int *)(PTR_PTR_005f2770 + 0x34 + (i) * 4))
#define WRAP_40eee0(a, b) \
    if (a > _DAT_005cc730 && b < _DAT_005ccd6c) a = a - _DAT_005cc568; \
    else if (b > _DAT_005cc730 && a < _DAT_005ccd6c) b = b - _DAT_005cc568

// MATCH: 0x0040eee0 FUN_0040eee0
int FUN_0040eee0(int car, int score)
{
    int mode;
    int nrem;
    int i;
    int winner;
    int first;
    int found;
    int k;
    int team;
    float a;
    float b;

    winner = 0;
    mode = FUN_0042f6a0();
    FUN_004a2cbd("car reset=%d, score=%d\n", car, score);
    nrem = 0;
    for (i = 0; i < 4; i++)
        if (SLOT_40eee0(i) != 0 && FUN_0046c7b0(i) == 1)
            nrem++;
    FUN_004a2cbd("numcarsremaining=%d\n", nrem);
    if (nrem == 1)
        for (i = 0; i < 4; i++)
            if (SLOT_40eee0(i) != 0 && FUN_0046c7b0(i) == 1)
                winner = i;
    first = 0;
    while (DAT_008a94c0[first] != -1)
        first++;
    DAT_008a94c0[first] = car;

    if (DAT_008a94d0 == 2) {
        if (nrem == 1) {
            FUN_004a2cbd("loser is %d, winner is %d\n", car, winner);
            FUN_0040b290(car, -1);
            FUN_0040b290(winner, 1);
        } else {
            FUN_0040b290(0, 0);
            FUN_0040b290(1, 0);
        }
    }

    if (DAT_008a94d0 == 3) {
        if (FUN_0042f500() != 0) {
            if (nrem == 2) {
                team = -1;
                for (i = 0; i < 4; i++) {
                    if (SLOT_40eee0(i) != 0 && FUN_0046c7b0(i) == 1) {
                        if (team == -1) {
                            team = DAT_007f1a14[i].team;
                            first = i;
                        } else if (team == DAT_007f1a14[i].team) {
                            a = FUN_00408ad0(i);
                            b = FUN_00408ad0(first);
                            WRAP_40eee0(a, b);
                            if (a <= b) {
                                FUN_00422fd0(i);
                                FUN_0046c700(i, 1);
                            } else {
                                FUN_00422fd0(first);
                                FUN_0046c700(first, 1);
                            }
                            k = DAT_007f1a14[i].team;
                            for (i = 0; i < 4; i++)
                                if (DAT_007f1a14[i].a != -1)
                                    if (DAT_007f1a14[i].team == k) FUN_0040b290(i, 1);
                                    else FUN_0040b290(i, -1);
                        }
                    }
                }
            } else if (nrem == 1) {
                k = DAT_007f1a14[winner].team;
                for (i = 0; i < 4; i++)
                    if (DAT_007f1a14[i].a != -1)
                        if (DAT_007f1a14[i].team == k) FUN_0040b290(i, 1);
                        else FUN_0040b290(i, -1);
            }
        } else {
            if (nrem == 2) {
                FUN_0040b290(car, -score);
                if (DAT_007f0fd0 == 2) {
                    found = 0;
                    for (i = 0; i < 4; i++) {
                        if (DAT_007f0fd8 != i && FUN_0046c7b0(i) == 1) {
                            if (found) {
                                FUN_00422fd0(i);
                                FUN_0040b290(i, 0);
                                FUN_0040b290(first, 0);
                            } else {
                                found = 1;
                                first = i;
                            }
                        }
                    }
                }
                if ((mode == 3 || mode == 4 || mode == 5 || mode == 10) && FUN_0042f500() == 0 && DAT_007f0fd0 == 0) {
                    found = 0;
                    for (i = 0; i < 4; i++) {
                        if (SLOT_40eee0(i) != 0 && FUN_0046c7b0(i) == 1 && FUN_0040e470(i) == 2) {
                            if (!(found)) {
                                found = 1;
                                first = i;
                            } else {
                                a = FUN_00408ad0(i);
                                b = FUN_00408ad0(first);
                                WRAP_40eee0(a, b);
                                if (!(a <= b)) {
                                    FUN_00422fd0(first);
                                    FUN_0040b290(i, score);
                                    k = first;
                                } else {
                                    FUN_00422fd0(i);
                                    FUN_0040b290(first, score);
                                    k = i;
                                }
                                FUN_0040b290(k, 0);
                            }
                        }
                    }
                }
            } else if (nrem == 1) {
                FUN_0040b290(car, 0);
                FUN_0040b290(winner, 1);
            }
        }
    }

    if (DAT_008a94d0 == 4) {
        if (FUN_0042f6a0() == 6 && FUN_00431d80() != 0) {
            FUN_004a2cbd("here, numremaining=%d\n", nrem);
            if (nrem == 2) {
                found = 0;
                for (i = 0; i < 4; i++) {
                    if (SLOT_40eee0(i) != 0 && FUN_0046c7b0(i) == 1 && FUN_0040e470(i) == 2) {
                        if (!(found)) {
                            found = 1;
                            first = i;
                        } else {
                            a = FUN_00408ad0(i);
                            b = FUN_00408ad0(first);
                            WRAP_40eee0(a, b);
                            if (a <= b) {
                                FUN_00422fd0(i);
                                FUN_0040b290(first, 2);
                                k = i;
                            } else {
                                FUN_00422fd0(first);
                                FUN_0040b290(i, 2);
                                k = first;
                            }
                            FUN_0040b290(k, 1);
                        }
                    }
                }
            }
        }
        if (FUN_0042f500() != 0) {
            if (nrem == 3) {
                found = 0;
                team = -1;
                for (i = 0; i < 4; i++) {
                    if (SLOT_40eee0(i) != 0 && FUN_0046c7b0(i) == 1) {
                        if (team == -1) {
                            team = DAT_007f1a14[i].team;
                            found++;
                            first = i;
                        } else if (team == DAT_007f1a14[i].team) {
                            if (found == 1)
                                car = i;
                            found++;
                            if (found == 3) {
                                a = FUN_00408ad0(i);
                                b = FUN_00408ad0(first);
                                WRAP_40eee0(a, b);
                                if (!(a <= b)) {
                                    FUN_00422fd0(first);
                                    a = FUN_00408ad0(i);
                                    b = FUN_00408ad0(car);
                                    WRAP_40eee0(a, b);
                                    if (a <= b)
                                        k = i;
                                    else
                                        k = car;
                                } else {
                                    FUN_00422fd0(i);
                                    a = FUN_00408ad0(first);
                                    b = FUN_00408ad0(car);
                                    WRAP_40eee0(a, b);
                                    if (a <= b)
                                        k = first;
                                    else
                                        k = car;
                                }
                                FUN_00422fd0(k);
                                k = DAT_007f1a14[i].team;
                                for (i = 0; i < 4; i++)
                                    if (DAT_007f1a14[i].a != -1)
                                        FUN_0040b290(i, DAT_007f1a14[i].team == k ? score : -score);
                            }
                        }
                    }
                }
            } else if (nrem == 2) {
                team = -1;
                for (i = 0; i < 4; i++) {
                    if (SLOT_40eee0(i) != 0 && FUN_0046c7b0(i) == 1) {
                        if (team == -1) {
                            team = DAT_007f1a14[i].team;
                            first = i;
                        } else if (team == DAT_007f1a14[i].team) {
                            a = FUN_00408ad0(i);
                            b = FUN_00408ad0(first);
                            WRAP_40eee0(a, b);
                            if (a <= b)
                                k = i;
                            else
                                k = first;
                            FUN_00422fd0(k);
                            k = DAT_007f1a14[i].team;
                            for (i = 0; i < 4; i++)
                                if (DAT_007f1a14[i].a != -1)
                                    if (DAT_007f1a14[i].team == k) FUN_0040b290(i, 1);
                                    else FUN_0040b290(i, -1);
                        }
                    }
                }
                return 0;
            } else if (nrem == 1) {
                k = DAT_007f1a14[winner].team;
                for (i = 0; i < 4; i++)
                    if (DAT_007f1a14[i].a != -1)
                        if (DAT_007f1a14[i].team == k) FUN_0040b290(i, 1);
                        else FUN_0040b290(i, -1);
                goto tail;
            }
        } else {
            if (nrem == 3) {
                FUN_0040b290(car, score * -2);
                if (DAT_007f0fd0 == 2) {
                    found = 0;
                    for (i = 0; i < 4; i++) {
                        if (DAT_007f0fd8 != i && FUN_0046c7b0(i) == 1) {
                            if (found == 0) {
                                found = 1;
                                first = i;
                            } else if (found == 1) {
                                found = 2;
                                car = i;
                            } else if (found == 2) {
                                FUN_00422fd0(i);
                                FUN_0040b290(i, 0);
                                FUN_00422fd0(first);
                                FUN_0040b290(first, 0);
                                FUN_0040b290(car, 0);
                            }
                        }
                    }
                }
                if ((mode == 3 || mode == 4 || mode == 5 || mode == 10) && FUN_0042f500() == 0 && DAT_007f0fd0 == 0) {
                    found = 0;
                    for (i = 0; i < 4; i++) {
                        if (SLOT_40eee0(i) != 0 && FUN_0046c7b0(i) == 1 && FUN_0040e470(i) == 2) {
                            if (found == 0) {
                                found = 1;
                                first = i;
                            } else if (found == 1) {
                                found = 2;
                                car = i;
                            } else if (found == 2) {
                                FUN_0040d590(i, first, car, score);
                            }
                        }
                    }
                    return 0;
                }
            } else if (nrem == 2) {
                FUN_0040b290(car, -score);
                if (DAT_007f0fd0 == 2) {
                    found = 0;
                    for (i = 0; i < 4; i++) {
                        if (DAT_007f0fd8 != i && FUN_0046c7b0(i) == 1) {
                            if (found) {
                                FUN_00422fd0(i);
                                FUN_0040b290(i, 0);
                                FUN_0040b290(first, 0);
                            } else {
                                found = 1;
                                first = i;
                            }
                        }
                    }
                }
                if ((mode == 3 || mode == 4 || mode == 5 || mode == 10) && FUN_0042f500() == 0 && DAT_007f0fd0 == 0) {
                    found = 0;
                    for (i = 0; i < 4; i++) {
                        if (SLOT_40eee0(i) != 0 && FUN_0046c7b0(i) == 1 && FUN_0040e470(i) == 2) {
                            if (!(found)) {
                                found = 1;
                                first = i;
                            } else {
                                a = FUN_00408ad0(i);
                                b = FUN_00408ad0(first);
                                WRAP_40eee0(a, b);
                                if (a <= b) {
                                    FUN_00422fd0(i);
                                    FUN_0040b290(first, 2);
                                    k = i;
                                } else {
                                    FUN_00422fd0(first);
                                    FUN_0040b290(i, 2);
                                    k = first;
                                }
                                FUN_0040b290(k, 1);
                            }
                        }
                    }
                    return 0;
                }
            } else if (nrem == 1) {
                if (FUN_0040b6d0(car) > 10)
                    score = 0;
                FUN_0040b290(car, score);
                FUN_0040b290(winner, 2);
                goto tail;
            }
        }
    } else if (nrem == 1) {
tail:
        a = FUN_00408a50(winner);
        FUN_00408a70(0, a);
        FUN_00408a70(1, a);
        FUN_00408a70(2, a);
        FUN_00408a70(3, a);
        return 1;
    }
    return 0;
}
