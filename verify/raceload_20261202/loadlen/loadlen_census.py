# T2-LOADLEN-3-VS-108: class the clock calls that make up each side's load length (dn_warp) and read the
# load-length-dependent word 0x007f1010 around the race anchor on both sides. Read-only over committed-run raw data.
#   py -3.12 verify/raceload_20261202/loadlen/loadlen_census.py REF_DIR EXE_DIR
# REF_DIR = ref1 (detorig.py, calllog.bin = one 64-byte record per main-thread clock call from the warp to the anchor:
# [N, kind, esp[0..13]], esp[0] = return address of the clock call). EXE_DIR = the exe arm (PortTop_ReplayTrace.cpp files).
import hashlib, json, struct, sys
from collections import Counter
from pathlib import Path

import numpy as np

TEXT_LO, TEXT_HI = 0x00401000, 0x005cc000
MARK = {0x00429297: "FUN_00429290 (piz progress callback) -> 0x0045d3f0",
        0x004b305c: "0x004b305c",
        0x004950ce: "0x004950b0 QpcTimeScaledTo3Mhz QPC call",
        0x005ab058: "0x005ab040 QPC call"}
WORDS = [0x007f1010, 0x007f0ff0, 0x007f1030]


def sha(p):
    return hashlib.sha256(Path(p).read_bytes()).hexdigest()


def calllog(d):
    b = (Path(d) / "calllog.bin").read_bytes()
    out = []
    for o in range(0, len(b) - 63, 64):
        w = struct.unpack_from("<16I", b, o)
        out.append((w[0], w[1], [x for x in w[2:] if TEXT_LO <= x < TEXT_HI]))
    return out


def klass(frames):
    ret = frames[0] if frames else 0
    if ret == 0x004950ce:
        return "A 0x004950b0 (matched QpcTimeScaledTo3Mhz) <- " + (f"0x{frames[1]:08x}" if len(frames) > 1 else "?")
    if 0x00429297 in frames:
        via = " (stack also holds 0x004b305c)" if 0x004b305c in frames else " (stack holds 0x005a60bf only)"
        return "B 0x005ab040 <- 0x005a6ea9 <- 0x005a60bf <- 0x0045d414 <- 0x00429297 (FUN_00429290 callback)" + via
    return "C ret 0x%08x, frames %s" % (ret, " ".join(f"0x{x:08x}" for x in frames[1:4]))


def ticks(d):
    m = json.loads((Path(d) / "meta.json").read_text())
    t = m["ticks"]
    raw = np.fromfile(Path(d) / t["file"], dtype="<u4")
    recw = t["recw"]
    recs = raw[: (raw.size // recw) * recw].reshape(-1, recw)
    off = 2 + t["nblk"]
    va = []
    for lo, hi in t["raw"]:
        va += list(range(lo, hi, 4))
    return m, recs, {v: off + i for i, v in enumerate(va)}


def f32(u):
    return struct.unpack("<f", struct.pack("<I", int(u)))[0]


def main(ref, exe):
    print(f"ref {ref}: calllog.bin sha256 {sha(Path(ref) / 'calllog.bin')}, meta.json sha256 {sha(Path(ref) / 'meta.json')}")
    print(f"exe {exe}: meta.json sha256 {sha(Path(exe) / 'meta.json')}, ticks.bin sha256 {sha(Path(exe) / 'ticks.bin')}")
    print(f"ref ticks.bin sha256 {sha(Path(ref) / 'ticks.bin')}")
    for nm, d in (("ref", ref), ("exe", exe)):
        m = json.loads((Path(d) / "meta.json").read_text())
        r, w = m.get("race") or {}, m.get("warp") or {}
        print(f"{nm}: warp N {w.get('n')} tick {w.get('tick')}; race anchor N {r.get('n')} tick {r.get('tick')} dn_warp "
              f"{r.get('dn_warp')}; rw_polls {r.get('rw_polls')} rw_waits {r.get('rw_waits')}; bootlen "
              f"{ {k: (m.get('bootlen') or {}).get(k) for k in ('n', 'qpc', 'tgt', 'rw_polls')} }")
    cl = calllog(ref)
    print(f"\nref load window: {len(cl)} clock calls logged (kind 1 = QPC: {sum(1 for c in cl if c[1] == 1)}, "
          f"kind 0 = timeGetTime/GetTickCount: {sum(1 for c in cl if c[1] == 0)}), N {cl[0][0]}..{cl[-1][0]}")
    c = Counter(klass(f) for _, _, f in cl)
    for k, v in sorted(c.items()):
        print(f"  {v:4d}  {k}")
    print("  order (N: class letter): " + " ".join(f"{n}:{klass(f)[0]}" for n, _, f in cl if klass(f)[0] != "B"))
    print("\n0x007f1010 / 0x007f0ff0 / 0x007f1030 raw words at the records around the anchor (record i = boundary of tick i+1)")
    for nm, d in (("ref", ref), ("exe", exe)):
        m, recs, col = ticks(d)
        for i in range(max(0, 297), min(len(recs), 303)):
            vals = []
            for v in WORDS:
                if v in col:
                    u = int(recs[i, col[v]])
                    vals.append(f"0x{v:08x}=0x{u:08x}" + (f" ({f32(u):.6f})" if v == 0x007f1010 else f" ({u})"))
                else:
                    vals.append(f"0x{v:08x}=not raw")
            print(f"  {nm} record {i} tick {int(recs[i, 0])} N {int(recs[i, 1])}: " + ", ".join(vals))
        print(f"  {nm}: {len(recs)} records")


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2])
