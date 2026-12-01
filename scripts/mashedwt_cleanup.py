"""Row-close cleanup of private game roots under D:\\MashedWT (HB-MASHEDWT-ROOT-CLEANUP, 2026-11-27).

A step's private root is <base>\\<step>_root[<suffix>] (WORKER_RULES.md "Game runs"), a robocopy of
original\\ (0.43-0.47 GB). Nothing removed it: 473 copies were 220 GB. diag.py wt-remove (the one
row-close point the merge train uses, merge_train.ps1 Remove-Wt) now calls cleanup_for_step().

Rules (memory mashedwt-junction-roots-check-targets-before-delete):
  * only <root>\\original is removed; the rest of the root and <step>_data stay.
  * a root whose original\\ is a junction: the link alone is removed (cmd /c rmdir), the target is not touched.
  * REFUSE when any other root has a reparse point into this root (a kept root still resolves through it).
  * REFUSE fixed roots that tools default to, roots written within MIN_AGE_DAYS, and roots named in a live
    process command line.
  * never rmdir /s or rmtree through a junction: every reparse point inside original\\ is unlinked alone first.
prep_root() is the root-prep copy with original\\hook_dual_install.log left out (45 MB log, 447 copies = 19.6 GB).
"""
import calendar
import json
import os
import re
import shutil
import stat
import subprocess
import sys
import time

BASE = os.environ.get("MASHEDWT_BASE", r"D:\MashedWT")
FIXED = ("kfdot", "mtrain", "PORT-BATCH-TOOL", "savelink", "D5-DEPS-LOCAL", "DDKOBJ-SPIKE")
EXCLUDE_FILES = ("hook_dual_install.log",)
MIN_AGE_DAYS = 7.0


def is_reparse(p):
    try:
        return bool(os.lstat(p).st_file_attributes & stat.FILE_ATTRIBUTE_REPARSE_POINT) or os.path.islink(p)
    except (OSError, AttributeError):
        return False


def _norm(p):
    return os.path.normcase(os.path.normpath(p))


def _unlink_link(p):
    """Remove one link only, never its target."""
    if os.path.isdir(p):
        r = subprocess.run(["cmd", "/c", "rmdir", p], capture_output=True, text=True)
        return r.returncode == 0
    os.unlink(p)
    return True


def _link_target(p):
    try:
        return _norm(os.path.realpath(p))
    except OSError:
        return None


def junction_targets(base, skip_root=None):
    """{normalized target: [link paths]} for every reparse point at depth 1 inside every root (except skip_root)."""
    out = {}
    skip = _norm(skip_root) if skip_root else None
    for d in os.listdir(base):
        rd = os.path.join(base, d)
        if not os.path.isdir(rd) or is_reparse(rd) or _norm(rd) == skip:
            continue
        try:
            names = os.listdir(rd)
        except OSError:
            continue
        for n in names:
            p = os.path.join(rd, n)
            if is_reparse(p):
                t = _link_target(p)
                if t:
                    out.setdefault(t, []).append(p)
    return out


def inbound_links(base, root):
    """Links from OTHER roots that point at root or anything inside it."""
    r = _norm(root)
    hits = []
    for t, links in junction_targets(base, skip_root=root).items():
        if t == r or t.startswith(r + os.sep):
            hits += links
    return hits


def _live_cmdlines():
    try:
        r = subprocess.run(["powershell", "-NoProfile", "-Command",
                            "Get-CimInstance Win32_Process | ForEach-Object { $_.CommandLine }"],
                           capture_output=True, text=True, timeout=60)
        return r.stdout.lower()
    except Exception:
        return None


def tree_bytes(p):
    n = 0
    for dp, dn, fn in os.walk(p):
        dn[:] = [d for d in dn if not is_reparse(os.path.join(dp, d))]
        for f in fn:
            fp = os.path.join(dp, f)
            try:
                if not is_reparse(fp):
                    n += os.lstat(fp).st_size
            except OSError:
                pass
    return n


def _rm_ro(func, path, exc):
    os.chmod(path, stat.S_IWRITE)
    func(path)


def remove_original(orig):
    """Delete orig (a real dir) after unlinking every reparse point inside it alone."""
    for dp, dn, fn in os.walk(orig):
        for d in list(dn):
            p = os.path.join(dp, d)
            if is_reparse(p):
                dn.remove(d)
                if not _unlink_link(p):
                    raise RuntimeError("cannot unlink link " + p)
        for f in fn:
            p = os.path.join(dp, f)
            if is_reparse(p):
                _unlink_link(p)
    shutil.rmtree(orig, onerror=_rm_ro)


def roots_for_step(base, step):
    if not os.path.isdir(base):
        return []
    pre = step + "_root"
    return [os.path.join(base, d) for d in sorted(os.listdir(base))
            if d.startswith(pre) and os.path.isdir(os.path.join(base, d))]


def cleanup_for_step(step, base=None, min_age_days=MIN_AGE_DAYS, dry_run=False, live_text=None):
    """Returns list of (root, status, bytes_reclaimed, note). A refusal is a result, never an exception."""
    base = base or BASE
    res = []
    if any(step == f or step.startswith(f + "_") for f in FIXED):
        return [(step, "refused", 0, "fixed tool root")]
    live = live_text if live_text is not None else _live_cmdlines()
    for root in roots_for_step(base, step):
        orig = os.path.join(root, "original")
        if not os.path.lexists(orig):
            res.append((root, "skip", 0, "no original\\"))
            continue
        inb = inbound_links(base, root)
        if inb:
            res.append((root, "refused", 0, f"{len(inb)} other root(s) link into it, e.g. {inb[0]}"))
            continue
        if live is None:
            res.append((root, "refused", 0, "live-process check unavailable"))
            continue
        if _norm(root) in live:
            res.append((root, "refused", 0, "named in a live process command line"))
            continue
        age = (time.time() - os.path.getmtime(root)) / 86400
        if age < min_age_days:
            res.append((root, "refused", 0, f"root written {age:.1f} d ago (< {min_age_days})"))
            continue
        if is_reparse(orig):
            tgt = _link_target(orig)
            if not dry_run:
                _unlink_link(orig)
            res.append((root, "unlinked", 0, f"original\\ was a link to {tgt}; link removed, target untouched"))
            continue
        nbytes = tree_bytes(orig)
        if not dry_run:
            remove_original(orig)
        res.append((root, "dry" if dry_run else "removed", nbytes, "original\\ deleted"))
    return res


IMAGE_NAME = "mashed_image.bin"
EXTRACT_IMAGE = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "re", "tools", "image",
                             "extract_image.py")


def stage_image(src, dst):
    """RO-AUDIOINIT-45D460-REACH-7 (KICKOFF_run58 rule 15): stage dst\\original\\mashed_image.bin with
    re/tools/image/extract_image.py from src\\MASHED.exe.unpatched (anchor-checked, exclusive create) when the copy
    has none. src is only read. Returns False only when extract_image.py fails. A src with no MASHED.exe.unpatched (not
    an install, e.g. the self-test's fake one) prints a warning and returns True: there is nothing to stage from."""
    img = os.path.join(dst, "original", IMAGE_NAME)
    if os.path.exists(img):
        return True
    exe = os.path.join(src, "MASHED.exe.unpatched")
    if not os.path.exists(exe):
        print("[prep] WARNING no %s: %s not staged" % (exe, IMAGE_NAME))
        return True
    return subprocess.run([sys.executable, EXTRACT_IMAGE, "--exe", exe, "--out", img]).returncode == 0


# ---- HB-MASHEDWT-DATA-RETENTION (2026-12-01, run policy 12) -------------------------------------------------
# Data retention under BASE. DRY RUN BY DEFAULT: nothing is deleted unless apply=True (CLI --apply).
#  A. <step>_data* of a row whose ledger stage is "merged" for >= RETAIN_DAYS: drop *.bmp (captures; RESULT keeps hashes).
#  B. mtrain_data\<pass>\ older than RETAIN_DAYS: keep logs and result files only (KEEP_EXT / KEEP_NAME), drop the rest
#     (bmp, *.step.csv, *.gates.csv, *.ptrace.log, .msd, captures and any other raw arm data).
#  Protected, never scanned: names starting RO-REF-, PROV-INSITU-REF1, d2ref, REPLAY-ORACLE- (case-insensitive).
#  Reparse points are never followed or deleted: the walk skips linked dirs and linked files.
RETAIN_DAYS = 7.0
PROTECT_PREFIX = ("ro-ref-", "prov-insitu-ref1", "d2ref", "replay-oracle-")
KEEP_EXT = (".log", ".txt", ".md", ".tsv", ".json", ".out", ".pid", ".hash", ".sha256")
KEEP_NAME = ("result", "report", "summary", "verdict")
RAW_LOG = (".ptrace.log",)
LEDGER = os.environ.get("MASHEDWT_LEDGER", r"C:\Users\maria\Desktop\Proyectos\Mashed\log\orch\roadmap.json")


def is_protected(name):
    n = name.lower()
    return any(n.startswith(p) for p in PROTECT_PREFIX)


def keep_file(name):
    n = name.lower()
    if n.endswith(RAW_LOG):
        return False
    return n.endswith(KEEP_EXT) or any(k in n for k in KEEP_NAME)


def merged_ages(ledger_path, now=None):
    """{row id: age in days since it went merged} from the live ledger (stage merged only); None if unreadable."""
    now = now or time.time()
    out = {}
    try:
        rows = json.load(open(ledger_path, encoding="utf-8"))["rows"]
    except (OSError, ValueError, KeyError):
        return None
    for r in rows:
        if r.get("stage") != "merged":
            continue
        try:
            t = calendar.timegm(time.strptime(r["updated"], "%Y-%m-%dT%H:%M:%SZ"))
        except (KeyError, ValueError):
            continue
        out[r["id"]] = (now - t) / 86400
    return out


def _walk_files(top, pred):
    """(path, size) of files under top matching pred, never entering or counting reparse points."""
    for dp, dn, fn in os.walk(top):
        dn[:] = [d for d in dn if not is_reparse(os.path.join(dp, d))]
        for f in fn:
            fp = os.path.join(dp, f)
            if is_reparse(fp) or not pred(f):
                continue
            try:
                yield fp, os.lstat(fp).st_size
            except OSError:
                pass


def retention(base=None, ledger=None, days=RETAIN_DAYS, apply=False, now=None, repo=None, cited=None):
    """Plan (and with apply=True carry out) the retention drops. Categories: merged_data_bmp, mtrain_pass_raw."""
    base = base or BASE
    now = now or time.time()
    res = {"cat": {"merged_data_bmp": [0, 0], "mtrain_pass_raw": [0, 0]}, "protected": [], "files": [], "errors": [],
           "skipped_unmerged": 0, "skipped_young": 0, "skipped_links": 0, "candidates": 0, "cited_kept": [0, 0]}
    if not os.path.isdir(base):
        res["errors"].append("base missing: " + base)
        return res
    ages = merged_ages(ledger or LEDGER, now)
    if ages is None:
        res["errors"].append("ledger unreadable, category A skipped")
        ages = {}
    for d in sorted(os.listdir(base)):
        dp = os.path.join(base, d)
        if not os.path.isdir(dp):
            continue
        if is_protected(d):
            res["protected"].append(d)
            continue
        if is_reparse(dp):
            res["skipped_links"] += 1
            continue
        m = re.match(r"^(.+?)_data", d)
        if not m or d == "mtrain_data":
            continue
        age = ages.get(m.group(1))
        if age is None:
            res["skipped_unmerged"] += 1
            continue
        if age < days:
            res["skipped_young"] += 1
            continue
        for fp, sz in _walk_files(dp, lambda f: f.lower().endswith(".bmp")):
            res["files"].append((fp, sz, "merged_data_bmp"))
    mt = os.path.join(base, "mtrain_data")
    if os.path.isdir(mt) and not is_reparse(mt):
        for d in sorted(os.listdir(mt)):
            dp = os.path.join(mt, d)
            if not os.path.isdir(dp) or is_reparse(dp):
                continue
            try:
                age = (now - os.path.getmtime(dp)) / 86400
            except OSError:
                continue
            if age < days:
                res["skipped_young"] += 1
                continue
            for fp, sz in _walk_files(dp, lambda f: not keep_file(f)):
                res["files"].append((fp, sz, "mtrain_pass_raw"))
    res["candidates"] = len(res["files"])
    if res["files"]:
        if cited is None:
            cited = cited_paths(repo, base)
        keep = []
        for f in res["files"]:
            if is_cited(f[0], base, cited):
                res["cited_kept"][0] += 1
                res["cited_kept"][1] += f[1]
            else:
                keep.append(f)
        res["files"] = keep
    for fp, sz, cat in res["files"]:
        res["cat"][cat][0] += 1
        res["cat"][cat][1] += sz
    if apply:
        for fp, sz, cat in res["files"]:
            if is_reparse(fp):
                continue
            try:
                os.chmod(fp, stat.S_IWRITE)
                os.unlink(fp)
            except OSError as e:
                res["errors"].append(f"{fp}: {e}")
    return res


# Cited-keep (HB-MASHEDWT-RETENTION-CITED-KEEP, 2026-12-01): a candidate whose exact path is written in repo text
# (git grep over tracked text plus log/orch/*.md) is kept, because a RESULT / SHA256SUMS list names it as evidence.
REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
_CITE_RE = re.compile(r"MashedWT[\\/]+[^\s\"'<>|*?`,;()\[\]{}]+", re.I)


def _cite_norm(p):
    """Lowercase, forward slashes, runs collapsed (JSON-escaped backslashes included), trailing dots/colons cut."""
    return re.sub(r"[\\/]+", "/", p).lower().rstrip(".:")


def cited_paths(repo=None, base=None):
    """Set of normalized 'mashedwt/<rel path>' strings cited in tracked text (git grep) and log/orch/*.md."""
    repo = repo or REPO
    texts = []
    try:
        r = subprocess.run(["git", "-C", repo, "grep", "-I", "-h", "-o", "-i", "-E", r"MashedWT[^[:space:]\"'<>|*?`]+"],
                           capture_output=True, text=True, errors="replace", timeout=600)
        texts.append(r.stdout)
    except (OSError, subprocess.SubprocessError):
        pass
    od = os.path.join(repo, "log", "orch")
    if os.path.isdir(od):
        for f in os.listdir(od):
            if f.lower().endswith(".md"):
                try:
                    texts.append(open(os.path.join(od, f), encoding="utf-8", errors="replace").read())
                except OSError:
                    pass
    out = set()
    for t in texts:
        for m in _CITE_RE.finditer(t):
            out.add(_cite_norm(m.group(0)))
    return out


def is_cited(fp, base, cited):
    rel = _cite_norm(os.path.relpath(fp, os.path.dirname(os.path.abspath(base))))
    return rel in cited or ("mashedwt/" + _cite_norm(os.path.relpath(fp, base))) in cited


def print_retention(res, apply):
    print("retention " + ("APPLY" if apply else "DRY RUN (nothing deleted)"))
    for cat, (n, b) in res["cat"].items():
        print(f"  {cat}: {n} files, {b / 2**30:.2f} GB")
    print(f"  candidates: {res['candidates']}; kept as cited in repo text: {res['cited_kept'][0]} "
          f"({res['cited_kept'][1] / 2**30:.2f} GB); would delete: {len(res['files'])}")
    print(f"  total: {sum(b for _, b in res['cat'].values()) / 2**30:.2f} GB")
    print(f"  protected names skipped ({len(res['protected'])}): " + ", ".join(res["protected"]))
    print(f"  skipped: {res['skipped_unmerged']} _data dirs of unmerged/unknown rows, "
          f"{res['skipped_young']} younger than {RETAIN_DAYS:g} d, {res['skipped_links']} linked dirs")
    for e in res["errors"][:20]:
        print("  error: " + e)


def selftest():
    """Fake base: protected names, a junction, a young pass, an unmerged row, a merged-old row. Never touches BASE."""
    import tempfile
    t = tempfile.mkdtemp(prefix="mwt_ret_")
    fails = []

    def mk(path, size=10):
        os.makedirs(os.path.dirname(path), exist_ok=True)
        open(path, "wb").write(b"x" * size)

    def chk(ok, msg):
        print(("PASS " if ok else "FAIL ") + msg)
        if not ok:
            fails.append(msg)
    now = time.time()
    old = now - 10 * 86400
    iso = lambda ts: time.strftime("%Y-%m-%dT%H:%M:%SZ", time.gmtime(ts))
    rows = [{"id": "OLD-ROW", "stage": "merged", "updated": iso(old)},
            {"id": "NEW-ROW", "stage": "merged", "updated": iso(now - 86400)},
            {"id": "WIP-ROW", "stage": "working", "updated": iso(old)},
            {"id": "RO-REF-X", "stage": "merged", "updated": iso(old)}]
    led = os.path.join(t, "roadmap.json")
    json.dump({"rows": rows}, open(led, "w"))
    b = os.path.join(t, "MashedWT")
    j = lambda *p: os.path.join(b, *p)
    mk(j("OLD-ROW_data", "a.bmp"), 100)
    mk(j("OLD-ROW_data", "r.log"), 5)
    mk(j("NEW-ROW_data", "a.bmp"), 100)
    mk(j("WIP-ROW_data", "a.bmp"), 100)
    mk(j("RO-REF-X_data", "a.bmp"), 100)
    mk(j("d2ref_data", "a.bmp"), 100)
    mk(j("mtrain_data", "oldpass", "arms", "H.step.csv"), 1000)
    mk(j("mtrain_data", "oldpass", "arms", "H.ptrace.log"), 500)
    mk(j("mtrain_data", "oldpass", "arms", "H.log"), 7)
    mk(j("mtrain_data", "oldpass", "REPORT.txt"), 7)
    mk(j("mtrain_data", "newpass", "arms", "H.step.csv"), 1000)
    mk(j("OLD-ROW_data", "cited.bmp"), 100)
    mk(j("OLD-ROW_data", "cited_json.bmp"), 100)
    mk(j("mtrain_data", "oldpass", "arms", "C.step.csv"), 300)
    NL = chr(10)
    repo = os.path.join(t, "repo")
    os.makedirs(os.path.join(repo, "log", "orch"))
    open(os.path.join(repo, "log", "orch", "x.md"), "w").write(
        "evidence " + j("OLD-ROW_data", "cited.bmp") + " and " + j("mtrain_data", "oldpass", "arms", "C.step.csv").upper() + NL
        + json.dumps({"p": j("OLD-ROW_data", "cited_json.bmp")}) + NL)
    os.utime(j("mtrain_data", "oldpass"), (old, old))
    link = j("OLD-ROW_data", "lnk")
    r = subprocess.run(["cmd", "/c", "mklink", "/J", link, j("d2ref_data")], capture_output=True, text=True)
    chk(r.returncode == 0, "junction created for the test")
    dry = retention(b, led, apply=False, now=now, repo=repo)
    chk(dry["cited_kept"] == [3, 500], f"dry: cited_kept = {dry['cited_kept']} (want [3, 500])")
    chk(dry["candidates"] == 6, f"dry: candidates = {dry['candidates']} (want 6)")
    chk(dry["cat"]["merged_data_bmp"] == [1, 100], f"dry: merged_data_bmp = {dry['cat']['merged_data_bmp']} (want [1, 100])")
    chk(dry["cat"]["mtrain_pass_raw"] == [2, 1500], f"dry: mtrain_pass_raw = {dry['cat']['mtrain_pass_raw']} (want [2, 1500])")
    chk(os.path.exists(j("OLD-ROW_data", "a.bmp")), "dry run deleted nothing")
    chk(sorted(dry["protected"]) == ["RO-REF-X_data", "d2ref_data"], f"protected skipped = {dry['protected']}")
    retention(b, led, apply=True, now=now, repo=repo)
    chk(os.path.exists(j("OLD-ROW_data", "cited.bmp")), "apply: bmp cited by exact path in log/orch/*.md kept")
    chk(os.path.exists(j("OLD-ROW_data", "cited_json.bmp")), "apply: bmp cited with JSON-escaped path kept")
    chk(os.path.exists(j("mtrain_data", "oldpass", "arms", "C.step.csv")), "apply: pass file cited (case differs) kept")
    chk(not os.path.exists(j("OLD-ROW_data", "a.bmp")), "apply: old merged bmp deleted")
    chk(os.path.exists(j("OLD-ROW_data", "r.log")), "apply: log kept")
    chk(os.path.exists(j("NEW-ROW_data", "a.bmp")), "apply: young merged row kept")
    chk(os.path.exists(j("WIP-ROW_data", "a.bmp")), "apply: unmerged row kept")
    chk(os.path.exists(j("d2ref_data", "a.bmp")), "apply: protected d2ref bmp kept (junction not followed)")
    chk(os.path.exists(j("RO-REF-X_data", "a.bmp")), "apply: protected RO-REF kept")
    chk(not os.path.exists(j("mtrain_data", "oldpass", "arms", "H.step.csv")), "apply: old pass step.csv dropped")
    chk(not os.path.exists(j("mtrain_data", "oldpass", "arms", "H.ptrace.log")), "apply: old pass ptrace.log dropped")
    chk(os.path.exists(j("mtrain_data", "oldpass", "arms", "H.log")), "apply: old pass .log kept")
    chk(os.path.exists(j("mtrain_data", "oldpass", "REPORT.txt")), "apply: old pass REPORT kept")
    chk(os.path.exists(j("mtrain_data", "newpass", "arms", "H.step.csv")), "apply: young pass kept")
    _unlink_link(link)
    shutil.rmtree(t, onerror=_rm_ro)
    print("SELFTEST " + ("FAIL %d" % len(fails) if fails else "PASS"))
    return 1 if fails else 0


def prep_root(src, dst):
    """Root-prep copy: robocopy src to dst\\original without hook_dual_install.log (no /MIR, nothing deleted), then
    stage_image() (original\\mashed_image.bin, rule 15)."""
    cmd = ["robocopy", src, os.path.join(dst, "original"), "/E", "/NFL", "/NDL", "/NJH", "/NJS", "/NP",
           "/XF", *EXCLUDE_FILES]
    if subprocess.run(cmd).returncode >= 8:
        return False
    return stage_image(src, dst)


if __name__ == "__main__":
    a = sys.argv[1:]
    if a[:1] == ["prep"] and len(a) == 3:
        sys.exit(0 if prep_root(a[1], a[2]) else 1)
    if a[:1] == ["clean"] and len(a) >= 2:
        for r in cleanup_for_step(a[1], dry_run="--dry-run" in a):
            print(r)
        sys.exit(0)
    if a[:1] == ["retention"]:
        ap = "--apply" in a
        print_retention(retention(apply=ap), ap)
        sys.exit(0)
    if a[:1] == ["selftest"]:
        sys.exit(selftest())
    print("usage: mashedwt_cleanup.py prep <original_dir> <root_dir> | clean <step> [--dry-run] | "
          "retention [--apply] (dry run by default) | selftest")
    sys.exit(2)
