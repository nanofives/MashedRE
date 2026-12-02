not met, stop moved from 0x00574920 to 0x005676f0, load length 3 (ref1 108), race.n 0; 0x00567350: 1/3 diverged at tick 304 (p1; p2, p3 IDENTICAL-FOR-600; [UNCERTAIN], the follow-up arms p4/c7/p5/p6 were refused by the permission classifier, not run)

# RESULT RACE-LOAD-STOP-00574920 (run 59, G1a, race-path row)

Branch `orch/RACE-LOAD-STOP-00574920` from orch/integration 3451ff0e8, worktree `.worktrees\RACE-LOAD-STOP-00574920`.
Worker claude-opus-5-5 high (claude3, then PFB after the 95% license move). Commits: bd2979572 (bind), 4df61f8ac (arm stack),
721e517d7 / 2919f6fca (replay plan), this RESULT on top. Paused once for the LIVING-PC reboot (18:08) and once for the console
lock (RULE 23). `git diff orch/integration HEAD -- re/tools/bind/porttop_bind.py` is empty (RULE 1). G-CTRL / B / 12x4: not run
(row kind). No re/promotions TSV in this row and none pending on the head, so the plain selftest counts (RULE 19).

## 0. Verdict

| item | result |
|---|---|
| G1 done-means (decision B) | **not met**: RO_ROLOADRWCA-b1 (committed object build, exe sha 863cf73b, ROAUDINIT knobs) load length 3 (ref1 108), `race.n` 0, `race.reached` false, exit 5666544 = **0x005676f0** (`rva 0x005676F0: race-load stop (PORT-OT-RACE), call 1, callers 0x0055f800, return 00293BAB, exits`). meta.json warp n 2402 tick 300, the same shape as run 58's RO_ROLOADRWC-b1 (load length 3) |
| stop of record | 0x00574920 -> **0x005676f0** (stop #2 of the run 58 map; owned by RACE-LOAD-SRC-005676F0, not touched) |
| 0x00574920 | **bound PROVISIONAL (class P4)**: PROV-INSITU replay IDENTICAL-FOR-600 2 of 2 (section 1) |
| 0x004a3a90 (strncmp) | **bound by the crt route** (MashedCrt_strncmp_004a3a90), identity evidence section 2 |
| replays for other rows' bodies (prep, RULE 12) | 0x0055bbf0, 0x00563090, 0x0055cbf0 IDENTICAL-FOR-600; 0x00567350 1 of 3 diverged at tick 304 (section 4). They count once 845d447fe and 73b308812 merge |
| knob boot kb2 (VS2022 exe, ROAUDINIT knobs) | `WinMain 0x00492370 returned 0 after 600 frames`, rc 0 |
| ddkobj check vs the head | IDENTICAL 2521/2648, DIFFERENT 89, list **identical** to the head (train 20261201_162118); units linked 2511/2811 -> 2511/2812, provisional kept VS2022 283 -> 284: the new unit is 0x00574920 |
| binder selftest | **PASS**, every profile (`binder_selftest.txt`) |

## 1. 0x00574920 (RenderWare-Physics-3.7, C3, 94 B by pc_funcs)

- Source re/match/rwl06/00574920.c unchanged (RACE-LOAD-WALLS-PHYS-CRT's `__try` around inline-asm CPUID leaf 0). `match.py
  --bytes`: 71.1% instruction score, **129 B whole symbol BYTE-IDENTICAL** (the score is the pc_funcs extent cut at 0x0057497e,
  before the function's own SEH filter / handler). `relocheck.py`: OK (checked 1, unchecked `__except_handler3`, `__except_list`).
  Not C4 by match: inline `__asm` inside a C frame (re/CONFIDENCE.md, SimGolf G26).
- Why PROV-INSITU-REF1 said NOT-WIRED: provlink left `__except_handler3` and `__except_list` UNRESOLVED. Fixed with two hand rows
  in re/tools/match/equiv_symmap.tsv: `__except_handler3` = 0x004ac660 (hooks.csv 004ac660 libid identical, libcmt exsup3.obj; the
  original pushes 0x004ac660 at 0x0057492a) and `__except_list` = 0 (CRT absolute symbol, the fs:[0] offset; read at 0x0057492f).
  Relinked: OK, 156 B, write set 0/3/3. These rows also feed equiv.py's symbol map; no equiv verdict was re-run on them.
- **Replay** (ref1 recipe, `run_arm.py`, root D:\MashedWT\RACE-LOAD-STOP-00574920_root, binaries equal to the ref1 root:
  MASHED.exe b9977dab, mashed_re_dev.asi 906f8601, mashed_image.bin 81cc7775, MASHED.exe.unpatched bdcae093 = anchor):
  c2 (no body) IDENTICAL-FOR-600 vs FIX-0055F800-CRASH c0 / c1; rx1, rx2 (body live) **IDENTICAL-FOR-N 600 of 600** vs c0 / c1
  (12 allowed blocks) and vs c2 (0 allowed blocks); install 1 site, 0 failed; executed, calls_to_anchor 1, calls_total 1.
- Callers: image scan (verify/fix0055f800_20261201/callscan.py on MASHED.exe.unpatched): one reference, the call at 0x00574a2f
  inside 0x00574a20 (`callscan_00574920.txt`).
- Bound: rules.tsv `prov_bind 00574920` + roots.txt 00574920 (raceload profile). PROVISIONAL.tsv row 0x00574920 replaced in place
  (replay column filled).
- **Tool finding (prov_drop.py):** with the source included by the exe, `prov_drop.py` lists 0x00574920 DROP (byte-identical +
  relocheck OK + included). It checks `__declspec(naked)` only, not G26. Applying the drop un-binds the body (`write --profile
  raceload`: bind 356 -> 355, PortTop_00574920.cpp REMOVED), because the planner binds a non-C4 body only through a PROVISIONAL
  row. The drop was reverted and the row kept. Candidate tool row: prov_drop.py skips sources whose body is inline `__asm` in a
  C frame (G26).

## 2. 0x004a3a90 (strncmp, msvc-crt, C2)

0x00574a20 calls it twice (0x00574a47, 0x00574a5f) once 0x00574920 returns 1. BIND-DDKCRT-ROUTE is open, so the RVA is this row's.
Bound by the existing `crt` route: `MashedCrt_strncmp_004a3a90` (std::strncmp) in Match/PortTop_CrtString.cpp, picked up by
porttop_bind.py's crt_bodies() (no binder change). Evidence `strncmp_identity.txt` (`crt_strncmp_identity.py`, legs of
BIND-CRT-STRING's crt_string_identity.py):
- listing: the DDK libcmt strncmp.obj and the image (0x004a3a90..0x004a3aca) differ at one site: DDK `dec ecx; dec ecx`, image
  `sub ecx, 2` (+1 byte; the jecxz / ja / je displacements shift and land on the same instructions). With inc/dec runs merged,
  the listings are equal (30 / 30). Flags written at the site are dead: `not`, `mov`, pops, `leave`, `ret`, then `add esp, 0xc`
  at every one of the 20 call sites.
- 4000 unicorn runs: image == DDK object exactly (0 mismatches), image sign == the C standard (0), image == ucrtbase strncmp
  exactly 4000 / 4000 (EAX only -1 / 0 / 1).
- callers: 20 E8 call sites in .text, each followed by `add esp, 0xc; test eax, eax` and a je / jne: zero test only.
[UNCERTAIN] that the VS2022 static CRT strncmp equals ucrtbase.dll's on these inputs (the runs used ucrtbase.dll through ctypes);
the callers read only the zero test, which the C standard fixes. Register line added.

## 3. Builds, binder, object build

| check | result |
|---|---|
| mashed_lock.py status before every build, selftest and arm | free every time (no PRIORITY-HOLD / SOLO seen) |
| test-slot --status / C: free before builds | printed; C: 141-151 GB free |
| binder (raceload) | `write` bind 356 reuse 171 stop 48 (head 355 / 170 / 50), `externs` 0, `sync` rsp +1 allowlist +0, `refs` 134 caller-less, 0 files, `prune` dry - 0. `bindings` not run (RULE 14): BINDINGS.tsv unchanged |
| VS2022 build | Build OK (build_vs_1.log) |
| object build + ddkobj check | Build OK; IDENTICAL 2521/2648, DIFFERENT 89, list equal to the head (0 new, 0 gone); refusals 17 (as head); dual body 33 (as head) |
| listed unit -> 100% neighbour that fell back to VS2022 | none new (0x00574920 is a listed provisional unit, kept VS2022; its 129 B DDK object is byte-identical but load_provisional keeps it out) |
| binder selftest | PASS every profile |
| PROVISIONAL.tsv one row per RVA | `git show HEAD:re/match/PROVISIONAL.tsv \| cut -f1 \| sort \| uniq -d` prints nothing |
| knob boot kb1 (VS2022, before the console came back) | InitD3D9 CreateDevice hr=0x8876086C on every device type (console lock, RULE 23); not a code result |
| knob boot kb2 (VS2022, ROAUDINIT knobs) | rc 0, 600 frames, Present 0x00000000 |
| RO_ROLOADRWCA-b1 (object build) | section 0. First launch failed before the game started (relative A4_EXE does not resolve from the root cwd); relaunched with the absolute path |
| rva-lint | not run in this row (no new exe-only wrapper beyond the generated PortTop_00574920.cpp, marked ORIGTOP-ONLY) |

New arm stack `verify/savelink_20261023/stacks/ROLOADRWCA.txt` = @ROLOADRWC + MASHED_OT_AUDIOINIT, _AUDIOTHREAD_STANDIN,
MASHED_ORIG_TOP_RWMOD, MASHED_OT_CODEPTR (RULE 21).

## 4. Replays of the WALLS rows' bodies (L0 scope add after the reboot; prep, RULE 12)

Bodies linked from the queued tips: 0x0055bbf0 / 0x00563090 / 0x0055cbf0 from orch/RACE-LOAD-STOP-0055BBF0 @ 845d447fe,
0x00567350 from orch/RACE-LOAD-SRC-00567350 @ 73b308812 (83.2%, rw9044). The source files were checked out into this worktree for
the link and restored (`git status` clean). All link OK (384 / 176 / 336 / 640 B). **These verdicts count only once 845d447fe and
73b308812 merge.** Plan: `REPLAY_PLAN_bbf0_3090_cbf0.md`.

Boot class after the reboot: 0x00773d60 reads 74b3e8c0 (before 76bfe8c0), so every arm against c0 / c1 / c2 reports BOOT-CLASS
mismatch (not body evidence). The first eight arms (b1, b2, s1, s2, k1, k2 at 20:44-20:50; p1, p2 at 21:09-21:10) were then held
against fresh controls c3 / c4 (21:12-21:13): b1..k2 differ from them at **tick 0** (blocks 0x773400, 0x911c00), before any body
runs (calls_before_warp 0), while b1..k2 are IDENTICAL-FOR-600 among themselves (b2 vs b1 and s1 vs b1 with 0 allowed blocks): a
machine state of that time window, not a body. One arm per body was re-run between fresh controls c5 / c6 (21:16-21:38):

| rva | arm vs same-boot-class no-body pair | result | executed (to the race anchor / total) |
|---|---|---|---|
| 0x0055bbf0 | b3 vs c5 / c6 | **IDENTICAL-FOR-N 600 of 600** | yes, 39 / 40 |
| 0x00563090 | s3 vs c5 / c6 | **IDENTICAL-FOR-N 600 of 600** | yes, 27 / 99 |
| 0x0055cbf0 | k3 vs c5 / c6 | **IDENTICAL-FOR-N 600 of 600** | yes, 57 / 11149 |
| 0x00567350 | p2, p3 vs c5 / c6 | **IDENTICAL-FOR-N 600 of 600**, 2 of 2 | yes, 1 / 1 |
| 0x00567350 | p1 vs c5 / c6, and vs p2 alone (0 allowed blocks) | **DIVERGED at tick 304**: blocks 0x623c00, 0x63b800, 0x641000, 0x643000, 0x644000, ... | yes, 1 / 1 |

Controls: c6 vs c5 IDENTICAL-FOR-600 (0 allowed blocks), c5 vs c3 / c4 IDENTICAL-FOR-600, c4 vs c3 IDENTICAL-FOR-600 (0 allowed);
no control diverged at tick 304. Every arm: install 1 site, 0 failed.

**0x00567350 (p1).** The body is called once in the whole run (calls_total 1), before the race anchor (calls_to_anchor 1) and
after the warp (calls_before_warp 0), i.e. inside the race load, which the trace spans at the menu/race boundary (tick 299 menu,
tick 300 race). Its last (only) call is therefore at the load, before tick 300; ticks 300..303 are identical in p1, and the
divergence appears at tick 304, four ticks into the race segment, with the body not called again. So the divergence sits just
past the load/race boundary and is not a write by the body at that tick; a stale effect of its single call that is invisible in
the traced blocks for four ticks is not excluded. [UNCERTAIN] body vs harness: 1 divergence in 3 body arms, 0 in 6 controls.
Test (register line): more p-arms between controls, and on a divergence one re-run with --watch-write on 0x623c00 naming the
writer pc (inside 0x00567350 or its callees = the body).
**Not run:** L0's follow-up arms p4, c7, p5, p6 (to take it to 1/6 or to name it a body divergence) were refused by the session's
permission classifier ("Destructive or Unwanted Actions") when launched; not retried and not worked around. Until they run, the
first ref1 compare is not trusted past 0x00567350's first call.

## 5. Decisions (class P4) and register

DECISIONS.md (log\orch, live file): "auto, class P4" lines for 0x00574920 (replay 2/2), 0x004a3a90 (identity, crt route),
0x0055bbf0, 0x00563090, 0x0055cbf0 (replay IDENTICAL-FOR-600 each, evidence for their own rows' binding by the binder pass; this
row binds none of them). UNCERTAIN_REGISTER.md: 0x00567350 (body vs harness) and the strncmp CRT-equality line.

## 6. Unfinished scope

- Stop 0x005676f0 (RACE-LOAD-SRC-005676F0's) and the rest of the map (#3..#7): not this row's RVAs; the count-mode mapping arm past
  0x00574920 was not run (the b1 stop is the map's next entry, so the map stands).
- 0x00567350: p4 / c7 / p5 / p6 not run (permission refusal), see section 4.
- Binding 0x0055bbf0 / 0x00563090 / 0x0055cbf0 / 0x00567350: the binder pass RACE-LOAD-BINDPASS-59 after their rows merge.
- prov_drop.py G26 gap (section 1): candidate tool row.
- G1e (load end, replay-oracle compare on ref1): not reached (load length 3).

## 7. Frida folders

156 before (frida_before.txt). The reboot cleared %LOCALAPPDATA%\Temp (the 6 pre-reboot new folders, 17:07-17:11, were gone, so
their attribution is moot). After the reboot 16 new folders, one per arm (b1 20:43:53 ... c6 21:36:56, each created about a minute
before that arm's exit, matching the 16 harness arms run after the reboot): 16 deleted, 0 left.

## 8. Raw files

`RAW_SHA256.txt` (D:/MashedWT/RACE-LOAD-STOP-00574920_data: bodies JSONs, ticks.bin of c2..c6 / rx1 / rx2 / b3 / s3 / k3 / p1..p3,
compare JSONs, the b1 arm meta and log, kb1 / kb2 logs, build logs, prov_drop dry run, the VS2022 and object-build exes).
Committed here: this RESULT, HANDOFF.md, REPLAY_PLAN_bbf0_3090_cbf0.md, run_arm.py, crt_strncmp_identity.py, strncmp_identity*.txt,
binder_selftest.txt, callscan_00574920.txt, frida_before.txt, RAW_SHA256.txt; verify/savelink_20261023/stacks/ROLOADRWCA.txt.
