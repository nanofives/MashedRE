"""Print where equiv.py's default (A1) mode raises Fallback for one row (diagnostic for HB-EQUIV-FRAME-ESCAPE).

usage: py -3.12 verify/equivpd_20261203/where_fallback.py <source.c> 0xRVA [--x87-pushdepth] [--frame-escape]
"""
import pathlib
import sys
import traceback

ROOT = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 're' / 'tools' / 'match'))
import equiv  # noqa: E402

orig_init = equiv.Fallback.__init__


def init(self, *a, **k):
    print('FALLBACK', a, flush=True)
    st = traceback.extract_stack()[-8:-1]
    for fr in st:
        print('   %s:%d %s | %s' % (pathlib.Path(fr.filename).name, fr.lineno, fr.name, fr.line))
    orig_init(self, *a, **k)


equiv.Fallback.__init__ = init

orig_step = equiv.Ctx.step


def step(self, side, st, cs, *a, **k):
    try:
        return orig_step(self, side, st, cs, *a, **k)
    except equiv.Fallback:
        print('  AT %s 0x%x %s %s' % (side.name, cs.address, cs.mnemonic, cs.op_str))
        for op in cs.operands:
            if op.type == equiv.X.X86_OP_MEM:
                print('     addr', equiv.show(self.addr(side, st, cs, op))[:400])
        raise


equiv.Ctx.step = step
equiv.X87_PUSHDEPTH = '--x87-pushdepth' in sys.argv
if hasattr(equiv, 'FRAME_ESCAPE'):
    equiv.FRAME_ESCAPE = '--frame-escape' in sys.argv
for r in equiv.check_source(sys.argv[1], only=int(sys.argv[2], 16)):
    print(equiv.fmt(r))
