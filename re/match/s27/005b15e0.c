// FLAGS: /O2 /Ob1 /G5
// TOOLCHAIN rw9044
/* MATCH-S27 0x005b15e0 (RACE-TICK-SRC-005B15E0, run 63): PARKED at 62.7% (regs 48.5%, ops 80.6%, 695/711 insns), not matched. Flag word +0x188 written through volatile (each statement reloads and stores, as at 0x005b1773..0x005b1797); residue = the register plan (original: param_3 in ebp, iVar9 in edi, see verify/match_20261203/src5b15e0/RESULT_RACE-TICK-SRC-005B15E0.md). equiv.py NOT-PROVEN: not admitted, not provisional. */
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

typedef void (*S27_cb3)(int *, uint, int);
typedef int (*S27_alloc)(int, int);
typedef void (*S27_free)(int, int);
typedef int (*S27_rw2)(int, int);
typedef void (*S27_cb5)(int, int, uint, undefined4, int *);
__declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void * hHandle, unsigned long dwMilliseconds);
__declspec(dllimport) int __stdcall ReleaseSemaphore(void * hSemaphore, long lReleaseCount, long * lpPreviousCount);
MGLOBAL(int, DAT_007d3ff8, 0x007d3ff8);
void FUN_004522d0(int p0);
uint FUN_00550bc0(int p0);
void FUN_005ab190(int *p0, int p1, int p2, S27_cb5 p3, int *p4);
void FUN_005ab1c0(int *p0, int p1, S27_cb5 p2, int *p3);
void FUN_005ab2f0(int p0, int *p1, int p2, int *p3, S27_cb5 p4, int *p5);
void FUN_005ab340(int *p0, int *p1, S27_cb5 p2, int *p3);
int FUN_005ab370(int *p0, S27_cb5 p1, int *p2);
int FUN_005adf30(int p0, int p1);
void FUN_005ae0b0(int *p0);
int FUN_005aea10(int p0, int p1);
void FUN_005b1500(int *p0);
void FUN_005b2080(int *p0);
void FUN_005b2190(int *p0);
int FUN_005b3020(int *p0);
void FUN_005b30e0(int *p0, int p1, int p2);
int FUN_005b8130(int *p0, int *p1);
int FUN_005b8200(int p0);
typedef struct { int a; int b; int c; int d; int fl; } S27_E;
// MATCH: 0x005b15e0 FUN_005b15e0
void FUN_005b15e0(int param_1,int param_2,uint param_3,undefined4 param_4,int *param_5)
{
  int iVar5;
  int uVar10;
  int bVar2;
  int iVar9;
  uint *puVar1;
  unsigned iVar3;
  uint uVar6;
  S27_cb3 pcVar8;
  int uVar4;
  uint uVar7;

  if (4 == param_3) {
    *param_5 = *(int *)(0x24 + param_1);
  }
  if ((*(volatile byte *)(param_5 + 0x62) & 8) != 0) {
    iVar9 = *(int *)(0x20 + param_5[0x46]);
    *(volatile int *)(param_5 + 0x62) = 0xfffffff7 & *(volatile int *)(param_5 + 0x62);
    WaitForSingleObject((void *)param_5[99],0xffffffff);
    if (0 != (*(volatile int *)(param_5 + 0x62) & 0x2000)) {
      ReleaseSemaphore((void *)param_5[99],1,(long *)0x0);
      return;
    }
    while (param_2) {
      iVar3 = param_5[0x52];
      if ((*(volatile byte *)(iVar3 + 0x10 + 0x14 * param_5[0x54]) & 0x10) != 0) {
        ((S27_E *)param_5[0x52])[param_5[0x54]].fl = 0x12;
        if ((0 != param_5[0x5a]) && (param_5[0x3b] != -1)) {
          puVar1 = (uint *)(0x10 + param_5[0x52] + 0x14 * param_5[0x54]);
          *(volatile uint *)puVar1 = *(volatile uint *)puVar1 | 4;
        }
      }
      else {
        ((S27_E *)param_5[0x52])[param_5[0x54]].fl = 2;
      }
      iVar3 = 1 + param_5[0x54];
      if (iVar3 == param_5[0x59]) {
        iVar3 = 0;
      }
      param_5[0x54] = iVar3;
            param_2 = param_2 - iVar9;
    }
    ReleaseSemaphore((void *)param_5[99],1,(long *)0x0);
LAB_005b16e4:
    if (0 != (*(volatile int *)(param_5 + 0x62) & 0x20000)) {
      uVar4 = FUN_00550bc0(*(int *)(0xc + param_5[10]));
      param_5[100] = uVar4;
      return;
    }
    if ((((*(short *)((int)0x92 + param_5) != *(short *)(0x25 + param_5)) ||
         (*(short *)((int)0x96 + param_5) != 0)) || (0 != param_5[0x3a])) &&
       ((0 != param_5[0x3a] || (iVar9 = FUN_005b8130(0x23 + param_5,0x36 + param_5), iVar9)))
       ) {
      FUN_005b2190(param_5);
    }
    return;
  }
  if ((*(volatile byte *)(param_5 + 0x62) & 0x20) != 0) {
    *(volatile int *)(param_5 + 0x62) = 0xffffffdf & *(volatile int *)(param_5 + 0x62);
    goto LAB_005b16e4;
  }
  if ((*(volatile byte *)(param_5 + 0x62) & 0x10) != 0) {
    *(volatile int *)(param_5 + 0x62) = 0xffffffef & *(volatile int *)(param_5 + 0x62);
    if (4 == param_3) {
      if ((S27_cb3)param_5[0x44]) {
        (*(S27_cb3)param_5[0x44])(param_5,6,param_5[0x45]);
        FUN_005b1500(param_5);
        return;
      }
      goto LAB_005b1eed;
    }
    *(volatile int *)(param_5 + 0x62) = 4 | *(volatile int *)(param_5 + 0x62);
    *(volatile int *)(param_5 + 0x62) = 0x40 | *(volatile int *)(param_5 + 0x62);
    FUN_005ab2f0(param_5[10],10 + param_5,param_5[0x20],0x20 + param_5,FUN_005b15e0,param_5);
    return;
  }
  if (!((*(volatile byte *)(param_5 + 0x62) & 0x40) == 0)) {
    *(volatile int *)(param_5 + 0x62) = 0xffffffbf & *(volatile int *)(param_5 + 0x62);
    if (4 != param_3) {
      if ((param_5[0x20] == 0x80e) || (param_5[0x20] == 0x80d)) {
        if (param_5[0x20] == 0x80d) {
          *(volatile int *)(param_5 + 0x62) = 0x40 | *(volatile int *)(param_5 + 0x62);
          FUN_005ab2f0(param_5[10],10 + param_5,0x80e,0x20 + param_5,FUN_005b15e0,param_5);
          return;
        }
        *(volatile int *)(param_5 + 0x62) = 0x80 | *(volatile int *)(param_5 + 0x62);
        FUN_005ab190(10 + param_5,(int)(0x47 + param_5),0x14,FUN_005b15e0,param_5);
        return;
      }
    }
LAB_005b1b5f:
    pcVar8 = (S27_cb3)param_5[0x44];
    if (0 == pcVar8) goto LAB_005b1eed;
    uVar4 = param_5[0x45];
LAB_005b1ee3:
    (*pcVar8)(param_5,1 | param_3,uVar4);
  } else {
    if (*(volatile char *)(0x62 + param_5) < 0) {
      iVar9 = 0;
      *(volatile int *)(param_5 + 0x62) = 0xffffff7f & *(volatile int *)(param_5 + 0x62);
      if (4 == param_3) {
        if ((S27_cb3)0 != param_5[0x44]) {
          (*(S27_cb3)param_5[0x44])(param_5,5,param_5[0x45]);
          FUN_005b1500(param_5);
          return;
        }
        goto LAB_005b1eed;
      }
      if (!(!(!(!(!(!(!(!(!(!(!((0 == param_5[0x4d]) && (0 == param_5[0x4c]))))))))))))) {
        if (0 != param_5[0x49]) {
          iVar9 = 0x10;
        }
        if (0 != param_5[0x4b]) {
          iVar9 = param_5[0x4b] + iVar9;
        }
        *(volatile int *)(param_5 + 0x62) = 0x800 | *(volatile int *)(param_5 + 0x62);
      } else {
        iVar9 = param_5[0x47];
        *(volatile int *)(param_5 + 0x62) = 0x100 | *(volatile int *)(param_5 + 0x62);
      }
      param_5[0x46] = iVar3;
      iVar3 = (*(S27_alloc)param_5[0x41])(iVar9,param_5[0x43]);
      if (iVar3) {
        FUN_005ab190(10 + param_5,iVar3,iVar9,FUN_005b15e0,param_5);
        return;
      }
      goto LAB_005b1ed2;
    }
    if (!(0 == (*(volatile int *)(param_5 + 0x62) & 0x800))) {
      bVar2 = 0;
      iVar9 = 0;
      iVar3 = 0;
      *(volatile int *)(param_5 + 0x62) = 0xfffff7ff & *(volatile int *)(param_5 + 0x62);
      if (4 != param_3) {
        if (param_5[0x49]) {
          iVar9 = param_5[0x46];
        }
        if (0 != param_5[0x4b]) {
          iVar3 = param_5[0x49] + param_5[0x46];
        }
        if (((iVar9) && (0 != param_5[0x4c])) &&
           (iVar9 = FUN_005adf30(iVar9,param_5[0x4c]), 0 == iVar9)) {
          bVar2 = 1;
        }
        if (((0 != iVar3) && (0 != param_5[0x4d])) &&
           (iVar9 = (**(S27_rw2 *)(0xe8 + DAT_007d3ff8))(iVar3,param_5[0x4d]), 0 == iVar9)) {
          bVar2 = 1;
        }
        (*(S27_free)param_5[0x42])(param_5[0x46],param_5[0x43]);
        param_5[0x46] = 0;
        if (bVar2) {
          *(volatile int *)(param_5 + 0x62) = 0x80 | *(volatile int *)(param_5 + 0x62);
          FUN_005ae0b0(0x4c + param_5);
          iVar9 = FUN_005ab370(10 + param_5,FUN_005b15e0,param_5);
          FUN_005ab1c0(10 + param_5,(iVar9 - param_5[0x4b]) - param_5[0x49],FUN_005b15e0,param_5);
          return;
        }
        *(volatile int *)(param_5 + 0x62) = 0x10 | *(volatile int *)(param_5 + 0x62);
        param_5[0x20] = 0x80d;
        iVar9 = FUN_005ab370(10 + param_5,FUN_005b15e0,param_5);
        FUN_005ab1c0(10 + param_5,iVar9 + -0x14 + ((param_5[0x21] - param_5[0x4b]) - param_5[0x49]),FUN_005b15e0,param_5);
        return;
      }
      uVar10 = param_5[0x46];
      uVar4 = param_5[0x43];
    } else {
      if (0 != (*(volatile int *)(param_5 + 0x62) & 0x100)) {
        *(volatile int *)(param_5 + 0x62) = 0xfffffeff & *(volatile int *)(param_5 + 0x62);
        if (4 == param_3) {
          if ((S27_cb3)0 != param_5[0x44]) {
            (*(S27_cb3)param_5[0x44])(param_5,5,param_5[0x45]);
            FUN_005b1500(param_5);
            return;
          }
          goto LAB_005b1eed;
        }
        iVar9 = FUN_005b8200(param_5[0x46]);
        if (0 != iVar9) {
          iVar9 = FUN_005ab370(10 + param_5,FUN_005b15e0,param_5);
          FUN_005ab1c0(10 + param_5,iVar9 + -0x14 + (param_5[0x21] - param_5[0x47]),FUN_005b15e0,param_5);
          *(volatile int *)(param_5 + 0x62) = 0x200 | *(volatile int *)(param_5 + 0x62);
          return;
        }
        goto LAB_005b1b5f;
        param_5[0x46] = 0;
        (*(S27_free)param_5[0x42])(param_5[0x46],param_5[0x43]);
      }
      if (0 == (*(volatile int *)(param_5 + 0x62) & 0x200)) {
        if (0 == (param_5[0x62] & 0x400)) goto LAB_005b16e4;
        iVar9 = *(int *)(0x20 + param_5[0x46]);
        *(volatile int *)(param_5 + 0x62) = 0xfffffbff & *(volatile int *)(param_5 + 0x62);
        if (!((4 == param_3) || (0x80f != param_5[0x20]))) {
          if (0 == param_5[0x58]) {
            iVar3 = param_5[0x60];
            if (0 == iVar3) {
              iVar3 = 2;
            }
            iVar5 = FUN_005aea10(iVar3,0x3080e);
            param_5[0x51] = iVar5;
            iVar3 = iVar3 * (0x38 + iVar9);
            if (0 == iVar5) goto LAB_005b1ed2;
            param_5[0x58] = iVar3;
          }
          if ((param_5[0x5c]) || (0 == param_5[0x5f])) {
LAB_005b1ceb:
            uVar6 = (uint)param_5[0x58] / (iVar9 + 0x38U);
            param_5[0x59] = uVar6;
            uVar7 = (uint)param_5[0x5c] / (iVar9 + 0x14U);
            iVar3 = iVar3 + 0x14 * param_5[0x59];
            param_5[0x5f] = uVar7;
            param_5[0x58] = iVar3;
            iVar3 = iVar3 + param_5[0x51];
            param_5[0x52] = iVar3;
            iVar3 = uVar6 * iVar9;
            iVar9 = iVar9 * uVar7;
            param_5[0x66] = 0x10 * param_5[0x59] + iVar3;
            param_5[0x5c] = iVar9;
            param_5[0x65] = iVar3;
            if (0 == iVar9) {
              if (((*(volatile byte *)(param_5 + 0x62) & 2) == 0) && (0 != param_5[0x5a])) {
                FUN_004522d0(param_5[0x5a]);
              }
              param_5[0x5a] = 0;
            }
            param_5[0x5b] = param_5[0x5c] + param_5[0x5a];
            if ((!param_5[0x61]) &&
               (param_5[0x61] = (uint)param_5[0x59] >> 1, (uint)param_5[0x59] >> 1 == 0)) {
              param_5[0x61] = 1;
            }
            uVar6 = param_5[0x59];
            if (uVar6 <= (uint)param_5[0x61]) {
              param_5[0x61] = uVar6;
            }
            if (0 == param_5[0x60]) {
              param_5[0x60] = uVar6 >> 1;
              if (uVar6 >> 1 == 0) {
                param_5[0x60] = 1;
              }
              iVar9 = param_5[0x60];
              if (0 == iVar9) {
                iVar9 = 1;
              }
              param_5[0x60] = iVar9;
            }
            if (uVar6 <= (uint)param_5[0x60]) {
              param_5[0x60] = uVar6;
            }
            iVar9 = param_5[0x5f];
            if (0 != iVar9) {
              iVar3 = 0;
              do {
                *(int *)(0xc + iVar3 + param_5[0x5b]) = 0;
                iVar3 = 0x14 + iVar3;
                *(int *)(0x10 + iVar3 + param_5[0x5b]) = 1;
                iVar9 = iVar9 + -1;
              } while (0 != iVar9);
            }
            iVar9 = param_5[0x59];
            if (iVar9) {
              iVar3 = 0;
              do {
                *(int *)(iVar3 + param_5[0x66]) = 0;
                *(int *)(0xc + iVar3 + param_5[0x52]) = 0;
                *(int *)(0x10 + iVar3 + param_5[0x52]) = 1;
                iVar3 = 0x14 + iVar3;
                iVar9 = iVar9 + -1;
              } while (0 != iVar9);
            }
            uVar4 = *(int *)(0x10 + param_5[0x46]);
            param_5[0x4f] = uVar4;
            param_5[0x3b] = uVar4;
            param_5[0x50] = uVar4;
            FUN_005b2080(param_5);
            *(volatile int *)(param_5 + 0x62) = 0x8000 | *(volatile int *)(param_5 + 0x62);
            FUN_005b30e0(param_5,0,0);
            uVar4 = FUN_005b3020(param_5);
            if ((S27_cb3)0 == param_5[0x44]) {
              return;
            }
            (*(S27_cb3)param_5[0x44])(param_5,0,param_5[0x45]);
            return;
          }
          iVar5 = param_5[0x5f] * (0x14 + iVar9);
          iVar3 = FUN_005aea10(iVar5,0x3080e);
          param_5[0x5a] = iVar3;
          if (0 != iVar3) {
            param_5[0x5c] = iVar5;
            goto LAB_005b1ceb;
          }
          pcVar8 = (S27_cb3)param_5[0x44];
          if (0 == pcVar8) goto LAB_005b1eed;
          uVar4 = param_5[0x45];
        } else {
          (*(S27_free)param_5[0x42])(param_5[0x46],param_5[0x43]);
          param_5[0x46] = 0;
LAB_005b1ed2:
          pcVar8 = (S27_cb3)param_5[0x44];
          if (0 == pcVar8) goto LAB_005b1eed;
          uVar4 = param_5[0x45];
        }
        goto LAB_005b1ee3;
      }
      *(volatile int *)(param_5 + 0x62) = 0xfffffdff & *(volatile int *)(param_5 + 0x62);
      if (4 != param_3) {
        *(volatile int *)(param_5 + 0x62) = 0x400 | *(volatile int *)(param_5 + 0x62);
        FUN_005ab340(10 + param_5,0x20 + param_5,FUN_005b15e0,param_5);
        return;
      }
      uVar10 = param_5[0x46];
      uVar4 = param_5[0x43];
    }
    param_5[0x46] = 0;
    (*(S27_free)param_5[0x42])(uVar10,uVar4);
    if ((S27_cb3)param_5[0x44]) {
      (*(S27_cb3)param_5[0x44])(param_5,5,param_5[0x45]);
      FUN_005b1500(param_5);
      return;
    }
  }
LAB_005b1eed:
  FUN_005b1500(param_5);
  return;
}
