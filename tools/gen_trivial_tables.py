#!/usr/bin/env python3
"""Lists uncited decompiled functions of three trivial shapes and prints C rows for src/Engine/RTrivial.c:
globals  : return DAT_x; / return &DAT_x; / DAT_x = param_1;      -> {address, data address, kind, width}
vptrs    : *param_1 = &SYM; [param_1[1] = param_2;]              -> {address, vtable address, copies param_2 to word 1}
forwards : FUN_x(self->_iv[,arg]); / (*self->_iv->f0[N])(...)    -> {address, ivar, callee or slot, is slot, has arg, returns}"""

import re, glob, os, sys

D = "analysis/decomp/KidPix3D-i386"
exclude = ("RTrivial.c",)
cited = set()
for root in ("src", "tests"):
    for f in glob.glob(root + "/**/*", recursive=True):
        if os.path.isfile(f) and not f.endswith(exclude):
            cited |= set(re.findall(r"FUN_([0-9a-f]{8})", open(f, errors="ignore").read()))
for f in glob.glob("docs/*.md"):
    if not f.endswith("function_classes.md"):
        cited |= set(re.findall(r"FUN_([0-9a-f]{8})", open(f).read()))
W = {
    "BOOL": 1,
    "bool": 1,
    "byte": 1,
    "char": 1,
    "undefined1": 1,
    "short": 2,
    "ushort": 2,
    "undefined2": 2,
    "int": 4,
    "uint": 4,
    "undefined4": 4,
    "long": 4,
    "ulong": 4,
}
globs, vptrs, fwds = [], [], []
for p in sorted(glob.glob(D + "/FUN_*.c")):
    a = os.path.basename(p)[4:12]
    if a in cited:
        continue
    t = open(p).read()
    m = re.search(r"^(\w+)\s+\*?\s*FUN_%s\(([^)]*)\)" % a, t, re.M)
    if not m:
        continue
    ret, params = m.group(1), m.group(2)
    body = t[t.index("{", t.index(")")) + 1 : t.rindex("}")]
    stm = [l.strip() for l in body.split("\n") if l.strip() and not l.strip().startswith("/*")]
    s = " ".join(stm)
    g = re.fullmatch(r"return (?:\((\w+)\))?(\*)?\(?(&)?_?DAT_([0-9a-f]{8});?", s.rstrip(";") + ";")
    m1 = re.fullmatch(r"return (?:\((\w+)\))?DAT_([0-9a-f]{8});", s)
    m2 = re.fullmatch(r"return &DAT_([0-9a-f]{8});", s)
    m3 = re.fullmatch(r"_?DAT_([0-9a-f]{8}) = param_1; return;", s)
    if m1 and ret in W:
        globs.append((a, int(m1.group(2), 16), 0, 2 if m1.group(1) == "int" else W[ret]))
    elif m2:
        globs.append((a, int(m2.group(1), 16), 1, 4))
    elif m3 and re.match(r"^\w+ param_1", params) and params.split()[0] in W and "," not in params:
        globs.append((a, int(m3.group(1), 16), 2, W[params.split()[0]]))
    v1 = re.fullmatch(r"\*param_1 = &(?:PTR|DAT)_\w*?([0-9a-f]{8}); return;", s)
    v2 = re.fullmatch(r"\*param_1 = &(?:PTR|DAT)_\w*?([0-9a-f]{8}); param_1\[1\] = param_2; return;", s)
    v3 = re.fullmatch(r"param_1\[1\] = param_2; \*param_1 = &(?:PTR|DAT)_\w*?([0-9a-f]{8}); return;", s)
    if v1 and "param_1" in params and "int" not in params.split("param_1")[0].replace("undefined4", ""):
        vptrs.append((a, int(v1.group(1), 16), 0))
    elif v2 or v3:
        vptrs.append((a, int((v2 or v3).group(1), 16), 1))
    f1 = re.fullmatch(r"FUN_([0-9a-f]{8})\(self->(_\w+)(?:,(\w+))?\); return;", s)
    f2 = re.fullmatch(r"\(\*\(code \*\)self->(_\w+)->f0\[(\d+)\]\)\(self->\1(?:,(\w+))?\); return;", s)
    f3 = re.fullmatch(r"\w+ (\w+); \1 = FUN_([0-9a-f]{8})\(self->(_\w+)\); return \1;", s) or re.fullmatch(
        r"(\w+) (\w+); \2 = FUN_([0-9a-f]{8})\(self->(_\w+)\); return \2;", s
    )
    if f1 and (not f1.group(3) or f1.group(3) in params):
        fwds.append((a, f1.group(2), int(f1.group(1), 16), 0, 1 if f1.group(3) else 0, 0))
    elif f2 and (not f2.group(3) or f2.group(3) in params):
        fwds.append((a, f2.group(1), int(f2.group(2)), 1, 1 if f2.group(3) else 0, 0))
    else:
        f4 = re.fullmatch(r"\w+ (\w+); (\w+) = FUN_([0-9a-f]{8})\(self->(_\w+)\); return \2;", s)
        if f4 and ret in W:
            fwds.append((a, f4.group(4), int(f4.group(3), 16), 0, 0, 1))
print("// globals")
for a, d, k, w in globs:
    print("    {0x%s, 0x%08x, %d, %d}, /* FUN_%s */" % (a, d, k, w, a))
print("// vptrs")
for a, v, c in vptrs:
    print("    {0x%s, 0x%08x, %d}, /* FUN_%s */" % (a, v, c, a))
print("// forwards")
for a, iv, c, sl, ha, r in fwds:
    print('    {0x%s, "%s", 0x%x, %d, %d, %d}, /* FUN_%s */' % (a, iv, c, sl, ha, r, a))
print(len(globs), len(vptrs), len(fwds), "rows", file=sys.stderr)
