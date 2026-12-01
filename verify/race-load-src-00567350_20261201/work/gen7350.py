import itertools
T = {'a': 'ALIGN16(q * 8)', 'b': 'ALIGN16(k * 4)', 'c': 'ALIGN16(q * 16)', 'd': 'ALIGN16(n / 3 * 64)',
     'e': 'ALIGN16(m * 4)', 'f': 'ALIGN16(q2 * 4)', 'g': 'ALIGN16(q2 * 96)'}
ALLOCS = [('g0', 'p3[0]'), ('f0', 'p3[7]'), ('f1', 'p3[10]'), ('e0', 'p3[13]'), ('e1', 'p3[4]'), ('e2', 'p3[16]'),
          ('e3', 'p3[1]'), ('b0', 'p3[19]'), ('a0', 'p3[28]'), ('a1', 'p3[25]'), ('c0', 'p3[34]'), ('c1', 'p3[37]'),
          ('c2', 'p2[0]'), ('c3', 'p2[3]')]
SUM = "c4 d0 d1 g0 f1 f0 e3 e2 e1 e0 b0 a1 a0 c3 c2 c1 c0".split()
GROUPS = {'a': ['a0', 'a1'], 'b': ['b0'], 'c': ['c0', 'c1', 'c2', 'c3', 'c4'], 'd': ['d0', 'd1'],
          'e': ['e0', 'e1', 'e2', 'e3'], 'f': ['f0', 'f1'], 'g': ['g0']}
TAIL = """  p3[9] = ALIGN16(q * 2);
  p3[12] = ALIGN16(q * 2);
  p3[15] = ALIGN16(m);
  p3[6] = ALIGN16(m);
  p3[18] = ALIGN16(m);
  p3[3] = ALIGN16(m);
  p3[21] = ALIGN16(k);
  p3[30] = ALIGN16(q);
  p3[27] = ALIGN16(q);
  p3[36] = ALIGN16(n);
  p3[39] = ALIGN16(n);
  p2[2] = ALIGN16(n);
  p2[5] = ALIGN16(n);"""
Q2 = {'mul': 'q * 2', 'add': 'q + q', 'shl': 'q << 1'}


def build(gorder, q2form='mul', sumorder=None, arena_first=False, sep_ptr=True, dorder=None):
    decls, stmts = [], []
    decls.append("  int q;")
    decls.append("  int q2;")
    for g in (dorder or gorder):
        for v in GROUPS[g]:
            decls.append(f"  int s_{v};")
    decls.append("  int total;")
    decls.append("  int off;")
    if not sep_ptr:
        decls.append("  int ptr;")
    if arena_first:
        stmts.append("  ar->cur = ALIGN16(ar->cur);\n  *base = ar->cur;")
    stmts.append("  q = n / 4;")
    stmts.append(f"  q2 = {Q2[q2form]};")
    for g in gorder:
        for v in GROUPS[g]:
            stmts.append(f"  s_{v} = {T[g]};")
    stmts.append("  total = " + " + ".join("s_" + t for t in (sumorder or SUM)) + ";")
    if not arena_first:
        stmts.append("  ar->cur = ALIGN16(ar->cur);\n  *base = ar->cur;")
    stmts.append("  ar->cur = ALIGN16(ar->cur + total);\n  off = 0;")
    for i, (s, d) in enumerate(ALLOCS):
        if sep_ptr:
            stmts.append(f"  {{ int ptr{i} = 0; if (off + s_{s} <= total) {{ ptr{i} = *base + off; off += s_{s}; }} {d} = ptr{i}; }}")
        else:
            stmts.append(f"  ptr = 0; if (off + s_{s} <= total) {{ ptr = *base + off; off += s_{s}; }} {d} = ptr;")
    stmts.append(TAIL)
    return ("// TOOLCHAIN rw9044\n// FLAGS: /O2 /Ob1 /G5\n"
            "typedef struct Arena7350 { int f0; int f4; int cur; } Arena7350;\n"
            "#define ALIGN16(x) (((x) + 0xf) & ~0xf)\n// MATCH: 0x00567350 FUN_00567350\n"
            "void FUN_00567350(Arena7350 *ar, int *p2, int *p3, int *base, int n, int m, int k)\n{\n"
            + "\n".join(decls) + "\n\n" + "\n".join(stmts) + "\n}\n")


def candidates(argv):
    if argv and argv[0] == 'sum':
        out = []
        for p in itertools.permutations('abcdefg'):
            so = []
            for g in p:
                so += list(reversed(GROUPS[g]))
            out.append(('gfcbdae', 'mul', tuple(so), False, True))
        return out
    out = []
    for p in itertools.permutations('abcdefg'):
        g = ''.join(p)
        for af in (False, True):
            out.append((g, 'mul', None, af, True))
    return out
