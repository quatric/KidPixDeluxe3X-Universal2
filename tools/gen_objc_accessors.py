#!/usr/bin/env python3
"""Lists decompiled Objective-C property accessors that only read or write one instance variable of self and prints
C table rows (address, ivar, kind, width) for src/Engine/RObjcAccessors.c.
kinds: 0 getter, 1 non-nil test, 2 setter (also the set-if-changed form)."""

import re, glob, os, sys

D = "analysis/decomp/KidPix3D-i386"
cited = set()
for root in ("src", "tests"):
    for f in glob.glob(root + "/**/*", recursive=True):
        if os.path.isfile(f) and not f.endswith("RObjcAccessors.c"):
            cited |= set(re.findall(r"FUN_([0-9a-f]{8})", open(f, errors="ignore").read()))
for f in glob.glob("docs/*.md"):
    if not f.endswith("function_classes.md"):
        cited |= set(re.findall(r"FUN_([0-9a-f]{8})", open(f).read()))
WIDTH = {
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
    "id": 4,
    "long": 4,
    "ulong": 4,
    "undefined4": 4,
}
rows = []
for p in sorted(glob.glob(D + "/*.c")):
    name = os.path.basename(p)[:-2]
    a = name[4:]
    if not name.startswith("FUN_") or a in cited:
        continue
    t = open(p).read()
    m = re.search(r"^(\w+)\s+\*?\s*FUN_%s\(([^)]*)\)" % a, t, re.M)
    if not m:
        continue
    ret = m.group(1)
    body = t[t.index("{", t.index(")")) + 1 : t.rindex("}")]
    stm = [l.strip() for l in body.split("\n") if l.strip()]
    stm = [l for l in stm if not l.startswith("/*")]
    s = " ".join(stm)
    g = re.fullmatch(r"return self->(_\w+);", s)
    n = re.fullmatch(r"return self->(_\w+) != \(id\)0x0;", s)
    st = re.fullmatch(r"self->(_\w+) = (\w+); return;", s)
    st2 = re.fullmatch(r"if \(self->(_\w+) != (\w+)\) \{ self->\1 = \2; \} return;", s)
    if g and WIDTH.get(ret):
        rows.append((a, g.group(1), 0, WIDTH[ret]))
    elif n:
        rows.append((a, n.group(1), 1, 4))
    elif st or st2:
        mm = st or st2
        params = [x.strip() for x in m.group(2).split(",")]
        ty = None
        for x in params:
            if x.endswith(mm.group(2)):
                ty = x.split()[0].rstrip("*")
        if ty in WIDTH and "*" not in m.group(2).split(mm.group(2))[0].split(",")[-1]:
            rows.append((a, mm.group(1), 2, WIDTH[ty]))
for a, iv, k, w in rows:
    print('    {0x%s, "%s", %d, %d}, /* FUN_%s */' % (a, iv, k, w, a))
print(len(rows), "rows", file=sys.stderr)
