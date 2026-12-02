Verdict: the declared offset HIDES A REAL DIFFERENCE. 104 of ref1's 108 load clock calls are made inside the piz progress callback FUN_00429290, and the port never calls that callback. Its 0x00429240 leg writes 0x007f1010, a word the compare does not mask, and on ref1 that word is +1.750366 (about 105 x 1/60) higher at the first anchor-aligned record. That word is transient: from the next record on it holds a value that does not depend on the load. The port-side value at that record is not measured, because RO_RFWA-s2 has 0 records after the anchor.

# RESULT T2-LOADLEN-3-VS-108 (run 61, 2026-12-02)

Worker cmx6bromg05lhmk1dx1ysp93w, lead G2 (cmx6boold04svmk1drnt5qcqs). Branch `orch/T2-LOADLEN-3-VS-108` from `5d850fb38`,
worktree `D:\MashedWT\T2-LOADLEN-3-VS-108`. Row kind: evidence. This row changed no source, ran no build and no gates, booted no
game and ran no Frida harness. It only reads committed-run raw data. RVA owned: none.

Inputs (sha256 in `loadlen_census.txt`, this folder):
- ref1 = `D:/MashedWT/RO-REF-NAME_data/ref1` (detorig.py, `--read-wait --read-wait-rtfs`). `meta.json` `4c2d3d05...9b50`,
  `ticks.bin` `ff55f400...7bf2`, `calllog.bin` `2d47385d...2af7` (copied here as `ref1_calllog.bin`, same sha).
- port = RO_RFWA-s2 (RESULT_RESTACK-RUN60-END, committed at `43f79b020`; object build ddk_r1 `fdddaef5...92b0`):
  `D:/MashedWT/RESTACK-RUN60-END_data/arms/RO_RFWA-s2/meta.json` `bdf65573...fabd`, `ticks.bin` `5ca1adba...b3cf7`, arm log
  `RO_RFWA-s2.log` `bca605dd...8767` (the same shas as `verify/raceload_20261202/restack/RAW_SHA256.txt`). meta `code_trap` mode 1
  armed. Under rule 29 this arm is a **stop report** (2 stop lines after the anchor, RESULT_RESTACK-RUN60-END line 1). The load
  window (warp to anchor) has no stop or trap line, and that window is the only thing read here.
- Tool: `loadlen_census.py` (`bde2ab44...6561`), output `loadlen_census.txt` (`c5539d03...3cb1`):
  `py -3.12 verify/raceload_20261202/loadlen/loadlen_census.py D:/MashedWT/RO-REF-NAME_data/ref1 D:/MashedWT/RESTACK-RUN60-END_data/arms/RO_RFWA-s2`.

## 1. The two counts are different scopes (measured plus source)

| side | what N counts | warp N | anchor N | dn_warp | source |
|---|---|---|---|---|---|
| ref1 | every main-thread call through the IAT slots QPC `0x005cc0c4` and timeGetTime / GetTickCount `0x005cc2b4` / `0x005cc0c8` (detorig.js `SLOTS`, `qpcStub` / `tgtStub` `inc [N]`) | 3524 | 3632 | **108** | ref1 meta.json |
| port | QPC reads from the main thread whose return address is the call inside the matched `0x004950b0` body, plus the `0x005ab040` / `0x005aafb0` bodies under QPCWRAP (`PortTop_Replay.cpp` header items 1 and the `g_wrapCalls` counter. The arm log lines 78-80 show that QPCWRAP is on) | 3332 | 3335 | **3** | RO_RFWA-s2 meta.json, log lines 489-608 |

In both runs, warp and anchor fall in the same tick (300). Neither count moves virtual time inside that tick. ref1's cfg has
`qstep 0`, and its stub writes `Q` and adds `qstep`. The port's Q advances only at the tick from tick 1 on (`PortTop_Replay.cpp`
header item 1). So the +105 is a count of calls, not a clock offset. What matters is what runs around those calls.

## 2. The 108 iterations on ref1, by call site (measured, ref1 calllog.bin)

There are 108 records, all of kind 1 (QPC), N 3524..3631. The site comes from esp[0] (the return address) plus the `.text` dwords of a
14-dword stack scan. That is a scan, not an unwound backtrace.

| count | return address and stack frames | what it is |
|---|---|---|
| 97 | `0x005ab058` <- `0x005a6ea9` <- `0x005a60bf` <- `0x0045d414` <- `0x00429297` | QPC in `0x005ab040`, reached from FUN_00429290 (`0x00429292 call 0x45d3f0`, RESULT_RO-REF-FIXED-LOAD section 1) |
| 7 | the same chain, with `0x004b305c` also on the stack | the same callback chain. The stack also holds `0x004b305c` |
| 1 | `0x005ab058` <- `0x005c758e` <- `0x005b9cd2` <- `0x005a6d84` (N 3527) | QPC in `0x005ab040` outside the callback |
| 3 | `0x004950ce` (QPC in `0x004950b0`) <- `0x0040d280` (N 3524), `0x0040d3f6` (N 3630), `0x00492d36` (N 3631) | the matched `QpcTimeScaledTo3Mhz` callers. The port wraps exactly this site |

So **104 of the 108 are made inside the piz progress callback FUN_00429290**, 1 is the audio-side `0x005c758e` read, and 3 go
through `0x004950b0`. ref1's `rw_polls` is 190 at the anchor and 93 at tick 1 (meta `race`, `bootlen`). That leaves 97 forced
piz polls after tick 1, which equals the 97-record group. [UNCERTAIN] that the 97 group is exactly the poll loop at `0x004b688f`
and the 7 group is a second caller of the callback through `0x004b305c`. The return address `0x004b6891` is not inside the
14 scanned dwords, so the pairing rests on the count equality. A register line is added.

Exit condition of the loop (from the disassembly cited in RESULT_RO-REF-FIXED-LOAD section 1, not re-read here). FUN_004b67e0
issues ReadFile with an OVERLAPPED (`0x004b685d`). It then loops at `0x004b6873`: it calls the callback `[0x7d3e5c]` at `0x004b688f`,
then `GetOverlappedResult(.., bWait 0)` at `0x004b68a2`, and repeats while GetLastError is `0x3e4` (ERROR_IO_INCOMPLETE,
`0x004b68b0`). Under `--read-wait`, the first poll of every read waits, so each read costs exactly one callback. The anchor is the
first main-thread clock call that sees `DAT_00771968 == 3` (detorig.js `watch`). ref1 writes 3 at `0x00492a6c`, after
`call 0x0040d440` (RESULT_RO-CTL-WARP-N section 3).

## 3. What ends the port's wait early: there is no wait

- The port's piz reads are synchronous. `Piz/PizReader.cpp:40` `fopen`, `:54` `fread(data_, 1, data_size_, fp)` reads the whole
  archive at mount. There is no OVERLAPPED read and no poll loop, so no callback runs per read.
- `PortTop_PizFs_SetIdle_004b6560` (`Match/PortTop_00402750_Pieces.cpp:155-158`) stores the callback pointer and never calls
  it. The arm prints this at registration: `RO_RFWA-s2.log:163`, `[PIZ_FS] 0x004b6560 callback 001F99B0 arg 0 recorded (not
  called by the exe reader)`. Between the warp (`:493`) and the anchor (`:608`), the log has 10 piz mounts (training.piz x2, led,
  ai, perm) and every RW_FS read reports "from piz -> memory stream", which is the synchronous path.
- So the 104 callback-chain calls cannot happen on the port. The 1 call through `0x005c758e` is not counted by the port. The 3
  remaining calls equal the 3 port reads. [UNCERTAIN] that the port's 3 are the same three `0x004950b0` callers
  (`0x0040d280`, `0x0040d3f6`, `0x00492d36`). The port's qpclog stops at tick 2 (`PortTop_Replay.cpp` `QpcLog`, `g_tick >= 2`),
  so its per-site split in the load is not logged. A register line is added.

This answers the read-wait note at UNCERTAIN_REGISTER.md:38 (RO-REF-NAME, "exe read wait") with a measurement. Its test (an
exe replay arm with the trace clock count read against ref1's meta) is RO_RFWA-s2: port dn_warp 3 against 108. That is what the
note predicted: it cannot equal 108 by a read wait. The missing 105 are 104 callbacks plus 1 audio read.

## 4. Is the anchor-aligned offset safe? (measured on ref1, port side open)

The aligned compare (`re/frida/detorig_firstdiv.py` `align_to_anchor`) starts at the first record after the anchor tick. On ref1
that is index 300 (tick column 301). The record is taken at the tick boundary, before FUN_00493390's per-tick store at
`0x0049344b` (RESULT_RO-CTL-WARP-N section 3). So it still holds every value the load wrote.

Raw word `0x007f1010` (inside ref1's tick-raw range `0x007f0c00-0x007f1400`), from `loadlen_census.txt`:

| ref1 record | tick column | N | 0x007f1010 |
|---|---|---|---|
| 299 | 300 | 3523 | `0x42e160c8` (112.689026) |
| 300 (first aligned record) | 301 | 3641 | `0x42e4e0f8` (114.439392) |
| 301 | 302 | 3663 | `0x42e0c81f` (112.390862) |

- From record 299 to record 300 the word rises by **+1.750366**, which is 105.02 x 1/60. RESULT_RO-CTL-WARP-N section 3 names
  the writer: `fstp [0x7f1010]` at `0x004291cf` in FUN_00428d30, each +0.0166667 (`fadd [0x5cd694]`), with stack `0x0042926f`
  (FUN_00429240) <- `0x004292a9` (FUN_00429290). That is the callback the port does not call. [UNCERTAIN] the exact write
  count (105 by the value against 104 callback-chain calls by the log). It is not needed for the verdict. A watch run would settle it.
- Neither `re/frida/warp_normalize.tsv` nor `re/frida/replay_masks.tsv` covers `0x007f1010`. The span scan in this row found no
  row covering it. So the first aligned record compares it.
- From record 301 on, the value does not depend on the load length. `0x42e0c81f` is the value RESULT_RO-CTL-WARP-N measured in
  both w1 (110 calls) and w2 (109 calls).
- The other persistent words that depend on the load length on the original are masked. `0x007d7108` (+102 per extra load call,
  RESULT_RO-CTL-WARP-N section 3) is `MASK:renderware` (`warp_normalize.tsv:35`). The audio clock `0x007dca50`
  (`FUN_005a6ea0`, store `0x005a6f16`, and `0x005a6ea9` is the call in the 104-chain) sits inside `MASK:audio`
  `0x007dc948` +5816 (`warp_normalize.tsv:36`) and `0x007dca30` (`replay_masks.tsv`).

Consequence: on the first port arm that has records after the anchor, record tick' 1 of the aligned compare will show block
`0x007f1000` (`0x007f1010`) unless the port runs the progress callback once per read, as ref1 does under `--read-wait`. That is a
real port difference (a body the original runs about 104 times in the load), not an alignment artefact. Its visible effect in the
unmasked image ends after one record. [UNCERTAIN] the port-side value: RO_RFWA-s2 has 0 records after the anchor (port records
297-299 are pre-warp and hold `0x42e0d74f` at record 299). [UNCERTAIN] that the callback's other callees (`0x0045d3f0` audio
update, `0x004967e0` raw poll, the rest of `0x00429240` / `0x00428d30`) leave no other unmasked word that persists. The only
evidence is original against original at +1..+17 extra iterations (RESULT_RO-CTL-WARP-N: only blocks `0x007f1000` and
`0x007d7000` NEW, and `0x007f1000` clean by tick 600), not 0 against 104. Register lines are added for both.

## 5. Checks run

| check | result |
|---|---|
| `loadlen_census.py` over ref1 and RO_RFWA-s2 (output `loadlen_census.txt`) | 108 = 97 + 7 + 1 + 3 classified. Both dn_warp read from meta (108 / 3). `0x007f1010` read at records 297-302 (ref1) and 297-299 (port) |
| sha256 of the inputs against `restack/RAW_SHA256.txt` | equal (log, meta, ticks of RO_RFWA-s2) |
| span scan of `warp_normalize.tsv` + `replay_masks.tsv` for `0x007f1010`, `0x007d7108`, `0x007dca50`, `0x007719a4`, `0x00771998`, `0x0077199c` (inline, this session) | `0x007f1010` none. `0x007d7108` MASK:renderware. `0x007dca50` MASK:audio (2 rows). The other three are not covered (they carry boot k, not the load, RESULT_RO-CTL-WARP-N line 105) |
| grep of the port source for the callback and the reader | `PortTop_00402750_Pieces.cpp:155-158`, `Piz/PizReader.cpp:40,54` |
| arm log read, lines 160-163 and 486-613 of `RO_RFWA-s2.log` | the callback is recorded and not called. No stop or trap line between warp and anchor |
| builds, gates, ddkobj, game arms, Frida harness | none run (evidence row). No frida-<hash> folder listing was needed because no harness ran |

## 6. Unfinished scope (not implied)

- The port-side `0x007f1010` at the first aligned record, and the full aligned compare from tick' 2, wait for the first port arm
  with records after the anchor (the RACE-FRAME stop work).
- The per-site split of the port's 3 load clock reads (qpclog stops at tick 2).
- Whether the port should call the progress callback once per piz read (a source row, not this one). The register lines carry the
  tests.

## Evidence (committed in this folder)

`RESULT_T2-LOADLEN-3-VS-108.md`, `loadlen_census.py`, `loadlen_census.txt`, `ref1_calllog.bin` (`2d47385d...2af7`).
Register: 4 lines added to `re/orchestrator/UNCERTAIN_REGISTER.md` (T2-LOADLEN-3-VS-108 a-d).
