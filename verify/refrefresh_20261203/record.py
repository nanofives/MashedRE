"""REF-REFRESH-ON-NEW-BOARD: one-page record of a ref_arms.py run for the commit (ctx sidecar with the Windows boot time, meta
race / bootlen, the log's key lines) plus the raw-file sha256 list (raw stays on D:).
    py -3.12 verify/refrefresh_20261203/record.py <label> [<label> ...]"""
import hashlib, json, sys
from pathlib import Path

OUT = Path(__file__).resolve().parent / "runs"
OUT.mkdir(exist_ok=True)
sha = lambda p: hashlib.sha256(p.read_bytes()).hexdigest()
for L in sys.argv[1:]:
    D = Path("D:/MashedWT/RO-REF-NEWBOARD_data") if L in ("ref1", "ref2") else Path("D:/MashedWT/REF-REFRESH-ON-NEW-BOARD_data")
    ctx = json.loads((D / f"{L}.ctx.json").read_text())
    m = json.loads((D / L / "meta.json").read_text())
    log = (D / f"{L}.log").read_text(errors="replace").splitlines()
    keys = ("bootlen", "warp at", "race anchor", "=== rc", "exited", "error", "crash", "Traceback")
    # 0x00911f80 (FUN_004c7a70, set at game start from the attached display) from the tick-1 checkpoint dump
    w = "n/a"
    for c in m.get("ckpt") or []:
        if c.get("k", 0) >= 200 and int(c.get("tick", -1)) == 1 and (D / L / c["file"]).exists():
            b = (D / L / c["file"]).read_bytes()
            o = 0x00911f80 - 0x005ea000
            w = f"0x{int.from_bytes(b[o:o + 4], 'little'):x}" if len(b) >= o + 4 else "dump too short"
    disp = ctx.get("display")
    if disp is None:
        side = Path(__file__).resolve().parent / "runs" / "display_ref1_ref2.json"
        disp = {"note": f"driver started before the display probe existed; snapshot {side.name} (same boot)",
                **(json.loads(side.read_text()) if side.exists() else {})}
    lines = [f"# run {L} (REF-REFRESH-ON-NEW-BOARD)", "",
             f"0x00911f80 at tick 1: {w}", f"display: {json.dumps(disp)[:700]}",
             f"dir {D.as_posix()}/{L}", f"root {ctx['root']}", f"harness head {ctx['harness_head']}",
             f"Windows boot: LastBootUpTime {ctx['boot_time'].get('LastBootUpTime')} (GetTickCount64: "
             f"{ctx['boot_time'].get('from_GetTickCount64')})",
             f"wall {ctx['start']} -> {ctx['end']}  rc {ctx['rc']}",
             f"root hashes unchanged by the run: {ctx['root_hashes_before'] == ctx['root_hashes_after']}",
             f"MASHED.exe {ctx['root_hashes_before'].get('MASHED.exe')}  gamesave.bin {ctx['root_hashes_before'].get('gamesave.bin')}",
             f"race {json.dumps(m.get('race'))[:400]}", f"bootlen {json.dumps(m.get('bootlen'))[:300]}",
             f"lock before: {' | '.join(ctx['lock_before'])}", f"argv: {ctx['argv']}", "", "log key lines:"]
    lines += ["  " + l[:300] for l in log if any(k in l for k in keys)]
    (OUT / f"{L}.md").write_text("\n".join(lines) + "\n", encoding="utf-8")
    files = [D / f"{L}.log", D / f"{L}.ctx.json"] + sorted(p for p in (D / L).iterdir() if p.is_file())
    (OUT / f"RAW_SHA256_{L}.txt").write_text("".join(f"{sha(p)} *{p.relative_to(D).as_posix()}\n" for p in files))
    print(f"{L}: boot {ctx['boot_time'].get('LastBootUpTime')} rc {ctx['rc']} race {json.dumps(m.get('race'))[:120]}")
