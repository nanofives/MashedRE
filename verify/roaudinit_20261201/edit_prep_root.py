# RO-AUDIOINIT-45D460-REACH-7: scripts/mashedwt_cleanup.py prep_root() also stages original\mashed_image.bin (rule 15).
p = 'scripts/mashedwt_cleanup.py'
s = open(p, encoding='utf-8', newline='').read()
nl = '\r\n' if '\r\n' in s else '\n'
a = r'''def prep_root(src, dst):
    """Root-prep copy: robocopy src to dst\\original without hook_dual_install.log (no /MIR, nothing deleted)."""
    cmd = ["robocopy", src, os.path.join(dst, "original"), "/E", "/NFL", "/NDL", "/NJH", "/NJS", "/NP",
           "/XF", *EXCLUDE_FILES]
    return subprocess.run(cmd).returncode < 8
'''.replace('\n', nl)
b = r'''IMAGE_NAME = "mashed_image.bin"
EXTRACT_IMAGE = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "re", "tools", "image",
                             "extract_image.py")


def stage_image(src, dst):
    """RO-AUDIOINIT-45D460-REACH-7 (KICKOFF_run58 rule 15): stage dst\\original\\mashed_image.bin with
    re/tools/image/extract_image.py from src\\MASHED.exe.unpatched (anchor-checked, exclusive create) when the copy
    has none. src is only read. Returns True when the image is in place afterwards."""
    img = os.path.join(dst, "original", IMAGE_NAME)
    if os.path.exists(img):
        return True
    exe = os.path.join(src, "MASHED.exe.unpatched")
    if not os.path.exists(exe):
        print("[prep] no %s: %s not staged" % (exe, IMAGE_NAME))
        return False
    return subprocess.run([sys.executable, EXTRACT_IMAGE, "--exe", exe, "--out", img]).returncode == 0


def prep_root(src, dst):
    """Root-prep copy: robocopy src to dst\\original without hook_dual_install.log (no /MIR, nothing deleted), then
    stage_image() (original\\mashed_image.bin, rule 15)."""
    cmd = ["robocopy", src, os.path.join(dst, "original"), "/E", "/NFL", "/NDL", "/NJH", "/NJS", "/NP",
           "/XF", *EXCLUDE_FILES]
    if subprocess.run(cmd).returncode >= 8:
        return False
    return stage_image(src, dst)
'''.replace('\n', nl)
assert s.count(a) == 1, 'anchor'
open(p, 'w', encoding='utf-8', newline='').write(s.replace(a, b))
print('ok')
