not met, paused by L0 (re-priority to 0x00538d60, 2026-12-03 ~20:50): static answer done, binding not started.

state: (2026-12-03) paused. Worktree D:\MashedWT\RACE-TICK-SRC-004CAEA0 (locked, from ad5dff2b7). Nothing in the tree changed except
this file. Next step: section 3.

# RESULT RACE-TICK-SRC-004CAEA0 (run 63, worker, paused)

## 1. What the original 0x004caea0 returns

- It is not a device creator. Disassembly of MASHED.exe.unpatched 0x004caea0..0x004cafcb (300 B): zeroes 0x007d4574..0x007d4587,
  sets 0x006181c8..0x006181d8 to -1, 4-entry table at 0x007d40c0 (loop 0x004caee0..0x004caef8), 0x007d4154 = 0; if 0x007d4568 != 0
  frees its 0x104 slots through RwGlobals +0x11c (0x004caf20) and calls 0x004ccc50 (0x004caf41), else creates it with 0x004cc7f0(0x40,
  0xf, 0x10, 0x30411) (0x004caf56) and zeroes 0x007d4158 (rep stosd 0x004caf6f); allocates 0x007d4558 through RwGlobals +0x118
  (0x004caf82) and copies 16 dwords from 0x005d8b90 into it (0x004caf9c); frees 0x007d4570 through +0x10c (0x004cafb6).
- **Returns `[0x007d4110]`** (`mov eax, dword ptr [0x7d4110]` at 0x004cafc5): the RW D3D9 device pointer.
- 0x00402750 stores that return in [0x00771a0c] at 0x004027f1 (call at 0x004027e8) and calls SetRenderState through vtable +0xe4 at
  0x004027f9 and 0x0040280b.

## 2. Where the original's real device comes from

- [0x007d4110] is written by CreateDevice: `push 0x7d4110` (ppReturnedDeviceInterface) at 0x004c8296 in 0x004c7a70 (the D3D9 device
  system function, _rwDeviceSystemFn); cleared at 0x004c8e3a in 0x004c8c70 (teardown, after Release through +0x8 at 0x004c8e37).
  Those are the only writers among the 303 dword references (byte search + decode).
- On the RW core route that already happens: verify/rwccorerun_20261111/RESULT_RWC-CORE-RUN.md:203 (RwEngineStart 0x004c2fb0:
  CreateDevice hr 0, device [0x007d4110] nonzero), through RwCore_004c7a70 (re/match/rwd01/004c7a70.c, provisional 93.2%).
  In the original, 0x00402750 calls 0x00496e40 at 0x004027e3 just before 0x004caea0.

## 3. Status of the body and what the binding needs (not done)

- re/match/s20/004caea0.c is BYTE-IDENTICAL (match.py --bytes: 300 B, 0 differing, ddk and rw9044) and relocheck OK (32/0); hooks.csv C4
  (applied promotion re/promotions/applied/C4RECLASS-SHA-EOL-refresh.tsv). The match_ledger row (77.5%) is stale. So the brief's "no
  source" does not hold: no match work is needed.
- What the port lacks is an exe body: Match/PortTop_00402750.cpp:42 `#define FUN_004caea0 PortTop_StandIn04E_004caea0` (the fake
  device, Match/PortTop_00402750_Pieces.cpp:304-321). verify/rwccorerun_20261111/RwCore_Bodies.tsv has no 0x004caea0 row; its callees
  0x004cc7f0 and 0x004ccc50 are match100 RW core bodies.
- Proposed (L-124, no librw binding): add '004caea0' to ROOTS in verify/rwccorerun_20261111/gen_rwcore_tus.py (regen gives
  RwCore_004caea0 from the matched source), and route FUN_004caea0 in 0x00402750 through a selector: RwCore_004caea0 when the RW core
  route is on (the device is in [0x007d4110]), the stand-in otherwise (on the librw route [0x007d4110] stays 0, so the real body would
  return NULL and the two SetRenderState calls would fault). Then build, selftest, and the SC25_BOOT arm (STACK).
