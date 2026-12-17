#!/usr/bin/env python3
"""Straight-line functions made only of stores, loads and constants: parses the uncited decompiled bodies into micro-ops and writes src/Engine/RMicro.c
(a table interpreted by RMicroRun). Functions with any control flow, calls, floats or unparsed statements are left alone."""

import glob, os, re, sys
from collections import Counter

root = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
D = os.path.join(root, "analysis/decomp/KidPix3D-i386/")
SZ = {
    "undefined1": 1,
    "byte": 1,
    "char": 1,
    "bool": 1,
    "uchar": 1,
    "undefined2": 2,
    "short": 2,
    "ushort": 2,
    "undefined4": 4,
    "int": 4,
    "uint": 4,
    "long": 4,
    "ulong": 4,
    "undefined8": 8,
    "longlong": 8,
    "ulonglong": 8,
}
SIGNED = {"char", "short", "int", "long", "longlong"}


def cited():
    s = set()
    for p in ["src/**/*.[chm]", "src/**/*.cpp", "tests/*", "docs/*.md"]:
        for f in glob.glob(os.path.join(root, p), recursive=True):
            if f.endswith("function_classes.md") or f.endswith("RMicro.c") or f.endswith("RGetters.c"):
                continue
            s |= set(re.findall(r"FUN_([0-9a-f]{8})", open(f, errors="ignore").read()))
    return s


def num(t):
    v = int(t, 16) if t.lower().startswith("0x") else int(t)
    v &= 0xFFFFFFFF
    return v - (1 << 32) if v >= 1 << 31 else v


def ty(name):
    return SZ[name], name in SIGNED


class Bad(Exception):
    pass


def parse_sig(sig):
    m = re.search(r"\((.*)\)", sig, re.S)
    ps = {}
    args = (
        [a.strip() for a in m.group(1).replace("\n", " ").split(",")] if m.group(1).strip() not in ("", "void") else []
    )
    for a in args:
        mm = re.fullmatch(r"(\w+)\s*(\*+)?\s*(param_\d+)", a)
        if not mm:
            raise Bad("sig")
        ps[mm.group(3)] = (mm.group(1), len(mm.group(2) or ""))
    return ps


def ref(expr, ps):
    """('mem', param index, byte offset, size, signed) | ('par', index) | ('const', value)"""
    expr = expr.strip()
    while expr.startswith("(") and expr.endswith(")") and re.fullmatch(r"\([^()]*\)", expr):
        expr = expr[1:-1].strip()
    if re.fullmatch(r"-?(0x[0-9a-f]+|\d+)", expr):
        return ("const", num(expr))
    m = re.fullmatch(r"param_(\d+)", expr)
    if m and "param_" + m.group(1) in ps:
        return ("par", int(m.group(1)) - 1)
    m = re.fullmatch(r"\*param_(\d+)", expr)
    if m:
        t, p = ps["param_" + m.group(1)]
        if p != 1 or t not in SZ:
            raise Bad("deref")
        return ("mem", int(m.group(1)) - 1, 0) + ty(t)
    m = re.fullmatch(r"param_(\d+)\[(\d+)\]", expr)
    if m:
        t, p = ps["param_" + m.group(1)]
        if p != 1 or t not in SZ:
            raise Bad("index")
        return ("mem", int(m.group(1)) - 1, int(m.group(2)) * SZ[t]) + ty(t)
    m = re.fullmatch(r"\*\((\w+) \*\)\(param_(\d+) \+ (-?(?:0x[0-9a-f]+|\d+))\)", expr)
    if m and m.group(1) in SZ:
        t, p = ps["param_" + m.group(2)]
        scale = 1
        if p == 1 and t in SZ:
            scale = SZ[t]
        elif p:
            raise Bad("pp")
        return ("mem", int(m.group(2)) - 1, num(m.group(3)) * scale) + ty(m.group(1))
    m = re.fullmatch(r"\*\((\w+) \*\)\(\(int\)param_(\d+) \+ (-?(?:0x[0-9a-f]+|\d+))\)", expr)
    if m and m.group(1) in SZ:
        return ("mem", int(m.group(2)) - 1, num(m.group(3))) + ty(m.group(1))
    m = re.fullmatch(r"\*\((\w+) \*\)param_(\d+)", expr)
    if m and m.group(1) in SZ:
        return ("mem", int(m.group(2)) - 1, 0) + ty(m.group(1))
    m = re.fullmatch(r"\(int\)\*\((\w+) \*\)\(param_(\d+) \+ (-?(?:0x[0-9a-f]+|\d+))\)", expr)
    raise Bad("expr " + expr)


rows = []
done = cited()
reasons = Counter()
for f in sorted(glob.glob(D + "FUN_*.c")):
    a = os.path.basename(f)[4:12]
    if a in done:
        continue
    t = re.sub(r"/\*.*?\*/", "", open(f, errors="ignore").read(), flags=re.S)
    if re.search(
        r"float|double|FUN_(?!%s)|_[A-Za-z]+\(|::|\bif\b|\bfor\b|\bwhile\b|\bdo\b|DAT_|PTR_|in_|unaff|Stack|self|\(\*",
        t.replace("FUN_" + a, ""),
    ):
        reasons["skip"] += 1
        continue
    sig, _, rest = t.partition("{")
    rest = rest.rsplit("}", 1)[0]
    try:
        ps = parse_sig(sig)
        stmts = [s.strip() for s in rest.split(";")]
        stmts = [
            s
            for s in stmts
            if s
            and not re.fullmatch(
                r"(u?int|short|ushort|undefined\d?|char|byte|uint|bool|code|longlong|ulonglong) \**\w+", s
            )
        ]
        ops = []
        ret = None
        for s in stmts:
            if s == "return":
                continue
            m = re.fullmatch(r"return (.+)", s)
            if m:
                ret = ref(m.group(1), ps)
                continue
            m = re.fullmatch(r"(.+?) = (.+)", s, re.S)
            if not m or " = " in m.group(2):
                raise Bad("stmt")
            dst = ref(m.group(1), ps)
            if dst[0] != "mem":
                raise Bad("dst")
            ops.append((dst, ref(m.group(2), ps)))
        if not ops or len(ops) > 12:
            reasons["noops"] += 1
            continue
        rows.append((a, ops, ret, len(ps)))
    except Bad as e:
        reasons[str(e)[:12]] += 1
    except KeyError:
        reasons["key"] += 1


def cref(r):
    if r is None:
        return "{RM_NONE, 0, 0, 0, 0, 0}"
    if r[0] == "const":
        return "{RM_CONST, 0, 0, 0, 0, %d}" % r[1]
    if r[0] == "par":
        return "{RM_PAR, %d, 0, 0, 0, 0}" % r[1]
    return "{RM_MEM, %d, %d, %d, %d, 0}" % (r[1], r[3], 1 if r[4] else 0, r[2])


out = [
    "/* Generated by tools/gen_micro.py: straight-line functions (stores, loads, constants) as micro-ops, each cited by address. */",
    '#include "RMicro.h"',
    "",
    "const RMicroOp kRMicroOps[] = {",
]
starts = []
n = 0
for a, ops, ret, np_ in rows:
    starts.append((a, n, len(ops), ret))
    for dst, src in ops:
        out.append("    {%s, %s}, /* FUN_%s */" % (cref(dst), cref(src), a))
        n += 1
out += ["};", "", "const RMicroFn kRMicroFns[] = {"]
for a, st, c, ret in starts:
    out.append("    {0x%s, %d, %d, %s}," % (a, st, c, cref(ret)))
out += ["};", "const unsigned kRMicroCount = %d;" % len(starts), ""]
open(os.path.join(root, "src/Engine/RMicro.c"), "w").write("\n".join(out))
print(len(rows), "functions,", n, "ops;", dict(reasons))
