not met: bound in the RACE-BIND-61 stack, no build or arm on this branch (first step answered: YES, all 104 load calls of 0x004c52f0 run inside the piz progress callback 0x00429290; source work in progress)

# RESULT RACE-TICK-SRC-004C52F0 (run 61, 2026-12-02)

Worker cmx6cs4rs0fglmk1d92esm9hm (claude3, Opus 5.5 high), lead G2 (cmx6boold04svmk1drnt5qcqs). Branch
`orch/RACE-TICK-SRC-004C52F0` from `5d850fb38`, worktree `D:\MashedWT\RACE-TICK-SRC-004C52F0`. Row kind: race-path,
top-down. RVA owned: 0x004c52f0 only.

## 1. First step: is 0x004c52f0 called from the piz progress callback 0x00429290 on ref1? YES (measured)

**Answer: yes. Every one of the 104 race-load calls of 0x004c52f0 (warp -> race anchor) runs inside FUN_00429290,**
through the chain 0x00429290 -> 0x00429240 -> 0x00428d30 -> 0x00401ee0 -> 0x00401da0 -> 0x004c1480 -> 0x004c52f0,
one 0x004c52f0 call per callback call. So **REPLAY-PIZ-PROGRESS-CB-429290 and this row are one piece of work: the
follow-up is "call the original progress callback per piz read", not a mask.** On the port, 0x004c52f0's 104 load calls
are missing for the same reason the 104 callback-chain clock calls are missing
(verify/raceload_20261202/loadlen/RESULT_T2-LOADLEN-3-VS-108.md @ 0c2025552, section 3: the port's piz reader never calls
the callback that `PortTop_PizFs_SetIdle_004b6560` records). Raising 0x004c52f0's source does not add those 104 calls.
Its 10 window calls and 90225 calls in 600 ticks (census aa1257f50) are race-tick calls, outside the callback.

### Static path (Ghidra, Mashed_pool11, read only)
`graph_call_paths 0x00429290 -> 0x004c52f0` (max depth 10) gives exactly one path:
0x00429290 -> 0x00429240 -> 0x00428d30 -> 0x00401ee0 -> 0x00401da0 -> 0x004c1480 -> 0x004c52f0.
0x004c52f0 has 12 caller functions and 0x004c1480 has 43, so the static path alone does not decide the runtime caller.
The arm below does.

### The arm (c1): ordered call log of the seven chain functions on the original
- Script: `verify/raceload_20261202/src_004c52f0/cb_chain_census.py` = the ref1 recipe of
  `verify/raceload_20261202/census_norow/norow_census.py` (aa1257f50) with this row's root, data folder and lock label, and
  `--prov-count` / `--prov-rlog` over the seven chain functions (detorig.js ordered native log: rlog index, return address,
  thread id, first stack argument per call; no JS per call).
- Launch: `test-slot py -3.12 verify/raceload_20261202/src_004c52f0/cb_chain_census.py c1 30` (test-slot outside,
  mashed_lock inside, label RACE-TICK-SRC-004C52F0). Exe `D:\MashedWT\RACE-TICK-SRC-004C52F0_root\original\MASHED.exe` (the
  patched original), root made with `scripts/mashedwt_cleanup.py prep` (original\ plus original\mashed_image.bin, sha256
  81CC7775...AFCD8, rule 15). Capacity: the T2-RACETICK-CENSUS census (verify/census_20261116/census_T2-RACETICK-CENSUS.tsv,
  9172afaf3, sha256 2b4601dfadc8...f4aa91) gives 0x00401ee0, 0x00401da0, 0x00428d30, 0x004c1480 and 0x004c52f0 no boot or
  menu calls, so the 200000-record log could not fill before the load (it held 930 records at the anchor).
- Result: detorig rc 0, `prov install 14 sites, 0 failed`, `prov rows 7 executed 7`, warp at N=3524, race anchor N=3632
  **dn_warp=108** (ref1: 108), 21 checkpoints, 0 lines matching trap / stop / crash / exception / access violation in c1.log.
  Rule 29 (code trap) and rule 21 (ROAUDINIT knobs) govern port-exe knob arms; c1 runs the original MASHED.exe under detorig
  with counters and the ordered log only (0 bodies), so neither applies. This is a census arm, not a load / frame / tick result.
- Reader: `py -3.12 verify/raceload_20261202/src_004c52f0/chain_from_rlog.py D:/MashedWT/RACE-TICK-SRC-004C52F0_data/census/c1`,
  output committed as `verify/raceload_20261202/src_004c52f0/chain_c1.txt`.

### Measured (chain_c1.txt)
| function | window calls | return address (window) | inside |
|---|---|---|---|
| 0x00429290 | 104 | `0x004b6891` x97, `0x004b69e6` x7 | the piz read poll paths |
| 0x00429240 | 104 | `0x004292a9` x104 | 0x00429290 |
| 0x00428d30 | 104 | `0x0042926f` x104 | 0x00429240 |
| 0x00401ee0 | 104 | `0x00428ec2` x104 | 0x00428d30 |
| 0x00401da0 | 104 | `0x00401ef2` x104 | 0x00401ee0 |
| 0x004c1480 | 104 | `0x00401eca` x104 | 0x00401da0 |
| 0x004c52f0 | 104 | `0x004c1498` x104 | 0x004c1480 |

- The 728 window records (rlog indices 202..929) are 104 consecutive groups in the order 0x00429290, 0x00429240, ...,
  0x004c52f0 with nothing between them, all on one thread (19180). Each of the 104 0x004c52f0 calls walks back to a
  0x00429290 call with every return address inside its parent's body: 104 of 104, 0 not.
- 0x004c52f0 calls before the warp: 0 (census aa1257f50: calls_before_warp 0, calls_to_anchor 104; same here).
- Side result for UNCERTAIN_REGISTER (T2-LOADLEN-3-VS-108 section 2, "[UNCERTAIN] that the 97 group is exactly the poll loop at
  `0x004b688f` and the 7 group is a second caller ... through `0x004b305c`"): the callback's return address is `0x004b6891`
  (the instruction after the `call [0x7d3e5c]` at `0x004b688f`) for 97 calls and `0x004b69e6` for 7 calls. The 97 / 7 split
  of the callback calls is now measured. Which function holds `0x004b69e6` and its relation to `0x004b305c` is not read here.

Raw files (not committed, `D:\MashedWT\RACE-TICK-SRC-004C52F0_data\census\`), sha256 in `RAW_SHA256.txt` (this folder).

Frida temp: 9 frida-<hash> folders before the arm, 11 after. New: `frida-09f2ef65...9e16` (13:45:17, inside this arm's lock
window) deleted; `frida-cf09a323...6445` (13:46:17) was created one second after this arm released the lock, when
MATCH-RAISE-00487280 took it (mashed_lock status: HELD by MATCH-RAISE-00487280 since 13:46:16), so it is not this row's and was
left. Count deleted: 1.

## 2. Source (in progress)
