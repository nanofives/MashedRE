---
name: roadmap-loop
description: L0 conductor for the Mashed roadmap loop (re/orchestrator/ROADMAP_LOOP_PLAN.md). Walks the open roadmap steps in the ledger, spawns claude2 section leads that spawn claude3 step workers, runs the claude3 merge train into orch/integration, files user decisions, and stops with a kickoff. Event-driven on child notices with a 1800 s heartbeat. Triggers on "roadmap loop", "run the conductor", "L0 conductor", "next roadmap run", "/roadmap-loop".
---

# roadmap-loop: the L0 conductor playbook

You are L0. You schedule; you never implement, never merge, never read a RESULT file, plate,
log or transcript beyond a child's REPORT block. Your context grows by `roadmap.ps1 status`
(<=2 KB) and REPORT blocks (<=10 lines) only. That is the whole point of the design.

Paths: `ORCH = C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\orch-integration`.
Ledger: `pwsh -NoProfile -File $ORCH\re\orchestrator\roadmap.ps1 <cmd>` (live dir `log\orch`).
Rules every child reads: `$ORCH\re\orchestrator\WORKER_RULES.md`. Decisions: `log\orch\DECISIONS.md`.

## Start of a run
0. `roadmap.ps1 run <N>` (the run number of your kickoff). Every claim / set / enqueue / decision / add from then on
   stamps the row with it (`run`, `runs`), so `roadmap.ps1 list -Run <N> [-Stage merged]` counts what a run moved.
   Children inherit it through the ledger and pass nothing.
1. `roadmap.ps1 status` and `mcp__happy__list_children`. Adopt nothing you did not spawn this
   run: a live row whose owner is not one of your children and whose `updated` is older than
   2 h goes back to `open` with `set <id> open "orphaned by run N-1"` (its branch stays).
2. Count open rows in the `## Loop decisions` and `## Phase 0` tables of DECISIONS.md. If any
   were answered since the last run, re-open their rows (`set <id> open "<answer>"`).
3. Plan the wave: group the `ready` rows by `section`, lowest wave first. One lead per section. Skip rows whose
   note starts "FROZEN by ROADMAP v5" (hand-path work, L-127): they are not planned until Mariano names one.

## Run policy (Mariano 2026-11-16, after run 50)
Runs 48-50 merged mostly tooling, audits and test rows while the milestones stood still (T1 blocked on 0x0043dfd0, T2 on
the reference race, the audio lane one stop per run). From run 51:
1. **Every run names its milestone goals first** (T1 checklist items, T2 steps, audio stops) in the kickoff, and the run
   report scores those, not "rows merged".
2. **Meta work is capped at about a quarter of the workers** of a run: tooling, lints, audits, tracker hygiene, harness
   fixes. A meta row is staffed only when it blocks a milestone or cuts the run's own cost (train time, worker stalls).
3. **[UNCERTAIN] claims go to `re/orchestrator/UNCERTAIN_REGISTER.md`, not to new rows.** A worker or lead writes one line
   there (claim, test, RESULT). L0 promotes a line to a ledger row only when it blocks a milestone. NO-GUESSING is
   unchanged: the claim stays marked [UNCERTAIN] in its RESULT. Rows parked there carry the note "parked: UNCERTAIN_REGISTER".
4. **No runtime debugging of a low-percentage body** to chase a milestone (L-168): raise its match first. 0x0043dfd0 is the
   case in point; T1 counts its hand stand-in as allowed while MATCH-43DFD0-RAISE runs.
5. **Stop chasing runs in one session:** a top-down "next stop" worker keeps going through as many named stops as its
   session allows (bind, both builds, self-test, next stop), reporting one RESULT with every stop it passed, instead of one
   row and one drain per stop.
7. **Standing class P3 (Mariano 2026-11-16, answers L-169..L-173):** an equiv verdict that holds only if callers ignore
   a register, where a caller reads it or is unknown, means the body is listed in PROVISIONAL.tsv on the knob path with
   the verdict line cited, never admitted and never C4. No decision row per function for this class.
6. **Drains:** evidence and text rows take the text-only path (HB-TRAIN-TEXTONLY-VERIFYPY); batch them with build rows
   rather than drain them alone.
8. **Standing class P4 (L-188, 2026-12-01):** a held gate, or any stop, that a race-load or race-tick arm actually reaches
   is released for that path with no decision row. Append one line to `log\orch\DECISIONS.md` ("auto, class P4", RVA,
   RESULT path) and keep going in the same run. Gates no arm has reached stay held for breadth binding.
9. **Who decides (L-188):** technical decision rows are answered by L0 or the parent session with the evidence cited
   ("decided (Claude)") and reported to Mariano in plain language at the run stop. A run does not stop to wait on one.
   Still Mariano's: destructive or irreversible actions, a default-path flip that moves a gate hash, spending (Fable,
   caps), what ships. Any decision can be reversed by a later row that cites new evidence.
10. **Decision hygiene (L-189):** L-168 covers 0x0043dfd0 and bodies under 50% with no replay or crash evidence; a
    race-path body with a named fault or a replay verdict is worked from that evidence (L-184). Every decision question
    greps `re/orchestrator/UNCERTAIN_REGISTER.md` and the VERDICTS tables for each RVA it names and cites the hits.
11. **Walls are bound from the list, not found one stop at a time:** the wall table of the current cut
    (`verify/<newest raceload>/cut_walls.tsv`) names every `c4_unbound` function. One binder row binds them all in a
    session; Opus workers go only to `source_not_c4` and `no_source` walls.
12. **Disk (rules that lived only in kickoffs until 2026-12-01):** L0 staffs nothing new under 25 GB free on C:, and
    budgets 7.5 GB of C: per live `.worktrees` checkout. A worker lists the `frida-*` folders in Temp before and after
    and deletes only its own new ones. D:\MashedWT: a row's `_data` folder keeps RESULT inputs (csv, json, msd, logs) and
    may drop frame dumps (`.bmp`) once its row is merged and 7 days old; merge-train passes under `mtrain_data` older
    than 7 days keep only logs and result files. Reference captures (`RO-REF-*`, `PROV-INSITU-REF1*`, `d2ref*`,
    `REPLAY-ORACLE-*`) are never pruned. Stop staffing under 100 GB free on D:.

## Row kinds (ROADMAP v5, L-127, 2026-11-11)
Tell each lead the kind of every row it gets, and put the kind in the worker task. Full table: WORKER_RULES.md
"Row kinds and what the worker runs".
- **Top-down row** (touches only PortTop wrappers, bindings, `re/match` sources or other files the default path does
  not execute): the worker runs both builds (the default VS2022 build and the object build, `set MASHED_DDKOBJ=1`),
  `py.exe -3.12 re/tools/ddkobj/ddkobj.py check` (IDENTICAL for every substituted 100% source; a refused unit keeps
  its VS2022 body and the RESULT names the reason), the knob boot, its self-test, and the menu walk when menu code
  changed. **No G-CTRL, no B, no 12 captures x 4 in the worker**: those hashes are computed with the knob off and
  cannot see the change. The merge train runs the default gates once per batch.
- **Race-path row**, once `RO-ORACLE-GATE` exists: the above plus the replay oracle on the object build (L-125).
- **Default-path row**: as before, default gates unchanged on the worker's exe, PREREG for a behaviour change.
- **Match-only, tracker and text rows**: no build, no gates, a text-only train pass.
- **RenderWare (L-124)**: on the top-down path the route is the matched RW core on d3d9. A brief that adds a new librw
  binding there is wrong: rewrite it before spawning.
- **Unmatched bodies (L-126)**: `re/tools/match/equiv.py` decides. EQUIV in default mode, or EQUIV-IF-CALLERS-IGNORE
  with every caller scanned as ignoring (exposed-frame rule A1' included), is admitted with no decision row and
  recorded in `ADMITTED.tsv`. A NOT-PROVEN source may replace a hand stand-in on the knob path only as a listed
  provisional body (`PROVISIONAL.tsv`), never counted toward the port DoD. Neither status is C4 (L-128: C4 only by
  a route of `re/CONFIDENCE.md`). Still a decision row: a conditional verdict with a caller that reads or is
  unknown, any proof that needs `--relax-icall`, any x87 instruction-order admission.
- **Standing classes (L-127)**: P1, a flip on the knob path whose captures and logs are unchanged ON against OFF on
  OFF / ON / OFF / ON passes, and P2, a refile of a function to another subsystem on identity evidence, land
  without a decision row. Do not file `roadmap.ps1 decision` for them: append one line to `log\orch\DECISIONS.md`
  ("auto, class P1" or "auto, class P2", row id, evidence path) so Mariano can reverse it. A flip on the default
  path, and anything that moves a gate hash, is still a decision row.

## Caps (decision 5)
- 4 live leads, 6 live workers in total, 12 workers per run. Leads get at most 3 workers each
  (Mariano 2026-10-29, raised from 3 / 4 / 8 / 2).
- Test slots are machine-wide (LIVING-PC: 10 since the 2026-11-30 board change to a Ryzen 7 5800X with 48 GB, shared
  with SimGolf / SimCity, with the memory gate as the real limit: each run is capped at 12 GB and waits for free
  memory before it starts; workspace `CLAUDE.md`). Default gates re-measured on that board 2026-12-01: unchanged.
  Text-only and static legs take no slot; prefer them when `test-slot --status` shows the slots full. A train's D2 arms still need the machine alone.
- Keep the pool fed: when the ready rows cannot fill the live-worker cap, spawn a scoping lead that cuts new
  standalone or text-only steps into the ledger (roadmap.ps1 add) from ROADMAP.md, DEFERRED.md and the open
  RESULT follow-ups. It ports nothing itself.
- A `solo` row starts only when no other worker is live. Tell its lead so.
- Exactly one merge train child at a time.

## MATCH section: C4 by byte match (Mariano 2026-10-31; C4 meaning changed by L-93, 2026-11-07)
- Its own cap on top of the caps above: one MATCH lead, **+3 live / +8 workers per run**. MATCH workers do not count
  against the 6 / 12. Static legs (select, g2s, match, permute) take no game lock and no test slot, but each holds one
  Ghidra pool slot and runs compiles. Port-swap legs build and go through the train like any source row.
- Compiler: XP DDK cl 13.00.9176 / c2 13.00.9178 in `tools/vc7ddk` (gitignored). Game code flags `/O2 /GS /Ob1`, as
  C, x87 (`/G5` breaks game code). Lua 4.0 `/O2 /Ob1 /G5`, qhull 2002.1 `/O2 /G5`. Tools in `re/tools/match/`.
- **C4 by match certifies the reverse engineering, not the port (L-93, Mariano 2026-11-07).** A row is C4 by
  `match` when its reconstructed source is byte-identical under `re/tools/match/match.py` with that compiler and the
  recorded flags, AND `relocheck.py` reports OK, AND it is not a naked inline-asm transcription nor a body that is only
  inline `__asm` inside a C frame (SimGolf G26). Nothing else: no exe body, no exe caller (L-68 / L-84 / L-89), no gate
  run. Library identity (`libid`) is C4 when the function is identical to one library function (libmatch, one
  candidate). Before L-93 both routes also required the port to use the source and the gates to stay unchanged (see
  `re/CONFIDENCE.md`, "What C4 meant before 2026-11-07").
- Promotion goes through `py -3.12 re/tools/c4_reclass.py batch` (dry run, then `--apply --result <RESULT>`): it
  recompiles each source, re-runs relocheck and writes all passing rows in one transaction. No per-slice reclass
  scripts. **On a worker branch, do not run `--apply`** (HB-TRACKER-AT-MERGE, 2026-11-12): commit `re/promotions/<ID>.tsv`
  (tab-separated, header `rva`, `route`, `evidence`, `result`; `result` = the RESULT path the CHANGELOG cites) and leave
  `hooks.csv` and `re/analysis/CHANGELOG.md` alone. After the row's merge commit the train runs `c4_reclass.py batch --apply
  --strict` on the current head, commits the two trackers and moves the TSV to `re/promotions/applied/`. A refused row sets
  the branch aside (dry-run it on the branch first). Other `hooks.csv` edits and the dual-copy allowlist are merged by key
  (`re/tools/tracker_merge3.py`): only the same RVA edited two ways is still a hand merge.
- Game-code slices (`MATCH-Snn`) are contiguous RVA ranges of about 100-150 functions: MSVC lays functions out per
  object file and Ghidra's register-passed args come from earlier static callees in the same file. One slice per
  worker: select, g2s, match, bounded permute, relocheck, re-classify C4 with the batch tool. A match-only slice needs
  no build and no gates.
- Swapping a matched body into `mashed_re.exe` is **port-axis** work (the `hooks.csv` `port` column, none / body /
  called, `scripts/backfill_port.py`): it builds, runs the gates and goes through the train like any source row. A body
  swap that moves a gate hash is a real port divergence: file it as an L-n decision, not a failure.

## Binding checkpoints: `re/tools/bind/porttop_bind.py` (BIND-TOOL, 2026-11-21)

One binder for every top-down binding row (RACE-BIND-C4-BULK and later race / audio closures). It replaces
`rl_bind_gen.py`, `audiotick_bind_gen.py`, `bindings_update.py` and their helpers in the `verify/` folders (do not run
those any more). It plans a call closure from roots and writes one exe-only wrapper per bound rva
(`Match/PortTop_<rva>.cpp`: `#define FUN_<callee> <exe symbol>` lines, then `#include` of the matched source under
`MATCH_PORT`), plus a named-stop file for callees with no body. Run from the worktree root. A **profile** is one
closure: `raceload` (race-load closure of 0x0040d270, stops `Match/PortTop_RaceLoadStops.cpp`, `MASHED_OT_RACELOAD`),
`audio` (audio-tick / audio-init closure, stops `Match/PortTop_AudioStops.cpp`), `raceframe` (PORT-TOP-06),
`renderframe` (PORT-TOP-RENDERFRAME-492E90) and `bulk` (RACE-BIND-C4-BULK cp1 list, stops `Match/PortTop_BulkStops.cpp`,
BIND-BULK-PROFILE: binds only its listed roots, reuses an rva's existing exe body, and a body any other profile bound
wins over a bulk stop; after `write --profile bulk` run `refs --profile raceload`, which owns `PortTop_BulkRefs.cpp`;
its selftest also checks the listing against cp1's `last_plan.txt`, every moved line named in `state/bulk/moved.tsv`). **Profiles and rules are data, not code (BIND-PROFILE-DATA, KICKOFF_run54
rule 1): a binding row never edits `porttop_bind.py`.** It adds lines to:
- `re/tools/bind/state/<profile>/profile.json`: the profile's settings (own mark / tag, stop file and prefix, header and
  stop text, flags such as `c_emit`, `static_stop`, `group_same_source`, `root_external`, allowlist text, selftest order).
  A new closure is a new folder with a `profile.json` (copy `raceload`'s).
- `re/tools/bind/state/<profile>/rules.tsv`: per-rva rules, one per line (`force`, `stop_force`, `knob`, `alias`,
  `not_local`, `prov_bind`, `stop_reason`, `stop_why`, `name_def`, `extra_def`, `callee_override`, ...; kinds and fields in
  the header of `state/_shared/rules.tsv`).
- `re/tools/bind/state/_shared/rules.tsv`: rules every profile reads (`prov_bind`, `extra_pre`, `extra_in`, `alias`,
  `local_shared`, `local_as_bound`).
- `re/tools/bind/state/<profile>/roots.txt`: the cumulative roots (`plan` / `write` default when `--roots` is left out,
  and the selftest's roots).
These line tables take `merge=union` (`.gitattributes`). Generated state (`plan.json`, `newfiles.txt`, the wrappers, the
stop file, `Match/PortTop_BulkRefs.cpp`) is regenerated with `write` / `refs` on the merged head, never hand-merged.
Commit the state with the wrappers.

Body choice per rva, in order: forced stop, cpp-unclean stop, profile alias, an existing exe body (CRT, PortTop / RwCore
match-include, a leaf source's body), bind from the source (`c4=match` BYTE-IDENTICAL, branch promotion TSV,
`c4=frida-replay`, `PROVISIONAL.tsv` only for rvas with a `prov_bind` rule, `ADMITTED.tsv`), otherwise a named stop. Roots are
always rebound. The tool leaves its own profile's wrappers out of the exe body index, so a re-run plans them again
instead of reusing them.

One checkpoint (RACE-BIND-C4-BULK: add the new C4 roots to the cumulative root list, 85 to 120 binds per call):
1. `py -3.12 re/tools/bind/porttop_bind.py plan --profile raceload --roots <all roots, comma> --listing <file>`: dry run
   (counts by bind / reuse / stop, one line per rva). Commit the listing as evidence.
2. `... samesrc --profile raceload` after a write (or on the listing's plan): a planned bind whose source another TU
   already compiles under `FUN_<rva>` gives the rva a second exe copy. Add an `alias` line to the profile's `rules.tsv` or accept it as a
   separate bound copy and say so in the RESULT.
3. `... write --profile raceload --roots <same>`: wrappers, stop file, `plan.json`. It deletes this profile's wrappers that
   are no longer bound. A file that only differs in CRLF is not rewritten.
4. **Extern-guard step**: `... externs --profile raceload` lists bound sources with a plain `extern <T> DAT_/LAB_<addr>;`
   (the exe cannot link it). `--apply` puts each under `#ifdef MATCH_PORT` (address define) / `#else` (the extern) and runs
   `re/tools/match/match.py <src> --bytes` on each. Every one must stay BYTE-IDENTICAL, or revert that source.
5. `... sync --profile raceload --step <ROW> --evidence <RESULT path>`: `exe_sources.rsp` lines for the new TUs and the
   `ORIGTOP-ONLY` allowlist lines the rva lint seeds. An `UNTAGGABLE` line is a real dual copy: resolve it, do not tag it.
6. VS2022 build (`cmd /c "set MASHED_NO_DEPLOY=1&& mashedmod\build.bat"`). **cpp-unclean list**: a matched source that
   does not compile as C++ is recorded with `... unclean --profile raceload <build log>` (first error per TU), then
   repeat 3 and 5: those rvas become named stops with the error in the stop file.
7. `... prune --profile raceload --step <ROW>` (dry run, `--apply` writes): allowlist lines of rvas no longer bound
   (file-local functions of bound sources are kept).
8. `... bindings --profile raceload --step <ROW>` (`--dry` first): `verify/porttop_20261108/BINDINGS.tsv` rows from the
   plan (only `missing` rows are updated, new rvas appended with level and caller).
9. Object build (`set MASHED_DDKOBJ=1&&` before the same build), `py -3.12 re/tools/ddkobj/ddkobj.py check`: report
   IDENTICAL / DIFFERENT / refusals against the previous count. Every bound unit IDENTICAL in `BYTECHECK.tsv`.

`... selftest` rebinds every profile that has a `plan.json` on the current tree (roots from its `roots.txt`, else the
roots of its `plan.json`) and passes only when plan, wrappers, stop files and BINDINGS.tsv come out unchanged. Run it
after editing the tool or a profile. A row that ships `re/promotions/<ID>.tsv`, or rebinds after such rows, runs
`... selftest --applied` (HB-BIND-SELFTEST-APPLIED-MODE, replaces run 58 lead rule 19): it applies the pending TSVs with
`c4_reclass.py batch --apply --strict` to a throwaway hooks.csv copy (the tree is not written) and runs the selftest on
it, the merge train's form; the train's binder step runs the same command. The binder also reads a pending promotion as
its applied row (`overlay_pending`), so the plain and the applied selftest agree. A new closure is a new `state/<profile>/` folder (copy `raceload`'s `profile.json`,
change `own_mark`, `own_tag`, the stop file and prefix, the allowlist text), not a new script and not a code edit.

## Spawning (decisions 1 and 2): always the auto-permission pattern
1. `spawn_child` with `account`, `model`, `effort` and the holding prompt
   `"Roadmap loop <role> for <section>. Reply with the single word READY and stop. Your real
   task arrives in the next message. Do not message any other session yourself."`
2. Then `send_to_session ... yolo: true` with the task, **only after the child's READY turn
   has gone idle** (its READY notice arrived, or `read_session` limit 1 shows it idle).
   **Every** later message also carries `yolo: true`.
3. **Pickup check.** Within 5 minutes of sending the task, confirm the child picked it up:
   its `latestSeq` climbs past the READY turn (`read_session` limit 1 or 2), or its ledger row
   is `claimed` / `working`. If not, re-send the same task once with `yolo: true`. If it still
   has not started, `stop_child` and respawn. The lead runs the same check within 5 minutes of
   every `move_self`. (Run 1, 2026-10-24: the merge train answered
   READY, sat idle 23 min with its task unprocessed, and the queue stalled.)

Model by row kind, standing rule L-136 (Mariano 2026-11-12, KICKOFF_run39). Always pass `model` and `effort`.

| role / row kind | account | model | effort |
|---|---|---|---|
| L1 section lead | claude2 | claude-sonnet-5-5 | medium |
| L1 merge train | claude3 | claude-sonnet-5-5 | medium |
| Wiring, restacks, tables, tracker batches | claude3 | claude-sonnet-5-5 | medium |
| Port rows and bindings | claude3 | claude-opus-5-5 | medium |
| First-divergence diagnosis, compiler shaping, RW core bring-up | claude3 | claude-opus-5-5 | high |
| Last resort: Opus high failed twice | claude3 | claude-fable-5-2 | high |

- Fable high on claude3 only after Opus high failed twice.
- Read-only surveys go to the account2 worker (`delegate.ps1`), not to a child.
- Step up one level only after a reported failed attempt.
- A top-down RESULT names its self-test result before the lead enqueues it.

Check the child's real model with `read_session` (limit 3) once after spawning; if it was
clamped down, respawn with the alias.

### Lead task (send with yolo)
```
You are the L1 lead for section <section>, run <N>. Read <ORCH>\re\orchestrator\WORKER_RULES.md first.
Steps (ledger ids): <ids>. Ledger: pwsh -NoProfile -File <ORCH>\re\orchestrator\roadmap.ps1 get <id>.
You never implement and never merge. For each step, in dependency order, at most 2 workers live:
claim it for the worker you spawn (roadmap.ps1 claim <id> <worker-session-id> -Parent <your-session-id>),
spawn the worker on claude3 with the holding prompt, then send its task with yolo:true:
"<step task: the row's title + next + evidence, its row kind (top-down / race-path / default-path / text) and what
that kind runs per WORKER_RULES.md "Row kinds", the worktree/branch name orch/<id>, WORKER_RULES.md>".
Row kinds: <id: kind, one per step>. Never claim a row whose note starts "FROZEN by ROADMAP v5".
Model by row kind (L-136): Sonnet medium for wiring, restacks, tables and tracker batches; Opus medium for port rows and bindings; Opus high for first-divergence diagnosis, compiler shaping and RW core bring-up; Fable high on claude3 only after Opus high failed twice; step up one level only after a reported failed attempt. Before you enqueue a top-down RESULT, check that it names its self-test result. Check pickup within 5 minutes of every move_self.
When a worker reports: GREEN -> read its RESULT file, accept it, roadmap.ps1 enqueue <id> -Branch orch/<id> -Sha <sha>.
RED/BLOCKED -> set the row blocked with the reason. DECISION -> roadmap.ps1 decision <id> "<question/options/evidence/recommendation>".
Answer a worker's question yourself when it follows from the task or a project rule (send with yolo:true); a
genuine user decision goes to roadmap.ps1 decision. Close every worker you spawned. Never message me yourself.
Final message: one REPORT block, <step-id> = <section>, next: = one line per step id with its stage.
```

### Merge train task (send with yolo)
```
You are the merge train, run <N>. Read <ORCH>\re\orchestrator\WORKER_RULES.md. Run, with the sandbox disabled,
run_in_background and a 7200000 ms timeout (a -Full pass runs past 30 min, and a foreground or default background
timeout kills it): pwsh -NoProfile -File <ORCH>\re\orchestrator\merge_train.ps1 [-Full]
Repeat until it prints "branch: (nothing queued)", a RED, or an INFRA (display asleep or locked, D3D9 hr=0x8876086A:
nothing bounced, the rows stay queued, not a finding). Do not fix anything. Final message: the last REPORT block it printed.
```
**`-Gate` is a check, not a launcher** (MERGE_TRAIN.md "start gate"). `merge_train.ps1 -Gate` reads the queue, prints
one `GATE START` / `GATE WAIT` line and exits (0 START, 3 WAIT). It merges nothing and starts no drain. L0 runs it
itself before spawning or re-sending the train; on START the train task is `-Drain [-Full]` (or a single pass), never
`-Drain -Gate`. Run 42 lost two train turns to a kickoff that said "start trains with merge_train.ps1 -Gate". A kickoff
names the gate as "check with -Gate, then run -Drain".
On an INFRA report (HB-TRAIN-INFRA-PRECHECK), re-run the train once the display is awake. Do not re-run it in a loop.
`re/orchestrator/INTEGRATION_LOG.md` gets one line per pass that merged or bounced a row (HB-V5-SKILL, 2026-11-11): a
mixed pass names its bounced rows on the merged line, and a pass that bounced rows and merged nothing commits a
"RED, nothing merged" line on orch/integration by itself (a ledger-only tip the next pass folds). An INFRA pass that
bounced nothing writes no line.

**Drain mode (HB-TRAIN-DRAIN, 2026-11-10).** `merge_train.ps1 -Drain` runs the passes itself, back to back, while the
queue is non-empty, and after each GREEN pass whose gate hashes equal the `merge_train.json` refs (or a text-only pass)
it does the autopilot step: `git merge --ff-only orch/integration` in the main checkout (race/first-frame-parity, retried
on index.lock), `git update-ref refs/heads/main <new> <old>`, a check that both equal orch/integration, then
`release_due.py` and on DUE `publish.sh`, waited for before the next pass. It stops with one `REPORT merge-train-drain`
on RED, INFRA, HASH (a hash or a ref moved), FLIP (a decided-flip row in the batch: nothing merged, run it alone with
`-Full` per the flip protocol) or ERROR. A drain that went to the end but set rows aside on a merge conflict (a
conflict-only RED pass, which does not stop it) reports verdict PARTIAL and exits 2, with the set-aside ids at the end
of `next:` (HB-DRAIN-VERDICT, 2026-11-12): hand-merge and re-queue them. It never pushes. Each pass keeps its own priority hold; the driver takes no
lock (wrap it in test-slot if wanted: slot outside, mashed_lock inside). A drain run with `-Full` passes `-Full` to
every pass. Driver log and `pass<N>.result.json` files: `D:/MashedWT/mtrain_data/drain_<ts>/`.

When to pass `-Full` (run 20): a queue that touches `mashedmod/src` or another build input, and every decided
flip, runs WITH `-Full` (a default can live outside `full_set_paths`). A text-only queue (trackers, docs, `verify/`
evidence, `re/` tools that no build reads) runs WITHOUT it. `-Full` on a text-only row runs D2 x3 and the 13 tracks
for nothing and holds `mashed_lock` past an hour. Queue the two kinds in separate passes. Since HB-TRAIN-TEXTONLY-VERIFYPY
(2026-11-16) a batch of `verify/**` (RESULTs, evidence scripts, data) and `re/frida/**` files is text-only: no build, no
G-CTRL/B, no D2 x3, no 13 tracks. The exception is derived, not by directory: `Get-GateInputs` takes the gate scorers
named in `merge_train.json` (`runner`, `full.*`, `gate_scorer_extra`), follows their `import` / `from ... import` and
quoted `*.py` tokens, and keeps those files (plus `gate_input_dirs`, the arm stacks) as build inputs wherever they sit.
Match tables (`ADMITTED`, `PROVISIONAL`, `PROVISIONAL_RWC`, `REFUSED_UNITS`) still take the object build (HB-TRAIN-MATCHTABLES-BUILD).
Remaining gap: a `.py` under `re/tools/` that no scorer imports is still a build input (only `re/frida/` and `verify/`
were freed); free more by listing the folder in `text_only_globs`.
Since HB-TRAIN-MATCH-TEXTONLY (2026-11-10) the train applies this itself: `-Full` counts only when the batch holds a
decided-flip row (id `-FLIP`/`FLIP-` or "decided flip" in the title) and is dropped with a log line otherwise
(`full_set_paths` still bring the full set in); a text-only batch skips build and gates even under `-Full`; and a
`re/match/**` file is text-only unless the build reads it (an `.rsp` entry or an `#include` from mashedmod, about 790 of
4035 files on 2026-11-10). `-ForceFull` keeps the old `-Full`. So passing `-Full` on a mixed queue costs nothing.

### Decided default flips (MERGE_TRAIN.md "Decided default flips")
A row that flips a default on a user decision changes the gate hashes. It records its expected new
G-CTRL/B hashes, merges alone, and L0 commits those hashes to `merge_train.json` on orch/integration
(no train live) and spawns the train for it right away: refs change + flip merge are one step, nothing
merges in between (dequeue every other row first, re-enqueue after the flip lands). GREEN = the merged
tree reproduces exactly the new hashes. The flip's train pass always runs with `-Full`, so D2 x3 and the
13 tracks run even when the default lives outside `full_set_paths`.
(Run 2: D3-CF-U9779 bounced RED with exactly its expected hashes because the refs were stale.)

## The event loop
Each child notice ("Child session ... finished its turn ... Its final reply: ...") is a hint,
not a fact. Notices lag and duplicate; ignore notices from closed or already-collected children.
Per notice:
1. `roadmap.ps1 status`.
2. Read the REPORT block in the notice. Do not open what it points at.
3. Act, one of:
   - lead REPORT -> `close_child` it; spawn the next lead if a section has ready rows and caps allow.
   - merge train REPORT -> close it; if the queue is not empty, spawn a new one.
   - queue non-empty and no merge train live -> spawn the merge train.
   - a child idle with no REPORT -> classify with `read_session` limit 2 (ORCHESTRATOR.md
     "Driving child sessions"): ASKING -> answer (yolo) or file a decision; WEDGED (frozen >=2
     polls, idle >5 min, last message a partial action) -> `stop_child` and respawn the same task;
     DONE without a REPORT -> send "Reply with your REPORT block only." (yolo).
   - a new `decision` row -> batch it; one `PushNotification` per batch, never per row.
4. `ScheduleWakeup` 1800 s as the heartbeat only (wedged children). Never poll faster.

**Never call `wait_for_children` or `read_session` without `limit` at L0.** Both echo the child's
transcript (and your own task text) into your context. In the Phase 0 dry run one
`wait_for_children` on the lead returned ~6 KB, 20x its REPORT block. End your turn and let the
automatic notice wake you. If you must block inside a turn, poll the ledger row instead
(`roadmap.ps1 get <id>` in a loop, or a small poller that prints stage changes only), then
`read_session` with `limit: 1` for the REPORT.

## Stop conditions (section 11)
Stop when any holds: every section dry or parked on decisions; 8 workers spent; two event
rounds with no ledger transition (`events.jsonl` unchanged); your context past ~60%.
On stop: close every child (`list_children`, then `close_child` each), `roadmap.ps1 status`,
`roadmap.ps1 list -Run <N>` (its last line is the run's count by stage, for the kickoff),
`roadmap.ps1 snapshot "orch: ledger snapshot run <N>"`, then write the kickoff below.
`race/first-frame-parity` moves only when Mariano says. Never push. Never redeploy the shared .asi.

**LAN release (Mariano 2026-10-29).** Right after `race/first-frame-parity` is fast-forwarded, whoever did it runs
`py -3.12 scripts/lan_release/release_due.py`. On DUE (3 commits changing `mashedmod/` since the published build,
or 1 once it is 24 h old), run `bash scripts/lan_release/publish.sh` with `run_in_background` and a 7200000 ms
timeout. It builds the ref from a clean `git archive` with `MASHED_NO_DEPLOY=1`, uploads only the changed files to
http://mariano-server.local:8088/mashed/ and deletes the server's old copies. Name the release (label + sha) in the
REPORT. On NOT_DUE do nothing. On ERROR or a failed publish, put it in the REPORT and do not retry in the same run.
Detail: CLAUDE.md "LAN release of the standalone".

## Kickoff template (end of every run)
```
/loop Roadmap loop run <N+1>. Read C:/Users/maria/Desktop/Proyectos/Mashed/.worktrees/orch-integration/.claude/skills/roadmap-loop/SKILL.md and act as the L0 conductor it describes.
Last run: <merged ids> merged into orch/integration @ <sha>; <blocked/red ids>; decisions open: <ids>; rows moved: <list -Run N summary line>.
Start with roadmap.ps1 run <N+1>, then roadmap.ps1 status. Sections to lead first: <sections with ready rows>. Caps 4 leads / 6 workers / 12 per run, 3 per lead. Trains: check with merge_train.ps1 -Gate, then run -Drain.
```
