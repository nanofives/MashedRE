"""RACE-TICK-STACK-63 (run 63, static): where each of the tick-1 functions that TICK1-DISTANCE-62 lists as "no exe body"
gets its exe body on the current tree, if anywhere.

    py -3.12 verify/racetick_20261203/stack63/tick1_bodies.py <tick1_states tsv> <out tsv>

Input: a tick1_states_<sha>.tsv of verify/raceload_20261203/endrun (TICK1-DISTANCE-62 re-join). Rows taken: state_stack not
bound, rwcore_body empty, ddkcrt_member empty or "not linked: ..." (the "no exe body at all" set, 35 on 0376fbbbd).

Evidence per rva, read from the working tree (no build, no run):
  plan_local   the rva is a file-local callee (plan.json v[4]) of a `bind` entry of some binder plan: the bound TU compiles it.
  rsp_define   a TU listed in mashedmod/exe_sources.rsp has `#define FUN_<rva> <sym>` and <sym> is defined (a function
               definition line `<sym>(...) {` or a `#define FUN_<x> <sym>` TU that #includes a source defining FUN_<x>) in an
               rsp TU or a source an rsp TU #includes.
  rsp_static   a re/match source #included by an rsp TU defines FUN_<rva> (a static of that TU).
  under_standin the only tick-1 caller chain on the original goes through a function whose exe body is a hand stand-in
               (given in STANDIN below, cited by file:line), so the exe never calls the rva.
  none         none of the above.
"""
import csv, json, os, re, sys

W = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..', '..'))
SRC = os.path.join(W, 'mashedmod', 'src', 'mashed_re')
# exe stand-ins that replace an original caller chain (rva -> (exe symbol, file:line)); filled from the reading below
STANDIN = {
    '004a2cbd': ('PortTop_Crt_004a2cbd', 'mashedmod/src/mashed_re/Match/PortTop_00493710.cpp:95 (vsnprintf + PortTop93_Log)'),
}


# Rows the tree scan cannot see: the body is CRT code the linker adds or the inside of another CRT function. Evidence:
# capstone on original/MASHED.exe.unpatched (anchor sha256 BDCAE093...) and the clean object-build map of 3c41d1181
# (D:/MashedWT/RACE-BIND-62_clean/3c41d1181/mashedmod/build/ddkobj/mashed_re_ddk.map, sha256 0cd3152c7d9ecb85...).
MAP = 'mashed_re_ddk.map of the clean object build 3c41d1181 (sha256 0cd3152c7d9ecb85)'
LINKED_CRT = {
    '004a338d': ('inside_crt_fn', 'not a call target: 0x004a3384 (acos) = lea edx,[esp+4] / call 0x004a70d5, which returns to '
                 '0x004a338d (push edx; fnstcw ...). The census return 0x00487c2f is the return of the call at 0x00487c2a, '
                 'whose target is 0x004a3384, so 0x004a338d runs as the tail of acos. Exe: _ddkcrt__CIacos / _ddkcrt_acos '
                 '(acos.obj) and _MashedCrt_acos_004a3384 (PortTop_CrtMath.obj) in ' + MAP),
    '004ae17b': ('linked_crt', 'called at 0x004a706b by 0x004a7047 (_startOneArgErrorHandling, linked as '
                 '_ddkcrt__startOneArgErrorHandling); hooks.csv libid: __87except of libcmt 87except.obj, differs at +0x6 '
                 '(immediate). Exe: _ddkcrt__87except (87except.obj, 0001:00078e22) in ' + MAP + '. [UNCERTAIN] that '
                 'the DDK error path gives the original\'s results: already registered as CRT-MATH-FINAL-FORM '
                 '(re/orchestrator/UNCERTAIN_REGISTER.md:122). Ref1 tick 1 enters it 24 times'),
    '004a3440': ('linked_crt', '__chkstk, a compiler-inserted stack probe: a compiled caller (0x005646c0, 36 calls) calls the '
                 'toolchain helper. Exe: __chkstk / __alloca_probe (LIBCMT:chkstk.obj, 0001:003252c0) in ' + MAP +
                 ': the VS2022 LIBCMT helper, not the DDK one; same probe contract, no data written'),
}


def rd(p):
    with open(p, encoding='utf-8', errors='replace') as f:
        return f.read()


def rsp_tus():
    out = []
    for l in rd(os.path.join(W, 'mashedmod', 'exe_sources.rsp')).splitlines():
        l = l.strip().strip('"')
        if not l or l.startswith('#'):
            continue
        p = l if os.path.isabs(l) else os.path.join(W, 'mashedmod', l)
        if not os.path.exists(p):
            p2 = os.path.join(SRC, l)
            p = p2 if os.path.exists(p2) else p
        if os.path.exists(p):
            out.append(os.path.normpath(p))
    return out


def includes(tu):
    res = []
    for m in re.finditer(r'^\s*#\s*include\s+"([^"]+)"', rd(tu), re.M):
        p = os.path.normpath(os.path.join(os.path.dirname(tu), m.group(1)))
        if os.path.exists(p) and p.endswith('.c'):
            res.append(p)
    return res


def defines_fun(text, name):
    return re.search(r'^[A-Za-z_][^;=\n(]*\b%s\s*\([^;{]*\)\s*\{?\s*$' % re.escape(name), text, re.M | re.I) is not None


def main():
    states, out_tsv = sys.argv[1], sys.argv[2]
    rows = list(csv.DictReader(open(states, encoding='utf-8'), delimiter='\t'))
    want = [r for r in rows if r['state_stack'] != 'bound' and not r['rwcore_body']
            and (not r['ddkcrt_member'] or r['ddkcrt_member'].startswith('not linked'))]
    tus = rsp_tus()
    tu_text = {t: rd(t) for t in tus}
    inc = {t: includes(t) for t in tus}
    inc_text = {p: rd(p) for t in tus for p in inc[t]}
    # symbol definitions available in the exe: function bodies in rsp TUs, plus FUN_<x> defined by an included source
    # under a `#define FUN_<x> <sym>` of that TU
    sym_def = {}
    for t in tus:
        tx = tu_text[t]
        for m in re.finditer(r'^\s*#\s*define\s+FUN_([0-9a-fA-F]{8})\s+([A-Za-z_]\w*)', tx, re.M):
            x, s = m.group(1).lower(), m.group(2)
            if any(defines_fun(inc_text[p], 'FUN_' + x) for p in inc[t]):
                sym_def.setdefault(s, os.path.relpath(t, W).replace('\\', '/'))
        for m in re.finditer(r'^[A-Za-z_][^;=\n(]*\b([A-Za-z_]\w*)\s*\([^;{]*\)\s*\{?\s*$', tx, re.M):
            sym_def.setdefault(m.group(1), os.path.relpath(t, W).replace('\\', '/'))
        # multi-line signatures: `<decl> sym(` with the parameter list continuing on the next lines, then a `{`
        for m in re.finditer(r'^[A-Za-z_][^;=\n]*\b([A-Za-z_]\w*)\s*\(\s*$([^;{}]*?)\)\s*\{', tx, re.M):
            sym_def.setdefault(m.group(1), os.path.relpath(t, W).replace('\\', '/'))
    plans = {}
    for p in ('raceload', 'raceframe', 'renderframe', 'audio', 'bulk', 'gates'):
        fp = os.path.join(W, 're/tools/bind/state/%s/plan.json' % p)
        if os.path.exists(fp):
            plans[p] = json.load(open(fp))
    local = {}
    for p, d in plans.items():
        for k, v in d.items():
            if v and v[0] == 'bind' and len(v) > 4:
                for c in v[4]:
                    local.setdefault(c, []).append('%s:%s(%s)' % (p, k, v[1]))
    census = {}
    cp = os.path.join(W, 'verify/census_tick1_20261203/tick1_ordered.tsv')
    for r in csv.DictReader(open(cp, encoding='utf-8'), delimiter='\t'):
        census[r['rva'].lower()] = r
    out = [['rva', 'name', 'size', 'calls_tick1', 'state_stack', 'owner_open_rows', 'first_caller_ref1', 'kind', 'exe_body']]
    for r in want:
        k = r['rva'][2:].lower()
        c = census.get('0x' + k, {})
        caller = c.get('first_caller_fn', '').lstrip('~').lower()
        kind, body = 'none', ''
        if k in local:
            kind, body = 'plan_local', ';'.join(local[k][:3])
        if kind == 'none':
            for t in tus:
                m = re.search(r'^\s*#\s*define\s+FUN_%s\s+([A-Za-z_]\w*)' % k, tu_text[t], re.M | re.I)
                if m and m.group(1) in sym_def:
                    kind, body = 'rsp_define', '%s defined in %s (mapped in %s)' % (
                        m.group(1), sym_def[m.group(1)], os.path.relpath(t, W).replace('\\', '/'))
                    break
        if kind == 'none':
            for t in tus:
                hit = [p for p in inc[t] if defines_fun(inc_text[p], 'FUN_' + k)]
                if hit:
                    kind, body = 'rsp_static', 'FUN_%s in %s (included by %s)' % (
                        k, os.path.relpath(hit[0], W).replace('\\', '/'), os.path.relpath(t, W).replace('\\', '/'))
                    break
        if kind == 'none':
            seen, cur = set(), caller
            while cur and cur not in seen:
                seen.add(cur)
                key = cur[2:] if cur.startswith('0x') else cur
                if key in STANDIN:
                    kind, body = 'under_standin', 'caller chain reaches 0x%s = %s, %s' % (key, STANDIN[key][0], STANDIN[key][1])
                    break
                cur = census.get('0x' + key, {}).get('first_caller_fn', '').lstrip('~').lower()
        if kind == 'none' and k in LINKED_CRT:
            kind, body = LINKED_CRT[k]
        out.append([r['rva'], r['name'], r['size'], r['calls_tick1'], r['state_stack'], r['owner_open_rows'],
                    c.get('first_caller_fn', ''), kind, body])
    with open(out_tsv, 'w', encoding='utf-8', newline='') as f:
        for o in out:
            f.write('\t'.join(o) + '\n')
    from collections import Counter
    cnt = Counter(o[7] for o in out[1:])
    print('rows', len(out) - 1, dict(cnt))


if __name__ == '__main__':
    main()
