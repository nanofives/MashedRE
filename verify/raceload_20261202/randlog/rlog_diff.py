# RACE-LOAD-RAND-COUNT-231: diff the ordered call logs of the original (detorig.py --prov-rlog, rlog_<stage>.bin/.json) and
# the port (rlog_port.py, <arm>.rlog.bin/.json) over the window warp -> race anchor.
# Original window: records [at_warp, at_anchor) of rlog_anchor. Port window: from the first _ddkcrt_srand(0x12345678) (the
# warp pin, PortTop_Replay PinRngs; the init self-test also seeds it) to the second (the anchor pin).
# Every return address is named "<callee> <- <caller site>": original = the absolute address in MASHED.exe; port = the map
# symbol containing it, translated to the original RVA when the symbol names one (8 hex digits after '_' in the name)
# and the offset is taken from that symbol's start (the DDK object of a matched unit has the original's layout).
#   py -3.12 rlog_diff.py <orig_dir> <port_out_dir> <arm> [--out <md>]
import json, re, struct, sys
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from rlog_port import read_map  # noqa: E402

PIN = 0x12345678


def recs(b):
    return [struct.unpack_from("<4I", b, i) for i in range(0, len(b), 16)]


def orig_events(d):
    j = json.loads((d / "rlog_anchor.json").read_text())
    names = [x.lower().replace("0x", "") for x in j["names"]]
    r = recs((d / "rlog_anchor.bin").read_bytes())
    lo, hi = j["at_warp"], j["at_anchor"]
    ev = [(names[i], f"{ret:08x}", tid, a0) for i, ret, tid, a0 in r[lo:hi]]
    return ev, {"n": j["n"], "stored": j["stored"], "at_warp": lo, "at_anchor": hi, "pre_warp": r[:lo]}


def port_events(d, arm):
    j = json.loads((d / f"{arm}.rlog.json").read_text())
    want = j["want"]
    base_rt = int(j["rlog"]["base"], 16)
    mbase, syms = read_map(Path(j["map"]))
    fsyms = [s for s in syms if s[0] >= mbase]
    addrs = [s[0] for s in fsyms]
    import bisect

    def name(ret):
        a = ret - base_rt + mbase
        k = bisect.bisect_right(addrs, a) - 1
        if k < 0:
            return f"?{a:08x}"
        s = fsyms[k]
        off = a - s[0]
        m = re.search(r"_([0-9a-fA-F]{8})(?:@|$|_)", s[1])
        if m and off < 0x4000:
            return f"{int(m.group(1), 16) + off:08x}"
        return f"{s[1]}+{off:x}"

    r = recs((d / f"{arm}.rlog.bin").read_bytes())
    pins = [k for k, (i, ret, tid, a0) in enumerate(r) if want[i] == "005c228e" and a0 == PIN and "PinRngs" in name(ret)]
    lo = pins[0] + 1 if pins else 0
    hi = pins[1] if len(pins) > 1 else len(r)
    ev = [(want[i], name(ret), tid, a0) for i, ret, tid, a0 in r[lo:hi]]
    pre = Counter(want[i] for i, *_ in r[:lo])
    return ev, {"n": j["rlog"]["n"], "stored": j["rlog"]["stored"], "srand_pins": pins, "lo": lo, "hi": hi, "pre_warp": pre,
                "srand_all": [(k, f"{r[k][3]:08x}", name(r[k][1])) for k, (i, *_x) in enumerate(r) if want[i] == "005c228e"]}


def main():
    od, pd, arm = Path(sys.argv[1]), Path(sys.argv[2]), sys.argv[3]
    outp = Path(sys.argv[sys.argv.index("--out") + 1]) if "--out" in sys.argv else None
    oe, oi = orig_events(od)
    pe, pi = port_events(pd, arm)
    L = []
    L.append(f"original window: records {oi['at_warp']}..{oi['at_anchor']} of {oi['n']} ({len(oe)} events); "
             f"port window: records {pi['lo']}..{pi['hi']} of {pi['n']} ({len(pe)} events), srand pins at {pi['srand_pins']}")
    L.append(f"port srand calls (record, seed, caller): {pi['srand_all'][:12]}")
    L.append(f"port calls before the warp pin by callee: {dict(pi['pre_warp'])}")
    L.append("")
    L.append("| callee | caller site | original | port |")
    L.append("|---|---|---|---|")
    co = Counter((c, s) for c, s, *_ in oe)
    cp = Counter((c, s) for c, s, *_ in pe)
    for k in sorted(set(co) | set(cp)):
        mark = "" if co[k] == cp[k] else " **differs**"
        L.append(f"| {k[0]} | {k[1]} | {co[k]} | {cp[k]}{mark} |")
    L.append("")
    # first difference of the ordered sequence (callee, caller site)
    so = [(c, s) for c, s, *_ in oe]
    sp = [(c, s) for c, s, *_ in pe]
    k = next((i for i in range(min(len(so), len(sp))) if so[i] != sp[i]), min(len(so), len(sp)))
    L.append(f"ordered (callee, caller site) sequences: identical for the first {k} events (original {len(so)}, port {len(sp)})")
    for lab, s, e in (("original", so, oe), ("port", sp, pe)):
        L.append(f"  {lab} events {max(0, k - 4)}..{k + 6}:")
        for i in range(max(0, k - 4), min(len(s), k + 7)):
            L.append(f"    {i:5d} {e[i][0]} <- {e[i][1]} arg0 {e[i][3]:08x} tid {e[i][2]}")
    # first difference restricted to the rand path (0x005c229b / 0x00564310 / 0x00564c80 and its 3 callers)
    RP = {"005c229b", "00564310", "00564c80", "00559c40", "0055ab30", "0055ae70"}
    ro = [x for x in oe if x[0] in RP]
    rp = [x for x in pe if x[0] in RP]
    k2 = next((i for i in range(min(len(ro), len(rp))) if ro[i][:2] != rp[i][:2]), min(len(ro), len(rp)))
    L.append("")
    L.append(f"rand-path subsequence: identical for the first {k2} events (original {len(ro)}, port {len(rp)})")
    for lab, s in (("original", ro), ("port", rp)):
        L.append(f"  {lab} events {max(0, k2 - 4)}..{k2 + 6}:")
        for i in range(max(0, k2 - 4), min(len(s), k2 + 7)):
            L.append(f"    {i:5d} {s[i][0]} <- {s[i][1]} arg0 {s[i][3]:08x} tid {s[i][2]}")
    txt = "\n".join(L)
    print(txt)
    if outp:
        outp.write_text(txt + "\n")


if __name__ == "__main__":
    main()
