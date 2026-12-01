"""CRT-MATH-FINAL-FORM (L-190 (1)): name the functions `ddkobj.py check` reports not-in-map, with the cause.

    py -3.12 re/tools/ddkobj/notinmap.py [--out <build dir>] [--tsv <out tsv>]

For each not-in-map row (ddkobj_summary.json `not_in_map_rvas`; RUN43_REPORT.md:17 listed 12 unclassified of 15), read
from the build json, link_ddk.rsp and mashed_re_ddk.map:
  - the DDK object that defines it, its exe symbol, whether its section is a COMDAT (/OPT:REF removes an unreferenced
    COMDAT, so the image has no body to compare);
  - every section on the link line that relocates to that symbol (another object's undefined external of the name, or
    another section of the defining object), and whether that section survived the link: a section survives when one of
    the symbols it defines is in the map.
Cause:
  opt-ref       the section is a COMDAT and no surviving section references it: /OPT:REF removed it. The VS2022 build
                keeps the caller's other copy (or the caller is itself removed), so the DDK body is dead in this link.
  KEPT-REF      a surviving section references it and it is still not in the map: needs a look (not expected).
  no-ref-nocomdat   not a COMDAT and not referenced (not expected).
"""
import argparse
import json
import pathlib
import re
import sys

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import coffedit as CE  # noqa: E402

ROOT = HERE.parents[2]
IMAGE_SCN_LNK_COMDAT = 0x00001000


def map_names(mp):
    names = set()
    for line in mp.read_text(errors="replace").splitlines():
        m = re.match(r"\s*[0-9a-fA-F]{4}:[0-9a-fA-F]{8}\s+(\S+)\s+[0-9a-fA-F]{8}\s", line)
        if m:
            names.add(m.group(1))
    return names


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default=str(ROOT / "mashedmod" / "build" / "ddkobj"))
    ap.add_argument("--tsv")
    a = ap.parse_args()
    out = pathlib.Path(a.out)
    rep = json.loads((out / "ddkobj_build.json").read_text())
    summ = json.loads((out / "ddkobj_summary.json").read_text())
    inmap = map_names(out / "mashed_re_ddk.map")
    want = set(summ["not_in_map_rvas"])
    defs = []
    for u in rep["units"]:
        if u["status"] != "ok":
            continue
        for d in u["defs"]:
            if d["rva"] in want and d["exe"] not in inmap:
                defs.append((d["rva"], u, d))
    names = {d["exe"] for _r, _u, d in defs}
    refs = {n: [] for n in names}       # name -> [(obj, section, kept)]
    objs = [l.strip().strip('"') for l in (out / "link_ddk.rsp").read_text().splitlines() if l.strip()]
    for o in objs:
        p = pathlib.Path(o)
        if p.suffix.lower() != ".obj" or not p.exists():
            continue
        try:
            co = CE.Coff.load(p)
        except Exception:   # noqa: BLE001  (not a plain COFF object)
            continue
        hit = {si for si, s in enumerate(co.slots) if s is not None and s.name in refs}
        if not hit:
            continue
        sec_syms = {}
        for s in co.syms:
            if s.sec > 0:
                sec_syms.setdefault(s.sec, []).append(s.name)
        for sec in co.sections:
            if sec.name.startswith(".debug"):
                continue
            for _off, si, _t in sec.relocs:
                if si in hit:
                    tgt = co.slots[si]
                    if tgt.sec == sec.index:
                        continue      # a self reference
                    kept = any(n in inmap for n in sec_syms.get(sec.index, []))
                    refs[tgt.name].append((p.name, ",".join(n for n in sec_syms.get(sec.index, [])
                                                             if not n.startswith((".", "$"))) or sec.name, kept))
    lines = ["rva\tsrc\texe_symbol\tcomdat\treferencing_sections\tkept_refs\tcause"]
    for rva, u, d in sorted(defs, key=lambda x: (x[0], x[2]["exe"])):
        co = CE.Coff.load(u["obj"])
        comdat = bool(co.section(d["sec"]).flags & IMAGE_SCN_LNK_COMDAT)
        r = sorted(set(refs.get(d["exe"], [])))
        kept = [x for x in r if x[2]]
        cause = "KEPT-REF" if kept else ("opt-ref" if comdat else "no-ref-nocomdat")
        rs = "; ".join(f"{o}:{s}{' (kept)' if k else ''}" for o, s, k in r) or "-"
        lines.append(f"{rva}\t{u['src']}\t{d['exe']}\t{'yes' if comdat else 'no'}\t{rs}\t{len(kept)}\t{cause}")
    text = "\n".join(lines) + "\n"
    if a.tsv:
        pathlib.Path(a.tsv).write_text(text)
    print(text, end="")
    tally = {}
    for ln in lines[1:]:
        c = ln.split("\t")[-1]
        tally[c] = tally.get(c, 0) + 1
    print(f"[notinmap] {len(lines) - 1} rows ({len(want)} rvas): {tally}")


if __name__ == "__main__":
    main()
