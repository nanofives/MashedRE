"""List the defined and undefined external symbols of the libcmt members behind the 9 CRT walls."""
import os, re, subprocess, sys
L = r"C:\Users\maria\Desktop\Proyectos\Mashed\tools\vc7ddk"
OUT = sys.argv[1]
env = dict(os.environ, PATH=L + r"\bin;" + os.environ["PATH"])
lib = L + r"\lib\wxp\i386\libcmt.lib"
for m in sys.argv[2:]:
    o = os.path.join(OUT, m + ".obj")
    subprocess.run([L + r"\bin\lib.exe", "/nologo", "/extract:obj\\i386\\%s.obj" % m, "/out:" + o, lib], env=env, check=True)
    t = subprocess.run([L + r"\bin\link.exe", "/dump", "/symbols", o], env=env, capture_output=True, text=True).stdout
    d, u = [], []
    for ln in t.splitlines():
        mm = re.search(r"\b(SECT\w+|UNDEF)\s+.*External\s+\|\s+(\S+)", ln)
        if mm:
            (u if mm.group(1) == "UNDEF" else d).append(mm.group(2))
    print("%s.obj  defs: %s" % (m, " ".join(d)))
    print("%s.obj  undef: %s" % (m, " ".join(u)))
