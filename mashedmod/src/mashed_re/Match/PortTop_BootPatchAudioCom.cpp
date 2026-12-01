// RO-AUDIOINIT-45D460-REACH-8: the skip_audio_com boot-patch contract for 0x005bc750 on the MASHED_ORIG_TOP knob path.
// The reference install every diff and the replay reference ref1 are measured against runs the PATCHED MASHED.exe, where
// scripts/patch_mashed_skip_audio_com.py replaces the first 3 bytes of 0x005bc750 (83 ec 34, SUB ESP,0x34) with
// 33 c0 c3 (XOR EAX,EAX; RET): the function returns 0 at entry (re/analysis/BOOT_PATCHES.md:14, the "real null-deref fix").
// Its callers clean their own 2 arguments (0x005ba9db add esp,8), so the early return is balanced.
// The fault it removes is the one the knob-on audio tick reached on this row's round 3 (verify/roaudinit_20261201/
// av_vs8c2.json): 0x005ba7f0 calls 0x005bc750(p+0xa8, p+0x44) on flag bits 0x80|0x08 of [p+0x78] while [p+0xa8] is NULL,
// and the matched body (re/match/s27/005bc750.c, byte-identical to MASHED.exe.unpatched) reads [NULL] at its first COM
// dispatch (original 0x005bc76c mov ecx,[eax]; exe PortTop_Bound_005bc750+0x26). Same contract precedent: fix_fopen in
// Match/PortTop_CrtStdio.cpp (NULL, never a garbage FILE*). Bound by `alias 005bc750` in re/tools/bind/state/audio/rules.tsv.
// EXE-ONLY: the .asi runs inside MASHED.exe, where the patch itself is applied.
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
extern "C" {
int __cdecl PortTop_BootPatch_005bc750(int **param_1, int *param_2)
{
    (void)param_1;
    (void)param_2;
    return 0;   // skip_audio_com: XOR EAX,EAX; RET at 0x005bc750
}
}
#endif // MASHED_STANDALONE
