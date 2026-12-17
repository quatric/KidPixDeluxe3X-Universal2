#!/usr/bin/env python3
"""Constructors and destructors of the engine's classes: uncited functions made only of vtable stores, constant field stores, calls to a base
constructor or destructor, and operator_delete. Writes src/Engine/RCtors.c as a table of ops (see RCtors.h)."""

import glob, os, re
from collections import Counter

root = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
D = os.path.join(root, "analysis/decomp/KidPix3D-i386/")
SZ = {
    "undefined1": 1,
    "byte": 1,
    "char": 1,
    "undefined2": 2,
    "short": 2,
    "ushort": 2,
    "undefined4": 4,
    "int": 4,
    "uint": 4,
}


def cited():
    s = set()
    for p in ["src/**/*.[chm]", "src/**/*.cpp", "tests/*", "docs/*.md"]:
        for f in glob.glob(os.path.join(root, p), recursive=True):
            if f.endswith("function_classes.md") or f.endswith("RCtors.c"):
                continue
            s |= set(re.findall(r"FUN_([0-9a-f]{8})", open(f, errors="ignore").read()))
    return s


def num(t):
    v = int(t, 16) if t.lower().startswith("0x") else int(t)
    v &= 0xFFFFFFFF
    return v - (1 << 32) if v >= 1 << 31 else v


def carg(a):
    a = a.strip()
    m = re.fullmatch(r"param_(\d)", a)
    if m:
        return ("P", int(m.group(1)) - 1, 0)
    m = re.fullmatch(r"param_(\d) \+ (0x[0-9a-f]+|\d+)", a)
    if m:
        return ("PO", int(m.group(1)) - 1, num(m.group(2)))
    if re.fullmatch(r"-?(0x[0-9a-f]+|\d+)", a):
        return ("C", 0, num(a))
    return None


def lhs(l, ps):
    """byte offset and size of a store through param_1"""
    m = re.fullmatch(r"\*param_1", l)
    if m:
        return 0, ps
    m = re.fullmatch(r"param_1\[(0x[0-9a-f]+|\d+)\]", l)
    if m:
        return num(m.group(1)) * ps, ps
    m = re.fullmatch(r"\*\((\w+) \*\)\(param_1 \+ (0x[0-9a-f]+|\d+)\)", l)
    if m and m.group(1) in SZ:
        return num(m.group(2)) * 4, SZ[m.group(1)]
    m = re.fullmatch(r"\*\((\w+) \*\)\(\(int\)param_1 \+ (0x[0-9a-f]+|\d+)\)", l)
    if m and m.group(1) in SZ:
        return num(m.group(2)), SZ[m.group(1)]
    return None


done = cited()
rows, why = [], Counter()
for f in sorted(glob.glob(D + "FUN_*.c")):
    a = os.path.basename(f)[4:12]
    if a in done:
        continue
    t = re.sub(r"/\*.*?\*/", "", open(f, errors="ignore").read(), flags=re.S)
    if not re.search(r"PTR_(FUN|LAB)_|operator_delete|FUN_(?!%s)" % a, t):
        continue
    if re.search(
        r"\b(if|for|while|do|switch|goto)\b|\(\*|DAT_|CONCAT|float|double|in_|unaff|stack0|(?<!\w)_\w+\(|::",
        t.replace("operator_delete", ""),
    ):
        why["ctl"] += 1
        continue
    sig, _, rest = t.partition("{")
    mm = re.search(r"\((.*)\)", sig, re.S)
    ptypes = re.findall(r"(\w+) \*?\s*param_1", mm.group(1)) if mm else []
    if not re.search(r"undefined4 \*param_1", sig) or len(re.findall(r"param_", sig)) > 4:
        why["sig"] += 1
        continue
    rest = rest.rsplit("}", 1)[0]
    stmts = [s.strip() for s in rest.split(";")]
    stmts = [s for s in stmts if s and not re.fullmatch(r"[A-Za-z_]\w*(?: \w+)* \**\w+", s) and s != "return"]
    ops = []
    ok = True
    for s in stmts:
        m = re.fullmatch(r"(.+?) = &(PTR_(?:FUN|LAB)_([0-9a-f]{8}))", s)
        if m:
            l = re.fullmatch(r"\*param_1", m.group(1)) and (0, 4) or None
            m2 = re.fullmatch(r"param_1\[(0x[0-9a-f]+|\d+)\]", m.group(1))
            if m2:
                l = (num(m2.group(1)) * 4, 4)
            m3 = re.fullmatch(r"\*\((\w+) \*\)\(param_1 \+ (0x[0-9a-f]+|\d+)\)", m.group(1))
            if m3 and m3.group(1) in SZ:
                l = (num(m3.group(2)) * 4, SZ[m3.group(1)])
            if not l:
                ok = False
                break
            ops.append(("VT", l[0], int(m.group(3), 16), 0))
            continue
        m = re.fullmatch(r"(.+?) = (-?(?:0x[0-9a-f]+|\d+))", s)
        if m:
            l = None
            m1 = re.fullmatch(r"\*param_1", m.group(1))
            if m1:
                l = (0, 4)
            m2 = re.fullmatch(r"param_1\[(0x[0-9a-f]+|\d+)\]", m.group(1))
            if m2:
                l = (num(m2.group(1)) * 4, 4)
            m3 = re.fullmatch(r"\*\((\w+) \*\)\(param_1 \+ (0x[0-9a-f]+|\d+)\)", m.group(1))
            if m3 and m3.group(1) in SZ:
                l = (num(m3.group(2)) * 4, SZ[m3.group(1)])
            m4 = re.fullmatch(r"\*\((\w+) \*\)\(\(int\)param_1 \+ (0x[0-9a-f]+|\d+)\)", m.group(1))
            if m4 and m4.group(1) in SZ:
                l = (num(m4.group(2)), SZ[m4.group(1)])
            if not l:
                ok = False
                break
            ops.append(("ST", l[0], num(m.group(2)), l[1]))
            continue
        m = re.fullmatch(r"FUN_([0-9a-f]{8})\(([^()]*)\)", s)
        if m:
            args = [carg(x) for x in m.group(2).split(",")] if m.group(2).strip() else []
            if any(x is None for x in args) or len(args) > 4:
                ok = False
                break
            ops.append(("CALL", int(m.group(1), 16), args, 0))
            continue
        m = re.fullmatch(r"operator_delete\(param_1\)", s)
        if m:
            ops.append(("DEL", 0, 0, 0))
            continue
        ok = False
        break
    if not ok or not ops or len(ops) > 10:
        why["shape"] += 1
        continue
    rows.append((a, ops))

out = [
    "/* Generated by tools/gen_ctors.py: constructors and destructors as op lists (see RCtors.h). */",
    '#include "RCtors.h"',
    "",
    "const RCtorOp kRCtorOps[] = {",
]
starts, n = [], 0
for a, ops in rows:
    starts.append((a, n, len(ops)))
    for kind, x, y, z in ops:
        if kind == "VT":
            out.append("    {RK_VT, 0x%x, 0x%x, 0, 0, {{0}}}, /* FUN_%s */" % (x, y, a))
        elif kind == "ST":
            out.append("    {RK_ST, 0x%x, %d, %d, 0, {{0}}}, /* FUN_%s */" % (x, y, z, a))
        elif kind == "CALL":
            cells = ", ".join("{RK_A%s, %d, %d}" % (k, i, v) for k, i, v in y)
            out.append("    {RK_CALL, 0, 0x%x, 0, %d, {%s}}, /* FUN_%s */" % (x, len(y), cells, a))
        else:
            out.append("    {RK_DEL, 0, 0, 0, 0, {{0}}}, /* FUN_%s */" % a)
        n += 1
out += ["};", "", "const RCtor kRCtors[] = {"]
for a, st, c in starts:
    out.append("    {0x%s, %d, %d}," % (a, st, c))
out += ["};", "const unsigned kRCtorCount = %d;" % len(starts), ""]
open(os.path.join(root, "src/Engine/RCtors.c"), "w").write("\n".join(out))
print(len(rows), "functions", n, "ops", dict(why))
