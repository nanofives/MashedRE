# PROV-INSITU per-tick verdict (2026-11-11): one detorig.py run with DDK bodies installed (--prov) against a reference
# run of the same configuration with no body, using a second reference run to name the blocks that differ between two
# unmodified runs (the MASK / RULE blocks of RO-WARP-NORMALIZE).
#
# Unlike detorig_ticks.py (which does not end the count on a CONSTANT block, one that differs from tick 0 on), every
# block outside the allowed set counts from tick 0: the bodies go live at the warp, before the load, so a divergence
# made during the load shows as a block that already differs at tick 0.
#
#   py -3.12 re/frida/prov_compare.py RUN REF_A REF_B [--json OUT]
# Verdict: IDENTICAL-FOR-N (N = ticks compared) or DIVERGED at tick t with the blocks (and raw words) that differ.
import argparse, json, struct, sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from detorig import DATA_LO, is_ptr_pair, region_of
from detorig_ticks import load


def diffs(ra, rb, nblk, n):
    return [{j for j in range(2, 2 + nblk) if ra[i][j] != rb[i][j]} for i in range(n)]


def _masked():
    """MASK:* rows of re/frida/warp_normalize.tsv (OS-assigned, library-owned, set before any hook) plus the RULE rows
    that hold OS handles / messages / the stdout cursor (HWND, WINMSG, FILEPTR). The STACKROW / RINGSTALE / RWPAD /
    RING4 rules are not masked: a body under test can write those structures."""
    out = set()
    for ln in (Path(__file__).resolve().parent / "warp_normalize.tsv").read_text(encoding="utf-8").splitlines():
        f = ln.split("	")
        if len(f) < 5 or not f[0].startswith("0x"):
            continue
        act = f[4]
        if act.startswith("MASK:") or act in ("RULE:HWND", "RULE:WINMSG", "RULE:FILEPTR"):
            va, cnt, stride, width = int(f[0], 16), int(f[1]), int(f[2], 16), int(f[3])
            for k in range(cnt):
                for o in range(0, max(width, 4), 4):
                    out.add(va + k * stride + o)
    return out


MASKED = _masked()
MASKED_LIST = sorted(MASKED)


# TIMER-PHASE rule (PROV-INSITU, measured 2026-11-11): three dwords of the frame-timer block hold values set during
# the load and rewritten at the first tick: 0x007f1010 (float), 0x007f102c and 0x007f1030 (one 50,000-count step
# apart between runs). At tick 0 they differ between unmodified-body runs: x_b1b (body 0x00477e60, 0 calls before the
# race anchor) and g95 against x_ref, with load lengths 118 / 119, and t95_150443_001_14 at 119 / 119. The block is
# equal again from tick 1 in all of them. Applied only at tick 0, only when that block is the one bad block and the
# raw copy of 0x007f0c00..0x007f1400 shows no other differing dword in it. Any reader that used the tick-0 values
# would move state that the later ticks still compare.
LOADLEN_BLOCK, LOADLEN_DWORDS = 0x007f1000, {0x007f1010, 0x007f102c, 0x007f1030}


def loadlen_rule(x, y, bad, raw_va, nblk, blk, mr, ma, notes):
    if [DATA_LO + (j - 2) * blk for j in bad] != [LOADLEN_BLOCK]:
        return False
    words = {raw_va[j - 2 - nblk] for j in range(2 + nblk, len(x)) if x[j] != y[j]
             and LOADLEN_BLOCK <= raw_va[j - 2 - nblk] < LOADLEN_BLOCK + blk}
    if not raw_va or not any(LOADLEN_BLOCK <= v < LOADLEN_BLOCK + blk for v in raw_va) or not words or not words <= LOADLEN_DWORDS:
        return False
    notes.append(f"race tick 0: {sorted(hex(w) for w in words)} differ, load lengths {mr['race'].get('dn_warp')} / {ma['race'].get('dn_warp')} (TIMER-PHASE rule)")
    return True


PHASE_NAME = {0: "boot", 1: "menu", 2: "load", 3: "race"}


# ALLOWED SET (ORACLE-ALLOWED-SET-62, run 63): the dwords that differ between two unmodified runs of the original live in one
# committed data file, re/frida/oracle_allowed_set.tsv (each entry with its writer address or an [UNCERTAIN] and its test).
# This module reads it; nothing here hard-codes an address of the set. Rules (column `rule`):
#   VARIANT    (RO-BOOT-BLOCK-MASK, 2026-11-13) the block is hash-only in the tick records, and a MASK row in a hash-only block
#              would drop the whole block, so the block is decided here: when its hash differs, the two runs' checkpoint
#              dumps (ckptNN.data.bin = .data 0x005ea000..) must agree on every dword of the block outside the entry's words,
#              and the hash must change at the same ticks in both runs. A run with a raw range over the block takes the
#              per-dword path with the words dropped. ptr_eq 1: heap-pointer pairs count as equal outside the words, as the
#              tick hash does (detorig.js tick hash, detorig.is_ptr; RO-CTL-68BC0C).
#   IOBUF:<k>  a file-read buffer: words dropped per dword where raw; a hash-only block of the entry is allowed at record i only
#              when a raw word of the same entry differs at record i and the block hash is equal again within k records.
# Before run 63 the boot words (0x00773c40..0x00773d43, 0x00773d60) and the pad words 0x0068bc0c / 0x0068bc1c were constants
# here; they are rows BOOT-EXEPATH, BOOT-K32PTR and PAD-68BC of the file now, with the same rule.
ALLOWED_SET_FILE = Path(__file__).resolve().parent / "oracle_allowed_set.tsv"


def _words(spec):
    out = set()
    for part in spec.split(","):
        part = part.strip()
        if "-" in part:
            lo, hi = (int(x, 16) for x in part.split("-"))
            out |= set(range(lo, hi, 4))
        elif part:
            out.add(int(part, 16))
    return out


def load_allowed_set(path=ALLOWED_SET_FILE):
    """{'variant': {block: (words, ptr_eq)}, 'iobuf': {block: (words, k, id)}, 'name': {block: id}, 'entries': {id: words},
    'sha256': ...}. Every word must sit in its row's block."""
    import hashlib
    raw = Path(path).read_bytes()
    variant, iobuf, name, entries = {}, {}, {}, {}
    hdr = None
    for ln in raw.decode("utf-8").splitlines():
        if not ln.strip() or ln.startswith("#"):
            continue
        f = ln.split("\t")
        if hdr is None:
            hdr = f
            continue
        r = dict(zip(hdr, f))
        blk, words = int(r["block"], 16), _words(r["words"])
        assert all(blk <= w < blk + 0x400 for w in words), f"allowed set row {r['id']}: a word outside block {blk:#010x}"
        entries.setdefault(r["id"], set()).update(words)
        name[blk] = name.get(blk, r["id"]) if name.get(blk) in (None, r["id"]) else name[blk] + "+" + r["id"]
        if r["rule"] == "VARIANT":
            w0, p0 = variant.get(blk, (set(), False))
            variant[blk] = (w0 | words, p0 or r["ptr_eq"] == "1")
        elif r["rule"].startswith("IOBUF:"):
            w0 = iobuf.get(blk, (set(), 0, r["id"]))[0]
            iobuf[blk] = (w0 | words, int(r["rule"].split(":", 1)[1]), r["id"])
        else:
            raise ValueError(f"allowed set row {r['id']}: unknown rule {r['rule']}")
    assert not set(variant) & set(iobuf), "a block is both VARIANT and IOBUF"
    return {"variant": variant, "iobuf": iobuf, "name": name, "entries": entries,
            "sha256": hashlib.sha256(raw).hexdigest(), "file": str(path)}


ALLOWED = load_allowed_set()
BOOT_BLOCK = 0x00773c00
PAD_BLOCK = 0x0068bc00
# hash-only block -> (words dropped, pointer pairs equal outside them)
VARIANT_BLOCKS = ALLOWED["variant"]
BOOT_WORDS = VARIANT_BLOCKS.get(BOOT_BLOCK, (set(), False))[0]
PAD_WORDS = VARIANT_BLOCKS.get(PAD_BLOCK, (set(), False))[0]
IOBUF_BLOCKS = ALLOWED["iobuf"]
VARIANT_WORDS = set().union(*(w for w, _ in VARIANT_BLOCKS.values()), *(w for w, _, _ in IOBUF_BLOCKS.values()))
# note labels: the two pre-run-63 blocks keep their old labels (scripts grep "boot-variant")
VARIANT_NAME = {b: {BOOT_BLOCK: "boot-variant", PAD_BLOCK: "pad-variant"}.get(b, "variant " + ALLOWED["name"][b])
                for b in VARIANT_BLOCKS}


def _ckpt_blocks(rundir, lo, size):
    """{ckpt index: bytes of [lo, lo+size) from ckptNN.data.bin}; {} when the run has none."""
    out = {}
    for f in sorted(Path(rundir).glob("ckpt*.data.bin")):
        try:
            # run 63: the whole number (was f.name[4:6], which read ckpt200..ckpt206, the race-tick dumps, all as 20, so
            # only the last of them was compared)
            k = int(f.name[4:].split(".", 1)[0])
            with open(f, "rb") as fh:
                fh.seek(lo - DATA_LO)
                b = fh.read(size)
        except (ValueError, OSError):
            continue
        if len(b) == size:
            out[k] = b
    return out


def boot_block_check(run, ref, blk, lo=BOOT_BLOCK):
    """(ok, detail): VARIANT_BLOCKS block lo of run against ref outside its words, over the checkpoint dumps both runs have."""
    words, ptr_eq = VARIANT_BLOCKS[lo]
    a, b = _ckpt_blocks(run, lo, blk), _ckpt_blocks(ref, lo, blk)
    ks = sorted(set(a) & set(b))
    if not ks:
        return False, "no common checkpoint dump"
    for k in ks:
        for o in range(0, blk, 4):
            w = lo + o
            if w in words or a[k][o:o + 4] == b[k][o:o + 4]:
                continue
            if ptr_eq and is_ptr_pair(struct.unpack_from("<I", a[k], o)[0], struct.unpack_from("<I", b[k], o)[0]):
                continue
            return False, f"ckpt{k:02d} dword {w:#010x} differs {a[k][o:o+4][::-1].hex()} vs {b[k][o:o+4][::-1].hex()}"
    return True, f"{len(ks)} checkpoints equal outside the {len(words)} {VARIANT_NAME.get(lo, hex(lo))} words" + (" (pointer pairs equal)" if ptr_eq else "")


def iobuf_ok(rr, ra, i, j, lo, rawpos, n):
    """IOBUF rule for hash-only block lo (column j) at record i: a raw word of the same entry differs at record i, and the
    block hash is equal again within k records."""
    words, k, eid = IOBUF_BLOCKS[lo]
    ent = [w for w in ALLOWED["entries"][eid] if w in rawpos]
    if not ent or not any(rr[i][rawpos[w]] != ra[i][rawpos[w]] for w in ent):
        return False
    return any(rr[i + d][j] == ra[i + d][j] for d in range(1, k + 1) if i + d < n)


def segments(meta):
    """RO-MENU-REPLAY boot mode: [[name, first record, last record], ...] from the tick phase bytes (detorig.py phase_runs).
    The warp tick ends the menu segment. Runs made without --boot have no phases: one 'race' segment."""
    ph = (meta.get("ticks") or {}).get("phases")
    if not ph:
        return None
    return [[PHASE_NAME.get(p, f"phase{p}"), a, b] for p, a, b in ph]


def segment_of(segs, i):
    for name, a, b in segs or []:
        if a <= i <= b:
            return name
    return None


def verdict(run, ref_a, ref_b, extra_pairs=()):
    try:
        mr, tr, rr = load(run)
    except (SystemExit, FileNotFoundError, KeyError) as e:
        m = {}
        try:
            m = json.loads((Path(run) / "meta.json").read_text())
        except Exception:
            pass
        return {"run": str(run), "verdict": "NO-TICKS", "identical_for": 0, "ticks": 0, "first": None,
                "rc": m.get("rc"), "exit": m.get("exit"), "detail": str(e)[:200]}
    ma, ta, ra = load(ref_a)
    mb, tb, rb = load(ref_b)
    nblk, blk = ta["nblk"], ta["block"]
    assert tr["recw"] == ta["recw"] == tb["recw"]
    n0 = min(len(ra), len(rb))
    allowed = set().union(*diffs(ra, rb, nblk, n0)) if n0 else set()
    for pa, pb in extra_pairs:
        _, tpa, rpa = load(pa)
        _, _, rpb = load(pb)
        assert tpa["nblk"] == nblk
        allowed |= set().union(*diffs(rpa, rpb, nblk, min(len(rpa), len(rpb))))
    n = min(len(rr), len(ra))
    raw_va = []
    for lo, hi in ta.get("raw") or []:
        raw_va += list(range(lo, hi, 4))
    va = lambda j: DATA_LO + (j - 2) * blk
    rawpos = {v: 2 + nblk + k for k, v in enumerate(raw_va)}
    first = None
    notes = []
    var_ok = {}
    # TIMER-PHASE applies at the race's first tick: record 0 in a warp-at-menu run, the first phase-3 record in a boot run
    race0 = next((a for name, a, b in (segments(ma) or []) if name == "race"), 0)
    for i in range(n):
        x, y = rr[i], ra[i]
        if (x[1] - mr["race"]["n"]) != (y[1] - ma["race"]["n"]):
            # the per-tick clock-call count is not a divergence by itself under --clock tick (REPLAY-ORACLE-DESIGN);
            # recorded only
            pass
        bad = []
        for j in range(2, 2 + nblk):
            if x[j] == y[j]:
                continue
            lo = DATA_LO + (j - 2) * blk
            if lo in rawpos and all(lo + 4 * k in rawpos for k in range(blk // 4)):
                # block copied raw every tick: decided per dword, MASK / OS dwords dropped, heap-pointer pairs dropped
                if any(x[rawpos[w]] != y[rawpos[w]] and w not in MASKED and w not in VARIANT_WORDS and not is_ptr_pair(x[rawpos[w]], y[rawpos[w]])
                       for w in range(lo, lo + blk, 4)):
                    bad.append(j)
            elif lo in VARIANT_BLOCKS:
                if lo not in var_ok:
                    var_ok[lo] = boot_block_check(run, ref_a, blk, lo)
                    notes.append(f"{VARIANT_NAME[lo]} block {lo:#010x}: {'masked' if var_ok[lo][0] else 'NOT masked'}, {var_ok[lo][1]}")
                boot_ok = var_ok[lo]
                if not boot_ok[0] and j not in allowed:
                    bad.append(j)
                elif boot_ok[0]:
                    # the hash must also move at the same ticks in both runs (a body writing the block elsewhere shows here)
                    if i and ((x[j] != rr[i - 1][j]) != (y[j] != ra[i - 1][j])):
                        bad.append(j)
            elif j not in allowed and not any(lo <= w < lo + blk for w in MASKED_LIST):
                # IOBUF after the MASK test: a block a MASK row already drops (MASK:audio covers the 0x007dce08 buffer
                # today, warp_normalize.tsv) stays dropped; the rule decides only blocks no MASK row touches
                if lo in IOBUF_BLOCKS and iobuf_ok(rr, ra, i, j, lo, rawpos, n):
                    notes.append(f"io-buffer block {lo:#010x} ({IOBUF_BLOCKS[lo][2]}): allowed at record {i}")
                    continue
                bad.append(j)
        if i == race0 and bad and loadlen_rule(x, y, bad, raw_va, nblk, blk, mr, ma, notes):
            bad = []
        if bad:
            raw = [(hex(raw_va[j - 2 - nblk]), f"{x[j]:08x}", f"{y[j]:08x}") for j in range(2 + nblk, len(x))
                   if x[j] != y[j] and not is_ptr_pair(x[j], y[j])]
            first = {"tick": i, "blocks": [[hex(va(j)), region_of(va(j))] for j in bad[:24]], "nblocks": len(bad), "raw": raw[:24]}
            break
    rep = {"run": str(run), "ref": str(ref_a), "ref2": str(ref_b), "ticks": n, "ref_ticks": n0,
           "allowed_blocks": [hex(va(j)) for j in sorted(allowed)], "complete": n >= 2724,
           "verdict": ("IDENTICAL-FOR-N" if n >= n0 else "INCOMPLETE") if first is None else "DIVERGED", "identical_for": n if first is None else first["tick"],
           "first": first, "rc": mr.get("rc"), "exit": mr.get("exit"), "notes": notes,
           "dn_warp": [mr["race"].get("dn_warp"), ma["race"].get("dn_warp")],
           "allowed_set": {"file": "re/frida/oracle_allowed_set.tsv", "sha256": ALLOWED["sha256"],
                           "entries": sorted(ALLOWED["entries"])}}
    segs = segments(ma)
    if segs:
        # boot mode: the segments of the reference, the run's own, and where the first divergence falls
        rep["segments"] = segs
        rep["run_segments"] = segments(mr)
        rep["segments_match"] = rep["run_segments"] == segs[:len(rep["run_segments"] or [])] if rep["run_segments"] else None
        if first:
            first["segment"] = segment_of(segs, first["tick"])
        rep["identical_by_segment"] = {name: max(0, min(b, rep["identical_for"] - 1) - a + 1) for name, a, b in segs}
        rep["ticks_by_segment"] = {name: b - a + 1 for name, a, b in segs}
        # BOOT-CLASS (RO-MENU-REPLAY, measured 2026-11-12): unmodified boot runs fall into classes that stay apart for
        # the whole run: the tick-0 value of 0x007f1030 (frame-timer block; 4 values seen in 25 runs, r5 vs r3 then
        # diverges at race tick 1752 in 0x00618000 with the timer dwords masked) and 0x00773d60 (kernel32 pointer, one value per boot of the machine;
        # a run and a reference of different boots differ in 0x00773c00 from tick 0, RO-CONTROL-DRIFT pair test). Recorded, not scored: a run whose
        # class differs from its reference's is re-run or scored against a same-class reference.
        # RO-BOOT-BLOCK-MASK: the kernel32 pointer 0x00773d60 (changes per reboot) replaces 0x006147d8 (a MASK:os toggle that
        # differs between two same-boot runs and caused no 0x00773c00 difference, RESULT_RO-CONTROL-DRIFT). It is in a
        # hash-only block, so it is read from checkpoint 0 of the run.
        def cls(r, d):
            out = {hex(w): f"{r[0][rawpos[w]]:08x}" for w in BOOT_CLASS_DWORDS if w in rawpos} if r else {}
            c0 = _ckpt_blocks(d, BOOT_BLOCK, blk).get(0)
            if c0 is not None:
                out[hex(BOOT_KEY)] = c0[BOOT_KEY - BOOT_BLOCK:BOOT_KEY - BOOT_BLOCK + 4][::-1].hex()
            return out
        rep["boot_class"] = {"run": cls(rr, run), "ref": cls(ra, ref_a), "ref2": cls(rb, ref_b)}
        rep["boot_class_match"] = rep["boot_class"]["run"] == rep["boot_class"]["ref"] == rep["boot_class"]["ref2"]
        if not rep["boot_class_match"]:
            notes.append(f"BOOT-CLASS mismatch {rep['boot_class']}: verdict not body evidence")
    return rep


BOOT_CLASS_DWORDS = (0x007f1030,)
BOOT_KEY = 0x00773d60


if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("run"); ap.add_argument("ref_a"); ap.add_argument("ref_b")
    ap.add_argument("--json", default="")
    ap.add_argument("--pair", action="append", default=[], help="A,B: another reference pair whose differing blocks are allowed")
    a = ap.parse_args()
    r = verdict(a.run, a.ref_a, a.ref_b, [p.split(",") for p in a.pair])
    print(f"{a.run}: {r['verdict']} {r['identical_for']} of {r['ticks']} (allowed blocks {len(r['allowed_blocks'])}, rc {r['rc']})")
    if r.get("segments"):
        print(f"  segments {r['segments']}  identical by segment {r['identical_by_segment']}  run segments match {r['segments_match']}")
    if r["first"]:
        print(f"  first divergence tick {r['first']['tick']} ({r['first'].get('segment')}): {r['first']['nblocks']} blocks {r['first']['blocks'][:8]}")
        for w in r["first"]["raw"][:10]:
            print("   raw", w)
    if a.json:
        Path(a.json).write_text(json.dumps(r, indent=1))
