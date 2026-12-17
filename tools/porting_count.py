#!/usr/bin/env python3
"""How many decompiled KidPix3D-i386 functions the port cites: by name in src/ and tests/, and also in docs/."""

import glob, os, re

root = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
dec = {os.path.basename(f)[4:12] for f in glob.glob(os.path.join(root, "analysis/decomp/KidPix3D-i386/FUN_*.c"))}


def refs(patterns):
    found = set()
    for pattern in patterns:
        for f in glob.glob(os.path.join(root, pattern), recursive=True):
            if f.endswith("function_classes.md"):
                continue  # a generated list of the uncited ones
            with open(f, errors="ignore") as h:
                found |= set(re.findall(r"FUN_([0-9a-f]{8})", h.read()))
    return found & dec


src = refs(["src/**/*.[chm]", "src/**/*.cpp", "tests/*"])
docs = refs(["docs/*.md"])
print("decompiled functions        %6d" % len(dec))
print("cited in src and tests      %6d  (%.1f%%)" % (len(src), 100.0 * len(src) / len(dec)))
print("cited in src, tests or docs %6d  (%.1f%%)" % (len(src | docs), 100.0 * len(src | docs) / len(dec)))
