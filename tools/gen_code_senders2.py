#!/usr/bin/env python3
"""Lists decompiled functions that only build a zeroed event record carrying one code and send it through a vtable slot,
either of the object itself or of an object held in a field. Prints C table rows for src/Engine/RCodeSenders2.c."""

import re, sys, glob, os

D = "analysis/decomp/KidPix3D-i386"
ZERO = [
    "local_34 = 0;",
    "local_30 = 0xffff;",
    "local_28 = 0;",
    "local_27 = 0;",
    "local_26 = 0;",
    "local_24 = 0;",
    "local_22 = 0;",
    "local_20 = 0;",
    "local_1c = 0;",
    "local_18 = 0;",
    "local_14 = 0;",
    "local_12 = 0;",
]
cited = set()
for root in ("src", "tests"):
    for f in glob.glob(root + "/**/*", recursive=True):
        if os.path.isfile(f):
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
    body = t[t.index("{", t.index(")")) :]
    if "local_30 = 0xffff;" not in body:
        continue
    stmts = [s.strip() for s in re.split(r"\n", body)]
    code = None
    m = re.search(r"local_10 = (0x[0-9a-f]+|\d+);", body)
    if not m:
        continue
    code = m.group(1)
    if not re.search(r"local_2c = %s;" % re.escape(code), body):
        continue
    if not all(z in body for z in ZERO):
        continue
    # send statement
    m1 = re.search(r"\(\*\*\(code \*\*\)\(\*param_1 \+ (0x[0-9a-f]+|\d+)\)\)\(param_1,&local_34,0\);", body)
    m2 = re.search(
        r"\(\*\*\(code \*\*\)\(\*\*\(int \*\*\)\(param_1 \+ (0x[0-9a-f]+|\d+)\) \+ (0x[0-9a-f]+|\d+)\)\)\(\*\(int \*\*\)\(param_1 \+ (0x[0-9a-f]+|\d+)\),&local_34,0\);",
        body,
    )
    ok = set(ZERO) | {"local_10 = %s;" % code, "local_2c = %s;" % code, "return;", "{", "}"}
    extra = [
        l.strip()
        for l in body.split("\n")
        if l.strip()
        and not re.match(r"(undefined\d?|int|short|byte|uint)\s", l.strip())
        and l.strip() not in ok
        and not l.strip().startswith("(**")
    ]
    if extra:
        continue
    if m1:
        slot = int(m1.group(1), 0)
        rows.append((a, int(code, 0), 0, slot))
    elif m2 and m2.group(1) == m2.group(3):
        rows.append((a, int(code, 0), int(m2.group(1), 0), int(m2.group(2), 0)))
for a, c, off, slot in rows:
    print("    {0x%s, 0x%x, 0x%x, 0x%x}, /* FUN_%s */" % (a, c, off, slot, a))
print(len(rows), "rows", file=sys.stderr)
