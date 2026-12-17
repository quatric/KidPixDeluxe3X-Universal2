#!/usr/bin/env python3
"""Lists uncited Objective-C methods that are lazy creators, retaining setters or pointer getters over one instance
variable and prints C table rows for src/Engine/RObjcAccessors2.c.
kinds: 0 pointer getter, 1 lazy new (cls, sel1), 2 lazy alloc + init (cls, sel1, arg), 3 retaining setter."""

import re, glob, os, sys

D = "analysis/decomp/KidPix3D-i386"
cited = set()
for root in ("src", "tests"):
    for f in glob.glob(root + "/**/*", recursive=True):
        if os.path.isfile(f) and not f.endswith("RObjcAccessors2.c"):
            cited |= set(re.findall(r"FUN_([0-9a-f]{8})", open(f, errors="ignore").read()))
for f in glob.glob("docs/*.md"):
    if not f.endswith("function_classes.md"):
        cited |= set(re.findall(r"FUN_([0-9a-f]{8})", open(f).read()))
V = r"\w+"
rows = []
for p in sorted(glob.glob(D + "/*.c")):
    a = os.path.basename(p)[4:12]
    if a in cited:
        continue
    t = open(p).read()
    m = re.search(r"^([\w ]+?)\s*\**\s*FUN_%s\(([^)]*)\)" % a, t, re.M | re.S)
    if not m or "self,SEL _cmd" not in t:
        continue
    body = t[t.index("{", t.index(")")) + 1 : t.rindex("}")]
    stm = [l.strip() for l in body.split("\n") if l.strip() and not l.startswith("/*")]
    stm = [l for l in stm if l == "return;" or not re.fullmatch(r"[\w ]+\s*\*?\s*\w+;", l)]
    s = " ".join(stm)
    ptr = re.match(r"^\s*(\w[\w ]*)\s*\*", m.group(0))
    g = re.fullmatch(r"return self->(_\w+);", s)
    n = re.fullmatch(
        r"if \(self->(_\w+) == \(id\)0x0\) \{ (%s) = _objc_msgSend\(cls_(\w+),sel_(\w+)\); self->\1 = \2; \} return self->\1;"
        % V,
        s,
    )
    n2 = re.fullmatch(
        r"if \(self->(_\w+) == \(id\)0x0\) \{ (%s) = _objc_msgSend\(cls_(\w+),sel_alloc\); \2 = _objc_msgSend\(\2,sel_(\w+)(?:,(\w+))?\); self->\1 = \2; \} return self->\1;"
        % V,
        s,
    )
    st = re.fullmatch(
        r"if \(self->(_\w+) != (\w+)\) \{ _objc_msgSend\(self->\1,sel_release\); (%s) = _objc_msgSend\(\2,sel_retain\); self->\1 = \3; \} return;"
        % V,
        s,
    )
    if g and "*" in m.group(1) + m.group(0).split("FUN_")[0]:
        rows.append((a, g.group(1), 0, "", "", 0))
    elif n:
        rows.append((a, n.group(1), 1, n.group(3), n.group(4), 0))
    elif n2:
        rows.append((a, n2.group(1), 2, n2.group(3), n2.group(4), int(n2.group(5) or 0)))
    elif st:
        rows.append((a, st.group(1), 3, "", "", 0))
for a, iv, k, c, s1, arg in rows:
    print('    {0x%s, "%s", %d, "%s", "%s", %d}, /* FUN_%s */' % (a, iv, k, c, s1, arg, a))
print(len(rows), "rows", file=sys.stderr)
