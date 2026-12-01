# gen_s2.py <name> <sum-order list of size names> : struct of sizes only for the total; carves use locals (tmpl.c)
import pathlib, sys
SP = pathlib.Path(__file__).parent
EXPR = {"sz5x4": "ALIGN16_76F0(n5 * 4)", "sz5x64": "ALIGN16_76F0(n5 * 64)", "szq": "ALIGN16_76F0((n5 / 4) * 16)",
        "sz3": "ALIGN16_76F0(third * 4)", "sz6x48": "ALIGN16_76F0(n6 * 48)", "sz6x32": "ALIGN16_76F0(n6 * 32)",
        "sz7x4": "ALIGN16_76F0(n7 * 4)", "sz7x8": "ALIGN16_76F0(n7 * 8)", "sz7x64": "ALIGN16_76F0(n7 * 64)",
        "sz8x4": "ALIGN16_76F0(n8 * 4)"}
P2 = ["sz5x4", "sz5x4", "sz6x32", "sz7x64", "sz7x4", "szq", "szq", "sz8x4", "sz8x4"]
P3 = ["sz6x48", "sz6x32", "sz5x64"] + ["sz5x4"] * 12 + ["sz3", "sz7x8", "sz7x4", "sz8x4", "sz8x4", "sz8x4", "sz8x4"]


import os
def make(name, order, tail="", head=""):
    t = (SP / os.environ.get("TMPL", "tmpl.c")).read_text()
    n = len(order)
    decl = "struct { int " + ", ".join(f"f{i}" for i in range(n)) + "; } ts;"
    fill = "".join(f"  ts.f{i} = {EXPR[s] if os.environ.get('USEEXPR') else s};\n" for i, s in enumerate(order))
    tot = head + " + ".join(f"ts.f{i}" for i in range(n)) + tail
    t = t.replace("  int total, off;\n", f"  int total, off;\n  {decl}\n")
    t = t.replace("  total = @TOTAL@;\n", fill + f"  total = {tot};\n")
    (SP / f"{name}.c").write_text(t)


if __name__ == "__main__":
    order = eval(sys.argv[2])
    make(sys.argv[1], order, sys.argv[3] if len(sys.argv) > 3 else "", sys.argv[4] if len(sys.argv) > 4 else "")
