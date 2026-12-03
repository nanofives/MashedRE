not met: 0x0055B4A0 is at 99.2% (132/132 instructions, 425 B, 9 differing unmasked bytes, relocheck OK 8/0), not a byte match, so
it is not bound (L0 rule: only a byte match or libid counts, no equiv admission). The stop stays PortTop_BulkStop_0055b4a0.

state: (2026-12-03) parked; best source committed on orch/RACE-TICK-SRC-0055B4A0 (D:\MashedWT\RACE-TICK-SRC-0055B4A0, locked, branched
from orch/RACE-TICK-SRC-0055B080 @ cea17a6c3). No binding files changed.

# RESULT RACE-TICK-SRC-0055B4A0 (run 63, worker)

Worker claude-opus-5-5 medium on claude3. Claimed 20:03 local; 99.2% at about 20:06; search for the last 9 bytes stopped at about 20:35.

## 1. What 0x0055B4A0 is (disassembly of MASHED.exe.unpatched, 0x0055b4a0..0x0055b648)

- cdecl (body, inertia descriptor). Frame 0x64 (`sub esp, 0x64` at 0x0055b4a4).
- Compares desc[0], desc[1], desc[2] with the float 0.0 at 0x005d757c (fcomp / fnstsw / test ah,0x44 / jnp at 0x0055b4a9, 0x0055b4bd,
  0x0055b4d1); any equal -> returns 0 (0x0055b643).
- Local {V3 d; quat q} at esp+0: d = 1.0f ([0x005cc320]) / sqrt(desc[i]) (fsqrt / fdivr at 0x0055b4e4..0x0055b52e), q = desc+0xc..+0x18
  (4 dwords, 0x0055b4e6..0x0055b501).
- call 0x005655a0(esp+0x1c, desc) (0x0055b532) and call 0x005655a0(esp+0x40, &local) (0x0055b541): two 3x3 results.
- Copies the three rows of the first result to world->arr(+0x10)->(+0x20)[idx*0x30] +0 / +0x10 / +0x20 and of the second to
  ->(+0x28)[idx*0x30] +0 / +0x10 / +0x20 (0x0055b54d..0x0055b63c); returns the body (eax loaded at 0x0055b546).

## 2. Best source: re/match/racetick/0055b4a0.c

| check | result |
|---|---|
| match.py --bytes | 99.2% (regs 99.2%, ops 99.2%), 132/132 ins, 425 B whole symbol, 9 differing unmasked bytes (first at +0x12e) |
| relocheck.py | OK checked=8 unchecked=0 |
| old source re/match/rwl05/0055b4a0.c | 50.8%, 114/132 ins, 362 B (for comparison) |

Toolchain ddk, /O2 /Ob1 /G5 (the flags that matched 0x0055b080 and 0x0057c3a0 in the same band).

### Residue (the only difference)

Original, first store of the second result (row 0 of arr+0x28), 0x0055b5c6..0x0055b5d7:

    mov ecx,[eax] ; mov edx,[ecx+0x10] ; mov ecx,[eax+4] ; lea ecx,[ecx+ecx*2] ; shl ecx,4 ; mov edx,[edx+0x28] ; add edx,ecx

Ours: the same seven instructions with `mov edx,[edx+0x28]` placed before the `lea`/`shl` pair (as the original itself does for row 0
of arr+0x20 at 0x0055b555). Everything before +0x12e and after +0x136 is byte-identical. Instruction count, frame, registers and
stack offsets are equal.

Row-by-row placement of the arr+0x2x load (E = before lea, L = after lea): original E L E | L L E, ours E L E | E L E.

### What was tried for the residue (all give the same 9 bytes at +0x12e unless noted)

- Statement forms of that store: field / deref / pointer-arithmetic / cast destinations x 4 source forms (16 combinations), comma
  rvalue, index-first `idx[arr]`, `(idx + arr)->`, byte-offset arithmetic (`idx*0x30`, `idx*3<<4`), integer address arithmetic in the
  raw Ghidra style (6 variants), per-row element and row pointer temps (6), a block-scope temp.
- Element types: named rows, row arrays, float[12], `float (*)[3][4]`, `float (*)[12]`, mixed between the two arrays (12 variants).
- Source matrix forms: struct rows, float[9], one `M9[2]` array, a struct of all locals, pointers to the locals, named rows.
- `__inline` helpers (not inlined by cl: real calls, worse) and `__forceinline` helpers per row / per tensor (same 9 bytes; the
  flag-selected one is worse).
- Loops over the rows (unrolled by c2 to the same code), guard-clause early returns, a label or goto before the second group,
  an `if (param_1)` around it, copies of the body / world pointer.
- Upstream: all 24 orders of the three 1/sqrt stores and the quaternion copy, with two quaternion types (48 variants: the residue
  stays and some orders add 4-55 bytes earlier), extern globals for 0x005d757c / 0x005cc320, float* prototypes and parameters,
  a whole-struct copy then overwrite (worse, 319 bytes), unsigned index, the six local declaration orders.
- Flags: /G4, /Ox, /Ob2, /Gy, /GF, /GS, /Gs, `-Og -Oi -Ot -Oy` give the same 9 bytes; /G6, /G7, no /G5 give 167; /Os, /O1 and /Oy-
  are worse. rw9044 (VC6 SP5 + PP c2 13.00.9044): the same 9 bytes with /G5, /G4, /Ox; 167 with /G6. Only one DDK c2 build is on
  disk (13.00.9178, tools/vc7ddk; tools/_download/xpddk2600* hold none).
- re/tools/match/match_permute.py: 3 rounds walk 40 (405 compiles) and 6 rounds walk 200 (1685 compiles): no improvement.
- No Xbox twin row for 0x0055b4a0 in re/console/match/xbuild_match_v2.csv.

[UNCERTAIN] what source shape makes c2 place the arr+0x28 load after the lea/shl pair at that one row. Test: a source that
reproduces E L E | L L E; the row-placement pattern above suggests a scheduler state difference entering the second group, which no
source change tried here moved.

## 3. Not done

- No binding (not a byte match). The bulk stop PortTop_BulkStop_0055b4a0 stays. It is reached only when (desc+0x48 & 2) != 0
  at 0x0055b13f in 0x0055b080.
- No build, no selftest, no arm (nothing that feeds the exe changed). No Frida harness, no frida folders.
- Next wall if it is bound later: 0x005655a0 (called twice at 0x0055b532 / 0x0055b541): source re/match/rwl06/005655a0.c at 14.8%, hooks.csv C3 (Lane2 hand body only), no row in RwCore_Bodies.tsv or BINDINGS.tsv.
