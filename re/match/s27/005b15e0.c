// FLAGS: /O2 /Ob1 /G5
// TOOLCHAIN rw9044
/* MATCH-S27 0x005b15e0 (RACE-TICK-SRC-005B15E0, run 63): work in progress, not matched. Start: Ghidra decompilation, flag tests as volatile byte reads, 0x20000 branch flipped (23.2%). The context+0x44 callback 0x005b1260 installs (push 0x5b15e0 at 0x005b14d3). */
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
// MATCH: 0x005b15e0 FUN_005b15e0
void FUN_005b15e0(int param_1,int param_2,uint param_3,undefined4 param_4,int *param_5)
{
  uint *puVar1;
  int bVar2;
  int iVar3;
  int uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  S27_cb3 pcVar8;
  int iVar9;
  int uVar10;

  if (param_3 == 4) {
    *param_5 = *(int *)(param_1 + 0x24);
  }
  if ((*(volatile byte *)(param_5 + 0x62) & 8) != 0) {
    iVar9 = *(int *)(param_5[0x46] + 0x20);
    param_5[0x62] = param_5[0x62] & 0xfffffff7;
    WaitForSingleObject((void *)param_5[99],0xffffffff);
    if ((param_5[0x62] & 0x2000) != 0) {
      ReleaseSemaphore((void *)param_5[99],1,(long *)0x0);
      return;
    }
    for (; param_2 != 0; param_2 = param_2 - iVar9) {
      iVar3 = param_5[0x52];
      if ((*(uint *)(iVar3 + 0x10 + param_5[0x54] * 0x14) & 0x10) == 0) {
        *(int *)(iVar3 + 0x10 + param_5[0x54] * 0x14) = 2;
      }
      else {
        *(int *)(iVar3 + 0x10 + param_5[0x54] * 0x14) = 0x12;
        if ((param_5[0x5a] != 0) && (param_5[0x3b] != -1)) {
          puVar1 = (uint *)(param_5[0x52] + 0x10 + param_5[0x54] * 0x14);
          *puVar1 = *puVar1 | 4;
        }
      }
      iVar3 = param_5[0x54] + 1;
      if (iVar3 == param_5[0x59]) {
        iVar3 = 0;
      }
      param_5[0x54] = iVar3;
    }
    ReleaseSemaphore((void *)param_5[99],1,(long *)0x0);
LAB_005b16e4:
    if ((param_5[0x62] & 0x20000) != 0) {
      uVar4 = FUN_00550bc0(*(int *)(param_5[10] + 0xc));
      param_5[100] = uVar4;
      return;
    }
    if ((((*(short *)((int)param_5 + 0x92) != *(short *)(param_5 + 0x25)) ||
         (*(short *)((int)param_5 + 0x96) != 0)) || (param_5[0x3a] != 0)) &&
       ((param_5[0x3a] != 0 || (iVar9 = FUN_005b8130(param_5 + 0x23,param_5 + 0x36), iVar9 != 0)))
       ) {
      FUN_005b2190(param_5);
    }
    return;
  }
  if ((*(volatile byte *)(param_5 + 0x62) & 0x20) != 0) {
    param_5[0x62] = param_5[0x62] & 0xffffffdf;
    goto LAB_005b16e4;
  }
  if ((*(volatile byte *)(param_5 + 0x62) & 0x10) != 0) {
    param_5[0x62] = param_5[0x62] & 0xffffffef;
    if (param_3 != 4) {
      param_5[0x62] = param_5[0x62] | 4;
      param_5[0x62] = param_5[0x62] | 0x40;
      FUN_005ab2f0(param_5[10],param_5 + 10,param_5[0x20],param_5 + 0x20,FUN_005b15e0,param_5);
      return;
    }
    if ((S27_cb3)param_5[0x44] != 0) {
      (*(S27_cb3)param_5[0x44])(param_5,6,param_5[0x45]);
      FUN_005b1500(param_5);
      return;
    }
    goto LAB_005b1eed;
  }
  if (!((*(volatile byte *)(param_5 + 0x62) & 0x40) == 0)) {
    param_5[0x62] = param_5[0x62] & 0xffffffbf;
    if (param_3 != 4) {
      iVar9 = param_5[0x20];
      if ((iVar9 == 0x80e) || (iVar9 == 0x80d)) {
        if (iVar9 == 0x80d) {
          param_5[0x62] = param_5[0x62] | 0x40;
          FUN_005ab2f0(param_5[10],param_5 + 10,0x80e,param_5 + 0x20,FUN_005b15e0,param_5);
          return;
        }
        param_5[0x62] = param_5[0x62] | 0x80;
        FUN_005ab190(param_5 + 10,(int)(param_5 + 0x47),0x14,FUN_005b15e0,param_5);
        return;
      }
    }
LAB_005b1b5f:
    pcVar8 = (S27_cb3)param_5[0x44];
    if (pcVar8 == 0) goto LAB_005b1eed;
    uVar4 = param_5[0x45];
LAB_005b1ee3:
    (*pcVar8)(param_5,param_3 | 1,uVar4);
  } else {
    if (*(volatile char *)(param_5 + 0x62) < 0) {
      iVar9 = 0;
      param_5[0x62] = param_5[0x62] & 0xffffff7f;
      if (param_3 == 4) {
        if ((S27_cb3)param_5[0x44] != 0) {
          (*(S27_cb3)param_5[0x44])(param_5,5,param_5[0x45]);
          FUN_005b1500(param_5);
          return;
        }
        goto LAB_005b1eed;
      }
      if ((param_5[0x4d] == 0) && (param_5[0x4c] == 0)) {
        iVar9 = param_5[0x47];
        param_5[0x62] = param_5[0x62] | 0x100;
      }
      else {
        if (param_5[0x49] != 0) {
          iVar9 = 0x10;
        }
        if (param_5[0x4b] != 0) {
          iVar9 = iVar9 + param_5[0x4b];
        }
        param_5[0x62] = param_5[0x62] | 0x800;
      }
      iVar3 = (*(S27_alloc)param_5[0x41])(iVar9,param_5[0x43]);
      param_5[0x46] = iVar3;
      if (iVar3 != 0) {
        FUN_005ab190(param_5 + 10,iVar3,iVar9,FUN_005b15e0,param_5);
        return;
      }
      goto LAB_005b1ed2;
    }
    if (!((param_5[0x62] & 0x800) == 0)) {
      iVar9 = 0;
      iVar3 = 0;
      bVar2 = 0;
      param_5[0x62] = param_5[0x62] & 0xfffff7ff;
      if (param_3 != 4) {
        if (param_5[0x49] != 0) {
          iVar9 = param_5[0x46];
        }
        if (param_5[0x4b] != 0) {
          iVar3 = param_5[0x46] + param_5[0x49];
        }
        if (((iVar9 != 0) && (param_5[0x4c] != 0)) &&
           (iVar9 = FUN_005adf30(iVar9,param_5[0x4c]), iVar9 == 0)) {
          bVar2 = 1;
        }
        if (((iVar3 != 0) && (param_5[0x4d] != 0)) &&
           (iVar9 = (**(S27_rw2 *)(DAT_007d3ff8 + 0xe8))(iVar3,param_5[0x4d]), iVar9 == 0)) {
          bVar2 = 1;
        }
        (*(S27_free)param_5[0x42])(param_5[0x46],param_5[0x43]);
        param_5[0x46] = 0;
        if (bVar2) {
          param_5[0x62] = param_5[0x62] | 0x80;
          FUN_005ae0b0(param_5 + 0x4c);
          iVar9 = FUN_005ab370(param_5 + 10,FUN_005b15e0,param_5);
          FUN_005ab1c0(param_5 + 10,(iVar9 - param_5[0x4b]) - param_5[0x49],FUN_005b15e0,param_5);
          return;
        }
        param_5[0x62] = param_5[0x62] | 0x10;
        param_5[0x20] = 0x80d;
        iVar9 = FUN_005ab370(param_5 + 10,FUN_005b15e0,param_5);
        FUN_005ab1c0(param_5 + 10,iVar9 + -0x14 + ((param_5[0x21] - param_5[0x4b]) - param_5[0x49]),FUN_005b15e0,param_5);
        return;
      }
      uVar4 = param_5[0x43];
      uVar10 = param_5[0x46];
    } else {
      if ((param_5[0x62] & 0x100) != 0) {
        param_5[0x62] = param_5[0x62] & 0xfffffeff;
        if (param_3 == 4) {
          if ((S27_cb3)param_5[0x44] != 0) {
            (*(S27_cb3)param_5[0x44])(param_5,5,param_5[0x45]);
            FUN_005b1500(param_5);
            return;
          }
          goto LAB_005b1eed;
        }
        iVar9 = FUN_005b8200(param_5[0x46]);
        if (iVar9 != 0) {
          param_5[0x62] = param_5[0x62] | 0x200;
          iVar9 = FUN_005ab370(param_5 + 10,FUN_005b15e0,param_5);
          FUN_005ab1c0(param_5 + 10,iVar9 + -0x14 + (param_5[0x21] - param_5[0x47]),FUN_005b15e0,param_5);
          return;
        }
        (*(S27_free)param_5[0x42])(param_5[0x46],param_5[0x43]);
        param_5[0x46] = 0;
        goto LAB_005b1b5f;
      }
      if ((param_5[0x62] & 0x200) == 0) {
        if ((param_5[0x62] & 0x400) == 0) goto LAB_005b16e4;
        iVar9 = *(int *)(param_5[0x46] + 0x20);
        param_5[0x62] = param_5[0x62] & 0xfffffbff;
        if ((param_3 == 4) || (param_5[0x20] != 0x80f)) {
          (*(S27_free)param_5[0x42])(param_5[0x46],param_5[0x43]);
          param_5[0x46] = 0;
LAB_005b1ed2:
          pcVar8 = (S27_cb3)param_5[0x44];
          if (pcVar8 == 0) goto LAB_005b1eed;
          uVar4 = param_5[0x45];
        }
        else {
          if (param_5[0x58] == 0) {
            iVar3 = param_5[0x60];
            if (iVar3 == 0) {
              iVar3 = 2;
            }
            iVar3 = (iVar9 + 0x38) * iVar3;
            iVar5 = FUN_005aea10(iVar3,0x3080e);
            param_5[0x51] = iVar5;
            if (iVar5 == 0) goto LAB_005b1ed2;
            param_5[0x58] = iVar3;
          }
          if ((param_5[0x5c] != 0) || (param_5[0x5f] == 0)) {
LAB_005b1ceb:
            uVar6 = (uint)param_5[0x58] / (iVar9 + 0x38U);
            uVar7 = (uint)param_5[0x5c] / (iVar9 + 0x14U);
            param_5[0x59] = uVar6;
            param_5[0x58] = iVar3;
            iVar3 = param_5[0x51] + iVar3;
            param_5[0x52] = iVar3;
            iVar3 = uVar6 * iVar9;
            iVar3 = iVar3 + param_5[0x59] * 0x14;
            param_5[0x65] = iVar3;
            param_5[0x66] = param_5[0x59] * 0x10 + iVar3;
            param_5[0x5f] = uVar7;
            iVar9 = uVar7 * iVar9;
            param_5[0x5c] = iVar9;
            if (iVar9 == 0) {
              if (((*(volatile byte *)(param_5 + 0x62) & 2) == 0) && (param_5[0x5a] != 0)) {
                FUN_004522d0(param_5[0x5a]);
              }
              param_5[0x5a] = 0;
            }
            param_5[0x5b] = param_5[0x5a] + param_5[0x5c];
            if ((param_5[0x61] == 0) &&
               (param_5[0x61] = (uint)param_5[0x59] >> 1, (uint)param_5[0x59] >> 1 == 0)) {
              param_5[0x61] = 1;
            }
            uVar6 = param_5[0x59];
            if (uVar6 <= (uint)param_5[0x61]) {
              param_5[0x61] = uVar6;
            }
            if (param_5[0x60] == 0) {
              param_5[0x60] = uVar6 >> 1;
              if (uVar6 >> 1 == 0) {
                param_5[0x60] = 1;
              }
              iVar9 = param_5[0x60];
              if (iVar9 == 0) {
                iVar9 = 1;
              }
              param_5[0x60] = iVar9;
            }
            if (uVar6 <= (uint)param_5[0x60]) {
              param_5[0x60] = uVar6;
            }
            iVar9 = param_5[0x5f];
            if (iVar9 != 0) {
              iVar3 = 0;
              do {
                iVar9 = iVar9 + -1;
                *(int *)(iVar3 + 0xc + param_5[0x5b]) = 0;
                *(int *)(iVar3 + 0x10 + param_5[0x5b]) = 1;
                iVar3 = iVar3 + 0x14;
              } while (iVar9 != 0);
            }
            iVar9 = param_5[0x59];
            if (iVar9 != 0) {
              iVar3 = 0;
              do {
                *(int *)(iVar3 + param_5[0x66]) = 0;
                *(int *)(iVar3 + 0xc + param_5[0x52]) = 0;
                *(int *)(iVar3 + 0x10 + param_5[0x52]) = 1;
                iVar3 = iVar3 + 0x14;
                iVar9 = iVar9 + -1;
              } while (iVar9 != 0);
            }
            uVar4 = *(int *)(param_5[0x46] + 0x10);
            param_5[0x4f] = uVar4;
            uVar4 = FUN_005b3020(param_5);
            param_5[0x50] = uVar4;
            param_5[0x3b] = uVar4;
            param_5[0x62] = param_5[0x62] | 0x8000;
            FUN_005b30e0(param_5,0,0);
            FUN_005b2080(param_5);
            if ((S27_cb3)param_5[0x44] == 0) {
              return;
            }
            (*(S27_cb3)param_5[0x44])(param_5,0,param_5[0x45]);
            return;
          }
          iVar5 = (iVar9 + 0x14) * param_5[0x5f];
          iVar3 = FUN_005aea10(iVar5,0x3080e);
          param_5[0x5a] = iVar3;
          if (iVar3 != 0) {
            param_5[0x5c] = iVar5;
            goto LAB_005b1ceb;
          }
          pcVar8 = (S27_cb3)param_5[0x44];
          if (pcVar8 == 0) goto LAB_005b1eed;
          uVar4 = param_5[0x45];
        }
        goto LAB_005b1ee3;
      }
      param_5[0x62] = param_5[0x62] & 0xfffffdff;
      if (param_3 != 4) {
        param_5[0x62] = param_5[0x62] | 0x400;
        FUN_005ab340(param_5 + 10,param_5 + 0x20,FUN_005b15e0,param_5);
        return;
      }
      uVar10 = param_5[0x46];
      uVar4 = param_5[0x43];
    }
    (*(S27_free)param_5[0x42])(uVar10,uVar4);
    param_5[0x46] = 0;
    if ((S27_cb3)param_5[0x44] != 0) {
      (*(S27_cb3)param_5[0x44])(param_5,5,param_5[0x45]);
      FUN_005b1500(param_5);
      return;
    }
  }
LAB_005b1eed:
  FUN_005b1500(param_5);
  return;
}
