#!/usr/bin/env python3
"""Lists uncited decompiled constructors/initialisers written as a short script over param_1: optional base calls
FUN_x(param_1, <args>), vtable stores *param_1 = &SYM, and field stores param_1[k] = 0 | param_N | &SYM | constant.
Prints rows {address, nops, ops...} for src/Engine/RCtorScripts.c. Op kinds: 0 base call, 1 store."""

import re, glob, os, sys

D = "analysis/decomp/KidPix3D-i386"
cited = set()
for root in ("src", "tests"):
    for f in glob.glob(root + "/**/*", recursive=True):
        if os.path.isfile(f) and not f.endswith("RCtorScripts.c"):
            cited |= set(re.findall(r"FUN_([0-9a-f]{8})", open(f, errors="ignore").read()))
for f in glob.glob("docs/*.md"):
    if not f.endswith("function_classes.md"):
        cited |= set(re.findall(r"FUN_([0-9a-f]{8})", open(f).read()))


def val(tok, params):
    tok = tok.strip()
    m = re.fullmatch(r"param_(\d+)", tok)
    if m and "param_" + m.group(1) in params:
        return ("p", int(m.group(1)))
    m = re.fullmatch(r"(?:\(\w+\))?(0x[0-9a-f]+|\d+|-\d+)", tok)
    if m:
        return ("c", int(m.group(1), 0) & 0xFFFFFFFF)
    m = re.fullmatch(r"&(?:PTR|DAT|UNK)_\w*?_?([0-9a-f]{8})", tok)
    if m:
        return ("c", int(m.group(1), 16))
    m = re.fullmatch(r"(?:\(code \*\))?(FUN|LAB)_([0-9a-f]{8})", tok)
    if m:
        return ("c", int(m.group(2), 16))
    return None


rows = []
for p in sorted(glob.glob(D + "/FUN_*.c")):
    a = os.path.basename(p)[4:12]
    if a in cited:
        continue
    t = open(p).read()
    m = re.search(r"^[\w \*]+FUN_%s\(([^)]*)\)" % a, t, re.M)
    if not m:
        continue
    params = {x.strip().split()[-1].lstrip("*") for x in m.group(1).split(",") if x.strip()}
    p1 = [x.strip() for x in m.group(1).split(",") if x.strip().endswith("param_1")]
    ptr1 = bool(p1) and "*" in p1[0]
    if "param_1" not in params:
        continue
    body = t[t.index("{", t.index(")")) + 1 : t.rindex("}")]
    stm = [l.strip() for l in body.split("\n") if l.strip() and not l.strip().startswith("/*")]
    stm = [
        l
        for l in stm
        if not re.match(r"^(undefined\d?|int|short|uint|ushort|byte|char|void|code|bool)\s*\**\s*\w+;$", l)
    ]
    ops = []
    ok = bool(stm)
    for l in stm:
        if l in ("return;", "return param_1;"):
            continue
        c = re.fullmatch(r"(?:\w+ = )?FUN_([0-9a-f]{8})\(param_1((?:,[^;]*?)?)\);", l)
        w = re.fullmatch(r"\*param_1 = (.+);", l)
        w2 = re.fullmatch(r"param_1\[(0x[0-9a-f]+|\d+)\] = (.+);", l)
        w3 = re.fullmatch(r"\*\(undefined(\d) \*\)\(param_1 \+ (0x[0-9a-f]+|\d+)\) = (.+);", l)
        w4 = re.fullmatch(r"\*\(undefined(\d) \*\)\(\(int\)param_1 \+ (0x[0-9a-f]+|\d+)\) = (.+);", l)
        if c:
            args = [x for x in c.group(2).split(",")[1:]] if c.group(2) else []
            vs = [val(x, params) for x in args]
            if any(v is None for v in vs) or len(vs) > 4:
                ok = False
                break
            ops.append((0, int(c.group(1), 16), vs))
        elif w:
            v = val(w.group(1), params)
            if v is None:
                ok = False
                break
            ops.append((1, 0, 4, v))
        elif w2:
            v = val(w2.group(2), params)
            if v is None:
                ok = False
                break
            ops.append((1, int(w2.group(1), 0) * 4, 4, v))
        elif w3 or w4:
            mm = w3 or w4
            v = val(mm.group(3), params)
            if v is None:
                ok = False
                break
            off = int(mm.group(2), 0) * (4 if (w3 and ptr1) else 1)
            ops.append((1, off, int(mm.group(1)), v))
        else:
            ok = False
            break
    if ok and ops and any(o[0] == 1 for o in ops):
        rows.append((a, ops))


def fmt(o):
    if o[0] == 0:
        vs = o[2] + [("c", 0)] * (4 - len(o[2]))
        return "{0, 0x%x, %d, {%s}}" % (
            o[1],
            len(o[2]),
            ", ".join("{%d, 0x%x}" % (1 if k == "p" else 0, v) for k, v in vs),
        )
    return "{1, 0x%x, %d, {{%d, 0x%x}}}" % (o[1], o[2], 1 if o[3][0] == "p" else 0, o[3][1])


for a, ops in rows:
    print("    {0x%s, %d, {%s}}, /* FUN_%s */" % (a, len(ops), ", ".join(fmt(o) for o in ops), a))
print(len(rows), "rows", file=sys.stderr)
