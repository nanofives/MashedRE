// Deterministic-original agent for MASHED.exe (PROMOTE-DETORIG-PILOT, 2026-11-01). Port of SimGolf's
// re/frida/js/scenario_det.js, cut down to what one pilot scenario needs. Driver: re/frida/detorig.py.
//
// Two runs of the same scenario on the original drift apart because the main thread reads real time:
// FUN_004950b0 (QueryPerformanceCounter rescaled to 3,000,000/s, IAT 0x005cc0c4) feeds the frame timer
// FUN_00493390, whose sample DAT_007f1030 (written at 0x00493459) is the race camera's sway input and so
// sets the phase-3 length; FUN_005ab040 reads QPC or timeGetTime (IAT 0x005cc2b4); GetTickCount
// (IAT 0x005cc0c8). Input lands in whichever frame happens to run. This agent makes the main thread's
// view of time a function of its own work:
//
//  1. VIRTUAL CLOCK. The three IAT slots point at native stubs. On the main thread (TEB+0x24 == MAIN)
//     timeGetTime / GetTickCount return T and advance T by cfg.step ms; QPC returns Q and advances Q by
//     cfg.qstep counts. Every main-thread clock call also increments N (the virtual timeline is N).
//     Other threads (audio, DirectShow) jump to the real API without entering JavaScript.
//  2. EVENTS ON N. When a main-thread clock call finds N >= due, the stub calls onDue (JavaScript, on
//     the main thread, which is blocked meanwhile). onDue runs every event whose N has come, in order:
//     the warp (selection globals, FUN_0040e480 slot activation, RNG pins, DAT_00771968 = 2), scripted
//     input changes, and checkpoints. A checkpoint reads .data + _rwdseg of MASHED.exe (the image's
//     whole writable range, 0x005ea000..0x00915008) and the two RNG states on the blocked main thread
//     and sends them to Python.
//  3. SCRIPTED INPUT. FUN_00497310(player, control) (the per-player control resolver, cdecl) is
//     replaced by a CModule that calls the original and, for player 0, returns the scripted value of
//     that control (default 0), so real keystrokes never reach player 0.
//  4. RNG PINS at the warp. CRT rand (0x005c229b) keeps its state at _getptd()+0x14 (_getptd =
//     0x004a8828, called here on the main thread); srand's only caller 0x004c0502 seeds it from
//     0x005c1dac. RenderWare's ring RNG FUN_00534870 is seeded by 0x005349b4..0x00534a74 with the
//     constant 0x9a319039 (0x00534a09), LCG 0x41c64e6d / 0x3039 over 31 dwords, then 0x136 draws
//     (0x00534a46); the menu consumes it a run-dependent number of times. Both are reset to fixed
//     states at the warp so the race starts from the same RNG state in every run.
//
// Config (prefixed by detorig.py as `const DETORIG_CFG = {...};`):
//   main            main thread id (owner of the game window)
//   t0, step        timeGetTime / GetTickCount start (ms) and ms per call
//   q0, qstep       QPC start and counts per call
//   warpAt          N (relative to install) at which the warp runs
//   scen            {track, mode, rule, car, team, cars}
//   input           [[dN, control, value], ...]  dN relative to the warp
//   ckpts           [dN, ...]  checkpoints relative to the warp
//   holdrand        CRT rand state written at the warp
//   witness         RVAs whose first code byte is reported (hook-live check)
//   negctl          negative control at the race anchor: 1 = +1 on the RW RNG word at the cursor, else a VA bumped by one
//   loadSleepMs     real ms slept in each main-thread clock call between the warp and phase 3 (load hold)
//   readWait        RO-REF-FIXED-LOAD: GetOverlappedResult from the piz poll loop (ret 0x004b68a4) waits (bWait 1), so each
//                   piz read costs one progress callback: fixed track-load length and boot count k (readWaitArm)
//   readWaitRtfs    with readWait, also the RtFS poll's GetOverlappedResult (ret 0x005510f5, FUN_00551090)
//   bootSleepMs     RO-REF-FIXED-LOAD: real ms slept per main-thread clock call until tick 1 (did not fix k, see the RESULT)
//   rebase          set T / Q at the race anchor to the values of an anchor at N = warpAt + 200
//   watch           [va, ...] (at most 2): hardware WRITE (cfg.watchMode 'rw': read or write) watchpoints on every thread from the race anchor on;
//                   each hit sends {kind:'watch', pc, bt, value, n} (pc = the instruction after the store)
//   callLog         log every main-thread clock call from the warp to the race anchor (PROMOTE-DETORIG-LOADHOLD):
//                   64 bytes per call = [N, kind (0 tgt, 1 qpc), esp[0..13]], sent with the race anchor
//   norm, normAt    [[va, width, value], ...] boot-counter pins (re/frida/warp_normalize.tsv, RO-WARP-NORMALIZE),
//                   written at 'warp', 'anchor' or 'both'
'use strict';
const CFG = DETORIG_CFG;
const IMG = 0x400000;
const M = Process.findModuleByName('MASHED.exe');
const ga = (va) => M.base.add(va - IMG);
const keep = [];
const K = (x) => { keep.push(x); return x; };

// ---------------------------------------------------------------- data block
// +0x00 T  +0x04 step  +0x08 due  +0x0c MAIN  +0x10 Qlo  +0x14 Qhi  +0x18 qstep  +0x1c onDue
// +0x20 tgt calls  +0x24 qpc calls  +0x28 forwarded  +0x30 N  +0x34 log on  +0x38 log index
const D = K(Memory.alloc(Process.pageSize));
const LOGCAP = 4096, LOGREC = 64;
const LOG = K(Memory.alloc(LOGCAP * LOGREC));
D.writeU32(CFG.t0 >>> 0);
D.add(4).writeU32(CFG.step >>> 0);
D.add(8).writeU32(0xffffffff);
D.add(0xc).writeU32(CFG.main >>> 0);
D.add(0x10).writeU32(CFG.q0 >>> 0);
D.add(0x14).writeU32(0);
D.add(0x18).writeU32(CFG.qstep >>> 0);
const N = () => D.add(0x30).readU32();
const setDue = (v) => D.add(8).writeU32(v >>> 0);

const CODE = K(Memory.alloc(Process.pageSize));
let codeOff = 0;
function emit(bytes) {
  const p = CODE.add(codeOff);
  Memory.patchCode(p, bytes.length, (w) => w.writeByteArray(bytes));
  codeOff = (codeOff + bytes.length + 15) & ~15;
  return p;
}
const u32 = (v) => { v = (typeof v === 'number') ? v >>> 0 : ptr(v).toUInt32(); return [v & 0xff, (v >>> 8) & 0xff, (v >>> 16) & 0xff, (v >>> 24) & 0xff]; };
const d = (off) => u32(D.add(off));
const CELLS = K(Memory.alloc(Process.pageSize));
let cellOff = 0;
function cell(v) { const c = CELLS.add(cellOff); cellOff += 4; c.writePointer(v); return c; }

// Call log (cfg.callLog): while [log on] != 0 and the index is below LOGCAP, record N, kind and 14 stack
// dwords from the stub's entry esp (esp[0] = the clock call's return address). Stack reads only.
function logBlock(kind) {
  const b = [0x83, 0x3d, ...d(0x34), 0x00, 0x74, 0x00];                       // cmp [logon],0; je skip
  const jeAt = b.length - 1;
  b.push(0x56, 0x57, 0x51,                                                     // push esi; push edi; push ecx
         0x8b, 0x3d, ...d(0x38), 0x81, 0xff, ...u32(LOGCAP), 0x73, 0x00);      // mov edi,[idx]; cmp edi,CAP; jae done
  const jaeAt = b.length - 1;
  b.push(0xff, 0x05, ...d(0x38), 0xc1, 0xe7, 0x06, 0x81, 0xc7, ...u32(LOG),  // inc [idx]; shl edi,6; add edi,LOG
         0x8b, 0x0d, ...d(0x30), 0x89, 0x0f, 0xc7, 0x47, 0x04, ...u32(kind),   // mov ecx,[N]; mov [edi],ecx; mov [edi+4],kind
         0x8d, 0x74, 0x24, 0x0c, 0x83, 0xc7, 0x08, 0xb9, 14, 0, 0, 0, 0xfc, 0xf3, 0xa5); // lea esi,[esp+12]; add edi,8; mov ecx,14; cld; rep movsd
  b[jaeAt] = b.length - (jaeAt + 1);
  b.push(0x59, 0x5f, 0x5e);                                                    // done: pop ecx; pop edi; pop esi
  b[jeAt] = b.length - (jeAt + 1);
  return b;                                                                    // skip:
}
// main-thread test with a rel32 jne (the log block makes the main-thread path longer than a rel8 reach)
function mainTest() { return [0x64, 0xa1, 0x24, 0, 0, 0, 0x3b, 0x05, ...d(0xc), 0x0f, 0x85, 0, 0, 0, 0]; }
function patchRel32(b, at) { const r = b.length - (at + 4); b[at] = r & 0xff; b[at + 1] = (r >>> 8) & 0xff; b[at + 2] = (r >>> 16) & 0xff; b[at + 3] = (r >>> 24) & 0xff; }

// timeGetTime / GetTickCount: stdcall, no args, value in eax.
function tgtStub(realCell) {
  const b = mainTest();                                                        // mov eax,fs:[24]; cmp eax,[MAIN]; jne real
  const jneAt = b.length - 4;
  b.push(...logBlock(0));
  b.push(0xa1, ...d(0), 0x8b, 0x0d, ...d(4), 0x01, 0x0d, ...d(0),              // mov eax,[T]; mov ecx,[step]; add [T],ecx
         0xff, 0x05, ...d(0x20), 0xff, 0x05, ...d(0x30),                         // inc [tgt]; inc [N]
         0x8b, 0x0d, ...d(0x30), 0x3b, 0x0d, ...d(8), 0x73, 0x01, 0xc3,          // mov ecx,[N]; cmp ecx,[due]; jae slow; ret
         0x50, 0xff, 0x15, ...d(0x1c), 0x58, 0xc3);                              // slow: push eax; call [onDue]; pop eax; ret
  patchRel32(b, jneAt);
  b.push(0xf0, 0xff, 0x05, ...d(0x28), 0xff, 0x25, ...u32(realCell));            // real: lock inc [fwd]; jmp [cell]
  return emit(b);
}
// QueryPerformanceCounter: stdcall (LARGE_INTEGER*), BOOL in eax.
function qpcStub(realCell) {
  const b = mainTest();
  const jneAt = b.length - 4;
  b.push(...logBlock(1));
  b.push(0x8b, 0x44, 0x24, 0x04,                                                 // mov eax,[esp+4]
         0x8b, 0x0d, ...d(0x10), 0x89, 0x08, 0x8b, 0x0d, ...d(0x14), 0x89, 0x48, 0x04, // *eax = Q
         0x8b, 0x0d, ...d(0x18), 0x01, 0x0d, ...d(0x10), 0x83, 0x15, ...d(0x14), 0x00, // Q += qstep
         0xff, 0x05, ...d(0x24), 0xff, 0x05, ...d(0x30),                         // inc [qpc]; inc [N]
         0x8b, 0x0d, ...d(0x30), 0x3b, 0x0d, ...d(8), 0x72, 0x06,                // mov ecx,[N]; cmp ecx,[due]; jb fast
         0xff, 0x15, ...d(0x1c),                                                 // call [onDue]
         0xb8, 1, 0, 0, 0, 0xc2, 0x04, 0x00);                                    // fast: mov eax,1; ret 4
  patchRel32(b, jneAt);
  b.push(0xf0, 0xff, 0x05, ...d(0x28), 0xff, 0x25, ...u32(realCell));
  return emit(b);
}

// ---------------------------------------------------------------- scripted input (CModule over FUN_00497310)
const CTL = K(Memory.alloc(64 * 4));            // scripted value per control for player 0
for (let i = 0; i < 64; i++) CTL.add(i * 4).writeS32(0);
const RESOLVER = ga(0x00497310);
const ORIG_CELL = K(Memory.alloc(8));
const ACTIVE = K(Memory.alloc(4));
ACTIVE.writeU32(0);
const setActive = (v) => ACTIVE.writeU32(v);
// RO-INPUT-RECORD (cfg.rec): the value FUN_00497310 returns for player 0 (the value the game consumes, scripted or
// not) is logged as one row (tick, control, value) whenever it differs from the previous return for that control.
// Native, no Interceptor: the logger sits in the replacement CModule. REC layout (u32): [0] on, [1] row count,
// [2] address of the tick counter (TK.st + 8), [3] overflow count, [4..67] last value per control, [68 + 3 * i] rows.
const REC_ROWS = 8192;
const REC = K(Memory.alloc((68 + 3 * REC_ROWS) * 4));
for (let i = 0; i < 68; i++) REC.add(i * 4).writeU32(0);
const cm = K(new CModule(`
  typedef int (*fn_t)(int, int);
  extern fn_t orig_cell;
  extern volatile int ctl[64];
  extern volatile int active;
  extern volatile unsigned int rec[];
  int repl(int p, int c) {
    int r = orig_cell(p, c);
    if (active && p == 0 && c >= 0 && c < 64) r = ctl[c];
    if (rec[0] && p == 0 && c >= 0 && c < 64 && (unsigned int)r != rec[4 + c]) {
      unsigned int n = rec[1];
      if (n < ${REC_ROWS}u) {
        unsigned int *row = (unsigned int *)&rec[68 + 3 * n];
        row[0] = *(const volatile unsigned int *)rec[2]; row[1] = (unsigned int)c; row[2] = (unsigned int)r;
        rec[1] = n + 1;
      } else rec[3]++;
      rec[4 + c] = (unsigned int)r;
    }
    return r;
  }
`, { orig_cell: ORIG_CELL, ctl: CTL, active: ACTIVE, rec: REC }));

// ---------------------------------------------------------------- events
const events = [];   // {n, s, fn}
let seq = 0, warpN = null, raceN = null, recAnchor = null;
function schedule(n, fn) { events.push({ n: n >>> 0, s: seq++, fn }); events.sort((a, b) => a.n - b.n || a.s - b.s); setDue(events.length ? events[0].n : 0xffffffff); }

const DATA_LO = 0x005ea000, DATA_HI = 0x00915008;   // .data (0x32a704) + _rwdseg (8), contiguous with padding
function rwRngPtr() {   // RenderWare RNG plugin block = *(0x007d3ff8) + *(0x007dc578)
  const g = ga(0x007d3ff8).readPointer();
  return g.add(ga(0x007dc578).readU32());
}
const getptd = new NativeFunction(ga(0x004a8828), 'pointer', [], 'mscdecl');
const rwDraw = new NativeFunction(ga(0x00534870), 'uint32', [], 'mscdecl');

function pinRngs() {
  const ptd = getptd();
  const before = ptd.add(0x14).readU32();
  ptd.add(0x14).writeU32(CFG.holdrand >>> 0);
  // reproduce 0x005349cf..0x00534a6d on the existing ring buffer
  const P = rwRngPtr();
  const buf = P.readPointer();
  const ringBefore = buf.readByteArray(0x7c);
  const cursBefore = [P.add(4).readU32(), P.add(8).readU32()];
  let v = 0x9a319039;
  buf.writeU32(v);
  for (let i = 1; i < 31; i++) { v = (Math.imul(v, 0x41c64e6d) + 0x3039) >>> 0; buf.add(i * 4).writeU32(v); }
  P.add(4).writeU32(buf.add(0xc).toUInt32());
  P.add(8).writeU32(buf.toUInt32());
  for (let i = 0; i < 0x136; i++) rwDraw();
  return { ptd: ptd.toString(), holdrand_before: before, rw_ring: buf.toString(), rw_cursors_before: cursBefore };
}

// Tick-clock pin (cfg.tick.pin, REPLAY-ORACLE-DESIGN): the frame timer's state was last written from the REAL clock
// before the install. Rewrite it from the virtual clock so the first virtual tick has a delta of one tick:
// DAT_007f1030 last sample and DAT_007f102c 1 s mark (FUN_00493390, stores 0x00493459 / 0x00493478) = the value
// FUN_004950b0 returns now ((Q * 3,000,000) / QPF, QPF = DAT_00771e70, re/match/s16/004950b0.c), DAT_00771984 drift
// = 0 (only FUN_00493390 references it, nondet_scan.txt), and FUN_00492e90's ms marks DAT_00771998 / DAT_0077199c
// = that value / 3000 (0x00492ecd: DAT_007719a0 = FUN_004950b0() / 3000).
function pinTimer() {
  const q = (BigInt(D.add(0x14).readU32()) << 32n) | BigInt(D.add(0x10).readU32());
  const qpf = BigInt(ga(0x00771e70).readU32()) | (BigInt(ga(0x00771e74).readU32()) << 32n);
  const v = Number(((q * 3000000n) / qpf) & 0xffffffffn) >>> 0;
  const before = [0x007f1030, 0x007f102c, 0x00771984, 0x00771998, 0x0077199c].map((a) => ga(a).readU32());
  ga(0x007f1030).writeU32(v); ga(0x007f102c).writeU32(v); ga(0x00771984).writeU32(0);
  ga(0x00771998).writeU32(Math.floor(v / 3000)); ga(0x0077199c).writeU32(Math.floor(v / 3000));
  return { v, before };
}

// Boot-counter normalisation (cfg.norm, RO-WARP-NORMALIZE): the PIN rows of re/frida/warp_normalize.tsv, expanded by
// detorig.py to [[va, width, value], ...]. Each is written on the main thread at the warp and/or at the race anchor
// (cfg.normAt). The writers and readers that justify each row are cited in the TSV.
function pinNorm(where) {
  if (!CFG.norm || !CFG.norm.length || !(CFG.normAt === 'both' || CFG.normAt === where)) return null;
  let changed = 0;
  const sample = [];
  for (const [va, w, v] of CFG.norm) {
    const p = ga(va);
    const old = w === 1 ? p.readU8() : (w === 2 ? p.readU16() : p.readU32());
    if (old !== (v >>> 0)) { changed++; if (sample.length < 8) sample.push([va.toString(16), old]); }
    if (w === 1) p.writeU8(v); else if (w === 2) p.writeU16(v); else p.writeU32(v >>> 0);
  }
  return { at: where, rows: CFG.norm.length, changed, sample };
}

// Audio thread off (cfg.audioOff = 'warp' | 'anchor', RO-AUDIO-ISOLATION). CreateThread (IAT 0x005cc0d0) has one
// caller, CRT __beginthread (0x005c2eca), whose one caller is the audio worker spawner FUN_005aef30 (DESIGN 1.5). So
// every thread whose Win32 start address lies inside MASHED.exe, other than the main thread, is a __beginthread
// worker. They are suspended (SuspendThread) at the chosen point and stay suspended until the process is killed.
// DirectShow / D3D / Frida threads start outside MASHED.exe and are left alone.
function audioOff(where) {
  if (CFG.audioOff !== where) return null;
  const k32 = Process.getModuleByName('kernel32.dll');
  const ntdll = Process.getModuleByName('ntdll.dll');
  const OpenThread = new NativeFunction(k32.getExportByName('OpenThread'), 'pointer', ['uint32', 'int', 'uint32'], 'stdcall');
  const SuspendThread = new NativeFunction(k32.getExportByName('SuspendThread'), 'uint32', ['pointer'], 'stdcall');
  const CloseHandle = new NativeFunction(k32.getExportByName('CloseHandle'), 'int', ['pointer'], 'stdcall');
  const NtQIT = new NativeFunction(ntdll.getExportByName('NtQueryInformationThread'), 'uint32', ['pointer', 'uint32', 'pointer', 'uint32', 'pointer'], 'stdcall');
  const lo = M.base.toUInt32() >>> 0, hi = (lo + M.size) >>> 0;
  const out = { suspended: [], other: [] };
  const buf = Memory.alloc(8);
  for (const t of Process.enumerateThreads()) {
    const h = OpenThread(0x0042, 0, t.id);          // THREAD_SUSPEND_RESUME | THREAD_QUERY_INFORMATION
    if (h.isNull()) { out.other.push([t.id, 'open failed']); continue; }
    buf.writeU32(0);
    NtQIT(h, 9, buf, 4, NULL);                      // ThreadQuerySetWin32StartAddress
    const sa = buf.readU32() >>> 0;
    if (t.id !== CFG.main && sa >= lo && sa < hi) {
      const prev = SuspendThread(h);
      out.suspended.push([t.id, '0x' + (sa - lo + IMG).toString(16), prev]);
    } else out.other.push([t.id, '0x' + sa.toString(16)]);
    CloseHandle(h);
  }
  return out;
}

function warp() {
  const s = CFG.scen;
  ga(0x0063ba7c).writeS32(s.track);   // TRACK_ENG
  ga(0x0067f17c).writeS32(s.track);   // TRACK_MENU
  ga(0x0067e9fc).writeS32(s.mode);
  ga(0x007f0fd0).writeS32(s.rule);
  ga(0x0067ea98).writeS32(s.car);
  ga(0x0067ea64).writeS32(s.team);
  const e480 = new NativeFunction(ga(0x0040e480), 'void', ['int', 'int'], 'mscdecl');
  // SOAK-P0: scenario field `slots` (4 states, default = the old [1, 2, 2, 2] shape cut at cars) feeds FUN_0040e480 per slot
  for (let k = 0; k < 4; k++) e480(k, s.slots ? s.slots[k] : (k === 0 ? 1 : (k < s.cars ? 2 : 0)));
  const pins = pinRngs();
  // PROV-INSITU (cfg.warpClock = K ticks): the virtual clock at the warp is the start value plus however many ticks the
  // menu ran since the install, and that count is not a function of N (the warp is scheduled on clock calls). Runs one
  // tick apart then pin the frame timer one 50,000-count step apart (0x007f102c / 0x007f1030), and the race reads it:
  // blocks 0x0068f400 / 0x006c2400 differ from tick 2 in every such run. Setting T and Q to fixed values here, before
  // pinTimer, makes the pinned timer the same in every run.
  if (TICK && TICK.pin && CFG.warpClock) {
    const k = BigInt(CFG.warpClock);
    const q = BigInt(CFG.q0) + k * BigInt(TICK.qtick);
    D.add(0x10).writeU32(Number(q & 0xffffffffn)); D.add(0x14).writeU32(Number(q >> 32n));
    D.writeU32((CFG.t0 + CFG.warpClock * TICK.ttick) >>> 0);
    pins.warpClock = { k: CFG.warpClock, q: q.toString() };
  }
  if (TICK && TICK.pin) pins.timer = pinTimer();
  const nw = pinNorm('warp');
  if (nw) pins.norm = nw;
  const ao = audioOff('warp');
  if (ao) pins.audioOff = ao;
  ga(0x00771968).writeU8(2);          // PHASE := load + spawn
  return pins;
}

// first code byte at each cfg.witness RVA (0xE9 = the .asi's inline JMP is live there)
function witness() { return (CFG.witness || []).map((va) => [va.toString(16), ga(va).readU8()]); }

function checkpoint(k) {
  const n = N();
  const blob = watchQuiet(() => ga(DATA_LO).readByteArray(DATA_HI - DATA_LO));   // rw watch: the agent's own read would trap
  // RO-FIRST-DIVERGENCE tick checkpoints can run before the CRT per-thread data or the RW globals exist (tick 0 = PE
  // entry): those fields are then null instead of throwing.
  const opt = (f) => { try { return f(); } catch (e) { return null; } };
  const ptd = opt(getptd);
  const P = opt(rwRngPtr);
  const info = {
    kind: 'ckpt', k, n, dn: n - raceN, dn_warp: n - warpN, tick: tickNow(),
    T: D.readU32(), Qlo: D.add(0x10).readU32(), Qhi: D.add(0x14).readU32(),
    tgt: D.add(0x20).readU32(), qpc: D.add(0x24).readU32(), fwd: D.add(0x28).readU32(),
    phase: ga(0x00771968).readU8(), clk_7f0ff0: ga(0x007f0ff0).readU32(), clk_7f0ff4: ga(0x007f0ff4).readU32(),
    frames_7f101c: ga(0x007f101c).readU32(), witness: witness(),
    holdrand: opt(() => ptd.add(0x14).readU32()),
    rw_ring: opt(() => Array.from(new Uint32Array(P.readPointer().readByteArray(0x7c)))),
    rw_cur: opt(() => [P.add(4).readU32() - P.readPointer().toUInt32(), P.add(8).readU32() - P.readPointer().toUInt32()]),
  };
  send(info, blob);
}

const onDue = K(new NativeCallback(() => {
  try {
    if (tevents.length) {   // RO-MENU-REPLAY tick events (the tick CModule set due = 0 at their tick)
      const t = tickNow();
      while (tevents.length && tevents[0].t <= t) { const e = tevents.shift(); e.fn(); }
      TK.st.add(12).writeU32(tevents.length ? tevents[0].t : 0);
    }
    const n = N();
    while (events.length && events[0].n <= n) { const e = events.shift(); e.fn(); }
    setDue(events.length ? events[0].n : 0xffffffff);
  } catch (e) {
    send({ kind: 'err', msg: 'onDue ' + e + ' ' + e.stack });
    setDue(0xffffffff);
  }
}, 'void', []));
D.add(0x1c).writePointer(onDue);

// ---------------------------------------------------------------- write watch (cfg.watch), port of scenario_launch.py's
// --watch-write: debug-register write watchpoints, armed on every thread at the race anchor (and at the install and the
// warp with cfg.watchFrom = 'install', RO-CTL-68BC0C). No code patch.
let watchHits = 0;
// rw watch only: run fn with this thread's debug-register slots cleared, then re-arm them (an agent read of a watched
// word would otherwise trap inside Frida's guarded read and throw).
function watchQuiet(fn) {
  // RO-FIRST-DIVERGENCE: also in 'w' mode, so the agent's own pins at the warp / anchor (pinTimer writes 0x007f1030) do
  // not trap inside the agent (o3 failed with 'single-step triggered at pinTimer'). Those writes are then not hits.
  if (!(CFG.watch && CFG.watch.length) || !watchArmed) return fn();
  const me = Process.getCurrentThreadId();
  const t = Process.enumerateThreads().find((x) => x.id === me);
  const addrs = CFG.watch.slice(0, 2).map((va) => ga(va));
  if (t) addrs.forEach((a, k) => { try { t.unsetHardwareWatchpoint(k); } catch (e) { } });
  try { return fn(); } finally { if (t) addrs.forEach((a, k) => { try { t.setHardwareWatchpoint(k, a, 4, CFG.watchMode === 'rw' ? 'rw' : 'w'); } catch (e) { } }); }
}
let watchArmed = false;
const watchPc = {};
function watchArm() {
  const addrs = (CFG.watch || []).slice(0, 2).map((va) => ga(va));
  if (!addrs.length) return 'no watch';
  Process.setExceptionHandler((det) => {
    if (det.type !== 'single-step' && det.type !== 'breakpoint') return CR_HANDLER ? CR_HANDLER(det) : false;
    try {
      const c = det.context;
      const pcs = '0x' + (c.pc.toUInt32() >>> 0).toString(16);
      const cnt = (watchPc[pcs] = (watchPc[pcs] || 0) + 1);
      // 'w' mode keeps the old behaviour (every hit up to 2000); 'rw' sends the first 4 hits per pc, then the count at 2^k
      const rw = CFG.watchMode === 'rw';
      if (rw && cnt > 4 && (cnt & (cnt - 1)) !== 0) { watchHits++; return true; }
      if (watchHits++ < 2000 || rw) {
        let bt = '';
        try { bt = Thread.backtrace(c, Backtracer.ACCURATE).slice(0, 12).map((p) => '0x' + (p.toUInt32() >>> 0).toString(16)).join('|'); } catch (e) { bt = 'bt-err'; }
        // RO-67F0B8-CALLER: cfg.watchStack = N also sends esp, ebp, a FUZZY backtrace and N raw dwords from esp, so the
        // caller chain can be resolved offline (call-before-return check) when the ACCURATE walk stops in FPO frames.
        let stk = null;
        if (CFG.watchStack) {
          stk = { esp: '0x' + (c.sp.toUInt32() >>> 0).toString(16), ebp: '0x' + (c.ebp.toUInt32() >>> 0).toString(16), fuzzy: '', words: [] };
          try { stk.fuzzy = Thread.backtrace(c, Backtracer.FUZZY).slice(0, 24).map((p) => '0x' + (p.toUInt32() >>> 0).toString(16)).join('|'); } catch (e) { stk.fuzzy = 'bt-err'; }
          try { for (let k = 0; k < CFG.watchStack; k++) stk.words.push((c.sp.add(4 * k).readU32() >>> 0).toString(16)); } catch (e) { stk.words.push('read-err'); }
        }
        send({ kind: 'watch', n: N(), tick: tickNow(), rec: TK ? TK.st.add(4).readU32() : null, cnt, mode: CFG.watchMode || 'w', tid: Process.getCurrentThreadId(), pc: '0x' + (c.pc.toUInt32() >>> 0).toString(16), bt,
               values: rw ? [] : addrs.map((a) => '0x' + a.readU32().toString(16)), ...(stk ? { stack: stk } : {}) });  // rw: a read here would re-trap
      }
    } catch (e) { /* keep running */ }
    return true;
  });
  if (CFG.watchMode === 'rw') Process.enumerateThreads().forEach((t) => { addrs.forEach((a, k) => { try { t.unsetHardwareWatchpoint(k); } catch (e) { } }); });
  const pre = addrs.map((a) => a.toString() + '=0x' + (a.readU32() >>> 0).toString(16)).join(',');  // read before arming (rw traps reads)
  let n = 0;
  Process.enumerateThreads().forEach((t) => {
    addrs.forEach((a, k) => { try { t.setHardwareWatchpoint(k, a, 4, CFG.watchMode === 'rw' ? 'rw' : 'w'); if (k === 0) n++; } catch (e) { } });
  });
  watchArmed = true;
  return 'watch armed (' + (CFG.watchMode || 'w') + ') on ' + n + ' threads: ' + pre;
}

// ---------------------------------------------------------------- tick clock + per-tick block hashes (REPLAY-ORACLE-DESIGN)
// cfg.tick = {va, qtick, ttick, cap, block}. A native listener (CModule onEnter, no JavaScript) on cfg.tick.va
// (FUN_00493390, the frame timer, entered once per main-loop iteration from FUN_00493480) advances the virtual
// clock by qtick QPC counts / ttick ms. With cfg.qstep = cfg.step = 0 the clock is then a function of the tick
// count only: every main-thread clock read inside one frame returns the same value, so neither the number of
// clock calls per frame nor the number of piz polls during the load can reach a clock-derived value.
// From the race anchor on (tst[0] = 1) the same listener hashes the writable image in cfg.tick.block-byte blocks
// (FNV-1a over dwords, a dword in [0x00995000, 0x30000000) with the low two bits clear is hashed as 0: the
// detorig.is_ptr heap rule), then appends the cfg.tick.raw ranges verbatim and stores [tick, N, hash per block] per tick, up to cfg.tick.cap ticks.
const TICK = CFG.tick || null;
let TK = null;
if (TICK) {
  const nw = (DATA_HI - DATA_LO) >>> 2;
  const bw = TICK.block >>> 2;
  const nblk = Math.ceil(nw / bw);
  const raw = (TICK.raw || []).map(([lo, hi]) => [lo, (hi - lo) >>> 2]);
  const rawW = raw.reduce((a, r) => a + r[1], 0);
  const recw = 2 + nblk + rawW;
  const rawCopy = raw.map(([lo, n]) => `  { const unsigned int *s = (const unsigned int *)0x${ga(lo).toString(16).replace('0x', '')}; for (i = 0; i < ${n}u; i++) rec[o++] = s[i]; }`).join(' ');
  const buf = K(Memory.alloc(TICK.cap * recw * 4));
  const st = K(Memory.alloc(64));
  for (let i = 0; i < 16; i++) st.add(i * 4).writeU32(0);
  // RO-MENU-REPLAY: tph[k] = the phase byte DAT_00771968 at tick record k (boot mode hashes from the first tick, so the
  // segments boot / menu / load / race are read from it), and tst[3] = the tick at which the next tick event is due:
  // when the counter reaches it, due := 0, so the next main-thread clock call (FUN_00493390's own FUN_004950b0 read,
  // the first clock call of the tick) enters onDue, which runs every tick event that has come (tickSchedule).
  const tph = K(Memory.alloc(TICK.cap + 16));
  const src = `
#include <gum/guminterceptor.h>
extern volatile unsigned int dblk[16];
extern volatile unsigned int tst[16];
extern unsigned int tbuf[];
extern unsigned char tph[];
void onEnter(GumInvocationContext *ic) {
  unsigned long long q = ((unsigned long long)dblk[5] << 32) | dblk[4];
  q += ${TICK.qtick >>> 0}u;
  dblk[4] = (unsigned int)q; dblk[5] = (unsigned int)(q >> 32);
  dblk[0] += ${TICK.ttick >>> 0}u;
  tst[2]++;
  if (tst[2] == 1 && tst[4]) { dblk[1] = 0; dblk[6] = 0; }   /* RO-MENU-REPLAY boot: per-call steps end at the first tick */
  if (tst[3] && tst[2] >= tst[3]) { dblk[2] = 0; tst[3] = 0; }
  if (!tst[0] || tst[1] >= ${TICK.cap >>> 0}u) return;
  tph[tst[1]] = *(const unsigned char *)0x${ga(0x00771968).toString(16).replace('0x', '')};
  unsigned int *rec = tbuf + tst[1] * ${recw}u;
  rec[0] = tst[2]; rec[1] = dblk[12];
  const unsigned int *p = (const unsigned int *)0x${ga(DATA_LO).toString(16).replace('0x', '')};
  unsigned int b, i, w = 0;
  for (b = 0; b < ${nblk}u; b++) {
    unsigned int h = 2166136261u;
    for (i = 0; i < ${bw}u && w < ${nw}u; i++, w++) {
      unsigned int v = p[w];
      if (v >= 0x00995000u && v < 0x30000000u && !(v & 3u)) v = 0;
      h = (h ^ v) * 16777619u;
    }
    rec[2 + b] = h;
  }
  { unsigned int o = 2 + ${nblk}u;
${rawCopy}
  }
  tst[1]++;
}
`;
  const cmT = K(new CModule(src, { dblk: D, tst: st, tbuf: buf, tph }));
  TK = { nblk, recw, buf, st, cm: cmT, tph };
}
const tickNow = () => (TK ? TK.st.add(8).readU32() : null);

// REPLAY-SIMRETURN-COMPARE-62 (cfg.simret = {va}, detorig.py --simret): ONE extra record, in the ticks.bin record format of
// the tick listener above ([tick, N, hash per block, raw words], same blocks, heap rule and raw ranges), taken at the
// RETURN of the first call of cfg.simret.va (default 0x004111c0, the race frame) entered after the race anchor, plus a
// full-image copy at that moment. A native listener (CModule onEnter / onLeave), attached at the race anchor, so ref1's
// boot, menu and load run with no listener there. sst: 0 armed, 1 done, 2 depth, 3 return address of the first call,
// 4 arg 0, 5 thread id, 6 calls entered after the anchor (first call only is recorded; nested calls counted by depth).
// rec[0] = the tick counter (tst[2]) and rec[1] = N (dblk[12]) at the return, the tick listener's own fields.
const SIMRET = (CFG.simret && TK) ? CFG.simret : null;
let SR = null;
if (SIMRET) {
  const nw = (DATA_HI - DATA_LO) >>> 2;
  const bw = TICK.block >>> 2;
  const nblk = TK.nblk, recw = TK.recw;
  const raw = (TICK.raw || []).map(([lo, hi]) => [lo, (hi - lo) >>> 2]);
  const rawCopy = raw.map(([lo, n]) => `  { const unsigned int *s = (const unsigned int *)0x${ga(lo).toString(16).replace('0x', '')}; for (i = 0; i < ${n}u; i++) rec[o++] = s[i]; }`).join(' ');
  const sbuf = K(Memory.alloc(recw * 4));
  const simg = K(Memory.alloc(nw * 4));
  const sst = K(Memory.alloc(64));
  for (let i = 0; i < 16; i++) sst.add(i * 4).writeU32(0);
  const src = `
#include <gum/guminterceptor.h>
extern volatile unsigned int dblk[16];
extern volatile unsigned int tst[16];
extern volatile unsigned int sst[16];
extern unsigned int sbuf[];
extern unsigned int simg[];
void onEnter(GumInvocationContext *ic) {
  if (!sst[0] || sst[1]) return;
  if (sst[2]++ == 0) {
    sst[6]++;
    sst[3] = (unsigned int)(gsize)gum_invocation_context_get_return_address(ic);
    sst[4] = (unsigned int)(gsize)gum_invocation_context_get_nth_argument(ic, 0);
    sst[5] = (unsigned int)gum_invocation_context_get_thread_id(ic);
  }
}
void onLeave(GumInvocationContext *ic) {
  if (!sst[0] || sst[1] || !sst[2]) return;
  if (--sst[2]) return;
  unsigned int *rec = sbuf;
  rec[0] = tst[2]; rec[1] = dblk[12];
  const unsigned int *p = (const unsigned int *)0x${ga(DATA_LO).toString(16).replace('0x', '')};
  unsigned int b, i, w = 0;
  for (b = 0; b < ${nblk}u; b++) {
    unsigned int h = 2166136261u;
    for (i = 0; i < ${bw}u && w < ${nw}u; i++, w++) {
      unsigned int v = p[w];
      if (v >= 0x00995000u && v < 0x30000000u && !(v & 3u)) v = 0;
      h = (h ^ v) * 16777619u;
    }
    rec[2 + b] = h;
  }
  { unsigned int o = 2 + ${nblk}u;
${rawCopy}
  }
  for (w = 0; w < ${nw}u; w++) simg[w] = p[w];
  sst[7] = *(const unsigned char *)0x${ga(0x00771968).toString(16).replace('0x', '')};
  sst[1] = 1;
}
`;
  const cmS = K(new CModule(src, { dblk: D, tst: TK.st, sst, sbuf, simg }));
  SR = { st: sst, buf: sbuf, img: simg, cm: cmS, recw, nblk, nw, va: SIMRET.va >>> 0, attached: false };
}
function simretArm() {   // at the race anchor, on the main thread
  if (!SR || SR.attached) return;
  try { keep.push(Interceptor.attach(ga(SR.va), SR.cm)); SR.attached = true; SR.st.writeU32(1); }
  catch (e) { send({ kind: 'err', msg: 'simret attach ' + e }); }
}
function simretDump() {
  if (!SR) return;
  const r = (i) => SR.st.add(i * 4).readU32();
  const done = r(1) === 1;
  const imgVa = (x) => (x ? '0x' + ((x - M.base.toUInt32() + IMG) >>> 0).toString(16) : null);
  const info = { kind: 'simret', va: '0x' + SR.va.toString(16), attached: SR.attached, done, depth: r(2),
                 ret: imgVa(r(3)), ret_raw: '0x' + r(3).toString(16), arg0: r(4), tid: r(5), calls: r(6), phase: r(7),
                 tick: done ? SR.buf.readU32() : null, n: done ? SR.buf.add(4).readU32() : null,
                 nblk: SR.nblk, recw: SR.recw, block: TICK.block, raw: TICK.raw || [] };
  send(info, done ? SR.buf.readByteArray(SR.recw * 4) : new ArrayBuffer(0));
  if (done) send({ kind: 'simret_img', tick: info.tick, n: info.n }, SR.img.readByteArray(SR.nw * 4));
}

// Tick events (RO-MENU-REPLAY): {t, s, fn} run on the main thread in the first clock call of tick t or later.
const tevents = [];
function tickSchedule(t, fn) {
  tevents.push({ t: t >>> 0, s: seq++, fn });
  tevents.sort((a, b) => a.t - b.t || a.s - b.s);
  TK.st.add(12).writeU32(tevents[0].t);
}
// Stale-field poison (cfg.poison, RO-STACKROW-READERS): the event ring 0x007ec9e4 (256 rows x 0x40, type word
// DAT_007e9de4[row]) is filled from 16 stack dwords per row, and each producer writes only some of them. At the entry
// of every ring consumer (FUN_00422ba0, FUN_0040be50, FUN_004648b0) a native listener overwrites, in every row, the
// fields that row's producer leaves unwritten, so a consumer that read one would see the poison:
//   type 3 (FUN_00469aa0, 0x00469cc8): dwords 10..15 (+0x28..+0x3c)      type 4 (FUN_00469df0): dword 15 (+0x3c)
//   type 8 (FUN_0047def0, 0x0047e5f1 / 0x0047e7b2): dwords 2..8 and 15
// mode 'pos' (positive control) also overwrites type-4 dword 9 (+0x24), which FUN_00469df0 writes and 0x00422e6a reads.
const POISON = CFG.poison || null;
let PZ = null;
if (POISON) {
  const st = K(Memory.alloc(16)); st.writeU32(0); st.add(4).writeU32(0);
  const src = `
#include <gum/guminterceptor.h>
extern volatile unsigned int pst[4];
void onEnter(GumInvocationContext *ic) {
  unsigned int *ring = (unsigned int *)0x${ga(0x007ec9e4).toString(16).replace('0x', '')};
  const unsigned int *typ = (const unsigned int *)0x${ga(0x007e9de4).toString(16).replace('0x', '')};
  unsigned int r, j, v = ${POISON.value >>> 0}u;
  if (!pst[0]) return;
  pst[1]++;
  for (r = 0; r < 256u; r++) {
    unsigned int *row = ring + r * 16u;
    unsigned int t = typ[r];
    if (t == 3u) { for (j = 10; j < 16; j++) row[j] = v; }
    else if (t == 4u) { row[15] = v; ${POISON.mode === 'pos' ? 'row[9] = v;' : ''} }
    else if (t == 8u) { for (j = 2; j < 9; j++) row[j] = v; row[15] = v; }
  }
}
`;
  const cmP = K(new CModule(src, { pst: st }));
  PZ = { st, cm: cmP, at: [0x00422ba0, 0x0040be50, 0x004648b0] };
}

function tickDump() {
  if (!TK) return;
  const n = TK.st.add(4).readU32();
  const recb = TK.recw * 4;
  const per = Math.max(1, Math.floor((4 << 20) / recb));
  for (let i = 0; i < n; i += per) {
    const m = Math.min(per, n - i);
    send({ kind: 'ticks', first: i, count: m, total: n, nblk: TK.nblk, recw: TK.recw, block: TICK.block, raw: TICK.raw || [],
           phases: i === 0 ? Array.from(new Uint8Array(TK.tph.readByteArray(n))) : undefined },
         TK.buf.add(i * recb).readByteArray(m * recb));
  }
}

// ---------------------------------------------------------------- PROV-INSITU
// cfg.prov.bodies (re/tools/prov/provlink.py): DDK objects of match sources, linked against the original image. At the
// warp each body is copied into executable memory behind a counting stub (`inc dword [cnt_i]` + `jmp body`), and an
// inline JMP rel32 is written at its RVA. cfg.prov.count: RVAs that only get a native call counter (Interceptor +
// CModule, no JS on the hot path), the census of which functions run in this scenario.
const PROV = CFG.prov || null;
let PV = null;
let PV_AT = null;
function provInstall() {
  if (!PROV) return null;
  const bodies = PROV.bodies || [], count = PROV.count || [];
  const nb = bodies.length + count.length;
  // counters and code on separate whole pages: a counter store on a code page costs a self-modifying-code clear per call
  const pg = (n) => Math.ceil(Math.max(n, 1) / Process.pageSize) * Process.pageSize;
  const cnt = K(Memory.alloc(pg(nb * 4 * 2)));   // [0..nb) live counters, [nb..2nb) snapshot at the anchor
  for (let i = 0; i < 2 * nb; i++) cnt.add(i * 4).writeU32(0);
  let total = 0;
  // PROV-WRITESET: cfg.prov.wlog = N makes each stub single-step (TF) the first N calls of its body, see wsInstall
  // PROV-WRITESET-SCENARIO: cfg.prov.wstride {rva: K} steps every K-th call (calls 1, K+1, 2K+1, ...) up to WL stepped
  // calls, so the sample spans the whole race instead of its first ticks. Absent = the first WL calls (as before).
  const WS_K = PROV.wstride || null;
  // cfg.prov.warm = 'anchor': no call is stepped before the race anchor (provSnap sets the arm word). Stepping during the
  // load shortened it (dn_warp 110 against 118 unstepped), so the stepped race was not the reference race.
  const WS_ARM = !!(WS_K && PROV.warm === 'anchor');
  const WL = PROV.wlog || 0, SZ = WL ? (WS_K ? 80 : 48) : 16;
  const kdw = (WL && WS_K) ? K(Memory.alloc(pg(bodies.length * 8 + 4))) : null;   // [2i] countdown to the next stepped call, [2i+1] stepped calls, [2n] arm word
  if (kdw) { kdw.add(bodies.length * 8).writeU32(WS_ARM ? 0 : 1); PV_ARM = kdw.add(bodies.length * 8); }
  const offs = bodies.map((b) => { const o = total; total += SZ + b.code.length / 2; total = (total + 15) & ~15; return o; });
  const mem = total ? K(Memory.alloc(pg(total))) : null;
  const installed = [];
  bodies.forEach((b, i) => {
    const stub = mem.add(offs[i]);
    const body = stub.add(SZ);
    const code = [];
    for (let k = 0; k < b.code.length; k += 2) code.push(parseInt(b.code.substr(k, 2), 16));
    const dv = new DataView(new ArrayBuffer(code.length)); code.forEach((x, k) => dv.setUint8(k, x));
    const base = body.toUInt32() >>> 0;
    for (const o of b.abs) dv.setUint32(o, (dv.getUint32(o, true) + base) >>> 0, true);
    for (const [o, t] of Object.entries(b.ext)) { const p = base + Number(o) + 4; dv.setInt32(Number(o), (t - p) | 0, true); }
    const ca = cnt.add(i * 4).toUInt32() >>> 0;
    const ent = base + b.entry;
    const le = (v) => [v & 0xff, (v >>> 8) & 0xff, (v >>> 16) & 0xff, (v >>> 24) & 0xff];
    const s = [0xff, 0x05, ...le(ca)];
    if (WL && WS_K) {   // dec [kd] ; jnz skip ; mov [kd], K ; cmp [ws], N ; jae skip ; inc [ws] ; pushfd ; or dword [esp], 0x100 ; popfd ; skip:
      const kv = Math.max(1, (WS_K[b.rva] || WS_K[b.rva.toLowerCase()] || 1) | 0);
      const kd = kdw.add(i * 8), ws = kdw.add(i * 8 + 4);
      kd.writeU32(1); ws.writeU32(0);
      const kda = kd.toUInt32() >>> 0, wsa = ws.toUInt32() >>> 0;
      const arma = PV_ARM.toUInt32() >>> 0;
      s.push(0x83, 0x3d, ...le(arma), 0x00, 0x74, 0x2d);   // cmp dword [arm], 0 ; je skip
      s.push(0xff, 0x0d, ...le(kda), 0x75, 0x25, 0xc7, 0x05, ...le(kda), ...le(kv),
             0x81, 0x3d, ...le(wsa), ...le(WL), 0x73, 0x0f, 0xff, 0x05, ...le(wsa), 0x9c, 0x81, 0x0c, 0x24, 0x00, 0x01, 0x00, 0x00, 0x9d);
    } else if (WL) {   // cmp [cnt], N+1 ; jae skip ; pushfd ; or dword [esp], 0x100 ; popfd ; skip:
      s.push(0x81, 0x3d, ...le(ca), ...le(WL + 1), 0x73, 0x09, 0x9c, 0x81, 0x0c, 0x24, 0x00, 0x01, 0x00, 0x00, 0x9d);
    }
    const jat = s.length;
    s.push(0xe9, 0, 0, 0, 0);
    const rj = (ent - ((stub.toUInt32() >>> 0) + jat + 5)) | 0;
    s.splice(jat + 1, 4, ...le(rj));
    while (s.length < SZ) s.push(0xcc);
    Memory.protect(stub, SZ + code.length, 'rwx');
    stub.writeByteArray(s);
    body.writeByteArray(dv.buffer);
    const site = ga(parseInt(b.rva, 16));
    const before = Array.from(new Uint8Array(site.readByteArray(5)));
    const rel = ((stub.toUInt32() >>> 0) - ((site.toUInt32() >>> 0) + 5)) | 0;
    Memory.patchCode(site, 5, (w) => { w.writeU8(0xe9); w.add(1).writeS32(rel); });
    const after = Array.from(new Uint8Array(site.readByteArray(5)));
    // install check: the site holds E9 to the stub, and the stub's jmp lands on the body entry
    const back = (site.toUInt32() >>> 0) + 5 + site.add(1).readS32();
    const land = (stub.toUInt32() >>> 0) + jat + 5 + stub.add(jat + 1).readS32();
    installed.push({ rva: b.rva, site_before: before.map((x) => x.toString(16)).join(' '), site_after: after.map((x) => x.toString(16)).join(' '),
                     jmp_ok: (back >>> 0) === (stub.toUInt32() >>> 0) && (land >>> 0) === (ent >>> 0), stub: stub.toString(), base: '0x' + (base >>> 0).toString(16), entry: '0x' + (ent >>> 0).toString(16), size: b.code.length / 2 });
  });
  let cm = null;
  if (count.length) {
    cm = K(new CModule(`
#include <gum/guminterceptor.h>
void onEnter(GumInvocationContext *ic) { unsigned int *c = GUM_IC_GET_FUNC_DATA(ic, unsigned int *); (*c)++; }
`));
    count.forEach((rva, j) => {
      const i = bodies.length + j;
      // T2-RACETICK-CENSUS (cfg.prov.probe): attach the bare onEnter pointer, a probe listener that does not replace the
      // return address (no leave trampoline, no per-thread invocation stack). The CModule object form is a call
      // listener: on the race tick every counted frame's return slot held a trampoline-page address (c10, r2, r3).
      try { Interceptor.attach(ga(parseInt(rva, 16)), PROV.probe ? cm.onEnter : cm, cnt.add(i * 4)); installed.push({ rva, count_only: true }); }
      catch (e) { installed.push({ rva, count_only: true, err: '' + e }); }
    });
  }
  // RACE-LOAD-RAND-COUNT-231 (cfg.prov.rlog): an ordered call log of the listed RVAs, native (call-listener CModule,
  // no JS per call). Record (u32 x4): rlog index, return address, thread id, first stack argument. rl[0] count,
  // rl[1] capacity; records from rl[4]. Calls past the capacity are counted, not stored.
  let RL = null;
  const rlog = PROV.rlog || [];
  if (rlog.length) {
    const cap = PROV.rlcap || 200000;
    const rl = K(Memory.alloc(pg(16 + cap * 16)));
    rl.writeU32(0); rl.add(4).writeU32(cap);
    const rcm = K(new CModule(`
#include <gum/guminterceptor.h>
extern unsigned int rl[];
extern unsigned int GetCurrentThreadId(void);
void onEnter(GumInvocationContext *ic) {
  unsigned int n = rl[0];
  if (n < rl[1]) {
    unsigned int *e = &rl[4 + n * 4];
    e[0] = (unsigned int) GUM_IC_GET_FUNC_DATA(ic, gsize);
    e[1] = (unsigned int) (gsize) gum_invocation_context_get_return_address(ic);
    e[2] = GetCurrentThreadId();
    e[3] = (unsigned int) (gsize) gum_invocation_context_get_nth_argument(ic, 0);
  }
  rl[0] = n + 1;
}
`, { rl, GetCurrentThreadId: Process.getModuleByName('kernel32.dll').getExportByName('GetCurrentThreadId') }));
    rlog.forEach((rva, j) => {
      try { Interceptor.attach(ga(parseInt(rva, 16)), rcm, ptr(j)); installed.push({ rva, rlog: j }); }
      catch (e) { installed.push({ rva, rlog: j, err: '' + e }); }
    });
    RL = { rl, names: rlog, cap };
  }
  PV = { cnt, nb, names: bodies.map((b) => b.rva).concat(count), installed, RL };
  if (WL && mem) wsInstall(mem, total, WL);
  send({ kind: 'provinst', installed });
  return { n: nb, bodies: bodies.length, count: count.length, fail: installed.filter((x) => x.err || x.jmp_ok === false).length };
}
// PROV-WRITESET-114: single-step log of the DDK bodies. A native vectored handler (CModule, no JS per step) logs
// eip + registers before every instruction of a body (blob range [lo, hi)), steps over calls to code outside the blob
// (int3 at the return address, back in the blob) and ends a frame at the body's own return. Records of 10 dwords:
// eip, eax, ecx, edx, ebx, esp, ebp, esi, edi, base_esp | 1 on a frame's first record (base_esp = esp at body entry,
// pointing at the return address). The store targets are computed offline (re/tools/prov/prov_writeset.py).
let WS = null;
function wsInstall(mem, total, WL) {
  const CAP = (CFG.prov && CFG.prov.wcap) || (1 << 21);   // records (PROV-WRITESET-SCENARIO: --prov-wcap)
  const buf = K(Memory.alloc(CAP * 40));
  const stm = K(Memory.alloc(Process.pageSize));
  for (let i = 0; i < 192; i++) stm.add(i * 4).writeU32(0);
  const cm = K(new CModule(`
extern unsigned int st[];   /* 0 buf, 1 cap, 2 count, 3 lo, 4 hi, 5 depth, 6 overflow, 7 traps, 8 frames, 9 foreign, 10 bp misses; plain memory from Memory.alloc, a CModule's own globals are not writable */
#define fb (st + 64)   /* frame base esp */
#define fs (st + 96)   /* frame suspended (return address patched) */
#define fa (st + 128)  /* patched address */
#define fo (st + 160)  /* original byte */
static void rec(unsigned char *cx, unsigned int first) {
  unsigned int n = st[2];
  if (n >= st[1]) { st[6]++; return; }
  unsigned int *r = (unsigned int *)(st[0] + n * 40);
  r[0] = *(unsigned int *)(cx + 0xB8); r[1] = *(unsigned int *)(cx + 0xB0); r[2] = *(unsigned int *)(cx + 0xAC);
  r[3] = *(unsigned int *)(cx + 0xA8); r[4] = *(unsigned int *)(cx + 0xA4); r[5] = *(unsigned int *)(cx + 0xC4);
  r[6] = *(unsigned int *)(cx + 0xB4); r[7] = *(unsigned int *)(cx + 0xA0); r[8] = *(unsigned int *)(cx + 0x9C);
  r[9] = fb[st[5] - 1] | first;
  st[2] = n + 1;
}
int __attribute__((stdcall)) veh(unsigned int *ep) {   /* the OS calls a vectored handler stdcall */
  unsigned int *er = (unsigned int *)ep[0];
  unsigned char *cx = (unsigned char *)ep[1];
  unsigned int code = er[0];
  unsigned int *eip = (unsigned int *)(cx + 0xB8), *efl = (unsigned int *)(cx + 0xC0), *esp = (unsigned int *)(cx + 0xC4);
  unsigned int ip = *eip, d = st[5];
  unsigned int tid = ((unsigned int (__attribute__((stdcall)) *)(void))st[16])();
  if (code == 0x80000004u) {
    int inb = ip >= st[3] && ip < st[4];
    st[7]++;
    if (tid != st[17]) { *efl &= ~0x100u; st[15]++; return -1; }   /* only the main thread is logged: the frame state is global */
    if (inb) {
      if (d == 0 || fs[d - 1]) {
        if (d >= 31) { st[9]++; *efl &= ~0x100u; return -1; }
        fb[d] = *esp; fs[d] = 0; st[5] = d + 1; st[8]++;
        rec(cx, 1);
      } else rec(cx, 0);
      *efl |= 0x100u; return -1;
    }
    if (d == 0 || fs[d - 1]) { st[9]++; st[11] = ip; st[12] = d; *efl &= ~0x100u; return -1; }   /* stray step: counted, TF cleared */
    {
      unsigned int top = *esp;
      unsigned int rv = (top >= 0x10000u) ? *(unsigned int *)top : 0;
      if (*esp < fb[d - 1] && rv >= st[3] && rv < st[4]) {
        unsigned char *pa = (unsigned char *)rv;
        fa[d - 1] = rv; fo[d - 1] = *pa; *pa = 0xCC; fs[d - 1] = 1;
        *efl &= ~0x100u; return -1;
      }
      st[5] = d - 1; *efl &= ~0x100u; return -1;
    }
  }
  if (code == 0x80000003u) {
    unsigned int a = ip, i;
    if (tid != st[17]) return 0;   /* Windows reports Eip at the int3 byte itself */
    for (i = st[5]; i > 0; i--) {
      if (fs[i - 1] && fa[i - 1] == a) {
        *(unsigned char *)a = (unsigned char)fo[i - 1]; fs[i - 1] = 0;
        st[5] = i;
        *eip = a; *efl |= 0x100u; return -1;
      }
    }
    st[10]++;
  }
  return 0;
}
`, { st: stm }));
  const lo = mem.toUInt32() >>> 0;
  const st = stm;
  st.writePointer(buf); st.add(4).writeU32(CAP); st.add(8).writeU32(0);
  st.add(12).writeU32(lo); st.add(16).writeU32(lo + total);
  st.add(16 * 4).writeU32(Process.getModuleByName('kernel32.dll').getExportByName('GetCurrentThreadId').toUInt32());
  st.add(17 * 4).writeU32(CFG.main >>> 0);
  const add = new NativeFunction(Process.getModuleByName('kernel32.dll').getExportByName('AddVectoredExceptionHandler'), 'pointer', ['uint', 'pointer']);
  const vk = Object.keys(cm).find((k) => /^_?veh/.test(k));   // stdcall may decorate the symbol (veh@4)
  if (!vk) throw new Error('veh not exported: ' + Object.keys(cm));
  const h = add(1, cm[vk]);
  WS = { cm, buf, st, lo, hi: lo + total, handler: h.toString() };
  if (CFG.prov.wlive) {   // live breadcrumbs: the process can die inside the handler, so a JS timer keeps the last state on disk
    const lf = new File(CFG.prov.wlive, 'w');
    let lastN = -1, lastT = -1;
    setInterval(() => {
      const n = st.add(8).readU32(), tr = st.add(28).readU32();
      if (n === lastN && tr === lastT) return;
      lastN = n; lastT = tr;
      const stats = []; for (let i = 0; i < 18; i++) stats.push(st.add(i * 4).readU32());
      const m = Math.min(n, 12), rows = [];
      for (let i = n - m; i < n; i++) { const r = []; for (let k = 0; k < 10; k++) r.push(buf.add(i * 40 + k * 4).readU32().toString(16)); rows.push(r.join(' ')); }
      lf.write(JSON.stringify({ stats, rows }) + String.fromCharCode(10)); lf.flush();
    }, 25);
  }
  Process.setExceptionHandler((d) => {   // crash report: the fault, our counters and the last 400 records
    const n = st.add(8).readU32(), m = Math.min(n, 400);
    const stats = []; for (let i = 0; i < 18; i++) stats.push(st.add(i * 4).readU32());
    const c = d.context;
    send({ kind: 'wcrash', type: d.type, address: '' + d.address, memory: d.memory ? JSON.stringify(d.memory) : null,
           ctx: { eip: '' + c.eip, esp: '' + c.esp, eax: '' + c.eax, ecx: '' + c.ecx, edx: '' + c.edx, ebx: '' + c.ebx, ebp: '' + c.ebp, esi: '' + c.esi, edi: '' + c.edi },
           stats, blob: [lo, lo + total], n }, buf.add((n - m) * 40).readByteArray(m * 40));
    return false;
  });
}
function wsDump() {
  if (!WS) return;
  const n = WS.st.add(8).readU32();
  const stats = []; for (let i = 0; i < 18; i++) stats.push(WS.st.add(i * 4).readU32());
  const CH = 1 << 16;
  for (let i = 0; i < n; i += CH) {
    const m = Math.min(CH, n - i);
    send({ kind: 'wlog', first: i, count: m, total: n, stats }, WS.buf.add(i * 40).readByteArray(m * 40));
  }
  if (!n) send({ kind: 'wlog', first: 0, count: 0, total: 0, stats }, new ArrayBuffer(0));
}
let PV_ARM = null;
function provSnap() { if (PV_ARM) PV_ARM.writeU32(1); if (PV) for (let i = 0; i < PV.nb; i++) PV.cnt.add((PV.nb + i) * 4).writeU32(PV.cnt.add(i * 4).readU32()); if (PV && PV.RL) PV.RL.atAnchor = PV.RL.rl.readU32(); }
function rlogReport(stage) {
  if (!PV || !PV.RL) return;
  const R = PV.RL, n = R.rl.readU32(), m = Math.min(n, R.cap);
  send({ kind: 'rlog', stage, names: R.names, n, stored: m, at_warp: R.atWarp == null ? null : R.atWarp, at_anchor: R.atAnchor == null ? null : R.atAnchor },
       m ? R.rl.add(16).readByteArray(m * 16) : null);
}
function provReport(stage) {
  if (!PV) return;
  rlogReport(stage || 'end');
  const rows = PV.names.map((rva, i) => ({ rva, calls_boot: PV.atTick1 ? PV.atTick1[i] : null, calls_before_warp: PV.atWarp ? PV.atWarp[i] : null, calls_to_anchor: PV.cnt.add((PV.nb + i) * 4).readU32(), calls_total: PV.cnt.add(i * 4).readU32() }));
  send({ kind: 'prov', stage: stage || 'end', rows, installed: PV.installed, snaps: PV.snaps || null, fpmask: fpmReport() });
}
// T2-RACEPATH-CENSUS (cfg.prov.snap): a copy of every census counter at the FIRST enter (or leave) of each listed RVA,
// so a run splits the counts at function boundaries too (example: the audio init 0x004669b0 enter / leave). One JS
// listener per snap RVA; it copies once and then only returns.
function provSnapInstall() {
  if (!PV || !PROV || !PROV.snap || !PROV.snap.length) return;
  PV.snaps = {}; PV.snapSeq = 0;   // seq = order of the first calls across the snap RVAs
  for (const s of PROV.snap) {
    const key = s.rva + ':' + s.at;
    let done = false, L = null, hits = 0;
    // RACE-FRAME-WALL-00426030: at = enter#N / leave#N snaps at the N-th call (default the first), e.g. 0x004111c0:enter#2
    // = the start of the second race tick, so the window anchor -> first race tick -> first render frame closes there.
    const nth = parseInt((s.at.split('#')[1]) || '1', 10), atKind = s.at.split('#')[0];
    const take = () => {
      if (done) return; if (++hits < nth) return; done = true;
      if (L) { const l = L; setTimeout(() => l.detach(), 0); }   // no JS on later calls of this RVA (any thread)
      PV.snaps[key] = { seq: PV.snapSeq++, n: N(), tick: TK ? tickNow() : null, tid: Process.getCurrentThreadId(),
                        counts: Array.from(new Uint32Array(PV.cnt.readByteArray(PV.names.length * 4))) };
    };
    const cb = atKind === 'leave' ? { onLeave() { take(); } } : { onEnter() { take(); } };
    try { L = K(Interceptor.attach(ga(parseInt(s.rva, 16)), cb)); } catch (e) { PV.snaps[key] = { err: '' + e }; }
  }
}

// ---------------------------------------------------------------- RACE-TICK-CENSUS-TICK1-ORIG (cfg.census)
// Counting INT3 census of the original from the race anchor on. No Interceptor: at the anchor (main thread, inside the
// clock call that sees DAT_00771968 == 3) every site in cfg.census.sites gets 0xCC. A native vectored handler, first in
// the chain, counts each hit, restores the byte, single-steps one instruction (TF) and writes 0xCC back, so every call
// is counted. The tick entry cfg.census.tick (0x004111c0) splits the counts: tick_n = its main-thread enters so far, and
// an INT3 at the return address of each enter closes that tick. Counting stops at the leave of enter #limit.
// st (u32): 0 armed, 1 seq, 2 tick_n, 3 in_tick, 4 tick va, 5 retbp addr, 6 retbp byte, 7 retbp active, 8 main tid,
// 9 done, 10 limit, 11 seq at leave#1, 12 foreign int3, 13 foreign single-step, 14 pending overflow, 15 GetCurrentThreadId,
// 16 index lo, 17 index hi, 18 sites, 19 counted hits, 20 tick1 done, 21 nested tick enters, 22 retbp other-thread,
// 23 last stray single-step eip, 24 seq at done, 25 hits after done, 26 seq at enter#1, 27 sites with a mismatching byte (skipped); 64.. pending tid,
// 128.. pending addr, 192.. pending kind (1 site, 2 retbp).
// tb record (u32 x 12): 0 va, 1 byte, 2 calls anchor..enter#1 (main), 3 calls in tick 1 (main), 4 calls in ticks 1..limit
// (main), 5 calls enter#1..leave#limit (main, in or between ticks), 6 calls on other threads, 7 first seq (1-based, 0 never),
// 8 first return address, 9 first tid, 10 first state (tick_n << 2 | in_tick << 1 | main), 11 calls between ticks (main).
let CS = null;
function censusArm() {
  const C = CFG.census;
  if (!C || CS) return null;
  const sites = C.sites, n = sites.length, NR = 12;
  const pg = (b) => Math.ceil(Math.max(b, 1) / Process.pageSize) * Process.pageSize;
  let lo = 0xffffffff, hi = 0;
  for (const s of sites) { if (s[0] < lo) lo = s[0]; if (s[0] + 1 > hi) hi = s[0] + 1; }
  const st = K(Memory.alloc(pg(1024)));
  const tb = K(Memory.alloc(pg(n * NR * 4)));
  const ix = K(Memory.alloc(pg((hi - lo) * 2)));
  const cm = K(new CModule(`
extern unsigned int st[];
extern unsigned int tb[];
extern unsigned short ix[];
#define NR 12
typedef long (__attribute__((stdcall)) *ICE)(volatile long *, long, long);
static int pend(unsigned int tid, unsigned int a, unsigned int kind) {   /* one slot per thread, claimed with InterlockedCompareExchange */
  unsigned int i, f = 64;
  for (i = 0; i < 64; i++) if (st[64 + i] == tid) { f = i; break; }
  if (f == 64) for (i = 0; i < 64; i++) if (st[64 + i] == 0 && ((ICE)st[50])((volatile long *)&st[64 + i], (long)tid, 0) == 0) { f = i; break; }
  if (f == 64) { st[14]++; return 0; }
  st[128 + f] = a; st[192 + f] = kind; return 1;
}
int __attribute__((stdcall)) veh(unsigned int *ep) {
  unsigned int *er = (unsigned int *)ep[0];
  unsigned char *cx = (unsigned char *)ep[1];
  unsigned int code = er[0];
  unsigned int *eip = (unsigned int *)(cx + 0xB8), *efl = (unsigned int *)(cx + 0xC0), *esp = (unsigned int *)(cx + 0xC4);
  unsigned int ip = *eip;
  if (code == 0x80000003u) {
    unsigned int tid = ((unsigned int (__attribute__((stdcall)) *)(void))st[15])();
    if (st[7] && ip == st[5]) {
      *(unsigned char *)ip = (unsigned char)st[6];
      if (tid == st[8]) {
        st[7] = 0; st[3] = 0;
        if (st[2] == 1 && !st[20]) { st[20] = 1; st[11] = st[1]; }
        if (st[2] >= st[10]) { st[9] = 1; st[24] = st[1]; }
        return -1;
      }
      st[22]++;
      if (pend(tid, ip, 2)) *efl |= 0x100u;
      return -1;
    }
    if (ip >= st[16] && ip < st[17]) {
      unsigned int k = ix[ip - st[16]];
      if (k) {
        unsigned int *r = &tb[(k - 1) * NR];
        if (r[0] == ip) {
          unsigned int main = (tid == st[8]);
          *(unsigned char *)ip = (unsigned char)r[1];
          if (st[9] || !st[0]) { st[25]++; return -1; }
          if (main && ip == st[4]) {
            if (st[3]) st[21]++;
            else {
              st[2]++; st[3] = 1;
              if (st[2] == 1) st[26] = st[1] + 1;
              if (!st[7]) { unsigned int ra = *(unsigned int *)(*esp); st[5] = ra; st[6] = *(unsigned char *)ra; *(unsigned char *)ra = 0xCC; st[7] = 1; }
            }
          }
          st[1]++; st[19]++;
          if (!r[7]) { r[7] = st[1]; r[8] = *(unsigned int *)(*esp); r[9] = tid; r[10] = (st[2] << 2) | (st[3] << 1) | main; }
          if (!main) r[6]++;
          else if (st[2] == 0) r[2]++;
          else { if (st[3]) { r[4]++; if (st[2] == 1) r[3]++; } else r[11]++; r[5]++; }
          if (pend(tid, ip, 1)) *efl |= 0x100u;
          return -1;
        }
      }
    }
    st[12]++;
    return 0;
  }
  if (code == 0x80000004u) {
    unsigned int tid = ((unsigned int (__attribute__((stdcall)) *)(void))st[15])(), i;
    for (i = 0; i < 64; i++) if (st[64 + i] == tid && st[192 + i]) break;
    if (i == 64) { st[13]++; st[23] = ip; *efl &= ~0x100u; return -1; }   /* stray step (a TF a stepped pushfd kept): counted, TF cleared */
    {
      unsigned int a = st[128 + i], kd = st[192 + i];
      st[192 + i] = 0;
      if (kd == 1) { if (!st[9] && st[0]) *(unsigned char *)a = 0xCC; }
      else if (kd == 2) { if (st[7] && st[5] == a) *(unsigned char *)a = 0xCC; }
      *efl &= ~0x100u;
      return -1;
    }
  }
  if (code >= 0xC0000000u && code != 0xC000008Fu && code != 0xC00002B5u && !st[28]) {
    unsigned int k, sp = *esp;
    st[28] = code; st[29] = ip; st[30] = er[6]; st[31] = er[5]; st[32] = ((unsigned int (__attribute__((stdcall)) *)(void))st[15])();
    for (k = 0; k < 24; k++) st[256 + k] = (sp >= 0x10000u) ? ((unsigned int *)sp)[k] : 0;
    st[33] = *(unsigned int *)(cx + 0xB0); st[34] = *(unsigned int *)(cx + 0xAC); st[35] = *(unsigned int *)(cx + 0xA8);
    st[36] = *(unsigned int *)(cx + 0xA4); st[37] = *(unsigned int *)(cx + 0xB4); st[38] = *(unsigned int *)(cx + 0xA0); st[39] = *(unsigned int *)(cx + 0x9C); st[40] = sp;
    ((void (__attribute__((stdcall)) *)(unsigned int))st[51])(1500);
  }
  return 0;
}
`, { st, tb, ix }));
  for (let i = 0; i < 300; i++) st.add(i * 4).writeU32(0);
  // index table and records; a site whose live byte is not the on-disk byte (an Interceptor patch of this agent) is skipped
  const skipped = [];
  let armedN = 0;
  const live = [];
  sites.forEach((s, i) => {
    const p = ga(s[0]);
    const b = p.readU8();
    const r = tb.add(i * NR * 4);
    for (let k = 0; k < NR; k++) r.add(k * 4).writeU32(0);
    r.writeU32(p.toUInt32() >>> 0); r.add(4).writeU32(b);
    if (b !== s[1]) { skipped.push(['0x' + s[0].toString(16), b, s[1]]); return; }
    ix.add((s[0] - lo) * 2).writeU16(i + 1);
    live.push(p);
  });
  const tick = C.tick >>> 0;
  st.add(4 * 4).writeU32(ga(tick).toUInt32() >>> 0);
  st.add(8 * 4).writeU32((CFG.main || Process.getCurrentThreadId()) >>> 0);
  st.add(10 * 4).writeU32(C.limit >>> 0);
  st.add(15 * 4).writeU32(Process.getModuleByName('kernel32.dll').getExportByName('GetCurrentThreadId').toUInt32());
  st.add(50 * 4).writeU32(Process.getModuleByName('kernel32.dll').getExportByName('InterlockedCompareExchange').toUInt32());
  st.add(51 * 4).writeU32(Process.getModuleByName('kernel32.dll').getExportByName('Sleep').toUInt32());
  st.add(16 * 4).writeU32(ga(lo).toUInt32() >>> 0);
  st.add(17 * 4).writeU32(ga(hi).toUInt32() >>> 0);
  st.add(18 * 4).writeU32(n);
  st.add(27 * 4).writeU32(skipped.length);
  const add = new NativeFunction(Process.getModuleByName('kernel32.dll').getExportByName('AddVectoredExceptionHandler'), 'pointer', ['uint', 'pointer']);
  const vk = Object.keys(cm).find((k) => /^_?veh/.test(k));
  if (!vk) throw new Error('census veh not exported: ' + Object.keys(cm));
  const h = add(1, cm[vk]);
  // the whole site span writable once: the handler writes the bytes without VirtualProtect
  const pLo = ga(lo).and(ptr(Process.pageSize - 1).not()), span = ((ga(hi).toUInt32() >>> 0) - (pLo.toUInt32() >>> 0) + Process.pageSize) & ~(Process.pageSize - 1);
  Memory.protect(pLo, span, 'rwx');
  st.writeU32(1);
  for (const p of live) { p.writeU8(0xcc); armedN++; }
  CS = { st, tb, n, NR, sent: {}, handler: h.toString(), armed: armedN, skipped };
  send({ kind: 'census_arm', sites: n, armed: armedN, skipped, main: st.add(32).readU32(), tick: '0x' + tick.toString(16), limit: C.limit, n_clock: N() });
  CS.timer = setInterval(() => censusPoll(), 100);
  return { sites: n, armed: armedN, skipped: skipped.length };
}
function censusStats() { const a = []; for (let i = 0; i < 28; i++) a.push(CS.st.add(i * 4).readU32()); return a; }
function censusFault() { const a = []; for (let i = 28; i < 41; i++) a.push('0x' + (CS.st.add(i * 4).readU32() >>> 0).toString(16)); const sk = []; for (let i = 256; i < 280; i++) sk.push('0x' + (CS.st.add(i * 4).readU32() >>> 0).toString(16)); return { code_eip_addr_rw_tid_eax_ecx_edx_ebx_ebp_esi_edi_esp: a, stack: sk }; }
function censusSend(stage) {
  if (!CS || CS.sent[stage]) return;
  CS.sent[stage] = 1;
  send({ kind: 'census', stage, stats: censusStats(), n: CS.n, nr: CS.NR, n_clock: N() }, CS.tb.readByteArray(CS.n * CS.NR * 4));
}
function censusPoll() {
  if (!CS) return;
  if (CFG.census.live) { try { if (!CS.lf) CS.lf = new File(CFG.census.live, 'w'); CS.lf.write(JSON.stringify({ n: N(), stats: censusStats(), fault: CS.st.add(28 * 4).readU32() ? censusFault() : null }) + String.fromCharCode(10)); CS.lf.flush(); } catch (e) { } }
  if (CS.st.add(20 * 4).readU32()) censusSend('t1');
  if (CS.st.add(9 * 4).readU32()) { censusSend('final'); clearInterval(CS.timer); }
}
// ---------------------------------------------------------------- PROV-CRASH-12 first-fault catcher (cfg.crash)
// An exception handler (no Interceptor) records the first real fault: type, faulting address, memory op, all registers,
// 64 stack dwords from esp, 32 code bytes from eip-16, and which --prov blob holds eip. A JS timer samples the main
// thread's context 40 times when N (main-thread clock calls) has not moved for cfg.crash.stall seconds (a hang).
// Each record is written to cfg.crash.file synchronously, then sent: the process can die before a send is delivered.
let CR_FILE = null, CR_HANDLER = null, CR_DONE = 0, CR_SYS = 0;
let FPM = null;   // --crash-fpmask log (crashArm)
function fpmReport() {
  if (!FPM) return null;
  const n = FPM.readU32(), rows = [];
  for (let i = 0; i < Math.min(n, 16); i++) {
    const o = FPM.add(16 + i * 32), d = [];
    for (let k = 0; k < 8; k++) d.push('0x' + (o.add(k * 4).readU32() >>> 0).toString(16));
    rows.push({ code: d[0], eip: d[1], fip: d[2], fcw: d[3], fsw: d[4], mxcsr: d[5], tid: d[6], esp: d[7] });
  }
  return { count: n, rows };
}
function crWrite(rec) {
  try { if (!CR_FILE) CR_FILE = new File(CFG.crash.file, 'a'); CR_FILE.write(JSON.stringify(rec) + String.fromCharCode(10)); CR_FILE.flush(); } catch (e) { }
  try { send(Object.assign({ kind: 'crash' }, rec)); } catch (e) { }
}
function crHex(p) { return '0x' + (p.toUInt32() >>> 0).toString(16); }
function crWhere(v) {
  v = v >>> 0;
  if (PV && PV.installed) for (const b of PV.installed) {
    if (!b.base) continue;
    const lo = parseInt(b.base, 16), st = parseInt(b.stub, 16);
    if (v >= lo && v < lo + b.size) return { rva: b.rva, off: '0x' + (v - lo).toString(16) };
    if (v >= st && v < lo) return { rva: b.rva, stub: '0x' + (v - st).toString(16) };
  }
  const m = Process.findModuleByAddress(ptr(v));
  return m ? { mod: m.name, off: '0x' + (v - (m.base.toUInt32() >>> 0)).toString(16) } : null;
}
function crCtx(c) {
  const r = {};
  for (const k of ['eip', 'esp', 'ebp', 'eax', 'ecx', 'edx', 'ebx', 'esi', 'edi']) r[k] = crHex(c[k]);
  let stack = [];
  try { const sp = c.esp; for (let i = 0; i < 64; i++) { const v = sp.add(i * 4).readU32() >>> 0; const w = crWhere(v); stack.push(w ? ['0x' + v.toString(16), w] : '0x' + v.toString(16)); } } catch (e) { stack.push('stack-err ' + e); }
  let code = '';
  try { code = Array.from(new Uint8Array(c.eip.sub(16).readByteArray(32))).map((x) => (x < 16 ? '0' : '') + x.toString(16)).join(' '); } catch (e) { code = 'code-err'; }
  return { ctx: r, stack, code, eip: r.eip, eip_in: crWhere(c.eip.toUInt32()) };
}
function crashArm() {
  if (!CFG.crash) return null;
  CR_HANDLER = (d) => {
    let dbgPrint = false;   // OutputDebugString raises 0x40010006 through RaiseException: its code is the first stack dword
    try { dbgPrint = d.type === 'system' && d.context.esp.readU32() === 0x40010006; } catch (e) { }
    if (d.type === 'system' && CFG.crash.system && !dbgPrint && CR_SYS++ < 16) {   // T2-RACEPATH-CENSUS: --crash-system logs these too (logging only)
      try { crWrite(Object.assign({ what: 'system', tid: Process.getCurrentThreadId(), n: N(), type: d.type, address: '' + d.address, nativeCode: d.nativeContext ? '' + d.nativeContext : null }, crCtx(d.context))); } catch (e) { crWrite({ what: 'system-err', msg: '' + e }); }
    }
    if (d.type === 'breakpoint' || d.type === 'single-step' || d.type === 'system') return false;
    if (CR_DONE++ < 4) {
      try { crWrite(Object.assign({ what: 'fault', tid: Process.getCurrentThreadId(), n: N(), type: d.type, address: '' + d.address, memory: d.memory ? { op: d.memory.operation, address: '' + d.memory.address } : null }, crCtx(d.context))); } catch (e) { crWrite({ what: 'fault-err', msg: '' + e }); }
      // T2-RACETICK-CENSUS: every census counter that moved since the anchor snapshot (provSnap), at the first fault:
      // [rva, calls now, calls at the anchor]. Before the anchor the snapshot is 0, so the rows are all calls so far.
      if (CR_DONE === 1 && PV && PV.nb) {
        try {
          const now = new Uint32Array(PV.cnt.readByteArray(PV.nb * 4)), at = new Uint32Array(PV.cnt.add(PV.nb * 4).readByteArray(PV.nb * 4));
          const rows = [];
          for (let i = 0; i < PV.nb; i++) if (now[i] !== at[i]) rows.push([PV.names[i], now[i], at[i]]);
          const snaps = {};   // first enter / leave of each --prov-snap RVA (seq, n, tick, tid), without the counter copies
          if (PV.snaps) for (const k of Object.keys(PV.snaps)) { const s = PV.snaps[k]; snaps[k] = { seq: s.seq, n: s.n, tick: s.tick, tid: s.tid, err: s.err }; }
          crWrite({ what: 'fault-counts', n: N(), moved: rows.length, rows, snaps });
        } catch (e) { crWrite({ what: 'fault-counts-err', msg: '' + e }); }
      }
    }
    return false;
  };
  Process.setExceptionHandler(CR_HANDLER);
  // T2-RACEPATH-CENSUS (--crash-fpmask): a native vectored handler, first in the chain (ahead of Frida's), for
  // STATUS_FLOAT_INEXACT_RESULT (0xC000008F) and STATUS_FLOAT_MULTIPLE_TRAPS (0xC00002B5). It logs the first 16
  // (code, eip, x87 FIP, FCW, FSW, MXCSR, tid, esp), masks the precision exception (x87 FCW bit 5 in FloatSave and in the
  // FXSAVE area, MXCSR PM), clears the pending x87 exception flags, and continues. An inexact x87 / SSE result is stored
  // whether PE is masked or not, so the values the program computes do not change; only the trap is gone.
  if (CFG.crash.fpmask) {
    const fpm = K(Memory.alloc(Process.pageSize));
    for (let i = 0; i < 1024; i++) fpm.add(i * 4).writeU32(0);
    const vcm = K(new CModule(`
extern unsigned int fpm[];
extern unsigned int __attribute__((stdcall)) gtid(void);
__attribute__((stdcall)) int veh(unsigned int **p) {
  unsigned int *rec = p[0]; unsigned char *c = (unsigned char *)p[1];
  unsigned int code = rec[0];
  if (code != 0xC000008F && code != 0xC00002B5) return 0;
  unsigned int n = fpm[0]++;
  if (n < 16) {
    unsigned int *o = fpm + 4 + n * 8;
    o[0] = code; o[1] = *(unsigned int *)(c + 0xB8); o[2] = *(unsigned int *)(c + 0x28);
    o[3] = *(unsigned int *)(c + 0x1C); o[4] = *(unsigned int *)(c + 0x20); o[5] = *(unsigned int *)(c + 0xCC + 0x18);
    o[6] = gtid(); o[7] = *(unsigned int *)(c + 0xC4);
  }
  *(unsigned int *)(c + 0x1C) |= 0x20;
  *(unsigned int *)(c + 0x20) &= ~0x80BFu;
  *(unsigned short *)(c + 0xCC) |= 0x20;
  *(unsigned short *)(c + 0xCE) &= (unsigned short)~0x80BFu;
  *(unsigned int *)(c + 0xCC + 0x18) |= 0x1000;
  *(unsigned int *)(c + 0xCC + 0x18) &= ~0x20u;
  return -1;
}
`, { fpm, gtid: Process.getModuleByName('kernel32.dll').getExportByName('GetCurrentThreadId') }));
    const AVEH = new NativeFunction(Process.getModuleByName('kernel32.dll').getExportByName('AddVectoredExceptionHandler'), 'pointer', ['uint32', 'pointer'], 'stdcall');
    const vk = Object.keys(vcm).find((k) => k === 'veh' || k === '_veh@4' || k.indexOf('veh') >= 0);   // stdcall export may be decorated
    if (!vk) throw new Error('fpmask: no veh export in ' + Object.keys(vcm).join(','));
    K(AVEH(1, vcm[vk]));
    FPM = fpm;
  }
  // T2-RACEPATH-CENSUS (--crash-exit): a process exit with no exception (ExitProcess / TerminateProcess) records who called it
  if (CFG.crash.exit) {
    // c6: a JS hook on mainCRTStartup's __except filter (0x004a4d4f -> 0x004aba86) killed the process with no exit call,
    // so the fault is handled natively instead (cfg.crash.fpmask below).
    const ex = [['kernel32.dll', 'ExitProcess'], ['kernel32.dll', 'TerminateProcess'], ['ntdll.dll', 'NtTerminateProcess'], ['ntdll.dll', 'RtlExitUserProcess']];
    for (const [m, f] of ex) {
      let a = null; try { a = Process.getModuleByName(m).getExportByName(f); } catch (e) { }
      if (!a) continue;
      Interceptor.attach(a, { onEnter(args) {
        let bt = [];
        try { bt = Thread.backtrace(this.context, Backtracer.FUZZY).slice(0, 24).map((x) => { const v = x.toUInt32() >>> 0; const md = Process.findModuleByAddress(x); return md ? md.name + '+0x' + (v - (md.base.toUInt32() >>> 0)).toString(16) : '0x' + v.toString(16); }); } catch (e) { bt = ['bt-err ' + e]; }
        crWrite({ what: 'exit', fn: f, tid: Process.getCurrentThreadId(), n: N(), a0: '' + args[0], a1: '' + args[1], bt });
      } });
    }
  }
  let lastN = -1, since = Date.now(), sampled = false;
  setInterval(() => {
    const n = N();
    if (n !== lastN) { lastN = n; since = Date.now(); return; }
    if (sampled || Date.now() - since < CFG.crash.stall * 1000) return;
    sampled = true;
    for (let i = 0; i < 40; i++) {
      try {
        const t = Process.enumerateThreads().find((x) => x.id === CFG.main);
        if (t) crWrite(Object.assign({ what: 'stall', k: i, n, tid: t.id, state: t.state }, crCtx(t.context)));
      } catch (e) { crWrite({ what: 'stall-err', k: i, msg: '' + e }); }
      Thread.sleep(0.05);
    }
  }, 250);
  return 'crash catcher armed, stall ' + CFG.crash.stall + ' s';
}

// ---------------------------------------------------------------- RO-REF-FIXED-LOAD read wait (cfg.readWait)
// FUN_004b67e0 (piz read) issues ReadFile with an OVERLAPPED at esp+0x10 of its loop frame (`lea edx, [esp+0x10]`
// 0x004b683e, `call [0x5cc1a4]` 0x004b685d), then loops at 0x004b6873: the progress callback [0x7d3e5c] (0x004b688f,
// FUN_00429290: two QPC calls, at 0x005a60bf and 0x00428af4), then GetOverlappedResult([0x7d3e48], ovl, .., bWait 0)
// (`call ebp` 0x004b68a2, ebp = [0x5cc100]), and repeats while the error is 0x3e4 (0x004b68b0). So the number of
// callbacks, and of clock calls, per read is the number of polls, which is how long the disk takes. The IAT slot
// 0x005cc100 (GetOverlappedResult) is pointed at a native stub that, when the return address is 0x004b68a4 (the
// game's call in that loop), sets the bWait argument to 1, so the first poll waits for the read: one callback per read,
// independent of the disk. The slot's only other reader is `call [0x5cc100]` at 0x005510ef (byte scan of
// MASHED.exe.unpatched for 00 c1 5c 00: 0x004b686f and 0x005510f1), which goes to the real API unchanged.
// A first form (Interceptor.attach at 0x004b6894 calling GetOverlappedResult(.., 1) from JS) crashed every run at
// 0x004b6b40 with edi clobbered after FUN_004b67e0 returned (RESULT_RO-REF-FIXED-LOAD runs r1_av, c1).
// Counters: D+0x40 forced calls, D+0x44 forced calls whose OVERLAPPED Internal word was STATUS_PENDING (0x103).
// cfg.readWaitRtfs also forces the slot's other caller, call [0x5cc100] at 0x005510ef (return 0x005510f5) in
// FUN_00551090 (RtFS handler: state +0x20 == 3 at 0x005510a8, bWait from its argument [esp+0x14] at 0x005510dd);
// counters D+0x48 / D+0x4c.
const RW = { get polls() { return D.add(0x40).readU32(); }, get waits() { return D.add(0x44).readU32(); },
             get fsPolls() { return D.add(0x48).readU32(); }, get fsWaits() { return D.add(0x4c).readU32(); } };
function readWaitArm() {
  for (const o of [0x40, 0x44, 0x48, 0x4c]) D.add(o).writeU32(0);
  const slot = ga(0x005cc100);
  const real = slot.readPointer();
  const c = cell(real);
  const sites = [[0x004b68a4, 0x40]];
  if (CFG.readWaitRtfs) sites.push([0x005510f5, 0x48]);
  const b = [];
  for (const [ret, co] of sites) {
    b.push(0x81, 0x3c, 0x24, ...u32(ga(ret)), 0x75, 0x00);                   // cmp dword [esp], ret; jne next
    const jneAt = b.length - 1;
    b.push(0xf0, 0xff, 0x05, ...d(co),                                       // lock inc [forced]
           0x50, 0x8b, 0x44, 0x24, 0x0c,                                     // push eax; mov eax, [esp+0xc] (lpOverlapped)
           0x81, 0x38, 0x03, 0x01, 0x00, 0x00, 0x75, 0x07,                   // cmp dword [eax], 0x103; jne +7
           0xf0, 0xff, 0x05, ...d(co + 4),                                   // lock inc [pending]
           0x58, 0xc7, 0x44, 0x24, 0x10, 0x01, 0x00, 0x00, 0x00,             // pop eax; mov dword [esp+0x10], 1 (bWait)
           0xff, 0x25, ...u32(c));                                           // jmp [cell]
    b[jneAt] = b.length - (jneAt + 1);                                       // next:
  }
  b.push(0xff, 0x25, ...u32(c));                                             // other callers: jmp [cell]
  const stub = emit(b);
  Memory.protect(slot, 4, 'rw-');
  slot.writePointer(stub);
  return 'read wait: IAT 0x005cc100 ' + real + ' -> ' + stub + ' sites ' + sites.map((x) => x[0].toString(16)).join(',');
}

// ---------------------------------------------------------------- install
const SLOTS =[[0x005cc2b4, 'tgt'], [0x005cc0c8, 'tgt'], [0x005cc0c4, 'qpc']];
function install() {
  // input first (inactive until the warp), then the clock slots
  ORIG_CELL.writePointer(Interceptor.replaceFast(RESOLVER, cm.repl));   // replaceFast returns the original's trampoline
  const res = [];
  for (const [va, kind] of SLOTS) {
    const slot = ga(va);
    const real = slot.readPointer();
    const stub = kind === 'tgt' ? tgtStub(cell(real)) : qpcStub(cell(real));
    Memory.protect(slot, 4, 'rw-');
    slot.writePointer(stub);
    res.push([va.toString(16), real.toString(), stub.toString()]);
  }
  if (TK) { Interceptor.attach(ga(TICK.va), TK.cm); res.push(['tick', TICK.va.toString(16)]); }
  // PROV-INSITU bodies / counters go live here, at the menu, not at the warp: work done inside the warp's clock call
  // (14 patchCode calls, or 326 Interceptor attaches) moved the frame-timer phase by one tick in 2 of 4 runs
  PV_AT = provInstall();
  if (PV_AT) res.push(['prov', PV_AT]);
  provSnapInstall();
  const CRA = crashArm();
  if (CRA) res.push(['crash', CRA]);
  if (PZ) { for (const va of PZ.at) Interceptor.attach(ga(va), PZ.cm); res.push(['poison', POISON.mode, POISON.value]); }
  // RO-CTL-68BC0C: cfg.watchFrom = 'install' arms the write watch here too (boot mode: the PE entry point; else the menu),
  // and re-arms it at the warp, so threads created after an arm are covered from the next one (anchor arm unchanged)
  if (CFG.watchFrom === 'install' && CFG.watch && CFG.watch.length) res.push(['watch', watchArm()]);
  if (CFG.readWait) res.push(['readwait', readWaitArm()]);
  const doWarp = () => {
    warpN = N();
    if (CFG.boot) {
      // RO-MENU-REPLAY: the warp runs at a fixed tick from boot. It must find the main menu (phase 1).
      const ph = ga(0x00771968).readU8();
      if (ph !== 1) { send({ kind: 'err', msg: `boot warp at tick ${tickNow()}: phase ${ph}, not the menu (1)` }); return; }
      if (CFG.menuCkpt) checkpoint(100);   // full image at the end of the menu segment, before the warp writes
    }
    if (CFG.watchFrom === 'install' && CFG.watch && CFG.watch.length) send({ kind: 'info', msg: 'warp ' + watchArm() });
    const pins = watchQuiet(warp);
    if (PV_AT) pins.prov = PV_AT;
    if (PV) PV.atWarp = PV.names.map((_, i) => PV.cnt.add(i * 4).readU32());
    if (PV && PV.RL) PV.RL.atWarp = PV.RL.rl.readU32();
    if (PV && PROV.snap && PROV.snap.length) provReport('warp');   // T2-RACEPATH-CENSUS: partial report, survives a later crash
    if (CFG.callLog) D.add(0x34).writeU32(1);
    send({ kind: 'warp', n: warpN, tick: tickNow(), pins });
    setActive(1);
    // The track load (phase 2) takes a run-dependent number of main-thread clock calls (2 frames apart
    // between two runs, measured 2026-11-01), so the scenario timeline is anchored at the first
    // main-thread clock call that sees DAT_00771968 == 3, where both RNGs are pinned again.
    const watch = () => {
      if (ga(0x00771968).readU8() !== 3) {
        // LOAD HOLD: the load took 113 / 118 / 119 / 122 main-thread clock calls in 7 runs (2026-11-01). Sleeping
        // cfg.loadSleepMs of real time in every main-thread clock call until phase 3 gives other threads time to
        // finish whatever the main thread polls, so the number of polls stops depending on their speed.
        if (CFG.loadSleepMs) Thread.sleep(CFG.loadSleepMs / 1000);
        schedule(N() + 1, watch); return;
      }
      raceN = N();
      provSnap();
      if (PV && PROV.snap && PROV.snap.length) provReport('anchor');   // T2-RACEPATH-CENSUS: partial report
      else rlogReport('anchor');
      if (TK) TK.st.writeU32(1);
      if (PZ) PZ.st.writeU32(1);
      simretArm();   // REPLAY-SIMRETURN-COMPARE-62: the first race-frame return after the anchor (cfg.simret)
      if (CFG.callLog && !CFG.callLogRace) {
        D.add(0x34).writeU32(0);
        const cnt = D.add(0x38).readU32();
        send({ kind: 'calllog', count: cnt, rec: LOGREC }, LOG.readByteArray(cnt * LOGREC));
      }
      const pins3 = watchQuiet(pinRngs);
      const na = watchQuiet(() => pinNorm('anchor'));
      if (na) pins3.norm = na;
      const ao3 = audioOff('anchor');
      if (ao3) pins3.audioOff = ao3;
      // Re-base the clock: the load takes 118 or 122 main-thread calls (measured 2026-11-01), so without this the
      // race starts at a run-dependent Q. T / Q become the values of an anchor at N = warpAt + 200.
      if (CFG.rebase) {
        const n0 = CFG.warpAt + 200;
        D.writeU32((CFG.t0 + n0 * CFG.step) >>> 0);
        const q = BigInt(CFG.q0) + BigInt(n0) * BigInt(CFG.qstep);
        D.add(0x10).writeU32(Number(q & 0xffffffffn)); D.add(0x14).writeU32(Number(q >> 32n));
      }
      // negative control: +1 on the RenderWare RNG word at the ring cursor (cfg.negctl = 1), or on a VA
      // (with cfg.negTick the control runs at that tick instead, RO-MENU-REPLAY)
      if (CFG.negTick) { }
      else if (CFG.negctl === 1) { const c = rwRngPtr().add(4).readPointer(); c.writeU32((c.readU32() + 1) >>> 0); }
      else if (CFG.negctl) { const p = ga(CFG.negctl); p.writeU32((p.readU32() + 1) >>> 0); }
      send({ kind: 'race', n: raceN, dn_warp: raceN - warpN, tick: TK ? TK.st.add(8).readU32() : null, frames_7f101c: ga(0x007f101c).readU32(),
             clk_7f0ff0: ga(0x007f0ff0).readU32(), clk_7f0ff4: ga(0x007f0ff4).readU32(), pins: pins3, witness: witness(), rw_polls: RW.polls, rw_waits: RW.waits, fs_polls: RW.fsPolls, fs_waits: RW.fsWaits });
      // RACE-TICK-CENSUS-TICK1-ORIG: armed after the race message, so its witness bytes are the unarmed ones
      if (CFG.census) { try { censusArm(); } catch (e) { send({ kind: 'census_err', msg: '' + e }); } }
      if (CFG.watch && CFG.watch.length) send({ kind: 'info', msg: watchArm() });
      if (CFG.rec && TK) { recAnchor = tickNow(); REC.add(8).writeU32(TK.st.add(8).toUInt32()); REC.writeU32(1); }
      if (CFG.inputTick) { const t0 = tickNow(); for (const [dt, c, v] of CFG.input) tickSchedule(t0 + dt, () => { CTL.add(c * 4).writeS32(v); }); }
      else for (const [dn, c, v] of CFG.input) schedule(raceN + dn, () => { CTL.add(c * 4).writeS32(v); });
      // SOAK-P0 probe (cfg.probe): no checkpoints and no end event; detorig.py polls rpc probe() until its own stop rule
      if (CFG.probe) return;
      CFG.ckpts.forEach((dn, k) => schedule(raceN + dn, () => checkpoint(k)));
      schedule(raceN + CFG.ckpts[CFG.ckpts.length - 1] + 1, () => {
        setDue(0xffffffff);
        if (TK) TK.st.writeU32(0);
        if (CFG.callLog && CFG.callLogRace) {
          D.add(0x34).writeU32(0);
          const cnt = D.add(0x38).readU32();
          send({ kind: 'calllog', count: cnt, rec: LOGREC }, LOG.readByteArray(cnt * LOGREC));
        }
        tickDump();
        simretDump();
        provReport();
        wsDump();
        if (PZ) { PZ.st.writeU32(0); send({ kind: 'info', msg: 'poison listener calls ' + PZ.st.add(4).readU32() }); }
        if (CFG.rec) {
          REC.writeU32(0);
          const nr = REC.add(4).readU32();
          send({ kind: 'inputrec', rows: nr, overflow: REC.add(12).readU32(), tick_anchor: recAnchor }, nr ? REC.add(68 * 4).readByteArray(nr * 12) : new ArrayBuffer(0));
        }
        if (CS) censusSend('end');
        send({ kind: 'done', n: N(), rw_polls: RW.polls, rw_waits: RW.waits, fs_polls: RW.fsPolls, fs_waits: RW.fsWaits });
      });
    };
    schedule(warpN + 1, watch);
  };
  if (CFG.boot) {
    // RO-MENU-REPLAY boot mode: hash from the first tick, warp at tick cfg.warpTick (counted from process start)
    TK.st.writeU32(1);
    // Before the first tick (CRT start, WinMain, device and frontend setup, intro movies) the main thread waits on
    // elapsed time with no frame-timer entry, so the clock advances per call there (cfg.bootStep / cfg.bootQstep) and
    // switches to tick-only at the first entry of the tick VA (tst[4] = 1: the CModule zeroes both steps).
    D.add(4).writeU32(CFG.bootStep >>> 0); D.add(0x18).writeU32(CFG.bootQstep >>> 0);
    TK.st.add(16).writeU32(1);
    tickSchedule(CFG.warpTick, doWarp);
    // RO-REF-FIXED-LOAD (cfg.bootSleepMs): BOOT HOLD, the load hold's twin for the boot segment. Before the first tick the
    // piz reads poll an overlapped read through the callback FUN_00429290 (stack 0x00429297 / 0x0045d414), and each poll
    // costs one QPC at 0x005a60bf and one at 0x00428af4 (RESULT_RO-CTL-WARP-N section 4, the k extra boot iterations).
    // Sleeping cfg.bootSleepMs of real time in every main-thread clock call until tick 1 lets each read complete before
    // its first poll. At tick 1 the per-kind call counts are sent ('bootlen') so a run's k can be checked.
    if (CFG.bootSleepMs) {
      const bh = () => {
        if (tickNow() >= 1) return;
        Thread.sleep(CFG.bootSleepMs / 1000);
        schedule(N() + 1, bh);
      };
      schedule(N() + 1, bh);
    }
    tickSchedule(1, () => send({ kind: 'bootlen', n: N(), tgt: D.add(0x20).readU32(), qpc: D.add(0x24).readU32(), tick: tickNow(), rw_polls: RW.polls, rw_waits: RW.waits, fs_polls: RW.fsPolls, fs_waits: RW.fsWaits }));
    // calls made before the first tick (CRT start to the main loop) = the boot segment of the census (provReport)
    if (PV) tickSchedule(1, () => { PV.atTick1 = PV.names.map((_, i) => PV.cnt.add(i * 4).readU32()); });
    // RO-CTL-WARP-N (cfg.callLogBoot): the call log runs from the install to the first clock call of tick 1, is sent as
    // 'calllog_boot', and its index is reset so a later --call-log segment (warp to race anchor) starts at record 0
    if (CFG.callLogBoot) {
      D.add(0x34).writeU32(1);
      tickSchedule(1, () => {
        D.add(0x34).writeU32(0);
        const cnt = D.add(0x38).readU32();
        send({ kind: 'calllog_boot', count: cnt, rec: LOGREC, tick: tickNow() }, LOG.readByteArray(cnt * LOGREC));
        D.add(0x38).writeU32(0);
      });
    }
    // RO-FIRST-DIVERGENCE: full-image checkpoints at ticks (k = 200 + i). Tick t's dump is taken in the first clock call
    // of tick t, after that tick's record (the CModule onEnter); detorig_firstdiv.py re-hashes it against record t - 1.
    // Tick 0 = here, at the install (PE entry point), before any instruction of MASHED.exe ran.
    (CFG.ckptTicks || []).forEach((t, i) => {
      if (t === 0) res.push(['ckpt-tick0', (checkpoint(200 + i), 'k ' + (200 + i))]);
      else tickSchedule(t, () => checkpoint(200 + i));
    });
    if (CFG.negTick) tickSchedule(CFG.negTick, () => {   // negative control inside the menu segment
      if (CFG.negctl === 1) { const c = rwRngPtr().add(4).readPointer(); c.writeU32((c.readU32() + 1) >>> 0); }
      else if (CFG.negctl) { const p = ga(CFG.negctl); p.writeU32((p.readU32() + 1) >>> 0); }
      send({ kind: 'info', msg: `negctl at tick ${tickNow()}` });
    });
  } else schedule(CFG.warpAt, doWarp);
  return res;
}

// RO-MENU-REPLAY boot mode (cfg.boot): detorig.py spawns the process suspended and loads this script before the first
// instruction of MASHED.exe runs. The install then happens at the image's entry point (PE AddressOfEntryPoint), on the
// main thread, after the loader has bound the IAT and run every DllMain: the virtual clock, the tick listener and any
// --prov body are live from the CRT's first instruction, so boot, intro, menu, load and race all run on the tick clock.
let BOOT = null;
if (CFG.boot) {
  const lfanew = M.base.add(0x3c).readU32();
  const ep = M.base.add(M.base.add(lfanew + 0x28).readU32());
  const l = Interceptor.attach(ep, {
    onEnter() {
      if (BOOT) return;
      const tid = Process.getCurrentThreadId();
      CFG.main = tid; D.add(0xc).writeU32(tid);
      BOOT = { ep: '0x' + (ep.sub(M.base).toUInt32() + IMG).toString(16), main: tid, slots: SLOTS.map(([va]) => ga(va).readPointer().toString()) };
      try { BOOT.install = install(); } catch (e) { send({ kind: 'err', msg: 'boot install ' + e + ' ' + e.stack }); }
      send({ kind: 'boot', boot: BOOT });
    },
  });
  keep.push(l);
}

rpc.exports = {
  boot() { return BOOT ? JSON.stringify(BOOT) : ''; },
  where() {   // main thread pc + backtrace (boot diagnosis)
    const t = Process.enumerateThreads().find((x) => x.id === CFG.main);
    if (!t) return 'no main';
    const f = (p) => { const m = Process.findModuleByAddress(p); return m ? m.name + '+0x' + p.sub(m.base).toString(16) : p.toString(); };
    let bt = [];
    try { bt = Thread.backtrace(t.context, Backtracer.FUZZY).slice(0, 14).map(f); } catch (e) { bt = ['bt ' + e]; }
    return t.state + ' ' + f(t.context.pc) + ' | ' + bt.join(' ');
  },
  tick() { return tickNow(); },
  // SOAK-P0: read-only sample, plain memory reads, no Interceptor. Car records 0x008815a0 + k * 0xd04 (detorig.py REGIONS),
  // world position = the +0x928 matrix row +0x30 = +0x958 / +0x95c / +0x960 (float x, y, z).
  probe() {
    const rd = (f) => { try { return f(); } catch (e) { return null; } };
    const d = rd(() => ga(0x0067e9f8).readS32());
    const cars = [];
    for (let k = 0; k < 4; k++) {
      const r = 0x008815a0 + k * 0xd04;
      cars.push(rd(() => [ga(r + 0x958).readFloat(), ga(r + 0x95c).readFloat(), ga(r + 0x960).readFloat()]));
    }
    return { tick: tickNow(), phase: rd(() => ga(0x00771968).readU8()), ui: rd(() => ga(0x0063ba8c).readS32()),
             ended: rd(() => ga(0x0063b90c).readS32()), winner: rd(() => ga(0x0063b914).readS32()), depth: d,
             fphase: rd(() => ga(0x0067eca4).readS32()), screen: d === null ? null : rd(() => ga(0x0067ed3c + d * 0x40).readS32()),
             mode: rd(() => ga(0x0067e9fc).readS32()), cars,
             // cooked input block 0x007f1038 (detorig.py REGIONS: 4 x 0x4c), players 0 and 1, raw dwords
             cin: rd(() => [0, 1].map((p) => Array.from(new Uint32Array(ga(0x007f1038 + p * 0x4c).readByteArray(0x4c))))),
             slot: rd(() => [0, 1, 2, 3].map((k) => ga(0x005f2770).readPointer().add(k * 4 + 0x34).readS32())) };
  },
  phase() { return ga(0x00771968).readU8(); },
  install() { return JSON.stringify(install()); },
  stats() { return { qpf: ga(0x00771e70).readU32(), N: N(), T: D.readU32(), tgt: D.add(0x20).readU32(), qpc: D.add(0x24).readU32(), fwd: D.add(0x28).readU32(), clk: ga(0x007f0ff0).readU32(), phase: ga(0x00771968).readU8(), tick: tickNow() }; },
};
