"""LIB-ROUTE-166: per-member link test of the ddkcrt route. For each libcmt member a candidate `ddkcrt` rule names, build
the renamed member alone (ddkcrt_rename.build, as re/tools/bind/ddkcrt_lib.py does, shim __getptd renamed), and link a
VS2022 /MT stub that calls every bound symbol of that member (plus the exe's shim ddkcrt__getptd, as
Match/PortTop_DdkCrt.cpp defines it). A member whose link fails (unresolved external = a DDK CRT internal the VS2022 CRT
does not define, or a duplicate of the exe's shim) is refused for every rva bound to it.
Usage: py -3.12 ddkcrt_linktest.py <candidate_rules.tsv> <scratch dir>  -> linktest.tsv (member, verdict, detail)"""
import os, pathlib, subprocess, sys, re

HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[1]
sys.path.insert(0, str(ROOT / 're/tools/ddkobj'))
sys.path.insert(0, str(ROOT / 're/tools/ddkobj/mathprobe'))
sys.path.insert(0, str(ROOT / 're/tools/bind'))
import coffedit as CE  # noqa
import ddkcrt_rename as DCR  # noqa
import ddkcrt_lib as DL  # noqa

VCVARS = r'"C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars32.bat"'
rules, scratch = sys.argv[1], pathlib.Path(sys.argv[2])
bymem = {}
for l in open(rules, encoding='utf-8'):
    f = l.rstrip('\n').split('\t')
    if f[0] == 'ddkcrt':
        bymem.setdefault(f[2], []).append((f[1], f[3]))
rows = []
for mem, lst in sorted(bymem.items()):
    d = scratch / mem.replace('.obj', '')
    d.mkdir(parents=True, exist_ok=True)
    for p in d.iterdir():
        p.unlink()
    got, defined, left, objs = DCR.build(d, [mem], None, True, rename=tuple(DL.SHIMS))
    seh = False
    for o in objs:
        co = CE.Coff.load(o)
        if any(s.name.startswith(('__except_handler', '___except_handler')) for s in co.syms) \
                or any(x.name == '.sxdata' for x in co.sections):
            seh = True
        if not any(s.name == '@feat.00' for s in co.syms):
            co.add_symbol('@feat.00', 1, CE.IMAGE_SYM_ABSOLUTE, 0, CE.IMAGE_SYM_CLASS_STATIC)
            co.save(o)
    if seh:
        rows.append((mem, 'REFUSED', 'registers an SEH handler (ddkcrt_lib.py step 5)', lst)); continue
    stub = d / 'stub.c'
    decl = ''.join('extern void %s(void);\n' % DL.c_name(s) for _r, s in lst)
    calls = ''.join('  (void)&%s;\n' % DL.c_name(s) for _r, s in lst)
    stub.write_text('#include <stddef.h>\n' + decl +
                    'static unsigned int s_ptd[0x88/4];\nvoid* __cdecl ddkcrt__getptd(void){return s_ptd;}\n'
                    'volatile void* g;\nint main(void){\n' + calls.replace('(void)&', 'g = (void*)&') + '  return 0;\n}\n')
    objs_s = ' '.join('"%s"' % o for o in objs)
    bat = d / 'link.bat'
    bat.write_text('@echo off\r\ncall %s >nul\r\ncl /nologo /MT /O2 "%s" /Fe"%s" /Fo"%s" /link /SAFESEH:NO /SUBSYSTEM:CONSOLE %s\r\n' % (
        VCVARS, stub, d / 'stub.exe', d / 'stub.obj', objs_s))
    r = subprocess.run(['cmd', '/c', str(bat)], capture_output=True, text=True, cwd=d)
    out = (r.stdout + r.stderr)
    errs = sorted(set(re.findall(r'(?:LNK2019|LNK2001|LNK2005)[^\n]*?symbol\s+(\S+)', out)))
    if r.returncode == 0 and (d / 'stub.exe').exists():
        rows.append((mem, 'LINKS', '', lst))
    else:
        rows.append((mem, 'REFUSED', 'VS2022 /MT link fails: ' + (' '.join(errs) if errs else out.strip().splitlines()[-1][:200]), lst))
    print(mem, rows[-1][1], rows[-1][2][:300])
with open(HERE / 'linktest.tsv', 'w', encoding='utf-8', newline='\n') as f:
    f.write('member\tverdict\trvas\tdetail\n')
    for mem, v, det, lst in rows:
        f.write('%s\t%s\t%s\t%s\n' % (mem, v, ','.join('0x' + r for r, _s in lst), det))
