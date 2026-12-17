#!/usr/bin/env python3
"""Lists uncited decompiled functions that only pass one constant (a literal or &DAT_x) as a stack argument to another function:
    undefinedN uStack0000000K; uStack0000000K = V; FUN_t(); return;
and prints C rows for src/Engine/RStubTable.c: {address, callee, argument index (K / 4 - 1), value}."""

import re, glob, os

D = "analysis/decomp/KidPix3D-i386"
cited = set()
for root in ("src", "tests"):
    for f in glob.glob(root + "/**/*", recursive=True):
        if os.path.isfile(f) and not f.endswith("RStubTable.c"):
            cited |= set(re.findall(r"FUN_([0-9a-f]{8})", open(f, errors="ignore").read()))
for f in glob.glob("docs/*.md"):
    if not f.endswith("function_classes.md"):
        cited |= set(re.findall(r"FUN_([0-9a-f]{8})", open(f).read()))
rows = []
for p in sorted(glob.glob(D + "/FUN_*.c")):
    a = os.path.basename(p)[4:12]
    if a in cited:
        continue
    t = open(p).read()
    if not re.search(r"^void\s+FUN_%s\(void\)" % a, t, re.M):
        continue
    body = t[t.index("{", t.index(")")) + 1 : t.rindex("}")]
    s = " ".join(l.strip() for l in body.split("\n") if l.strip() and not l.strip().startswith("/*"))
    m = re.fullmatch(
        r"\w+ \*?(\w+); \1 = (&?(?:DAT_[0-9a-f]{8}|PTR_\w*?[0-9a-f]{8}|-?\d+|0x[0-9a-f]+)); FUN_([0-9a-f]{8})\(\); return;",
        s,
    )
    if not m:
        continue
    k = re.fullmatch(r"\w*Stack([0-9a-f]{8})", m.group(1))
    if not k:
        continue
    idx = int(k.group(1), 16) // 4 - 1
    v = m.group(2)
    if v.startswith("&") or v.startswith("DAT") or v.startswith("PTR"):
        v = int(re.search(r"([0-9a-f]{8})$", v).group(1), 16)
    else:
        v = int(v, 0)
    rows.append((a, int(m.group(3), 16), idx, v & 0xFFFFFFFF))
for a, c, i, v in rows:
    print("    {0x%s, 0x%08x, %d, 0x%08x}, /* FUN_%s */" % (a, c, i, v, a))
import sys

print(len(rows), "rows", file=sys.stderr)
