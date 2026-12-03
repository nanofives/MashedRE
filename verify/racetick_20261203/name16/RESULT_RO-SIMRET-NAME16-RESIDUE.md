not met (static analysis row, no fix applied): the port's name[9..15] residue comes from 0x00462950 running as a VS2022
compile of an 88.8% provisional source, so its frame puts `char name[16]` on other stack bytes than the original's. The original
does not zero name; its 0 bytes are left by earlier frames at that stack depth. Proposed fix: byte-match 0x00462950 (frame already
equal), then one original write watch to confirm the last writer is a faithful frame.

state: (2026-12-03) done; committed on orch/RO-SIMRET-NAME16-RESIDUE (D:\MashedWT\RO-SIMRET-NAME16-RESIDUE, locked, from ad5dff2b7).
No game run (static first, as briefed).

# RESULT RO-SIMRET-NAME16-RESIDUE (run 63, worker)

Worker claude-opus-5-5 medium on claude3. Input: verify/raceload_20261203/RESULT_REPLAY-SIMRETURN-COMPARE-62.md (96df33721, merged
ad5dff2b7): first sim-return divergence 0x0060cce8, writer 0x0045de80 (original pc 0x0045def5, exe `_PortTop_Bound_0045de80+0xb4`),
copying the 16 bytes of 0x00462950's stack `char name[16]`; bytes after the NUL of "training" are 0 on the original, residue on the exe.

## 1. Which body of 0x00462950 the RFWAD port runs

- Stack b3c397cc6 (orch/RACE-BIND-63): verify/porttop_20261108/BINDINGS.tsv row 0x00462950 `near-match PortTop_Bound_00462950`,
  source re/match/s10/00462950.c "L-126 provisional ... NOT matched, knob path only", Match/PortTop_00462950.cpp, called by 0x00426e10.
  re/match/PROVISIONAL.tsv (b3c397cc6) lists it once: 88.8%, NOT-PROVEN.
- Object build: re/tools/ddkobj/ddkobj.py:616 / :894 keep a PROVISIONAL body on its VS2022 copy (`skip:provisional`, no DDK object
  linked). Observed on the object build of cea17a6c3 (orch/RACE-TICK-SRC-0055B080; b3c397cc6 = that branch merged into the stack):
  mashedmod/build/ddkobj/link_ddk.rsp:1656 links `build\obj\exe\PortTop_00462950.obj` (the VS2022 object) and
  mashed_re_ddk.map has `_PortTop_Bound_00462950` at 0001:0023ca50 from PortTop_00462950.obj; no BYTECHECK.tsv row for 0x00462950.
  The same holds for 0x0045de80 (PROVISIONAL 43.0%, link_ddk.rsp:2252, map 0001:00249690).
- So: **provisional source, VS2022 compile**, not a matched DDK object and not a hand body. (The stack exe itself was not rebuilt in
  this row; the class follows from PROVISIONAL.tsv at b3c397cc6 and ddkobj's rule, and the cea17a6c3 map shows it.)

## 2. What makes the original's name[9..15] bytes 0

Disassembly of MASHED.exe.unpatched 0x00462950:
- Frame: `sub esp, 0x98` (0x00462950), GS cookie (0x00462956..0x00462964), 4 pushes. `name` = esp+0x14..+0x23, `path` = esp+0x24..+0xa3
  (after the pushes).
- The only zero fill is `path` (the source's `char path[128] = ""`): `mov byte [esp+0x24],0` 0x0046296d, `rep stosd` (ecx 0x1f) from
  esp+0x25 0x0046297d, `stosw` 0x0046297f, `stosb` 0x00462986 = 128 bytes.
- `name` gets two writes only: sprintf(name, "") (`lea ecx,[esp+0x20]` with 3 pushes pending = esp+0x14, call 0x004a2b60 at
  0x004629a5: one NUL byte) and the inlined strcat of FUN_0041e980(param_1) (`lea edi,[esp+0x14]` 0x004629c7, NUL scan, `rep movsd` /
  `rep movsb` 0x004629df / 0x004629e7: strlen + 1 bytes, "training" + NUL = 9 bytes).
- **No explicit zeroing of name[9..15]: the 0 is caller-frame (call-history) state.** With E = esp right after `push ebx` at
  0x00426fe1 (argument of `call 0x462950` at 0x00426fe2 in 0x00426e10), name[9..15] = E-0x8f..E-0x89.
- Static reach (verify/racetick_20261203/name16/frame_reach.py, linear disassembly, call depth <= 6): of 6639 frames reached from the
  calls 0x00426e10 makes before 0x00426fe2, 108 extend over E-0x8f..E-0x89, e.g. the printf path 0x004987b0 (entry E+0x0, reaches
  E-0x210), 0x00402b70, 0x00496400, 0x004a2b60, and 0x00425b90 under 0x004262f0 (the call right before, at 0x00426fdc). Static reading
  cannot say which of them stored last or that the stored value is 0.
- [UNCERTAIN] which frame leaves 0 at E-0x8f..E-0x89 on the original. Test: one original run with a write watch on those 7 bytes
  (absolute address from esp at 0x00426fe2) from 0x00426e10 entry to the sprintf at 0x004629a5; the last writer's pc names it.
  Registered in re/orchestrator/UNCERTAIN_REGISTER.md.

## 3. Proposed fix (no port-only hack)

**F1: byte-match 0x00462950, then link its DDK object.** The DDK compile of the current source already reproduces the frame:
match.py re/match/s10/00462950.c --bytes = 88.8% (regs 94.7%, ops 97.3%), 339/334 ins, 1138 B, 163 differing bytes, first at
+0x251; the prologue, the path fill and the name writes (+0x0..+0x250) are byte-identical. The residue is the two count loops over
DAT_0088e670 / DAT_00690478 (original: `mov esi,[0x690478]; mov eax,[0x88e670]` both loaded before the first loop, ours one; loop branches `jae 0x462c63` and `jmp 0x462bf0` in the original listing of `match.py --show`;
register rotation esi/edx vs ecx/esi; a `jmp` + alignment the original has at the loop head), then a shift. relocheck BAD is that
shift (UNCERTAIN_REGISTER.md:51). Once 100% + relocheck OK, the PROVISIONAL row goes, ddkobj links the DDK object, and name lands on
E-0x98..E-0x89 as in the original.
- Why it should be enough: the caller 0x00426e10 and the two calls right before (0x00425ab0, 0x004262f0, and 0x00425b90 under it) are
  bound byte-matched (BINDINGS.tsv: matched, c4=match), so the frames over that slot are the original's code. Not proven: some of the
  108 reaching frames are not matched on the exe (e.g. the printf stand-in PortTop_Crt_004a2cbd); the write watch in section 2 says
  whether the last writer is a faithful one.
- Cost: one match row on a loop-shape residue (the class closed in this run for 0x0055b080 in minutes, and stuck at 9 B for 0x0055b4a0),
  then the binder regen (PROVISIONAL.tsv line removal, promotion TSV route match), the object build and one RFWAD arm to see
  0x0060cce8 read 0. Plus the original-side watch run (one boot) for the [UNCERTAIN] above.
- 0x0045de80 (the copier, PROVISIONAL 43.0%, DIVERGED@300 in VERDICTS.tsv:283) does not need to change for this dword: it copies
  whatever is in name. Its own divergence is separate.

**F2 (fallback, comparator, not a port change):** if F1 cannot reach 100%, treat bytes after the NUL of this name copy as
not-compared in the sim-return compare (0x0060cce8 and DAT_0068ecc8 + 9..15) only with reader evidence that nothing reads past the
NUL (rule: a new mask merges only with its reader evidence). Not proposed first because it hides a real frame difference.

Rejected: zeroing name in the port body (port-only hack, the brief excludes it).

## 4. Checks run

| check | result |
|---|---|
| match.py re/match/s10/00462950.c --bytes | 88.8%, 339/334 ins, 1138 B, 163 differing, first at +0x251 |
| relocheck.py re/match/s10/00462950.c | BAD (shift after +0x252, as registered at UNCERTAIN_REGISTER.md:51) |
| frame_reach.py | 6639 frames walked, 108 reach E-0x8f..E-0x89 |
| VERDICTS.tsv | :283 0x0045de80 DIVERGED@300; :284 0x00462950 IDENTICAL-FOR-600 (in situ replay of its own writes) |

No build, no arm, no Frida run (static row). No frida folders.
