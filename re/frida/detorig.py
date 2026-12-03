# Deterministic-original scenario run (PROMOTE-DETORIG-PILOT, 2026-11-01). Port of SimGolf's
# re/frida/scenario_ab.py + js/scenario_det.js, cut to one pilot scenario: agent re/frida/js/detorig.js.
#
# One run = Popen MASHED.exe (never frida.spawn), attach, wait for the menu (DAT_00771968 == 1), point the
# main thread's timeGetTime / GetTickCount / QueryPerformanceCounter IAT slots at virtual-clock stubs, then
# on the virtual timeline (N = main-thread clock calls): warp into the scenario race on the main thread
# (selection globals, FUN_0040e480, RNG pins, phase 2), feed scripted player-0 input through
# FUN_00497310, and dump the whole writable image (.data + _rwdseg) at fixed checkpoints.
# Kills only the pid it launched.
#
#   py -3.12 re/frida/detorig.py --label off_a --out D:/MashedWT/<step>_data/off_a [--hooks 0x00468980,0x00470670]
#   py -3.12 re/frida/detorig.py --compare DIR_A DIR_B          # checkpoint-by-checkpoint diff
#
# MASHED_ROOT selects the game install (<root>/original/MASHED.exe).
import os as _gos, sys as _gsys; _gsys.path.append(_gos.path.join(_gos.path.dirname(_gos.path.abspath(__file__)), '../orchestrator')); import mashed_launch_guard  # HB-LOCK-BARE-LAUNCH-SURVEY: game launches take MashedLock
import argparse, ctypes, ctypes.wintypes as wt, hashlib, json, os, subprocess, sys, time
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent.parent
GAME_ROOT = Path(os.environ.get("MASHED_ROOT", ROOT))
EXE = GAME_ROOT / "original" / "MASHED.exe"
DATA_LO = 0x005ea000

# The pilot scenario: QuickRace (mode 10) on track 0, player + 3 AI, rule 0. Player 0 holds control 4
# (accelerate, scenario_launch.py's press(4)) from the warp on, and steers with controls 0 / 1 in pulses.
SCENARIO = {"track": 0, "mode": 10, "rule": 0, "car": 0, "team": 0, "cars": 4}
INPUT = [  # [dN after the warp, control, value]
    [0, 4, 0xff],
    [6000, 0, 0xff], [6600, 0, 0],
    [9000, 1, 0xff], [9900, 1, 0],
    [12000, 0, 0xff], [12300, 0, 0],
]
CKPTS = [2000 * k for k in range(1, 16)]   # ~180 game frames apart at ~11 main-thread QPC calls per frame


def main_thread_of(pid, timeout=40.0):
    """Thread id that owns MASHED's top-level visible window."""
    u = ctypes.windll.user32
    found = []
    PROC = ctypes.WINFUNCTYPE(wt.BOOL, wt.HWND, wt.LPARAM)

    def cb(h, _):
        p = wt.DWORD()
        tid = u.GetWindowThreadProcessId(h, ctypes.byref(p))
        if p.value == pid and u.IsWindowVisible(h):
            found.append(tid)
        return True
    t_end = time.time() + timeout
    while time.time() < t_end:
        found.clear()
        u.EnumWindows(PROC(cb), 0)
        if found:
            return found[0]
        time.sleep(0.25)
    return None


class _Spawned:
    """subprocess.Popen-like handle for a frida-spawned pid (RO-MENU-REPLAY boot mode): poll / kill / returncode."""
    def __init__(self, pid):
        self.pid = pid; self.returncode = None
        k = ctypes.windll.kernel32
        self._h = k.OpenProcess(0x0001 | 0x1000 | 0x00100000, False, pid)   # TERMINATE | QUERY_LIMITED | SYNCHRONIZE

    def poll(self):
        if self.returncode is None and self._h:
            c = wt.DWORD()
            if ctypes.windll.kernel32.GetExitCodeProcess(self._h, ctypes.byref(c)) and c.value != 259:
                self.returncode = c.value
        return self.returncode

    def kill(self):
        if self._h:
            ctypes.windll.kernel32.TerminateProcess(self._h, 1)


def phase_runs(ph):
    """Tick phase bytes -> [[phase, first record, last record], ...] (record k = tick k + 1 in boot mode)."""
    out = []
    for i, v in enumerate(ph):
        if out and out[-1][0] == v:
            out[-1][2] = i
        else:
            out.append([v, i, i])
    return out


def run_asi(args):
    """RO-ORIG-ASI: the boot-mode replay without Frida. mashed_re_dev.asi (Core/ReplayAsi.cpp, knob MASHED_REPLAY_ASI) does
    in-process what detorig.js does in boot mode and writes asi_events.jsonl, ticks.bin, tick_phases.bin and
    ckptNN.data.bin; this builds meta.json in the Frida run's shape. The asi must sit at <root>/original/mashed_re_dev.asi
    (dinput8_shim.cpp loads it only when MASHED_RE_NO_AUTO_HOOK is unset). Kills only the pid it launched."""
    if not (args.boot and args.clock == "tick"):
        raise SystemExit("--asi needs --boot --clock tick (the RO-MENU-REPLAY configuration)")
    out = Path(args.out); out.mkdir(parents=True, exist_ok=True)
    for f in ("asi_done", "asi_events.jsonl", "ticks.bin", "tick_phases.bin"):
        (out / f).unlink(missing_ok=True)
    raw = [[int(x, 16), int(y, 16)] for x, y in (r.split("-") for r in args.tick_raw.split(",") if r)]
    norm = load_norm(args.normalize)["pin"] if args.normalize else []
    cfg = {"main": 0, "t0": 0x01000000, "step": 0, "q0": int(args.q0, 16), "qstep": 0, "warpAt": args.warp_at, "scen": SCENARIO,
           "input": INPUT, "ckpts": CKPTS, "holdrand": 0x12345678, "witness": [0x00468980, 0x00470670],
           "negctl": int(args.negctl, 16) if args.negctl else 0, "rebase": False, "loadSleepMs": args.load_sleep_ms,
           "callLog": False, "watch": [], "callLogRace": False,
           "tick": {"va": int(args.tick_va, 16), "qtick": args.qtick, "ttick": args.ttick, "cap": args.tick_cap,
                    "block": args.tick_block, "pin": True, "raw": raw},
           "boot": True, "warpTick": args.warp_tick, "menuCkpt": False, "bootStep": args.boot_step, "bootQstep": args.boot_qstep}
    if norm:
        cfg["norm"] = norm; cfg["normAt"] = args.normalize_at
    if args.neg_tick:
        cfg["negTick"] = args.neg_tick
    if int(args.tick_va, 16) != 0x00493390:
        raise SystemExit("--asi: the tick listener is fixed at 0x00493390")
    S = SCENARIO
    lines = [f"out {out.as_posix()}", f"t0 {cfg['t0']}", f"q0 {cfg['q0']}", f"qtick {args.qtick}", f"ttick {args.ttick}",
             f"bootstep {args.boot_step}", f"bootqstep {args.boot_qstep}", f"cap {args.tick_cap}", f"block {args.tick_block}",
             f"warptick {args.warp_tick}", f"holdrand {cfg['holdrand']}", f"negctl {cfg['negctl']}", f"negtick {args.neg_tick}",
             f"loadsleep {args.load_sleep_ms}", f"normat {args.normalize_at}",
             f"scen {S['track']} {S['mode']} {S['rule']} {S['car']} {S['team']} {S['cars']}"]
    lines += [f"raw {lo} {hi}" for lo, hi in raw]
    lines += [f"input {dn} {c} {v}" for dn, c, v in INPUT]
    lines += [f"ckpt {dn}" for dn in CKPTS]
    lines += [f"norm {va} {w} {v}" for va, w, v in norm]
    lines += [f"witness {va}" for va in cfg["witness"]]
    cfgp = out / "asi_cfg.txt"
    cfgp.write_text("\n".join(lines) + "\n")
    env = dict(os.environ)
    env["MASHED_FPS_CAP"] = str(args.fps)
    env.setdefault("MASHED_MUTE", "1")
    env.pop("MASHED_RE_NO_AUTO_HOOK", None)
    for k in ("MASHED_PHYS_C4_SELFTEST", "MASHED_SHADOW_AB", "MASHED_HOOK_ONLY", "MASHED_RE_DEV"):
        env.pop(k, None)
    env["MASHED_REPLAY_ASI"] = str(cfgp)
    asi = EXE.parent / "mashed_re_dev.asi"
    meta = {"label": args.label, "mode": "asi", "hooks": "", "exe": str(EXE), "fps": args.fps, "scenario": SCENARIO, "input": INPUT,
            "ckpts": CKPTS, "ckpt": [], "cfg": cfg, "asi": {"file": str(asi), "sha256": hashlib.sha256(asi.read_bytes()).hexdigest() if asi.exists() else None}}
    proc = subprocess.Popen([str(EXE)], cwd=str(EXE.parent), env=env)
    meta["pid"] = proc.pid
    print(f"=== detorig --asi {args.label} pid={proc.pid} exe={EXE} asi={meta['asi']['sha256']}", flush=True)
    rc = 1
    try:
        t_end = time.time() + args.timeout
        while time.time() < t_end and not (out / "asi_done").exists():
            if proc.poll() is not None:
                print(f"  game exited rc={proc.returncode}"); meta["exit"] = proc.returncode; break
            time.sleep(0.5)
        rc = 0 if (out / "asi_done").exists() else 6
    finally:
        if proc.poll() is None:
            proc.kill()
        try:
            proc.wait(timeout=30)   # the asi holds asi_events.jsonl open until the process is gone
        except subprocess.TimeoutExpired:
            print("  pid did not exit within 30 s of the kill", flush=True)
        evp = out / "asi_events.jsonl"
        for ln in (evp.read_text().splitlines() if evp.exists() else []):
            try:
                p = json.loads(ln)
            except ValueError:
                print("  bad event line", ln[:200]); continue
            k = p.get("kind")
            if k == "ckpt":
                f = out / p["file"]
                p["sha256"] = hashlib.sha256(f.read_bytes()).hexdigest() if f.exists() else None
                meta["ckpt"].append(p)
            elif k in ("boot",):
                meta["boot"] = p["boot"]
            elif k in ("warp", "race"):
                meta[k] = p
            elif k == "ticks":
                ph = (out / "tick_phases.bin").read_bytes() if (out / "tick_phases.bin").exists() else b""
                meta["tick_phases"] = phase_runs(list(ph))
                meta["ticks"] = {"total": p["total"], "nblk": p["nblk"], "recw": p["recw"], "block": p["block"], "raw": raw,
                                 "file": "ticks.bin", "phases": meta["tick_phases"]}
            elif k == "err":
                meta.setdefault("errors", []).append(p["msg"]); rc = rc or 8
            else:
                meta.setdefault("events", []).append(p)
        for k in ("warp", "race"):
            if k in meta:
                print(f"  {k} {json.dumps(meta[k])}", flush=True)
        if "ticks" in meta:
            print(f"  ticks {meta['ticks']['total']} x {meta['ticks']['nblk']} blocks", flush=True)
        meta["rc"] = rc
        (out / "meta.json").write_text(json.dumps(meta, indent=1))
    print(f"=== rc={rc} ckpts={len(meta['ckpt'])}", flush=True)
    return rc


def run(args):
    if getattr(args, "asi", False):
        return run_asi(args)
    import frida
    global SCENARIO, INPUT, CKPTS
    if args.scen:   # SOAK-P0: scenario JSON {track, mode, rule, car, team, cars, slots?, input?}
        sj = json.loads(Path(args.scen).read_text(encoding="utf-8"))
        SCENARIO = {k: sj[k] for k in ("track", "mode", "rule", "car", "team", "cars")}
        if "slots" in sj:
            SCENARIO["slots"] = sj["slots"]
        INPUT = sj.get("input", [])
    if args.probe:
        CKPTS = []
    out = Path(args.out); out.mkdir(parents=True, exist_ok=True)
    env = dict(os.environ)
    env["MASHED_FPS_CAP"] = str(args.fps)
    env.setdefault("MASHED_MUTE", "1")
    if args.hooks:
        env["MASHED_RE_DEV"] = "1"
        env["MASHED_HOOK_ONLY"] = args.hooks
        env["MASHED_HOOK_MANIFEST"] = str(out / "hook_manifest.txt")
        env.pop("MASHED_RE_NO_AUTO_HOOK", None)
    else:
        env["MASHED_RE_NO_AUTO_HOOK"] = "1"
    for k in ("MASHED_PHYS_C4_SELFTEST", "MASHED_SHADOW_AB"):
        env.pop(k, None)
    dev = None
    if args.boot:
        # RO-MENU-REPLAY: spawn suspended, so the agent installs at the PE entry point (detorig.js, cfg.boot)
        import frida
        dev = frida.get_local_device()
        pid = dev.spawn(str(EXE), cwd=str(EXE.parent), env=env)
        proc = _Spawned(pid)
    else:
        proc = subprocess.Popen([str(EXE)], cwd=str(EXE.parent), env=env)
        pid = proc.pid
    print(f"=== detorig {args.label} pid={pid} hooks={args.hooks or '-'} exe={EXE}", flush=True)
    meta = {"label": args.label, "pid": pid, "hooks": args.hooks, "exe": str(EXE), "fps": args.fps,
            "scenario": SCENARIO, "input": INPUT, "ckpts": CKPTS, "ckpt": []}
    rc = 1
    try:
        dev = dev or frida.get_local_device()
        sess = None
        for _ in range(200):
            try:
                sess = dev.attach(pid); break
            except Exception:
                time.sleep(0.1)
        if sess is None:
            print("error: attach failed"); return 3
        main = 0 if args.boot else main_thread_of(pid)
        print(f"  main thread {main}" + (" (set at the entry point)" if args.boot else ""), flush=True)
        cfg = {"main": main, "t0": 0x01000000, "step": 1, "q0": int(args.q0, 16), "qstep": args.qstep,
               "warpAt": args.warp_at, "scen": SCENARIO, "input": INPUT, "ckpts": CKPTS,
               "holdrand": 0x12345678, "witness": [0x00468980, 0x00470670],
               "negctl": int(args.negctl, 16) if args.negctl else 0, "rebase": args.rebase,
               "loadSleepMs": args.load_sleep_ms, "callLog": args.call_log,
               "watch": [int(x, 16) for x in args.watch.split(",") if x][:2], "watchFrom": args.watch_from, "watchMode": args.watch_mode, "watchStack": args.watch_stack,
               "callLogRace": args.call_log_race, "callLogBoot": args.call_log_boot, "bootSleepMs": args.boot_sleep_ms, "readWait": args.read_wait, "readWaitRtfs": args.read_wait_rtfs}
        if args.rec:
            cfg["rec"] = True
        if args.probe:
            cfg["probe"] = True
        if args.input_json:
            rj = json.loads(Path(args.input_json).read_text(encoding="utf-8"))
            cfg["input"] = [[int(r[0]), int(r[2]), int(r[3])] for r in rj["input"] if int(r[1]) == 0]
            cfg["inputTick"] = True
            meta["input_json"] = str(args.input_json)
        if args.audio_off:
            cfg["audioOff"] = args.audio_off   # RO-AUDIO-ISOLATION: suspend the __beginthread workers (detorig.js audioOff)
        if args.poison:
            # RO-STACKROW-READERS: poison the event-ring fields each row's producer leaves unwritten (detorig.js, cfg.poison)
            cfg["poison"] = {"mode": args.poison, "value": int(args.poison_value, 16)}
        if args.normalize:
            cfg["norm"] = load_norm(args.normalize)["pin"]; cfg["normAt"] = args.normalize_at
            print(f"  normalise {len(cfg['norm'])} dwords at {args.normalize_at} ({args.normalize})", flush=True)
        if args.clock == "tick" or args.tick_hash:
            # REPLAY-ORACLE-DESIGN: per-tick block hashes at --tick-va (detorig.js, cfg.tick). With --clock tick the
            # clock also advances only there; with --clock n --tick-hash it keeps the pilot's per-call steps.
            tick = args.clock == "tick"
            if tick:
                cfg["step"] = 0; cfg["qstep"] = 0
            cfg["tick"] = {"va": int(args.tick_va, 16), "qtick": args.qtick if tick else 0, "ttick": args.ttick if tick else 0,
                           "cap": args.tick_cap, "block": args.tick_block, "pin": tick,
                           "raw": [[int(x, 16), int(y, 16)] for x, y in (r.split("-") for r in args.tick_raw.split(",") if r)]}
        if args.crash_catch:
            # PROV-CRASH-12: first-fault catcher (exception handler, no Interceptor) plus a main-thread EIP sampler when
            # the clock-call count N stalls for --crash-catch seconds (detorig.js crashArm). Written to crash.jsonl.
            cfg["crash"] = {"file": str(out / "crash.jsonl").replace("\\", "/"), "stall": args.crash_catch, "system": args.crash_system, "exit": args.crash_exit, "fpmask": args.crash_fpmask}
        if args.prov or args.prov_count:
            # PROV-INSITU: DDK bodies (re/tools/prov/provlink.py JSON) behind inline JMPs from the warp on, and/or
            # native call counters only (census). detorig.js provInstall.
            bodies = []
            if args.prov:
                allb = json.loads(Path(args.prov).read_text())["bodies"]
                want = {x.strip().lower() for x in args.prov_rvas.split(",") if x.strip()} if args.prov_rvas else None
                bodies = [{"rva": b["rva"], "code": b["code"], "abs": b["abs"], "ext": b["ext"], "entry": b["entry"]}
                          for b in allb if b["status"] == "OK" and (want is None or b["rva"].lower() in want)]
            cnt = []
            if args.prov_count:
                cnt = [x.strip() for x in (Path(args.prov_count).read_text().split() if Path(args.prov_count).exists()
                                           else args.prov_count.split(",")) if x.strip()]
            snap = [{"rva": r.split(":")[0].strip(), "at": (r.split(":")[1].strip() if ":" in r else "enter")}
                    for r in args.prov_snap.split(",") if r.strip()]
            cfg["prov"] = {"rlog": [x.strip() for x in args.prov_rlog.split(",") if x.strip()],
                           "snap": snap, "bodies": bodies, "count": cnt, "wlog": args.prov_wlog, "wstride": (json.loads(Path(args.prov_wstride).read_text()) if args.prov_wstride else None), "warm": args.prov_warm, "probe": args.prov_probe, "wcap": args.prov_wcap, "wlive": (str(out / "wlive.jsonl").replace("\\", "/") if args.prov_wlog else "")}
            print(f"  prov: {len(bodies)} bodies, {len(cnt)} counters", flush=True)
        if args.simret:
            # REPLAY-SIMRETURN-COMPARE-62: one extra record at the return of the first post-anchor call of --simret
            # (detorig.js cfg.simret), written to <out>/simret/ as its own one-record run directory
            if "tick" not in cfg:
                raise SystemExit("--simret needs the tick record (--clock tick or --tick-hash)")
            cfg["simret"] = {"va": int(args.simret, 16)}
        if args.census_sites:
            # RACE-TICK-CENSUS-TICK1-ORIG: counting INT3 census from the race anchor (detorig.js censusArm). Sites file:
            # one "va<TAB>byte" per line (hex VA, the on-disk byte at that VA in <root>/original/MASHED.exe).
            cs = []
            for l in Path(args.census_sites).read_text().splitlines():
                if l and not l.startswith("#"):
                    va, b = l.split("\t")[:2]; cs.append([int(va, 16), int(b, 16)])
            cfg["census"] = {"sites": cs, "tick": int(args.census_tick, 16), "limit": args.census_limit, "live": str(out / "census_live.jsonl").replace("\\", "/")}
            print(f"  census: {len(cs)} sites, tick 0x{int(args.census_tick, 16):08x}, limit {args.census_limit}", flush=True)
        if args.warp_clock:
            cfg["warpClock"] = args.warp_clock
        if args.boot:
            # RO-MENU-REPLAY boot mode: tick clock and per-tick hashes from the entry point, warp at --warp-tick
            if "tick" not in cfg or not cfg["tick"]["pin"]:
                raise SystemExit("--boot needs --clock tick")
            cfg["boot"] = True; cfg["warpTick"] = args.warp_tick; cfg["menuCkpt"] = args.menu_ckpt
            cfg["bootStep"] = args.boot_step; cfg["bootQstep"] = args.boot_qstep
            if args.ckpt_ticks:
                cfg["ckptTicks"] = [int(x) for x in args.ckpt_ticks.split(",") if x != ""]
            if args.neg_tick:
                cfg["negTick"] = args.neg_tick
        meta["cfg"] = {k: v for k, v in cfg.items() if k not in ("prov", "census")}
        if "census" in cfg:
            meta["census_cfg"] = {"sites": len(cfg["census"]["sites"]), "tick": cfg["census"]["tick"], "limit": cfg["census"]["limit"], "file": args.census_sites}
        if "prov" in cfg:
            meta["prov_cfg"] = {"bodies": [b["rva"] for b in cfg["prov"]["bodies"]], "count": cfg["prov"]["count"], "file": args.prov}
        src = "const DETORIG_CFG = " + json.dumps(cfg) + ";\n" + (HERE / "js" / "detorig.js").read_text(encoding="utf-8")
        state = {"done": False, "err": None}

        def on_msg(m, data):
            if m.get("type") == "error":
                state["err"] = m.get("description"); print("  agent error:", m.get("description"), m.get("stack", ""), flush=True); return
            p = m["payload"]
            if p["kind"] == "ckpt":
                f = out / f"ckpt{p['k']:02d}.data.bin"
                f.write_bytes(data)
                p["sha256"] = hashlib.sha256(data).hexdigest()
                p["file"] = f.name
                meta["ckpt"].append(p)
                print(f"  ckpt {p['k']} dn={p['dn']} phase={p['phase']} clk={p['clk_7f0ff0']} sha={p['sha256'][:12]}", flush=True)
            elif p["kind"] == "watch":
                with open(out / "watch.jsonl", "a") as f:
                    f.write(json.dumps(p) + "\n")
                meta["watch_hits"] = meta.get("watch_hits", 0) + 1
            elif p["kind"] == "calllog":
                (out / "calllog.bin").write_bytes(data or b"")
                meta["calllog"] = {"count": p["count"], "rec": p["rec"], "file": "calllog.bin"}
            elif p["kind"] == "calllog_boot":
                (out / "calllog_boot.bin").write_bytes(data or b"")
                meta["calllog_boot"] = {"count": p["count"], "rec": p["rec"], "file": "calllog_boot.bin", "tick": p.get("tick")}
                print(f"  calllog_boot {p['count']} calls", flush=True)
                print(f"  call log {p['count']} calls", flush=True)
            elif p["kind"] == "bootlen":
                meta["bootlen"] = p; print(f"  bootlen at tick {p['tick']}: N={p['n']} qpc={p['qpc']} tgt={p['tgt']}", flush=True)
            elif p["kind"] == "boot":
                meta["boot"] = p["boot"]; print(f"  boot install at entry {p['boot'].get('ep')} main={p['boot'].get('main')}", flush=True)
            elif p["kind"] == "warp":
                meta["warp"] = p; print(f"  warp at N={p['n']} pins={p['pins']}", flush=True)
            elif p["kind"] == "race":
                meta["race"] = p; print(f"  race anchor N={p['n']} dn_warp={p['dn_warp']} frames={p['frames_7f101c']} clk={p['clk_7f0ff0']}/{p['clk_7f0ff4']} witness={p['witness']}", flush=True)
            elif p["kind"] == "ticks":
                with open(out / "ticks.bin", "ab" if p["first"] else "wb") as f:
                    f.write(data)
                if p["first"] == 0 and p.get("phases") is not None:
                    meta["tick_phases"] = phase_runs(p["phases"])
                meta["ticks"] = {"total": p["total"], "nblk": p["nblk"], "recw": p["recw"], "block": p["block"], "raw": p.get("raw"), "file": "ticks.bin",
                                 **({"phases": meta["tick_phases"]} if "tick_phases" in meta else {})}
                if p["first"] + p["count"] >= p["total"]:
                    print(f"  ticks {p['total']} x {p['nblk']} blocks", flush=True)
            elif p["kind"] == "simret":
                # REPLAY-SIMRETURN-COMPARE-62: <out>/simret/ = a one-record run directory in the ticks.bin format
                # (meta.json + ticks.bin + the image at the record), readable by detorig_firstdiv.py / detorig_report.py
                sd = out / "simret"; sd.mkdir(exist_ok=True)
                info = {k: v for k, v in p.items() if k != "kind"}
                info["marker"] = "simret"
                meta["simret"] = {**info, "dir": "simret"}
                if p["done"]:
                    (sd / "ticks.bin").write_bytes(data)
                    sm = {"side": "original", "label": f"{args.label}/simret", "simret": info,
                          "ticks": {"total": 1, "nblk": p["nblk"], "recw": p["recw"], "block": p["block"], "raw": p["raw"],
                                    "file": "ticks.bin"},
                          "race": meta.get("race"), "warp": meta.get("warp"), "ckpt": []}
                    (sd / "meta.json").write_text(json.dumps(sm, indent=1))
                print(f"  simret {p['va']}: done={p['done']} tick={p['tick']} n={p['n']} ret={p['ret']} arg0={p['arg0']} "
                      f"calls={p['calls']} phase={p['phase']}", flush=True)
            elif p["kind"] == "simret_img":
                sd = out / "simret"; sd.mkdir(exist_ok=True)
                f = sd / "ckpt200.data.bin"
                f.write_bytes(data)
                sha = hashlib.sha256(data).hexdigest()
                smp = sd / "meta.json"
                if smp.exists():
                    sm = json.loads(smp.read_text())
                    sm["ckpt"] = [{"kind": "ckpt", "k": 200, "tick": p["tick"], "n": p["n"], "file": f.name, "sha256": sha,
                                   "at": "simret"}]
                    smp.write_text(json.dumps(sm, indent=1))
                meta["simret"]["img_sha256"] = sha
            elif p["kind"] == "wlog":
                with open(out / "wlog.bin", "ab" if p["first"] else "wb") as f:
                    f.write(data or b"")
                meta["wlog"] = {"records": p["total"], "stats": p["stats"], "file": "wlog.bin"}
                if p["first"] + p["count"] >= p["total"]:
                    print(f"  wlog {p['total']} records stats(buf,cap,count,lo,hi,depth,overflow,traps,frames,strays,bpmiss,lastStrayIp,strayDepth,-,-,otherThreadSteps,tidFn,mainTid)={p['stats']}", flush=True)
            elif p["kind"] == "wcrash":
                (out / "wcrash.json").write_text(json.dumps(p, indent=0)); (out / "wcrash_tail.bin").write_bytes(data or b"")
                print("  WCRASH", {k: p[k] for k in ("type", "address", "memory", "ctx", "stats", "blob", "n")}, flush=True)
            elif p["kind"] == "provinst":
                (out / "prov_install.json").write_text(json.dumps(p, indent=0))
                bad = [x for x in p["installed"] if x.get("err") or x.get("jmp_ok") is False]
                print(f"  prov install {len(p['installed'])} sites, {len(bad)} failed {bad[:3]}", flush=True)
            elif p["kind"] == "rlog":
                # RACE-LOAD-RAND-COUNT-231: ordered call log (records u32 x4: index into names, return address, tid, arg0)
                (out / f"rlog_{p['stage']}.bin").write_bytes(data or b"")
                (out / f"rlog_{p['stage']}.json").write_text(json.dumps(p, indent=0))
                print(f"  rlog {p['stage']}: {p['n']} calls ({p['stored']} stored), at_warp {p['at_warp']} at_anchor {p['at_anchor']}", flush=True)
            elif p["kind"] == "prov":
                (out / ("prov.json" if p.get("stage", "end") == "end" else f"prov_{p['stage']}.json")).write_text(json.dumps(p, indent=0))
                meta["prov"] = {"file": "prov.json", "executed": sum(1 for r in p["rows"] if r["calls_total"]),
                                "install_fail": sum(1 for x in p["installed"] if x.get("err") or x.get("jmp_ok") is False)}
                print(f"  prov rows {len(p['rows'])} executed {meta['prov']['executed']} install_fail {meta['prov']['install_fail']}", flush=True)
            elif p["kind"] == "crash":
                print("  CRASH", json.dumps({k: p.get(k) for k in ("what", "type", "address", "memory", "n", "eip", "eip_in")}), flush=True)
            elif p["kind"] == "inputrec":
                import struct
                rows = [list(struct.unpack_from("<III", data, 12 * i)) for i in range(p["rows"])]
                (out / "inputrec.json").write_text(json.dumps({"format": "mashed-inputrec-1", "tick_anchor": p["tick_anchor"],
                                                               "overflow": p["overflow"], "rows": rows}), encoding="utf-8")
                print(f"  inputrec: {p['rows']} rows, anchor tick {p['tick_anchor']}, overflow {p['overflow']}", flush=True)
            elif p["kind"] == "census_arm":
                (out / "census_arm.json").write_text(json.dumps(p, indent=0))
                meta["census_arm"] = {k: p[k] for k in p if k != "skipped"}; meta["census_arm"]["skipped"] = len(p["skipped"])
                print(f"  census armed {p['armed']} of {p['sites']} sites, {len(p['skipped'])} skipped, main {p['main']} N={p['n_clock']}", flush=True)
            elif p["kind"] == "census":
                (out / f"census_{p['stage']}.bin").write_bytes(data or b"")
                (out / f"census_{p['stage']}.json").write_text(json.dumps(p, indent=0))
                meta.setdefault("census", {})[p["stage"]] = {"stats": p["stats"], "n_clock": p["n_clock"], "file": f"census_{p['stage']}.bin"}
                print(f"  census {p['stage']} N={p['n_clock']} stats={p['stats']}", flush=True)
            elif p["kind"] == "census_err":
                meta["census_err"] = p["msg"]; print("  CENSUS ERROR", p["msg"], flush=True)
            elif p["kind"] == "done":
                state["done"] = True
                meta["done"] = p
            else:
                print("  [agent]", p, flush=True)
                if p["kind"] == "err": state["err"] = p["msg"]

        scr = sess.create_script(src); scr.on("message", on_msg); scr.load()
        E = scr.exports_sync
        if args.boot:
            dev.resume(pid)
            t_end = time.time() + 30
            while time.time() < t_end and not E.boot() and not state["err"]:
                time.sleep(0.05)
            if not E.boot():
                print("  boot install did not run"); return 7
            t_end = 0
        else:
            t_end = time.time() + 60
        while time.time() < t_end and E.phase() != 1:
            if proc.poll() is not None: print("  game exited before the menu"); return 4
            time.sleep(0.25)
        if not args.boot:
            if E.phase() != 1:
                print("  timeout waiting for the menu"); return 5
            time.sleep(args.menu_wait)
            print("  install", E.install(), flush=True)
        t_end = time.time() + args.timeout
        last = 0
        t_start = time.time(); plast = 0; pf = None; hold = 0
        if args.probe:
            pf = open(out / "probe.jsonl", "w")
            meta["probe_t0"] = t_start
        while time.time() < t_end and not state["done"] and not state["err"]:
            if args.probe and time.time() - plast >= args.probe_every:
                plast = time.time()
                try:
                    pr = json.loads(json.dumps(E.probe())); pr["wall"] = round(plast - t_start, 2)
                    pf.write(json.dumps(pr) + "\n"); pf.flush()
                    # stop rule: match end (0x0063ba8c == 0xb) seen, then the results screen held, or --probe-after-end s elapsed
                    if pr.get("ui") == 0xb and "end_wall" not in meta:
                        meta["end_wall"] = pr["wall"]; meta["end_tick"] = pr["tick"]; print(f"  match end ui=0xb at tick {pr['tick']} wall {pr['wall']}", flush=True)
                    if "end_wall" in meta and pr["wall"] - meta["end_wall"] >= args.probe_after_end:
                        state["done"] = True; meta["probe_stop"] = "after_end"
                    if args.probe_stop_results and pr.get("fphase") == 3 and pr.get("screen") == 5:
                        hold += 1
                        if hold >= 3: state["done"] = True; meta["probe_stop"] = "results_screen"
                except Exception as e:
                    print("  probe failed", e, flush=True)
            if proc.poll() is not None:
                print(f"  game exited rc={proc.returncode}"); meta["exit"] = proc.returncode; break
            if time.time() - last > 5:
                try: print("  stats", E.stats(), flush=True)
                except Exception as e: print("  stats failed", e)
                try:
                    if args.boot and args.where: print("  where", E.where(), flush=True)
                except Exception as e: print("  stats failed", e)
                last = time.time()
            time.sleep(0.2)
        meta["stats_end"] = E.stats() if proc.poll() is None else None
        rc = 0 if state["done"] else 6
    finally:
        meta["rc"] = rc
        (out / "meta.json").write_text(json.dumps(meta, indent=1))
        if proc.poll() is None:
            proc.kill()
    print(f"=== rc={rc} ckpts={len(meta['ckpt'])}", flush=True)
    return rc


# Named ranges for the diff summary (addresses from re/frida/scenario_launch.py and the survey of 2026-11-01).
REGIONS = [
    (0x008815a0, 0x008815a0 + 4 * 0xd04, "car records 0x008815a0 (4 x 0xd04)"),
    (0x007f0ff0, 0x007f1038, "frame timer block 0x007f0ff0..0x007f1034"),
    (0x007f1038, 0x007f1038 + 4 * 0x4c, "cooked input 0x007f1038"),
    (0x007f14f8, 0x007f14f8 + 4 * 0x4c, "previous cooked input 0x007f14f8"),
    (0x00881560, 0x00881590, "A5 scratch 0x00881560"),
    (0x0088fbe0, 0x0088fbe0 + 64 * 0xb4, "pickup slots 0x0088fbe0"),
    (0x00771968, 0x00771969, "phase 0x00771968"),
    (0x00771984, 0x00771988, "timer drift 0x00771984"),
]


PTR_LO = 0x00995000


def is_ptr(v):
    # Heap range on this machine (0x0146xxxx..0x0f9xxxxx seen 2026-11-01), dword-aligned. The same bit
    # pattern as a float is a magnitude below 4.7e-10, so a float is not taken for a pointer in practice.
    # REPLAY-ORACLE-DESIGN (2026-11-11): lower bound moved from 0x01000000 to PTR_LO = 0x00995000, the end of
    # MASHED.exe's image (ImageBase + SizeOfImage): run t_b put heap blocks at 0x00d0a644 / 0x00d0eee0.
    return PTR_LO <= v < 0x30000000 and v & 3 == 0


def load_norm(path):
    """re/frida/warp_normalize.tsv (RO-WARP-NORMALIZE). Columns: va count stride width action value writer readers note.
    action PIN = write `value` at the warp / race anchor (both sides). MASK:<family> / RULE:<name> = not pinned, scored by
    detorig_report.py as that class. Returns {"pin": [[va, width, value], ...], "mask": {va: class}}."""
    pin, mask = [], {}
    # `path` may be several files joined by commas (RO-MASKS: warp_normalize.tsv,replay_masks.tsv); an earlier file's
    # mask class wins at the same dword (list warp_normalize.tsv first: its names are more specific).
    for one in str(path).split(","):
        for line in Path(one).read_text(encoding="utf-8").splitlines():
            if not line.strip() or line.startswith("#") or line.startswith("va\t"):
                continue
            f = line.split("\t")
            va, cnt, stride, width, action = int(f[0], 16), int(f[1]), int(f[2], 16), int(f[3]), f[4]
            for k in range(cnt):
                a = va + k * stride
                if action == "PIN":
                    pin.append([a, width, int(f[5], 16)])
                else:
                    for j in range(0, max(width, 4), 4):
                        mask.setdefault(a + j, action)
    return {"pin": pin, "mask": mask}


def is_ptr_pair(a, b):
    """A heap-layout difference, not a value difference: the heap starts 0x40000 apart between OFF runs
    and at non-page offsets when the .asi installs hooks (measured 2026-11-01)."""
    return is_ptr(a) and is_ptr(b)


def region_of(va):
    for lo, hi, name in REGIONS:
        if lo <= va < hi:
            return name
    return "other page 0x%08x" % (va & ~0xfff)


def compare(a, b, ign=None):
    A = json.loads((Path(a) / "meta.json").read_text()); B = json.loads((Path(b) / "meta.json").read_text())
    ka = {c["k"]: c for c in A["ckpt"]}; kb = {c["k"]: c for c in B["ckpt"]}
    rows = []
    for k in sorted(set(ka) | set(kb)):
        if k not in ka or k not in kb:
            rows.append({"k": k, "verdict": "MISSING"}); continue
        x, y = ka[k], kb[k]
        da = (Path(a) / x["file"]).read_bytes(); db = (Path(b) / y["file"]).read_bytes()
        diff_all = [i for i in range(0, min(len(da), len(db)), 4) if da[i:i + 4] != db[i:i + 4]]
        # A dword whose two values are both heap addresses is a heap-layout difference (is_ptr_pair).
        ptr = [i for i in diff_all if is_ptr_pair(int.from_bytes(da[i:i + 4], "little"), int.from_bytes(db[i:i + 4], "little"))]
        ptrset = set(ptr)
        diff = [i for i in diff_all if i not in ptrset]
        pages = sorted({(DATA_LO + i) & ~0xfff for i in diff})
        meta_keys = ["n", "dn", "T", "Qlo", "phase", "clk_7f0ff0", "clk_7f0ff4", "frames_7f101c", "holdrand", "rw_cur"]
        mdiff = {m: (x.get(m), y.get(m)) for m in meta_keys if x.get(m) != y.get(m)}
        if x.get("rw_ring") != y.get("rw_ring"): mdiff["rw_ring"] = "differs"
        by_region = {}
        for i in diff:
            r = region_of(DATA_LO + i); by_region[r] = by_region.get(r, 0) + 1
        rows.append({"k": k, "dn": x["dn"], "by_region": by_region, "verdict": "SAME" if not diff and not mdiff else "DIFF",
                     "raw_identical": not diff_all, "ptr_dwords": len(ptr), "dwords": len(diff), "pages": len(pages), "meta": mdiff,
                     "first": [hex(DATA_LO + i) for i in diff[:40]], "page_list": [hex(p) for p in pages[:60]],
                     "sha_a": x["sha256"], "sha_b": y["sha256"]})
    return rows


if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("--label", default="run")
    ap.add_argument("--out", default="")
    ap.add_argument("--hooks", default="")
    ap.add_argument("--fps", default="60")
    ap.add_argument("--negctl", default="", help="negative control at the race anchor: 1 = RW RNG word at the cursor +1, else a hex VA bumped by one")
    ap.add_argument("--rebase", action="store_true", help="set T / Q at the race anchor (runs off_e/off_f/neg_b; made worse, see RESULT)")
    ap.add_argument("--load-sleep-ms", type=int, default=50, help="load hold: real ms slept per main-thread clock call until phase 3 (0 = off)")
    ap.add_argument("--read-wait", action="store_true",
                    help="RO-REF-FIXED-LOAD: at 0x004b6894 (piz read poll loop, FUN_004b67e0) wait for a pending overlapped read, "
                         "so every read costs one progress callback (fixed track-load length and boot count k)")
    ap.add_argument("--read-wait-rtfs", action="store_true",
                    help="RO-REF-FIXED-LOAD: with --read-wait, also wait in the RtFS poll's GetOverlappedResult (0x005510ef, FUN_00551090)")
    ap.add_argument("--boot-sleep-ms", type=int, default=0,
                    help="RO-REF-FIXED-LOAD, --boot only: boot hold, real ms slept per main-thread clock call until tick 1 (0 = off), "
                         "so every boot piz read completes before its first poll (fixed boot count k)")
    ap.add_argument("--watch", default="", help="comma list (max 2) of hex VAs: hardware write watchpoints from the race anchor on (watch.jsonl)")
    ap.add_argument("--watch-from", choices=["anchor", "install"], default="anchor",
                    help="RO-CTL-68BC0C: 'install' also arms --watch at the install (boot mode: PE entry; else the menu) and re-arms at the warp")
    ap.add_argument("--watch-mode", choices=["w", "rw"], default="w",
                    help="RO-CTL-68BC0C follow-up: 'rw' arms the --watch debug registers for read OR write (x86 has no read-only); "
                         "hits are de-duplicated per pc (first 4 per pc sent, then counts at powers of two)")
    ap.add_argument("--watch-stack", type=int, default=0, help="RO-67F0B8-CALLER: also send esp, ebp, a FUZZY backtrace and N raw stack dwords per watch hit (0 = off)")
    ap.add_argument("--call-log", action="store_true", help="log every main-thread clock call from the warp to the race anchor (calllog.bin, 64 B per call)")
    ap.add_argument("--qstep", type=int, default=15000, help="QPC counts per main-thread QPC call")
    ap.add_argument("--clock", choices=["n", "tick"], default="n",
                    help="n: the clock advances per main-thread call (pilot); tick: only at --tick-va's entry (REPLAY-ORACLE-DESIGN)")
    ap.add_argument("--simret", default="", help="REPLAY-SIMRETURN-COMPARE-62: hex VA (e.g. 0x004111c0); one extra tick-format record at the return of its first call after the race anchor, in <out>/simret/ (needs the tick record)")
    ap.add_argument("--tick-va", default="0x00493390", help="tick boundary: FUN_00493390 frame timer, once per main-loop iteration")
    ap.add_argument("--qtick", type=int, default=166667, help="QPC counts per tick (QPF 10^7 / 60)")
    ap.add_argument("--ttick", type=int, default=17, help="timeGetTime / GetTickCount ms per tick")
    ap.add_argument("--tick-cap", type=int, default=3000, help="ticks hashed from the race anchor on")
    ap.add_argument("--tick-block", type=int, default=1024, help="bytes per hashed block")
    ap.add_argument("--tick-hash", action="store_true", help="per-tick block hashes with --clock n")
    ap.add_argument("--tick-raw", default="", help="comma list of LO-HI hex VA ranges copied raw into every tick record")
    ap.add_argument("--q0", default="0x40000000", help="virtual QPC start (low dword)")
    ap.add_argument("--call-log-race", action="store_true", help="keep the call log on past the race anchor (until 4096 calls)")
    ap.add_argument("--call-log-boot", action="store_true",
                    help="RO-CTL-WARP-N: --boot only, log every main-thread clock call from the install to the first tick (calllog_boot.bin)")
    ap.add_argument("--normalize", default="", help="boot-counter normalisation file (re/frida/warp_normalize.tsv): its PIN rows are written on the original")
    ap.add_argument("--normalize-at", choices=["warp", "anchor", "both"], default="both", help="when the PIN rows are written")
    ap.add_argument("--audio-off", choices=["warp", "anchor"], default="", help="suspend every non-main thread whose start address is in MASHED.exe (the __beginthread audio workers) at the warp or the race anchor")
    ap.add_argument("--poison", choices=["stale", "pos"], default="", help="overwrite the unwritten event-ring fields at every ring consumer from the race anchor on (pos = also type-4 +0x24, a read field)")
    ap.add_argument("--poison-value", default="0x7fc0dead", help="poison dword (hex)")
    ap.add_argument("--warp-clock", type=int, default=0, help="tick clock: set the virtual T / Q to start + K ticks at the warp, before the timer pin (PROV-INSITU)")
    ap.add_argument("--prov", default="", help="PROV-INSITU bodies JSON (re/tools/prov/provlink.py): inline JMP to each DDK body from the warp on")
    ap.add_argument("--prov-rvas", default="", help="comma list: only these bodies of --prov")
    ap.add_argument("--prov-wlog", type=int, default=0, help="PROV-WRITESET: single-step log of the first N calls of every --prov body (detorig.js wsInstall)")
    ap.add_argument("--prov-wstride", default="", help="PROV-WRITESET-SCENARIO: JSON {rva: K}; with --prov-wlog N step every K-th call (1, K+1, ...) up to N stepped calls per body")
    ap.add_argument("--prov-wcap", type=int, default=0, help="PROV-WRITESET-SCENARIO: write-log capacity in records (default 2097152, 40 B each)")
    ap.add_argument("--prov-warm", choices=["", "anchor"], default="", help="PROV-WRITESET-SCENARIO: with --prov-wstride, step no call before the race anchor")
    ap.add_argument("--crash-catch", type=float, default=0, help="PROV-CRASH-12: arm a first-fault exception handler at the install and sample the main thread's EIP once N stalls this many seconds (crash.jsonl)")
    ap.add_argument("--crash-system", action="store_true", help="T2-RACEPATH-CENSUS: with --crash-catch, also log the first 16 exceptions Frida types 'system' (logging only)")
    ap.add_argument("--crash-fpmask", action="store_true", help="T2-RACEPATH-CENSUS: with --crash-catch, a native first-in-chain VEH masks the x87/SSE precision exception on 0xC000008F / 0xC00002B5 and continues (logged in prov.json fpmask)")
    ap.add_argument("--crash-exit", action="store_true", help="T2-RACEPATH-CENSUS: with --crash-catch, record a backtrace at ExitProcess / TerminateProcess / NtTerminateProcess / RtlExitUserProcess")
    ap.add_argument("--prov-snap", default="", help="T2-RACEPATH-CENSUS: comma list rva[:enter|leave][#N]; with --prov-count, copy every counter at the first (or N-th) enter/leave of each (prov.json snaps)")
    ap.add_argument("--prov-probe", action="store_true", help="T2-RACETICK-CENSUS: with --prov-count, attach each counter as a probe (bare onEnter pointer, no return-address replacement)")
    ap.add_argument("--prov-rlog", default="", help="RACE-LOAD-RAND-COUNT-231: comma list of RVAs whose calls go into an ordered native log (index, return address, tid, arg0): rlog_<stage>.bin/.json; needs --prov-count")
    ap.add_argument("--census-sites", default="", help="RACE-TICK-CENSUS-TICK1-ORIG: va<TAB>byte file; counting INT3 census of every site from the race anchor (census_t1/final/end.bin)")
    ap.add_argument("--census-tick", default="0x004111c0", help="RACE-TICK-CENSUS-TICK1-ORIG: race tick entry that splits the census counts")
    ap.add_argument("--census-limit", type=int, default=300, help="RACE-TICK-CENSUS-TICK1-ORIG: counting stops at the leave of this tick entry")
    ap.add_argument("--prov-count", default="", help="comma list or file of RVAs that get a native call counter only (census)")
    ap.add_argument("--warp-at", type=int, default=600, help="N after install at which the warp runs")
    ap.add_argument("--boot", action="store_true", help="RO-MENU-REPLAY: frida-spawn, install at the PE entry point, hash every tick from boot (needs --clock tick)")
    ap.add_argument("--warp-tick", type=int, default=0, help="boot mode: tick (from process start) at which the warp runs; must find the main menu")
    ap.add_argument("--boot-step", type=int, default=1, help="boot mode: ms per main-thread timeGetTime / GetTickCount call before the first tick")
    ap.add_argument("--boot-qstep", type=int, default=15000, help="boot mode: QPC counts per main-thread QPC call before the first tick")
    ap.add_argument("--where", action="store_true", help="boot mode: print the main thread's backtrace with every stats line")
    ap.add_argument("--neg-tick", type=int, default=0, help="boot mode: apply --negctl at this tick instead of the race anchor")
    ap.add_argument("--menu-ckpt", action="store_true", help="boot mode: full-image checkpoint k=100 at the warp, before its writes")
    ap.add_argument("--ckpt-ticks", default="", help="RO-FIRST-DIVERGENCE, boot mode: comma list of ticks with a full-image checkpoint "
                                                       "(k = 200 + index; tick 0 = at the install, the PE entry point). Tick t's dump "
                                                       "is taken after tick t's record (ticks.bin index t - 1; detorig_firstdiv.py checks it)")
    ap.add_argument("--rec", action="store_true", help="RO-INPUT-RECORD: log the FUN_00497310 player-0 return values from the race anchor on (inputrec.json / inputrec.bin), native, no Interceptor")
    ap.add_argument("--input-json", default="", help="RO-INPUT-RECORD: scripted input from a replay.json (rows [tick after anchor, player, control, value], player 0 only), keyed by tick instead of by clock call")
    ap.add_argument("--asi", action="store_true", help="RO-ORIG-ASI: run the boot-mode replay in mashed_re_dev.asi (MASHED_REPLAY_ASI), no Frida; needs --boot --clock tick")
    ap.add_argument("--scen", default="", help="SOAK-P0: scenario JSON {track, mode, rule, car, team, cars, slots?, input?} replacing SCENARIO and INPUT")
    ap.add_argument("--probe", action="store_true", help="SOAK-P0: no checkpoints / no end event; poll rpc probe() into probe.jsonl until the stop rule or --timeout")
    ap.add_argument("--probe-every", type=float, default=1.0, help="SOAK-P0: seconds between probe samples")
    ap.add_argument("--probe-after-end", type=float, default=60.0, help="SOAK-P0: seconds to keep sampling after DAT_0063ba8c == 0xb")
    ap.add_argument("--probe-stop-results", action="store_true", help="SOAK-P0: stop once frontend phase 3 and screen type 5 hold for 3 samples")
    ap.add_argument("--menu-wait", type=float, default=2.0)
    ap.add_argument("--timeout", type=float, default=600)
    ap.add_argument("--compare", nargs=2, metavar=("DIR_A", "DIR_B"))
    a = ap.parse_args()
    if a.compare:
        rows = compare(*a.compare)
        for r in rows:
            print(json.dumps({k: v for k, v in r.items() if k not in ("page_list",)}))
        same = sum(r["verdict"] == "SAME" for r in rows)
        print(f"determinism: {same}/{len(rows)} checkpoints identical")
        sys.exit(0)
    if not a.out:
        ap.error("--out required")
    sys.exit(run(a))
