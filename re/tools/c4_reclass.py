#!/usr/bin/env python3
"""C4 by the static routes, batch mode (re-classify skill, "C4 by match or libid (L-93)").

L-93 (Mariano, 2026-11-07): C4 certifies the reverse engineering, not the port. A row is C4 by route `match` when its
reconstructed source is byte-identical under re/tools/match/match.py with the recorded compiler (XP DDK cl 13.00.9176 /
c2 13.00.9178) and the source's recorded flags, relocheck.py reports OK, and the source is not a naked inline-asm
transcription nor a body that is only inline __asm inside a C frame (SimGolf G26). A row is C4 by route `libid` when
the function is identical to one vendored library function (libmatch). Body in the exe, exe callers and gates are the
port axis (hooks.csv port column, C4R-PORTCOL), not part of this gate. Rubric: re/CONFIDENCE.md, "C4".

  c4_reclass.py batch    --tsv <batch.tsv> [--result <RESULT.md>] [--apply] [--strict] [--jobs N] [--report <out.tsv>]
                         [--hooks <copy>] [--changelog <copy>]   (a throwaway copy: porttop_bind.py selftest --applied)
  c4_reclass.py make-tsv --results <slice results.tsv> [...] --out <batch.tsv>

batch     Reads a TSV with columns `rva`, `route`, `evidence` (header required; extra columns ignored):
            route match   evidence = the matched source (.c, repo-relative, carrying `// MATCH: 0x<rva> <sym>`).
                          The gate recompiles it now (match.compare, --bytes) and runs relocheck on it, so the evidence
                          is the source as it is in the tree, not a score recorded earlier.
            route frida-replay  (L-128) evidence = a committed RESULT file naming the RVA with the lines
                          `IDENTICAL-FOR-<N> ...`, `install-check: ...`, `body-executed: ...`, `write-set: ...`.
                          Refused: a missing line, N = 0, `write-set: not-covered`, a STUB marker in hooks.csv
                          notes. Tag `c4=frida-replay`; counted apart from match / libid in the summary line.
            route libid   evidence = a libmatch TSV (libidentity_functions.tsv layout: rva, status, library_object,
                          lib_function, ...). The row must be `identical` / `identical-unlisted` with one candidate.
          Every row is gated on its own; a refused row is reported with the failing criterion and skipped. Rows
          already at C4 are skipped (no write). Dry run by default: prints the verdict per row and the CHANGELOG lines
          it would write. --apply writes hooks.csv (confidence C4, notes appended with `c4=match` / `c4=libid` and
          the evidence) and prepends one CHANGELOG line per promoted row below <!-- ENTRIES -->, all in one write per
          file. --apply needs --result (the RESULT the CHANGELOG cites). --strict writes nothing if any row is refused.
          Extent override (C4R-AC80-EXTENT): a route-match row listed in re/tools/match/extent_overrides.tsv is a
          Ghidra body made of several compiled symbols (a dispatcher plus statics it tail-jumps to). It is scored as
          the concatenation of the listed members: the member sizes must sum to pc_funcs body_size, the first member
          is the row's `// MATCH:` symbol, the others `// HIDDEN:` functions of the same source, and every member must
          be insn 100% at its size, whole-symbol BYTE-IDENTICAL and relocheck OK. Rows not in that table take the
          default path unchanged.
          Optional 5th column `lever`: when --apply promotes the row, that tag (e.g. `lever=volatile`) is appended to
          the notes in the same write (skipped when the notes already carry it). No other behaviour changes.
            route demote  (C4RECLASS-DEMOTE-OP, L-166) C4 -> C3. evidence = a committed file (repo-relative) that names
                          the RVA (an audit table, a RESULT); column `reason` (required, one line) says why. Refused: row
                          not in hooks.csv, evidence missing or not naming the RVA, empty reason, and a row whose notes
                          carry a `c4=` route tag (c4=match / c4=libid / c4=frida-replay: certified by a route, not this
                          op's business). SKIP: row not at C4 (no write). --apply sets confidence C3 (status and every
                          other column untouched), appends `<date> C4->C3 demoted (L-166): <reason>; evidence <evidence>;
                          <RESULT>` to the notes and writes one CHANGELOG line `C4->C3  demoted (L-166): ...`. Counted
                          apart in the summary (`by route: demote=N`). `c4_reclass.py demote --tsv <file>` is the same run with
                          header `rva`, `evidence`, `reason` and the route implied; the merge train applies a
                          `re/promotions/<ID>.tsv` whose rows say route `demote` through its usual `batch --apply --strict`.
          Optional column `reearn` (`1`): a route match / libid / frida-replay row already at C4 whose notes carry no
          `c4=` tag is gated like a new promotion instead of skipped; PASS keeps C4 and appends the route note
          (CHANGELOG `C4->C4  re-earned route <route>`). A row already tagged still SKIPs. Without the column nothing
          changes.
          Optional column `frida_diff`: when the row is written (promoted, re-earned or demoted), its `frida_diff` cell
          is replaced by this value in the same write (e.g. a bare `green` corrected to the RESULT it rests on).
tag       c4_reclass.py tag --tsv <file> [--apply] [--strict] [--result <RESULT.md>] [--hooks <copy>] [--changelog <copy>]
          Notes-only tag for an EXISTING row (any confidence, e.g. lever=volatile on a row already C4). TSV header
          `rva`, `tag` required. Dry run by default (`TAG` / `SKIP` / `REFUSED` per row). A row with no hooks.csv row is
          REFUSED; a tag already present as a whole token in the notes is SKIP (idempotent). --apply rewrites only the
          tagged lines (confidence and status untouched) and prepends ONE CHANGELOG line for the run. --strict writes
          nothing if any row is refused. --hooks / --changelog point at copies for a rehearsal.
refresh   c4_reclass.py refresh --tsv <file> [--apply] [--strict] [--result <RESULT.md>] [--jobs N] [--hooks <copy>] [--changelog <copy>]
          (C4RECLASS-SHA-REFRESH) Refreshes the `src sha256 <16 hex>` token in the C4 note of a row that is ALREADY C4
          by route match, when the source file changed after the promotion (formatting, comments, unrelated edits) and
          the recorded hash went stale. TSV `re/promotions/<ID>-refresh.tsv`, header (tab separated, required):
          `rva`, `src`, `result`. `src` = the matched source, repo-relative (.c / .cpp), and it must be the same file the
          row's C4 note names after `match.py`. `result` = the RESULT file the CHANGELOG cites (first row's value is used
          for --result when the flag is absent). Each row is gated on its own, like the match route: the tool recompiles
          the source now (match.compare --bytes) and runs relocheck, and REFUSES unless the function is byte-identical,
          insn 100% (or the same shorter-Ghidra-body case the match gate accepts) and relocheck OK, with the recorded
          compiler. Other REFUSED cases: row not in hooks.csv, row not at C4, row not C4 by `c4=match`, source differs
          from the note's source, no `src sha256` token in the notes. SKIP: the token already equals the current hash
          (idempotent, no write). Only that token changes (the last one in the notes; a 64-hex token becomes the 16-hex
          form); confidence, status, every other column and the rest of the notes stay byte-identical. --apply prepends
          ONE CHANGELOG line per refreshed row (`C4->C4 sha refresh old->new`, or `sha eol-normalise` when the old token
          is the legacy CRLF-raw hash of unchanged content). Dry run by default. --strict writes nothing if any row is refused.
          Hash (C4RECLASS-SHA-EOL): SHA-256 of the source with CRLF -> LF, first 16 hex, the same on every checkout.
          A token equal to the legacy CRLF-raw hash (the convention before C4RECLASS-SHA-EOL) is the same content, not
          stale: token_state() reports it as `crlf`, and refresh rewrites it to the LF form, labelled eol-only.
refresh-tsv  c4_reclass.py refresh-tsv --out <file> --result <RESULT.md> [--hooks <copy>]
          Read-only: writes a refresh TSV of every C4 `c4=match` row whose token is not the current LF hash, and prints
          the counts by token state (lf / crlf / content / no-source / no-token).
          The merge train applies `<ID>-refresh.tsv` with `refresh --apply --strict` on the current head and moves it to
          re/promotions/applied/, like a promotions TSV.
make-tsv  Turns MATCH slice results.tsv files into a batch TSV: every row whose recorded score is 100 becomes
          `rva  match  <source>`. The batch gate still recompiles each one.

Line numbering: `[N/M] 0x<rva> <route> PASS|REFUSED|SKIP <detail>`.
"""
import argparse, csv, datetime, hashlib, io, pathlib, re, sys
from concurrent.futures import ProcessPoolExecutor

ROOT = pathlib.Path(__file__).resolve().parents[2]
HOOKS = ROOT / "hooks.csv"
CHANGELOG = ROOT / "re" / "analysis" / "CHANGELOG.md"
MATCHDIR = pathlib.Path(__file__).resolve().parent / "match"
EXTENTS = MATCHDIR / "extent_overrides.tsv"
MARKER = "<!-- ENTRIES -->"
COMPILER = "XP DDK cl 13.00.9176 / c2 13.00.9178"
# Recorded compilers for the match route (re/CONFIDENCE.md). rw9044 = L-131 (2026-11-11): the Rich prodid 0x30 build
# 9044 objects (RenderWare), VC6 SP5 front end + Processor Pack c2 13.00.9044.
RECORDED = {"ddk": COMPILER, "rw9044": "VC6 SP5 cl 12.00.8804 + Processor Pack c2 13.00.9044 (L-131)"}
LIB_FLAGS = {   # recorded build of each vendored library (libid_reclass.py LIBS / PNGZLIB, RESULT_LIB-IDENTITY)
    "lua-4.0": "Lua 4.0 /Og /Oi /Ot /Oy /Ob1 /GF /G5",
    "qhull-2002.1": "qhull 2002.1 /Og /Oi /Ot /Oy /Ob2 /GF /G5",
    "libpng-1.0.12": "libpng 1.0.12 /O2 /G5",
    "zlib-1.1.3": "zlib 1.1.3 /O2 /G5",
    "msvc-crt": "DDK libcmt.lib member",
    "d3dx9-sum2003": "DirectX 9.0b SDK Summer 2003 d3dx9.lib member",
    "d3dx9-sum2004": "DirectX 9.0c SDK Summer 2004 d3dx9.lib member",
    "directshow-baseclasses-ddk": "XP DDK SP1 strmbase.lib member",
    # C4R-DSHOW-BASECLASSES: DX 9.0b SDK BaseClasses source, its baseclasses.dsp Release line + /Ob1 (159/159 rows)
    "directshow-baseclasses-sum2003": ("DirectShow BaseClasses source (DirectX 9.0b SDK Summer 2003) /Gz /MT /GX /O2 /Ob1 "
                                       "-D NDEBUG WIN32 _MBCS _LIB _WIN32_DCOM WINVER=0x400"),
}
LIBID_OK = {"identical", "identical-unlisted"}


# ---------------------------------------------------------------- tracker I/O (same rules as libid_reclass.py)
def read_raw(path):
    with open(path, encoding="utf-8", newline="") as f:
        return f.read()


def write_raw(path, text):
    with open(path, "w", encoding="utf-8", newline="") as f:
        f.write(text)


# ---------------------------------------------------------------- src sha256 token (C4RECLASS-SHA-EOL)
# The `src sha256 <16 hex>` token in a C4 note is the first 16 hex of SHA-256 over the source with every CRLF turned
# into LF, so it is the same on a CRLF checkout (core.autocrlf=true), an LF checkout, a `git archive` and the notebook
# hub. Before C4RECLASS-SHA-EOL the tool hashed the raw working-tree bytes (CRLF on Windows): src_sha_legacy() is that
# value computed from the content (LF form -> CRLF), so it does not depend on how the file is checked out either.
def _lf_bytes(path):
    return pathlib.Path(path).read_bytes().replace(b"\r\n", b"\n")


def src_sha(path):
    return hashlib.sha256(_lf_bytes(path)).hexdigest()[:16]


def src_sha_legacy(path):
    return hashlib.sha256(_lf_bytes(path).replace(b"\n", b"\r\n")).hexdigest()[:16]


def token_state(token, path):
    """'lf' = the token is the current LF-normalised hash, 'crlf' = the pre-C4RECLASS-SHA-EOL CRLF-raw hash of the same
    content (not stale, only the old convention), None = the source content changed since the token was written."""
    token = token[:16]
    if token == src_sha(path):
        return "lf"
    if token == src_sha_legacy(path):
        return "crlf"
    return None


def load_hooks(raw):
    """Line-based view of hooks.csv: only the lines this run promotes are re-serialized, so a file that does not
    round-trip through the csv module as a whole (an over-quoted cell on some other row) is still safe to edit."""
    eol = "\r\n" if "\r\n" in raw else "\n"
    lines = raw.split(eol)
    hi = next((i for i, l in enumerate(lines) if l.startswith("rva,")), None)
    if hi is None:
        sys.exit("REFUSED: hooks.csv header row missing")
    col = {n: k for k, n in enumerate(next(csv.reader([lines[hi]])))}
    index = {}
    for i, l in enumerate(lines[hi + 1:], hi + 1):
        k = l.split(",", 1)[0].lower()
        if re.fullmatch(r"[0-9a-f]{8}", k):
            if k in index:
                sys.exit(f"REFUSED: hooks.csv has two rows for {k}; nothing written")
            index[k] = i
    return lines, col, index, eol


def parse_line(line, col):
    row = next(csv.reader([line]))
    if len(row) < len(col):
        row += [""] * (len(col) - len(row))
    return row


def dump_line(row):
    buf = io.StringIO()
    csv.writer(buf, lineterminator="").writerow(row)
    return buf.getvalue()


def prepend_changelog(ctext, entries):
    ceol = "\r\n" if "\r\n" in ctext else "\n"
    cl = ctext.split(ceol)
    idx = next((i for i, l in enumerate(cl) if l.strip() == MARKER), None)
    if idx is None:
        sys.exit("REFUSED: CHANGELOG marker line missing")
    cl[idx + 1:idx + 1] = entries
    return ceol.join(cl)


def has_tag(notes, tag):
    """A tag is present when it appears as a whole token (delimited by start/end, space, `|`, `;`, `,`)."""
    return re.search(r"(?:^|[\s|;,])" + re.escape(tag) + r"(?=$|[\s|;,])", notes) is not None


def add_tag(notes, tag):
    if has_tag(notes, tag):
        return notes
    return (notes + " | " if notes else "") + tag


def load_tsv(path):
    with open(path, encoding="utf-8", newline="") as f:
        return list(csv.DictReader(f, delimiter="\t"))


def norm_rva(s):
    s = s.strip().lower()
    s = s[2:] if s.startswith("0x") else s
    if not re.fullmatch(r"[0-9a-f]{1,8}", s):
        raise ValueError(f"bad rva {s!r}")
    return f"{int(s, 16):08x}"


# ---------------------------------------------------------------- source checks (static, no compiler)
def strip_comments(t):
    return re.sub(r"//[^\n]*|/\*.*?\*/", " ", t, flags=re.S)


def brace_block(t, i):
    """t[i] == '{'; return the index just past the matching '}' (or len(t))."""
    d = 0
    for k in range(i, len(t)):
        if t[k] == "{":
            d += 1
        elif t[k] == "}":
            d -= 1
            if d == 0:
                return k + 1
    return len(t)


def function_text(text, rva, tag="MATCH"):
    """(header, body) of the definition that follows `// <tag>: 0x<rva>`; None when there is no such annotation."""
    m = re.search(r"//\s*" + tag + r":\s*(?:MASHED\.exe\s+)?0x0*" + rva.lstrip("0") + r"\b[^\n]*\n", text, re.I)
    if not m:
        return None
    rest = text[m.end():]
    clean = strip_comments(rest)
    i = clean.find("{")
    if i < 0:
        return None
    return clean[:i], clean[i:brace_block(clean, i)]


DECL = re.compile(r"(?:(?:const|volatile|unsigned|signed|static|register|struct|union|enum)\s+)*[A-Za-z_]\w*"
                  r"(?:\s*\*+\s*|\s+)[A-Za-z_]\w*(?:\s*\[[^\]]*\])?")


def asm_verdict(header, body):
    """None when the body is compiled C (inline __asm inside real C work is allowed), else the refusal reason."""
    if re.search(r"\bnaked\b", header):
        return "naked function (__declspec(naked)): an inline-asm transcription matches by construction"
    inner = body[1:-1]
    if not re.search(r"\b_{1,2}asm\b", inner):
        return None
    rest, n = inner, 0
    while True:
        m = re.search(r"\b_{1,2}asm\b\s*\{", rest)
        if not m:
            break
        j = brace_block(rest, m.end() - 1)
        rest, n = rest[:m.start()] + " ; " + rest[j:], n + 1
    rest, k = re.subn(r"\b_{1,2}asm\b[^\n]*", " ; ", rest)
    n += k
    work = []
    for st in (s.strip() for s in rest.split(";")):
        if not st or DECL.fullmatch(st) or re.fullmatch(r"return(?:\s+[A-Za-z_]\w*|\s+-?\d+)?", st):
            continue
        work.append(st)
    if not work:
        return (f"body is {n} inline __asm block(s) in a C frame with no other C statement "
                f"(SimGolf G26 rule: not match evidence)")
    return None


# ---------------------------------------------------------------- extent overrides (C4R-AC80-EXTENT)
def load_extents():
    """{rva8: {"source", "members": [(rva8, sym, size), ...], "evidence"}} from extent_overrides.tsv ('#' = comment)."""
    if not EXTENTS.is_file():
        return {}
    lines = [l for l in read_raw(EXTENTS).splitlines() if l.strip() and not l.lstrip().startswith("#")]
    out = {}
    for r in csv.DictReader(io.StringIO("\n".join(lines)), delimiter="\t"):
        mem = []
        for m in r["members"].split(","):
            sym, rest = m.strip().split("@")
            mr, size = rest.split(":")
            mem.append((norm_rva(mr), sym, int(size)))
        out[norm_rva(r["rva"])] = {"source": r["source"].strip().replace("\\", "/"), "members": mem,
                                   "evidence": r["evidence"].strip()}
    return out


def eval_extent(match, relocheck, p, text, ext):
    """Per-member score at the override size, whole-symbol byte compare and relocheck, on one fresh compile."""
    fl = match.file_flags(text) or match.DEFAULT_FLAGS
    secs, syms = match.coff(match.compile_obj(p, fl, match.file_lang(text), match.file_toolchain(text)))
    res = []
    for mrva, sym, size in ext["members"]:
        a = int(mrva, 16)
        acc, _, _, x, y, _, _ = match.score_function(a, secs, syms, sym, size)
        n, bad = match.byte_compare(a, secs, syms, sym)
        res.append({"rva": mrva, "sym": sym, "size": size, "acc": acc, "n_mine": len(x), "n_orig": len(y),
                    "bytes_n": n, "bytes_bad": len(bad)})
    # relocheck reads the functions to check from match.parse_annotations: hand it exactly the members
    orig_pa = match.parse_annotations
    match.parse_annotations = lambda t: [(int(m, 16), s) for m, s, _ in ext["members"]]
    try:
        rc = {f"{r[0]:08x}": r for r in relocheck.check(p)}
    finally:
        match.parse_annotations = orig_pa
    for d in res:
        r = rc.get(d["rva"])
        d["reloc"] = ("NOSYM", [], [], 0) if not r or r[1] == "NOSYM" else (r[1], list(r[2]), sorted(set(r[3])), r[4])
    return res


# ---------------------------------------------------------------- compiler evaluation (one process per source)
def eval_source(src_abs):
    """Recompile one source: {addr_hex8: {...}} from match.compare (bytes mode) and relocheck.check."""
    sys.path.insert(0, str(MATCHDIR))
    import match, relocheck  # noqa: E402
    p = pathlib.Path(src_abs)
    text = p.read_text()
    try:
        rel = p.resolve().relative_to(ROOT).as_posix()
    except ValueError:
        rel = None
    exts = {r: e for r, e in load_extents().items() if e["source"] == rel}
    out = {"_toolchain": match.file_toolchain(text), "_flags": match.file_flags(text) or match.DEFAULT_FLAGS,
           "_lang": match.file_lang(text)}
    try:
        for r in match.compare(p, quiet=True, bytes_mode=True):
            out[f"{r['addr']:08x}"] = {"acc": r["acc"], "n_mine": r["n_mine"], "n_orig": r["n_orig"],
                                       "bytes_n": r["bytes_n"], "bytes_bad": len(r["bytes_bad"]),
                                       "flags": r["flags"], "toolchain": r["toolchain"]}
        for r in relocheck.check(p):
            d = out.setdefault(f"{r[0]:08x}", {})
            if r[1] == "NOSYM":
                d["reloc"] = ("NOSYM", [], [], 0)
            else:
                d["reloc"] = (r[1], list(r[2]), sorted(set(r[3])), r[4])
        for rva, e in exts.items():
            out.setdefault(rva, {})["extent"] = eval_extent(match, relocheck, p, text, e)
    except BaseException as e:  # match.py / relocheck exit via SystemExit on a compile error
        out["_error"] = str(e).splitlines()[0][:160] if str(e) else type(e).__name__
    return out


def evaluate(sources, jobs):
    if jobs <= 1 or len(sources) <= 1:
        return {s: eval_source(str(ROOT / s)) for s in sources}
    with ProcessPoolExecutor(max_workers=jobs) as ex:
        return dict(zip(sources, ex.map(eval_source, [str(ROOT / s) for s in sources])))


# ---------------------------------------------------------------- gates
def gate_match(rva, src, ev):
    """(ok, detail, note_fragment) for route match. ev = eval_source() result for src."""
    path = ROOT / src
    if not path.is_file():
        return False, f"source {src} not found", None
    text = path.read_text()
    ft = function_text(text, rva)
    if ft is None:
        return False, f"no `// MATCH: 0x{rva}` definition in {src}", None
    header, body = ft
    bad = asm_verdict(header, body)
    if bad:
        return False, bad, None
    if "STUB" in body:
        return False, "STUB marker in the function body", None
    if ev.get("_error"):
        return False, f"match/relocheck failed: {ev['_error']}", None
    if ev.get("_toolchain") not in RECORDED:
        return False, (f"toolchain {ev.get('_toolchain')} is not a recorded compiler "
                       f"({', '.join(f'{k} = {v}' for k, v in RECORDED.items())})"), None
    ext = load_extents().get(rva)
    if ext is not None:
        return gate_extent(rva, src, ev, ext, path, text)
    r = ev.get(rva)
    if not r or "acc" not in r:
        return False, f"match.py produced no result for 0x{rva} (symbol not in the obj)", None
    if r["bytes_bad"]:
        return False, (f"not byte-identical: {r['bytes_bad']} differing unmasked bytes of {r['bytes_n']} "
                       f"(insn {100 * r['acc']:.1f}%)"), None
    if not (r["acc"] == 1 or r["n_mine"] > r["n_orig"]):
        return False, (f"whole symbol bytes equal but shorter than the original body "
                       f"({r['n_mine']}/{r['n_orig']} insns, {100 * r['acc']:.1f}%)"), None
    rc = r.get("reloc")
    if not rc:
        return False, "relocheck produced no line for this function", None
    st, rbad, unch, n = rc
    if st != "OK":
        return False, f"relocheck {st}" + (f": {'; '.join(rbad)[:200]}" if rbad else ""), None
    sha = src_sha(path)
    how ="insn 100.0%" if r["acc"] == 1 else f"insn {100 * r['acc']:.1f}% (Ghidra body short, {r['n_mine']}/{r['n_orig']})"
    note = (f"match.py {src} --bytes BYTE-IDENTICAL {r['bytes_n']} B, {how} ({RECORDED[ev['_toolchain']]}, {r['flags']}, "
            f"{ev.get('_lang', 'c')}); relocheck OK checked={n} unchecked={len(unch)}"
            + (f" [{','.join(unch)}]" if unch else "") + f"; src sha256 {sha}")
    return True, f"byte-identical {r['bytes_n']} B, relocheck OK ({n}/{len(unch)})", note


def gate_extent(rva, src, ev, ext, path, text):
    """Route match for a row in extent_overrides.tsv: every member must pass on its own, and the members must make
    up the whole pc_funcs body_size."""
    sys.path.insert(0, str(MATCHDIR))
    import match  # noqa: E402
    tsv = EXTENTS.relative_to(ROOT).as_posix()
    if ext["source"] != src:
        return False, f"extent override names source {ext['source']}, batch gives {src}", None
    mem = ext["members"]
    if mem[0][0] != rva:
        return False, f"extent override: first member 0x{mem[0][0]} is not the row 0x{rva}", None
    body = match.function_table().get(int(rva, 16))
    total = sum(m[2] for m in mem)
    if body is None or total != body:
        return False, f"extent override: member sizes sum {total} B != pc_funcs body_size {body}", None
    for k, (mrva, sym, size) in enumerate(mem):
        if k:
            hm = re.search(r"//\s*HIDDEN:\s*0x0*" + mrva.lstrip("0") + r"\s+(\S+)\s+(\d+)", text, re.I)
            if not hm or hm.group(1) != sym or int(hm.group(2)) != size:
                return False, f"extent member 0x{mrva}: no `// HIDDEN: 0x{mrva} {sym} {size}` in {src}", None
        ft = function_text(text, mrva, "MATCH" if k == 0 else "HIDDEN")
        if ft is None:
            return False, f"extent member 0x{mrva}: no definition after its marker in {src}", None
        bad = asm_verdict(*ft)
        if bad:
            return False, f"extent member 0x{mrva}: {bad}", None
        if "STUB" in ft[1]:
            return False, f"extent member 0x{mrva}: STUB marker in the function body", None
    res = (ev.get(rva) or {}).get("extent")
    if not res or len(res) != len(mem):
        return False, "extent override: no per-member evaluation for this source", None
    parts, nrel, unch_all = [], 0, []
    for d in res:
        if d["bytes_bad"]:
            return False, (f"extent member 0x{d['rva']}: not byte-identical, {d['bytes_bad']} differing unmasked "
                           f"bytes of {d['bytes_n']}"), None
        if d["acc"] != 1:
            return False, (f"extent member 0x{d['rva']}: insn {100 * d['acc']:.1f}% at {d['size']} B "
                           f"({d['n_mine']}/{d['n_orig']})"), None
        st, rbad, unch, n = d["reloc"]
        if st != "OK":
            return False, (f"extent member 0x{d['rva']}: relocheck {st}"
                           + (f": {'; '.join(rbad)[:200]}" if rbad else "")), None
        nrel += n
        unch_all += unch
        parts.append(f"0x{d['rva']} {d['size']}/{d['bytes_n']} B")
    sha = src_sha(path)
    r = ev.get(rva, {})
    note = (f"match.py {src} --bytes, extent override {tsv} ({len(mem)} members = pc_funcs body {body} B: "
            f"{', '.join(parts)} [ghidra/obj B]; each BYTE-IDENTICAL, insn 100.0%) ({RECORDED[ev['_toolchain']]}, "
            f"{r.get('flags', ev.get('_flags'))}, {ev.get('_lang', 'c')}); relocheck OK checked={nrel} "
            f"unchecked={len(unch_all)}" + (f" [{','.join(unch_all)}]" if unch_all else "")
            + f"; extent proof {ext['evidence']}; src sha256 {sha}")
    return True, (f"extent override: {len(mem)} members = {body} B, each byte-identical, relocheck OK "
                  f"({nrel}/{len(unch_all)})"), note


def gate_replay(rva, res_rel, hooks_notes):
    """L-128: replay form of the frida route. Evidence = RESULT text; checks the cited legs are present."""
    path = ROOT / res_rel
    if not path.is_file():
        return False, f"RESULT {res_rel} not found", None
    txt = path.read_text(encoding="utf-8", errors="replace")
    if not re.search(r"(?i)0x0*" + rva.lstrip("0") + r"\b", txt):
        return False, f"0x{rva} not named in {res_rel}", None
    m = re.search(r"IDENTICAL-FOR-(\d+)", txt)
    if not m or int(m.group(1)) == 0:
        return False, "no IDENTICAL-FOR-N (N > 0) line", None
    legs = {}
    for leg in ("install-check", "body-executed", "write-set"):
        lm = re.search(r"(?im)^\s*" + leg + r":\s*(\S.*)$", txt)
        if not lm:
            return False, f"missing leg line `{leg}:`", None
        legs[leg] = lm.group(1).strip()
    if re.match(r"(?i)not[- ]covered", legs["write-set"]):
        return False, "write-set not covered (stays C3, L-40)", None
    if re.match(r"(?i)(0\b|none|no\b)", legs["body-executed"]):
        return False, "body not executed in the run", None
    if re.search(r"\bSTUB\b", hooks_notes or ""):
        return False, "STUB marker in hooks.csv notes", None
    return True, f"IDENTICAL-FOR-{m.group(1)}", f"replay IDENTICAL-FOR-{m.group(1)}; install: {legs['install-check']}; write-set: {legs['write-set']}"


def gate_libid(rva, tsv_rel, cache):
    path = ROOT / tsv_rel
    if not path.is_file():
        return False, f"libmatch TSV {tsv_rel} not found", None
    if tsv_rel not in cache:
        cache[tsv_rel] = load_tsv(path)
    rows = [r for r in cache[tsv_rel] if r.get("rva") and norm_rva(r["rva"]) == rva]
    if not rows:
        return False, f"0x{rva} not in {tsv_rel}", None
    st = {r.get("status", "") for r in rows}
    ok = [r for r in rows if r.get("status") in LIBID_OK]
    if not ok:
        return False, f"libmatch status {','.join(sorted(st))} (needs identical, one candidate)", None
    names = sorted({r.get("lib_function", "") for r in ok})
    if len(names) != 1 or "identical-ambiguous" in st:
        return False, f"ambiguous identity: {','.join(names)} (several library functions with these bytes)", None
    r = ok[0]
    lib = r.get("library", "") or next((k for k in LIB_FLAGS if k.split("-")[0] in tsv_rel.lower()), "")
    key = next((k for k in LIB_FLAGS if lib.startswith(k)), None)
    flags = LIB_FLAGS.get(key, f"library {lib or '?'}")
    note = (f"libmatch {tsv_rel}: {r['status']} {r.get('library_object', '')} {r.get('lib_function', '')} "
            f"({r.get('lib_size', '?')} B; {flags}" + ("" if flags.startswith("DirectX") else f"; {COMPILER}") + ")")
    return True, f"{r['status']} {r.get('lib_function', '')}", note


def gate_demote(rva, evid, reason, notes):
    """C4RECLASS-DEMOTE-OP: (ok, detail, note) for route demote. The caller has checked the row is at C4."""
    if not reason or re.search(r"[\r\n\t]", reason):
        return False, "empty reason or reason with a control character", None
    tags = re.findall(r"(?:^|[\s|;,])(c4=[A-Za-z-]+)", notes or "")
    if tags:
        return False, f"row carries {', '.join(sorted(set(tags)))} (C4 by a route; demote only untagged C4 rows)", None
    path = ROOT / evid
    if not evid or not path.is_file():
        return False, f"evidence {evid or '<empty>'} not found", None
    txt = path.read_text(encoding="utf-8", errors="replace")
    if not re.search(r"(?i)\b(?:0x)?0*" + rva.lstrip("0") + r"\b", txt):
        return False, f"0x{rva} not named in {evid}", None
    return True, f"C4->C3: {reason}", f"{reason}; evidence {evid}"


# ---------------------------------------------------------------- batch
def cmd_batch(a):
    global HOOKS, CHANGELOG
    if getattr(a, "hooks", None):        # HB-BIND-SELFTEST-APPLIED-MODE: apply to a throwaway copy
        HOOKS = pathlib.Path(a.hooks)
    if getattr(a, "changelog", None):
        CHANGELOG = pathlib.Path(a.changelog)
    if a.apply and not a.result:
        sys.exit("REFUSED: --apply needs --result <RESULT.md> (the CHANGELOG evidence column)")
    if a.result and not (ROOT / a.result).is_file():
        sys.exit(f"REFUSED: --result {a.result} does not exist")
    batch = load_tsv(pathlib.Path(a.tsv))
    if a.cmd == "demote":       # same run, route implied (C4RECLASS-DEMOTE-OP)
        if not batch or not {"rva", "evidence", "reason"} <= set(batch[0]):
            sys.exit("REFUSED: demote TSV needs a header with columns rva, evidence, reason")
        for b in batch:
            b["route"] = "demote"
    if not batch or not {"rva", "route", "evidence"} <= set(batch[0]):
        sys.exit("REFUSED: batch TSV needs a header with columns rva, route, evidence")
    raw = read_raw(HOOKS)
    lines, col, index, eol = load_hooks(raw)
    sources = sorted({b["evidence"].strip().replace("\\", "/") for b in batch if b["route"].strip() == "match"})
    evals = evaluate(sources, a.jobs) if sources else {}
    date = a.date or datetime.date.today().isoformat()
    cache, log, report, seen = {}, [], [], set()
    npass = nref = nskip = 0
    by_route = {}
    total = len(batch)
    for k, b in enumerate(batch, 1):
        route, evid = b["route"].strip(), b["evidence"].strip().replace("\\", "/")
        try:
            rva = norm_rva(b["rva"])
        except ValueError as e:
            ok, detail, note, rva = False, str(e), None, b["rva"]
        else:
            ri = index.get(rva)
            if rva in seen:
                ok, detail, note = False, "duplicate rva in the batch", None
            elif ri is None:
                ok, detail, note = False, "no hooks.csv row (add it first: C1 by the identity)", None
            elif route == "demote":
                cur = parse_line(lines[ri], col)
                if cur[col["confidence"]] != "C4":
                    ok, detail, note = None, f"row is {cur[col['confidence']] or 'C0'}, not C4 (no write)", None
                else:
                    ok, detail, note = gate_demote(rva, evid, (b.get("reason") or "").strip(), cur[col["notes"]])
            elif parse_line(lines[ri], col)[col["confidence"]] == "C4" and not (
                    (b.get("reearn") or "").strip() == "1"
                    and not re.search(r"(?:^|[\s|;,])c4=", parse_line(lines[ri], col)[col["notes"]])):
                ok, detail, note = None, "already C4 (no write)", None
            elif route == "match":
                ok, detail, note = gate_match(rva, evid, evals.get(evid, {}))
            elif route == "libid":
                ok, detail, note = gate_libid(rva, evid, cache)
            elif route == "frida-replay":
                ok, detail, note = gate_replay(rva, evid, parse_line(lines[ri], col)[col["notes"]])
            else:
                ok, detail, note = False, f"unknown route {route!r} (match | libid | frida-replay | demote)", None
        seen.add(rva)
        verdict = "PASS" if ok else ("SKIP" if ok is None else "REFUSED")
        print(f"[{k}/{total}] 0x{rva} {route} {verdict} {detail}", flush=True)
        report.append((f"0x{rva}", route, evid, verdict, detail))
        if ok is None:
            nskip += 1
            continue
        if not ok:
            nref += 1
            continue
        npass += 1
        by_route[route] = by_route.get(route, 0) + 1
        r = parse_line(lines[index[rva]], col)
        old = r[col["confidence"]] or "C0"
        res = a.result or "<RESULT>"
        fd = (b.get("frida_diff") or "").strip()    # optional column: corrected frida_diff cell, same write
        if fd:
            r[col["frida_diff"]] = fd
        if route == "demote":
            r[col["confidence"]] = "C3"
            r[col["notes"]] = (r[col["notes"]] + " | " if r[col["notes"]] else "") + f"{date} C4->C3 demoted (L-166): {note}; {res}"
            lines[index[rva]] = dump_line(r)
            log.append(f"{date}  0x{rva}  {r[col['name']]}  C4->C3  demoted (L-166): {note}; evidence: {res}")
            continue
        frag = f"{date} C4 by route {route} ({'L-128' if route == 'frida-replay' else 'L-93'}): c4={route}; {note}; {res}"
        r[col["confidence"]] = "C4"
        r[col["notes"]] = (r[col["notes"]] + " | " if r[col["notes"]] else "") + frag
        lever = (b.get("lever") or "").strip()      # optional 5th column: a notes tag added in the same transaction
        if lever:
            r[col["notes"]] = add_tag(r[col["notes"]], lever)
        lines[index[rva]] = dump_line(r)
        why = {"match": "byte-identical + relocheck OK", "libid": "library identity"}.get(route, "replay IDENTICAL-FOR-N, JMP live") + f", {evid}"
        how = "re-earned route" if old == "C4" else "route"
        log.append(f"{date}  0x{rva}  {r[col['name']]}  {old}->C4  {how} {route} ({'L-128' if route == 'frida-replay' else 'L-93'}): {why}; evidence: {res}")
    print(f"batch: {npass} pass, {nref} refused, {nskip} skipped (already C4), {total} rows"
          + ("  [by route: " + ", ".join(f"{k}={v}" for k, v in sorted(by_route.items())) + "]" if by_route else ""))
    if a.report:
        with open(a.report, "w", encoding="utf-8", newline="") as f:
            w = csv.writer(f, delimiter="\t", lineterminator="\n")
            w.writerow(["rva", "route", "evidence", "verdict", "detail"])
            w.writerows(report)
    if not a.apply:
        print("dry run: nothing written. CHANGELOG lines that --apply would prepend:")
        for l in log:
            print("  " + l)
        return 0
    if a.strict and nref:
        print(f"--strict: {nref} refused rows, nothing written")
        return 1
    if not log:
        print("nothing to write")
        return 0
    write_raw(HOOKS, eol.join(lines))
    write_raw(CHANGELOG, prepend_changelog(read_raw(CHANGELOG), log))
    print(f"wrote hooks.csv ({npass} rows -> C4) and {len(log)} CHANGELOG lines")
    return 0


def cmd_tag(a):
    """Notes-only tag operation: append `tag` to the notes of an existing hooks.csv row if absent. Touches only that
    row's line (key-merge friendly), changes no confidence or status, writes one CHANGELOG line per run."""
    global HOOKS, CHANGELOG
    if a.hooks:
        HOOKS = pathlib.Path(a.hooks)
    if a.changelog:
        CHANGELOG = pathlib.Path(a.changelog)
    rows = load_tsv(pathlib.Path(a.tsv))
    if not rows or not {"rva", "tag"} <= set(rows[0]):
        sys.exit("REFUSED: tag TSV needs a header with columns rva, tag")
    lines, col, index, eol = load_hooks(read_raw(HOOKS))
    date = a.date or datetime.date.today().isoformat()
    seen, would, nref, nskip, total, changed = set(), 0, 0, 0, len(rows), {}
    for k, t in enumerate(rows, 1):
        tag = (t["tag"] or "").strip()
        try:
            rva = norm_rva(t["rva"])
        except ValueError as e:
            verdict, detail, rva = "REFUSED", str(e), t["rva"]
        else:
            ri = index.get(rva)
            if not tag or re.search(r"[\r\n\t]", tag):
                verdict, detail = "REFUSED", "empty tag or tag with a control character"
            elif ri is None:
                verdict, detail = "REFUSED", "no hooks.csv row"
            elif (rva, tag) in seen:
                verdict, detail = "REFUSED", "duplicate rva+tag in the TSV"
            else:
                r = parse_line(lines[ri], col)
                if has_tag(r[col["notes"]], tag):
                    verdict, detail = "SKIP", f"{tag} already in notes (no write)"
                else:
                    verdict, detail = "TAG", f"would append {tag}" if not a.apply else f"appended {tag}"
                    r[col["notes"]] = add_tag(r[col["notes"]], tag)
                    lines[ri] = dump_line(r)
                    changed.setdefault(rva, []).append((tag, r[col["name"]]))
        seen.add((rva, tag))
        print(f"[{k}/{total}] 0x{rva} tag {verdict} {detail}", flush=True)
        would += verdict == "TAG"
        nref += verdict == "REFUSED"
        nskip += verdict == "SKIP"
    print(f"tag: {would} {'tagged' if a.apply else 'would-tag'}, {nref} refused, {nskip} skipped (already tagged), {total} rows")
    if not a.apply:
        print("dry run: nothing written")
        return 0
    if a.strict and nref:
        print(f"--strict: {nref} refused rows, nothing written")
        return 1
    if not would:
        print("nothing to write")
        return 0
    res = f"; {a.result}" if a.result else ""
    summary = ", ".join(sorted({tg for v in changed.values() for tg, _ in v}))
    rvas = " ".join(f"0x{r}" for r in sorted(changed))
    entry = f"{date}  tag  {would} hooks.csv rows  notes-only tag {summary} (c4_reclass tag): {rvas}{res}"
    write_raw(HOOKS, eol.join(lines))
    write_raw(CHANGELOG, prepend_changelog(read_raw(CHANGELOG), [entry]))
    print(f"wrote hooks.csv ({would} rows tagged) and 1 CHANGELOG line")
    return 0


# 16 hex (the tool's form) or a full 64-hex digest (older hand-written notes); only the first 16 are compared, and a
# refresh replaces the whole token with the tool's 16-hex form.
SHA_TOKEN = re.compile(r"src sha256 ([0-9a-f]{64}|[0-9a-f]{16})(?![0-9a-f])")


def cmd_refresh(a):
    """Refresh only the src sha256 token of a C4 note (see the module docstring, `refresh`)."""
    global HOOKS, CHANGELOG
    if a.hooks:
        HOOKS = pathlib.Path(a.hooks)
    if a.changelog:
        CHANGELOG = pathlib.Path(a.changelog)
    rows = load_tsv(pathlib.Path(a.tsv))
    if not rows or not {"rva", "src", "result"} <= set(rows[0]):
        sys.exit("REFUSED: refresh TSV needs a header with columns rva, src, result")
    res = (a.result or rows[0]["result"] or "").strip()
    if a.apply and not res:
        sys.exit("REFUSED: --apply needs a result (the `result` column or --result)")
    lines, col, index, eol = load_hooks(read_raw(HOOKS))
    sources = sorted({r["src"].strip().replace("\\", "/") for r in rows})
    evals = evaluate(sources, a.jobs) if sources else {}
    date = a.date or datetime.date.today().isoformat()
    seen, log, total, nref, nskip = set(), [], len(rows), 0, 0
    nkind = {"crlf": 0, "content": 0}
    for k, b in enumerate(rows, 1):
        src = b["src"].strip().replace("\\", "/")
        try:
            rva = norm_rva(b["rva"])
        except ValueError as e:
            verdict, detail, rva = "REFUSED", str(e), b["rva"]
        else:
            ri = index.get(rva)
            verdict = "REFUSED"
            if rva in seen:
                detail = "duplicate rva in the TSV"
            elif ri is None:
                detail = "no hooks.csv row"
            else:
                r = parse_line(lines[ri], col)
                notes = r[col["notes"]]
                nm = re.search(r"c4=match; match\.py (\S+)", notes)
                old = SHA_TOKEN.findall(notes)
                if r[col["confidence"]] != "C4":
                    detail = f"row is {r[col['confidence']] or 'C0'}, not C4 (refresh only touches rows already at C4)"
                elif not nm:
                    detail = "row is not C4 by route match (no `c4=match; match.py <src>` in the notes)"
                elif nm.group(1) != src:
                    detail = f"source {src} is not the row's recorded source {nm.group(1)}"
                elif not old:
                    detail = "no `src sha256 <16 hex>` token in the notes"
                else:
                    state = token_state(old[-1], ROOT / src) if (ROOT / src).is_file() else None
                    ok, detail, note = gate_match(rva, src, evals.get(src, {}))
                    if ok:
                        new = SHA_TOKEN.findall(note)[-1]
                        if state == "lf":
                            verdict, detail = "SKIP", f"src sha256 {old[-1][:16]} already current (no write)"
                        else:
                            kind = ("eol: legacy CRLF-raw hash of unchanged content, now LF-normalised"
                                    if state == "crlf" else "source content changed")
                            verdict = "REFRESH"
                            nkind[state or "content"] += 1
                            detail = f"src sha256 {old[-1]} -> {new} [{kind}] ({detail})"
                            m = list(SHA_TOKEN.finditer(notes))[-1]
                            r[col["notes"]] = notes[:m.start(1)] + new + notes[m.end(1):]
                            lines[ri] = dump_line(r)
                            what = "sha eol-normalise" if state == "crlf" else "sha refresh"
                            log.append(f"{date}  0x{rva}  {r[col['name']]}  C4->C4  {what} (c4_reclass refresh): "
                                       f"src sha256 {old[-1]} -> {new}, {src} still byte-identical + relocheck OK; "
                                       f"evidence: {res or '<RESULT>'}")
        seen.add(rva)
        nref += verdict == "REFUSED"
        nskip += verdict == "SKIP"
        print(f"[{k}/{total}] 0x{rva} refresh {verdict} {detail}", flush=True)
    print(f"refresh: {len(log)} {'refreshed' if a.apply else 'would-refresh'} ({nkind['crlf']} eol-only, "
          f"{nkind['content']} content changed), {nref} refused, {nskip} skipped (already current), {total} rows")
    if not a.apply:
        print("dry run: nothing written. CHANGELOG lines that --apply would prepend:")
        for l in log:
            print("  " + l)
        return 0
    if a.strict and nref:
        print(f"--strict: {nref} refused rows, nothing written")
        return 1
    if not log:
        print("nothing to write")
        return 0
    write_raw(HOOKS, eol.join(lines))
    write_raw(CHANGELOG, prepend_changelog(read_raw(CHANGELOG), log))
    print(f"wrote hooks.csv ({len(log)} rows refreshed) and {len(log)} CHANGELOG lines")
    return 0


def cmd_refresh_tsv(a):
    """Read-only: list every C4 `c4=match` row whose src sha256 token is not the current LF-normalised hash, as a
    refresh TSV (rva, src, result). Writes only --out; hooks.csv is never touched."""
    global HOOKS
    if a.hooks:
        HOOKS = pathlib.Path(a.hooks)
    lines, col, index, _ = load_hooks(read_raw(HOOKS))
    out, cnt = [], {"lf": 0, "crlf": 0, "content": 0, "no-source": 0, "no-token": 0}
    for rva, ri in sorted(index.items()):
        r = parse_line(lines[ri], col)
        notes = r[col["notes"]]
        nm = re.search(r"c4=match; match\.py (\S+)", notes)
        if r[col["confidence"]] != "C4" or not nm:
            continue
        old = SHA_TOKEN.findall(notes)
        src = nm.group(1)
        if not old:
            cnt["no-token"] += 1
            continue
        if not (ROOT / src).is_file():
            cnt["no-source"] += 1
            print(f"0x{rva} source {src} not found (left out)")
            continue
        state = token_state(old[-1], ROOT / src)
        cnt[state or "content"] += 1
        if state != "lf":
            out.append((f"0x{rva}", src, a.result))
    with open(a.out, "w", encoding="utf-8", newline="") as f:
        w = csv.writer(f, delimiter="\t", lineterminator="\n")
        w.writerow(["rva", "src", "result"])
        w.writerows(out)
    print("refresh-tsv: c4=match rows with token: " + ", ".join(f"{k} {v}" for k, v in cnt.items())
          + f"; {len(out)} rows -> {a.out}")
    return 0


def cmd_make_tsv(a):
    out = []
    for res in a.results:
        for r in load_tsv(pathlib.Path(res)):
            pct = next((r[c] for c in ("best%", "pct", "exact_pct") if r.get(c)), "")
            src = next((r[c] for c in ("source", "file") if r.get(c)), "")
            try:
                ok = float(pct) >= 100.0
            except ValueError:
                ok = False
            if ok and src and r.get("rva"):
                out.append((f"0x{norm_rva(r['rva'])}", "match", src.replace("\\", "/")))
    with open(a.out, "w", encoding="utf-8", newline="") as f:
        w = csv.writer(f, delimiter="\t", lineterminator="\n")
        w.writerow(["rva", "route", "evidence"])
        w.writerows(out)
    print(f"{len(out)} rows -> {a.out}")
    return 0


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    b = sub.add_parser("batch")
    b.add_argument("--tsv", required=True)
    b.add_argument("--result")
    b.add_argument("--apply", action="store_true")
    b.add_argument("--strict", action="store_true")
    b.add_argument("--jobs", type=int, default=4)
    b.add_argument("--report")
    b.add_argument("--date")
    b.add_argument("--hooks", help="hooks.csv to edit instead of the repo's (throwaway copy)")
    b.add_argument("--changelog", help="CHANGELOG.md to edit instead of the repo's (throwaway copy)")
    d = sub.add_parser("demote")
    d.add_argument("--tsv", required=True)
    d.add_argument("--result")
    d.add_argument("--apply", action="store_true")
    d.add_argument("--strict", action="store_true")
    d.add_argument("--jobs", type=int, default=4)
    d.add_argument("--report")
    d.add_argument("--date")
    d.add_argument("--hooks", help="hooks.csv to edit instead of the repo's (throwaway copy)")
    d.add_argument("--changelog", help="CHANGELOG.md to edit instead of the repo's (throwaway copy)")
    m = sub.add_parser("make-tsv")
    m.add_argument("--results", nargs="+", required=True)
    m.add_argument("--out", required=True)
    t = sub.add_parser("tag")
    t.add_argument("--tsv", required=True)
    t.add_argument("--apply", action="store_true")
    t.add_argument("--strict", action="store_true")
    t.add_argument("--result")
    t.add_argument("--date")
    t.add_argument("--hooks", help="hooks.csv to edit instead of the repo's (rehearsal on a copy)")
    t.add_argument("--changelog", help="CHANGELOG.md to edit instead of the repo's (rehearsal on a copy)")
    f = sub.add_parser("refresh")
    f.add_argument("--tsv", required=True)
    f.add_argument("--apply", action="store_true")
    f.add_argument("--strict", action="store_true")
    f.add_argument("--result")
    f.add_argument("--jobs", type=int, default=4)
    f.add_argument("--date")
    f.add_argument("--hooks", help="hooks.csv to edit instead of the repo's (rehearsal on a copy)")
    f.add_argument("--changelog", help="CHANGELOG.md to edit instead of the repo's (rehearsal on a copy)")
    g = sub.add_parser("refresh-tsv")
    g.add_argument("--out", required=True)
    g.add_argument("--result", required=True)
    g.add_argument("--hooks", help="hooks.csv to read instead of the repo's")
    a = ap.parse_args(argv)
    return {"batch": cmd_batch, "demote": cmd_batch, "tag": cmd_tag, "refresh": cmd_refresh,
            "refresh-tsv": cmd_refresh_tsv}.get(a.cmd, cmd_make_tsv)(a)


if __name__ == "__main__":
    sys.exit(main())
