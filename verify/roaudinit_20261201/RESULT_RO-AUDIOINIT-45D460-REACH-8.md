# RESULT RO-AUDIOINIT-45D460-REACH-8 (run 58, G2): met. The knob-on audio closure no longer stops: the stop moved from 0x0045D7A0 (REACH-7, first audio tick) to none in a 600-frame knob-on boot, 600 audio ticks run (599 beyond REACH-7's stop), both builds, OT_TIMER self-test PASS 0/8410, code trap armed and self-test PASS 6/6; G2 holds (0x00604604 = 4 at record 0)

Branch `orch/RO-AUDIOINIT-45D460-REACH-8`, worktree `.worktrees/RO-AUDIOINIT-45D460-REACH-8`. Worker on claude3, Opus 5.5 high.
Row kind: race-path / top-down (audio closure). Ran both builds, the ddkobj check (in the object build), the binder selftest, the
knob-on boots and the RO arm on the object build. No G-CTRL, no B, no 12 captures.

Base: stacked on REACH-7 eda57bb4c (not merged into orch/integration at the start). Mid-row the lead had REACH-7 merged with
orch/integration a41e9603c (side task, REACH-7 @ **63c871e4d**, only `scripts/mashedwt_cleanup.py` conflicted, both changes kept,
`mashedwt_cleanup.py selftest` PASS and `mashedwt_cleanup_test.py` RESULT PASS 0). This branch merged 63c871e4d (986b6cf37).
**Every check counted below (round 4: builds r8e, selftest, boots b5, RO arm b5) ran on the merged tree** (RULE 12). Rounds 1-3
ran on the stacked tree and are kept as the path of the stop.

## Verdict (decision B, measured number)

| round | tree | knob-on boots vs_init_audio / ddk_init_audio (`knob_b_summary8.txt`) |
|---|---|---|
| REACH-7 a4 | 62f9875ae | exit 0x0045D7A0 after 2.1 / 2.0 s: named STOP, called from `PortTop_Bound_00466b50+0x50` |
| 1 (b1) | b12adf026 | exit **0x004A3907** after 5.3 / 4.8 s: bulk named stop `PortTop_BulkStop_004a3907`, caller 0x00472820 (called by 0x0045d7a0) |
| 2 (b2) | d4bb27a61 | exit **0x005BA7F0** after 2.5 / 2.4 s: audio named stop, return address `PortTop_Bound_005aab70+0x47` in both builds |
| 3 (b3) | 9c47fa381 | 0xC0000005 after 2.2 / 1.8 s in `PortTop_Bound_005bc750+0x26` (read of 0, `av_vs8c2.json`) |
| 3 merged (b4) | f01464e62 | 0xC0000005 after 2.6 / 2.2 s (the same fault on the merged tree) |
| **4 (b5)** | **0247de531** | **exit 0 after 7.1 / 7.1 s: `WinMain 0x00492370 returned 0 after 600 frames`**, `0x004926c0 calls 600, audio branch 600`, OT_TIMER self-test PASS (0 of 8410 checks failed), no STOP line, no code-trap execute report |

New stop: none within the 600-frame run (MASHED_DET_FRAMES=600). REACH-7 stopped on the first call of 0x004926c0 (frame 0); round 4
runs 600 calls, 599 ticks beyond. The NEW-block compare is unchanged (section 6): the RO stack does not run the audio tick.

## 1. 0x0045d7a0 (the REACH-7 stop) and 0x0045dd60 (the unconditional tail call of 0x00466b50), provisional

Both existing MATCH-S10 sources, checked against the listings (Ghidra pool slot 10, read-only):
- 0x0045d7a0 (re/match/s10/0045d7a0.c, 52.6%): constants 10.0f @0x005cc55c, 0.5f @0x005cc32c; the length compare is
  `fcomp [0x005cc55c]; test ah,0x41; jnz` (0x0045d8b5..0x0045d8c3), so an unordered length takes the snap branch, as the source's
  `> 10.0f` does. Cross products, identity reset (flags |= 0x20003, 0x0045d80a) and the five writes into [0x0068f61c] match the
  decompilation. The caller's next instruction after the call (0x00466b98) is `CALL 0x00492d10` at 0x00466b9d.
- 0x0045dd60 (re/match/s10/0045dd60.c, 78.7%): clamp constants 1.0f @0x005cc320, 0.0f @0x005d757c; `> 1.0` is `test ah,0x41; jnz`
  (0x0045dde3) and `< 0.0` is `test ah,5; jp` (0x0045ddfe), so NaN passes through unclamped, as in the source.
- equiv.py (tool commit 1ed7ceb1a, on orch/integration): both **NOT-PROVEN** (`equiv_0045d7a0.txt`: x87-region at orig 0x0045d846;
  `equiv_0045dd60.txt`: x87 operand order at orig 0x0045ddc6). equiv_dyn: 0x0045dd60 SAME 32+32; 0x0045d7a0 differs **only in ECX**
  on return, 32+32 (`equivdyn_*.txt`).
- PROVISIONAL.tsv rows (class P3, `add_prov8.py`), `prov_bind 0045d7a0` / `prov_bind 0045dd60` in state/audio/rules.tsv. hooks.csv
  unchanged (both C2). Callees of 0x0045d7a0 bind to existing exe bodies: 0x00467210 / 0x00472820 / 0x004728a0 (reuse
  `PortTop_Bound_*`), 0x004417e0 (bind), 0x004c3ac0 (`RwCore_004c3ac0`).

## 2. 0x004a3907 (_finite), crt route

0x004a3907 is the CRT `_finite` (hooks.csv C4, libid __finite). It was the bulk profile's named stop (`roots.txt`, plan `stop`).
No run-58 task file or ledger row names it, so this row owns it. Listing 0x004a3907..0x004a391b: `mov ax,[esp+0xa]; and ax,0x7ff0;
xor ecx,ecx; cmp ax,0x7ff0; setnz cl; mov eax,ecx; ret`. `MashedCrt_finite_004a3907` added to `Match/PortTop_CrtMath.cpp`. It
forwards to the existing verbatim lift `RwCoreLift_004a3907` (RwCore/RwCore_Lifted_00.cpp:191, PROVISIONAL_RWC.tsv line 16), so
there is one body for the rva. The binder's crt route picks it up with no binder edit. The bulk outputs were regenerated with the
tool (RULE 3): `PortTop_00472820.cpp` now `#define FUN_004a3907 MashedCrt_finite_004a3907`, BulkStops drops the stop, sync added
one dual-copy allowlist line, `bindings --profile bulk --rva 004a3907` updated 1 row. `state/bulk/moved.tsv` gets one line for
0x004a3907 and a totals line (only this row's rva; diff is the 2 lines).

## 3. 0x005ba7f0, source rewritten, provisional

0x005b9f30 stores `&FUN_005ba7f0` at +0x30 (0x005ba176, `mov dword ptr [esi+0x30],0x5ba7f0`), and 0x005aab70 calls through it.
The existing source (MATCH-S27 raw g2s, 18.9%) could not be bound as written. It read the flag dword at +0x48 through a float
pointer and tested the converted VALUE (`(uint)pfVar1[0x12] & 0x20`). It stored float values into the dword slots of the loop.
It called the COM methods through an unprototyped `code()`, which promotes float arguments to double and pops after a __stdcall
callee (the listing has no `add esp` after any of the 9 COM calls). It was rewritten from the listing 0x005ba7f0..0x005baa3e
(`mk_005ba7f0.py`, every block cited in the source header): typed __stdcall vtable calls, dword bit tests, the jump table at
0x005baa40 (1->4, 2->2, 3->1, 4->5, 5->6, 6->7, else 4). match.py **62.2%** (was 18.9%). equiv.py **NOT-PROVEN** (call-target pop
solution). equiv_dyn **0 differ** (32 uniform: 19 same / 13 inconclusive; 32 seeded: 3 / 29). PROVISIONAL.tsv row (class P3),
`prov_bind 005ba7f0`. Its callee 0x005bc750 (re/match/s27/005bc750.c, C4 match) bound in round 3. 0x005baa60 stays a named stop
(not reached in the 600 frames).

## 4. 0x005bc750: the skip_audio_com boot-patch contract (round 4)

- Round 3 fault: `PortTop_Bound_005bc750+0x26` = `mov ecx,[eax]` with eax = [p+0xa8] = 0, called from 0x005ba7f0's branch on
  flag bits 0x80 and 0x08 of [p+0x78] (`av_vs8c2.json`; the first 5 events of that file are the code trap's own self-test probes).
- The reference install every diff and ref1 are measured against has boot patch `skip_audio_com`: 0x005bc750 `83 ec 34` ->
  `33 c0 c3` (XOR EAX,EAX; RET), re/analysis/BOOT_PATCHES.md:14. The script header documents this exact fault ("the caller passes
  audio_obj + 0xa8 and that slot holds NULL, MOV ECX,[EAX] crashes", original 0x005bc76c).
- **Measured on the patched reference** (`orig_probe8.py`, `origprobe_o3.json`, 25 s). Frida cannot hook 0x005bc750 there
  (`origprobe_o2.json`: "unable to intercept function at 005BC750"), so the probe hooks the call site 0x005ba9cb. 0x005ba7f0 ran
  1305 times. Its first call has p = 0x040dee18, [p+0x78] = **0x1e8** and [p+0xa8] = **0**. The 0x005bc750 call site runs
  **once**, on that first call, and [p+0x78] = 0x68 after. 0x005baa60: 0 calls. So the reference also calls 0x005bc750 with a
  NULL [p+0xa8] on its first audio tick, and only the patch keeps it alive.
- Change: `alias 005bc750 PortTop_BootPatch_005bc750 Match/PortTop_BootPatchAudioCom.cpp` (state/audio/rules.tsv), a body that
  returns 0 at entry, knob path only (MASHED_STANDALONE TU, ORIGTOP-ONLY). Precedent: the fix_fopen contract in
  Match/PortTop_CrtStdio.cpp:123. The generated BINDINGS.tsv row says `matched` for it, which is the binder's word for any existing
  exe body. The body is the boot-patch contract, not the C4 source. Not hand-edited (RULE 3).
- **For L0 (RULE 16, technical):** this binds a boot-patch contract in place of a byte-matched body on the knob path. Recommended:
  keep it. It matches the reference install and ref1, and the matched body faults on the same NULL the stock original faults on.

## 5. Object build and binder

| check | result |
|---|---|
| `mashed_lock.py status` before each build and arm | free or another row's game run HELD; no PRIORITY-HOLD / SOLO |
| test-slot `--status` / C: free | slots free; C: 59 GB free at start, 138 GB later (no build or arm under 25 GB) |
| VS2022 builds r8a..r8e | rc 0 each; rva-lint NEW=0 each (r8e: 680 findings, all allowlisted) |
| object builds r8a..r8e (MASHED_DDKOBJ=1) | rc 0 each. Stacked tree vs run-57 head build: r8a/r8b 2477/2588, r8c 2478/2589 (+0x005bc750 IDENTICAL), DIFFERENT new none |
| **r8e (merged tree) vs the head's train build** (drain 3, `D:/MashedWT/mtrain_data/20261201_123433/build.log`, a41e9603c: IDENTICAL 2493/2608, DIFFERENT 89) | **IDENTICAL 2497/2612, DIFFERENT 89; DIFFERENT new none, gone none; skip:provisional new none, gone none** (`cmp_head8e.txt`). No listed unit -> 100% neighbour fell back to its VS2022 body. The 4 units DIFFERENT against the run-57 build (0x0053e5d0, 0x00564310, 0x005672c0, 0x005749b0) are DIFFERENT in the head's own train build too (`cmp_head8d_train.txt`) |
| binder after the merge | write / sync / bindings audio + bulk, refs raceload: 0 files changed (generated outputs consistent) |
| binder selftest | first run on the merged tree **FAIL 2** (bulk listing: 0x004a3907 and the totals not named in moved.tsv); after the 2 moved.tsv lines **PASS**; after round 4 **PASS** (`bind_selftest8.txt`, `bind_selftest8c.txt`) |
| audio plan | head of row: bind 465 reuse 88 stop 73 -> round 4: bind 468 reuse 92 stop 70 (`bind_steps8.txt`) |
| RULE 9 (sources included by TUs this branch changes) | **match 3** (0x00466b50, 0x005b9f30, 0x00472820: match.py --bytes BYTE-IDENTICAL, relocheck OK; wrapper `#define` targets changed only), **replay-C4 0**, admitted 0, **provisional 3** (0x0045d7a0 52.6%, 0x0045dd60 78.7%, 0x005ba7f0 62.2%; relocheck BAD), other: MashedCrt_finite_004a3907 (forwards to the PROVISIONAL_RWC lift), PortTop_BootPatch_005bc750 (boot-patch contract). 0x005bc750's matched source is no longer included (alias) |
| prov_drop.py (dry run) | PROVISIONAL.tsv rows 1008, DROP 0 (99 DROP lines, all PROVISIONAL_RWC.tsv, not this row's) |
| `git show HEAD:re/match/PROVISIONAL.tsv \| cut -f1 \| sort \| uniq -d` | prints nothing |
| promotions | none (no new C4; no `re/promotions/` file) |

## 6. RO arm RO_ROAUDINIT-pr1, object build, merged tree (b5)

exit 0, 600 ticks, 7 s (`ro_b5_selftests.txt`). portstate-image PASS 0/8, OT_CODEPTR image 123 written / 0 refused, [REPLAY] init
66 checks 0 failed, OT_AUDIOINIT PASS 0/12, OT_TIMER PASS 0/5990 (0x004926c0 calls 0: the ROAUDINIT stack runs audio init, not
the audio tick), [TRACE] PASS 0/33294, [REPLAY] PASS 0/666.
- G2: `[0x00604604]` at record 0 = 0x00000004 (signed 4) on ref1 and on the run (`dword_00604604_b5.txt`).
- Block compare vs ref1 (`firstdiv_b5.md`): first divergent record 0, 104 counted blocks, 78 raw words; NEW blocks
  **IDENTICAL-FOR-N 17 of 600, first 0x00898c00 at record 17**, unchanged from REACH-7 (frontend/HUD record table, not this row's).

## 7. Not done (listed)

- The replay compare with the audio tick live: the RO stack does not set MASHED_OT_AUDIOTICK, so the 3 new provisional bodies are
  not compared tick by tick against ref1. [UNCERTAIN] line in re/orchestrator/UNCERTAIN_REGISTER.md (REACH-8 P3 bodies).
- Which bodies ran, by count: not traced. 0x0045d7a0 ran (round 1 stopped in its callee 0x00472820). 0x005ba7f0 ran (round 3
  faulted in the callee it calls). 0x0045dd60: not measured.
- 0x005baa60 (named stop, flag bits & 7 branch of 0x005ba7f0) and the case-3/7 stops of 0x00466b50 (0x00463640, 0x0045e990,
  0x0045efe0, 0x00464ca0): not reached in 600 frames, not bound. equiv pre-check: 0x0045e990 **EQUIV** (admissible with no decision
  row when reached), 0x00463640 / 0x0045efe0 / 0x00464ca0 NOT-PROVEN.
- REACH-7's carried `--watch-write` read vs write on 0x006350cc / 0x006350fc: not worked (register line stays).
- First NEW block 0x00898c00 at record 17: not this row's RVAs, not worked.

## 8. Frida

frida-<hash> folders in %LOCALAPPDATA%\Temp: 149 before the first harness run (`frida_before8.txt`). Another session cleaned
between runs (43). This row's runs (catch_av8 x2, orig_probe8 x3) left **5** new folders. **Deleted 5**, only those named by the
before/after diff. 43 at the end.

## 9. Files

Committed: this RESULT; `re/match/s27/005ba7f0.c` (rewritten); PROVISIONAL.tsv rows 0x0045d7a0 / 0x0045dd60 / 0x005ba7f0;
state/audio rules + generated outputs; `Match/PortTop_CrtMath.cpp` (_finite), `Match/PortTop_BootPatchAudioCom.cpp`, the
exe_sources.rsp line; bulk regenerated outputs + moved.tsv lines; BINDINGS.tsv rows; one UNCERTAIN_REGISTER line; helpers and small
outputs in `verify/roaudinit_20261201/` (`*8*.py`, `equiv*`, `plan_audio8*.txt`, `bind_steps8.txt`, `cmp_head8*.txt`,
`av_vs8c2.json`, `origprobe_o2.json`, `origprobe_o3.json`, `knob_b_summary8.txt`, `ro_b5_selftests.txt`, `firstdiv_b5.md`).

Raw (`D:/MashedWT/RO-AUDIOINIT-45D460-REACH-8_data/`, full sha256 in `sha256.txt` there), first 16 hex:

| file | sha256 |
|---|---|
| buildr8a_vs / _ddk.log | 22a4e157fa76445a / d2db06fb9a5e9a6b |
| buildr8b_vs / _ddk.log | 7944afe828c14b20 / 70d79c819512b1c4 |
| buildr8c_vs / _ddk.log | 3815550b0b9e851d / e278c7e0f0173050 |
| buildr8d_vs / _ddk.log (merged tree, round 3) | aaeb6b77cc7f39fe / e080a3615fc424d5 |
| buildr8e_vs / _ddk.log (merged tree, round 4) | 897b963f7da88f7f / dc45ae43688d0835 |
| b1..b5 arms_knob.out | c0a447778e0d7eed / 638a31ad204fbff9 / 1f07a73cbc59399f / 0899e6d623f79312 / d59a59e561ca65fe |
| vs_init_audio.log / ddk_init_audio.log (b5) | ef03e6fc3264f2fd / 09ab03e799b48910 |
| b5/roarm.out / b5/ro/RO_ROAUDINIT-pr1.log | 9c9a3659855cdba2 / 421a5cf2f05eec57 |
| meta.json / ticks.bin / ckpt00.data.bin (b5) | dc60ab9ef06ed6d5 / 3bc6aa534c85022b / 3dbd6da0a9d119ae |
| b5/fd_ref1_pr1.txt | 64c721c6e69414ad |
| bind_selftest8.txt / prov_drop8.txt / dis_005b9f30_005bac00.txt | bc6deeb24b4afb1d / 88547deb37e2cec8 / 22866f86ccf7de73 |
