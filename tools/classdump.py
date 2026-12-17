#!/usr/bin/env python3
"""Lists a class's vtable slots (virtual methods) of the i386 engine and prints the decompilation of the ones nothing in src, tests or docs cites yet.
usage: classdump.py <vtable address (hex, from the class list)> [--all]"""

import os, re, struct, subprocess, sys

ROOT = os.path.join(os.path.dirname(__file__), "..")
d = open(os.path.join(ROOT, "analysis", "KidPix3D-i386"), "rb").read()


def f(v):
    return v - 4096 if v < 3428352 else 3424256 + v - 3428352


idx = {
    int(a, 16): (int(sz), fn)
    for a, sz, n, fn in (
        l.rstrip("\n").split("\t") for l in open(os.path.join(ROOT, "analysis/decomp/KidPix3D-i386/index.tsv"))
    )
}
cited = set()
for dd in ("src", "tests", "docs"):
    for r, _, fs in os.walk(os.path.join(ROOT, dd)):
        for fn in fs:
            cited |= set(
                int(m, 16)
                for m in re.findall(r"FUN_([0-9a-fA-F]{8})", open(os.path.join(r, fn), errors="ignore").read())
            )
base = int(sys.argv[1], 16)
for k in range(0, 200):
    w = struct.unpack_from("<I", d, f(base + 4 * k))[0]
    if w not in idx:
        if k < 4:
            continue
        break
    sz, fn = idx[w]
    tag = "cited" if w in cited else "NEW"
    print("//== slot %#x FUN_%08x %d bytes %s" % (k * 4, w, sz, tag))
    if tag == "NEW" or "--all" in sys.argv:
        subprocess.run([sys.executable, os.path.join(ROOT, "tools/fn.py"), "KidPix3D", "FUN_%08x" % w])
