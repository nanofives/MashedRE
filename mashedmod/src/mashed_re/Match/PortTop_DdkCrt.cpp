// BIND-DDKCRT-ROUTE (run 59): the shim names the XP DDK libcmt members of the ddkcrt route need (re/tools/bind/ddkcrt_lib.py
// links them renamed `_ddkcrt<name>` into both exe links). EXE ONLY. Listed in re/match/PROVISIONAL.tsv (L-126): not the
// original's bytes, never C4.
//
// ddkcrt__getptd (`_ddkcrt__getptd`) stands for the original's __getptd 0x004a8828 (libcmt tidtable.obj). The only linked
// member that calls it is rand.obj (ddkcrt_lib.py SHIMS refuses any other), whose two functions touch one field:
//   _rand  (0x005c229b): call __getptd; mov ecx,[eax+0x14]; imul ecx,0x343fd; add ecx,0x269ec3; mov [eax+0x14],ecx
//   _srand (0x005c228e): call __getptd; mov ecx,[esp+4]; mov [eax+0x14],ecx
// so the block is the original's per-thread data (_tiddata, 0x88 bytes: calloc(1, 0x88) at 0x004a8844..0x004a884b) with
// _holdrand at +0x14. The original keeps one block per thread (TlsGetValue on the index at 0x00616658, 0x004a882a..0x004a8838)
// and stores _holdrand = 1 in every new one: __getptd's first call on a thread at 0x004a8870, _mtinit's main-thread block at
// 0x004a8a52, _initptd at 0x004a8820. The shim keeps the same per-thread state with static TLS: each thread's block starts
// as a zeroed 0x88-byte block with +0x14 = 1, and nothing else is read. Fields the original also sets (+0x00 thread id at
// 0x004a8881, +0x04 = -1 at 0x004a887d, +0x54 = 0x00616920 at 0x004a8869) are not read by rand.obj and stay 0.
// The replay knob pins this state with ddkcrt_srand (Match/PortTop_Replay.cpp PinRngs), where the original side writes
// __getptd()+0x14 (re/frida/js/detorig.js pinRngs).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE

extern "C" {
static __declspec(thread) unsigned int s_ddkcrtPtd[0x88 / 4] = {0u, 0u, 0u, 0u, 0u, 1u};   // [5] = +0x14 _holdrand

void* __cdecl ddkcrt__getptd(void)
{
    return s_ddkcrtPtd;
}
}

#endif // MASHED_STANDALONE
