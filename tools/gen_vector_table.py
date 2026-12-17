#!/usr/bin/env python3
"""Lists decompiled instances of std::vector<T>::_M_insert_aux (the grow-or-shift insert of the libstdc++ the original linked) and prints C rows
for src/Engine/RVectorTable.c: {address, element size}. The element size is 0xffffffff / max_size, the constant the length check compares with."""

import re, glob, os, sys

D = "analysis/decomp/KidPix3D-i386"
rows = []
for p in sorted(glob.glob(D + "/FUN_*.c")):
    a = os.path.basename(p)[4:12]
    t = open(p, errors="ignore").read()
    if "vector::_M_insert_aux" not in t:
        continue
    m = re.search(r"== (0x[0-9a-f]+)\) \{\s*\w+ = std::__throw_length_error", t)
    if not m:
        print("skip", a, file=sys.stderr)
        continue
    mx = int(m.group(1), 16)
    rows.append((a, 0xFFFFFFFF // mx, mx))
for a, size, mx in rows:
    print("    {0x%s, %d, 0x%x}, /* FUN_%s */" % (a, size, mx, a))
print(len(rows), "rows", file=sys.stderr)
