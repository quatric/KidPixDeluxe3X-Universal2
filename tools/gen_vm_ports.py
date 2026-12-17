#!/usr/bin/env python3
"""Translates uncited decompiled functions made only of field stores, null tests, calls and returns over their
parameters, globals and one or two temporaries into rows of a small operation table (src/Engine/RVmPorts.c).
Prints C table text on stdout; the count of translated functions goes to stderr.

Operand kinds: 0 imm, 1 param, 2 field (param base, byte offset, width), 3 global (address, width),
4 symbol address, 5 pointer symbol (word at address + addend), 6 address of param + offset, 7 temporary.
Ops: 0 store, 1 if-nonzero, 2 if-zero, 3 call, 4 return, 5 loop-free end marker (unused)."""

import re, glob, os, sys

D = "analysis/decomp/KidPix3D-i386"
cited = set()
for root in ("src", "tests"):
    for f in glob.glob(root + "/**/*", recursive=True):
        if os.path.isfile(f) and not f.endswith("RVmPorts.c"):
            cited |= set(re.findall(r"FUN_([0-9a-f]{8})", open(f, errors="ignore").read()))
for f in glob.glob("docs/*.md"):
    if not f.endswith("function_classes.md"):
        cited |= set(re.findall(r"FUN_([0-9a-f]{8})", open(f).read()))

TW = {
    "size_t": 4,
    "id": 4,
    "SEL": 4,
    "BOOL": 1,
    "undefined4": 4,
    "int": 4,
    "uint": 4,
    "long": 4,
    "ulong": 4,
    "undefined2": 2,
    "short": 2,
    "ushort": 2,
    "float": 4,
    "longdouble": 4,
    "pthread_t": 4,
    "integer_t": 4,
    "__darwin_ct_rune_t": 4,
    "undefined1": 1,
    "char": 1,
    "byte": 1,
    "uchar": 1,
    "bool": 1,
    "void": 4,
    "code": 4,
    "undefined": 1,
    "double": 4,
    "dword": 4,
    "uid_t": 4,
    "gid_t": 4,
    "mach_port_t": 4,
    "time_t": 4,
    "off_t": 4,
    "ssize_t": 4,
    "intptr_t": 4,
    "uintptr_t": 4,
    "OSStatus": 4,
    "kern_return_t": 4,
    "mode_t": 4,
    "pid_t": 4,
}
DECL = re.compile(r"^(undefined\d?|int|uint|short|ushort|char|bool|void|code|byte|size_t|undefined\s*\*)\s*\**\s*\w+;$")

WT = ("undefined8", "ulonglong", "longlong", "double")


class Skip(Exception):
    pass


def parse_params(sig):
    ps = {}
    slot = 0
    for p in [x.strip() for x in sig.split(",") if x.strip()]:
        i = slot
        m = re.fullmatch(r"([\w ]+?)\s*(\**)\s*(\w+)", p)
        if not m:
            raise Skip("param")
        ty = m.group(1).split()[-1]
        stars = len(m.group(2))
        if stars > 1:
            raise Skip("ptrtype")
        if ty in WT and not stars:
            ps[m.group(3)] = (i, 0, 4, ty)
            slot += 2
            continue
        if ty not in TW:
            ty = "int"
        ps[m.group(3)] = (i, stars, TW[ty], ty)
        slot += 1
    return ps


def build(path, a):
    t = open(path).read()
    m = re.search(r"^(?:[\w ]+?)\s*\**\s*FUN_%s\(([^)]*)\)" % a, t, re.M | re.S)
    if not m:
        raise Skip("sig")
    if re.search(r"^double\s+\**FUN_%s\(" % a, t, re.M):
        raise Skip("dret")
    if re.search(r"\((?:longdouble|double)\)\s*_?[A-Za-z]\w*\(", t):
        raise Skip("double-returning call")
    sig = m.group(1).replace("\n", " ")
    if sig.strip() == "void":
        sig = ""
    ps = parse_params(sig)
    param_types = [x.strip().split()[0] for x in sig.split(",") if x.strip()]
    body = t[t.index("{", m.end()) + 1 : t.rindex("}")]
    for sm in sorted(set(re.findall(r"\b[a-z]{1,3}Stack_([0-9a-f]+)\b", body))):
        if not re.search(r"\blocal_%s\b" % sm, body):
            body = re.sub(r"\b[a-z]{1,3}Stack_%s\b" % sm, "local_" + sm, body)
    lines = [l.strip() for l in body.split("\n") if l.strip() and not l.strip().startswith("/*")]
    pofs = {}
    tinfo = {}
    decl_lines = set()
    ptr_locals = set()
    locs = {}
    decl_types = []
    wide = set()
    dvars = set()
    for l in lines:
        wm = re.fullmatch(r"(?:undefined8|ulonglong|longlong|double)\s+(\w+);", l)
        if wm:
            if l.startswith("double"):
                if ("&" + wm.group(1)) in body:
                    raise Skip("daddr")
                dvars.add(wm.group(1))
                wide.add(wm.group(1))
            elif ("&" + wm.group(1)) in body:
                locs[wm.group(1)] = (4, "int", 1)
            else:
                wide.add(wm.group(1))
            decl_lines.add(l)
            continue
        lm = re.fullmatch(r"([A-Za-z_][\w ]*?)\s*(\**)\s*(local_\w+)\s*(?:\[(\w+)\])?;", l)
        if lm and lm.group(1).split()[-1] == "return":
            lm = None
        if lm and lm.group(2) and not lm.group(4) and ("&" + lm.group(3)) not in body:
            st = len(lm.group(2))
            tn = lm.group(1).split()[-1]
            tinfo[lm.group(3)] = (st, TW.get(tn, 4) if st == 1 else 4, tn if tn in TW else "int")
            decl_types.append(tn)
            ptr_locals.add(lm.group(3))
            decl_lines.add(l)
            continue
        if lm and lm.group(2) and (lm.group(4) or ("&" + lm.group(3)) in body):
            locs[lm.group(3)] = (4, "int", int(lm.group(4), 0) if lm.group(4) else 0)
            decl_types.append(lm.group(1).split()[-1])
            decl_lines.add(l)
            continue
        if lm and lm.group(1).split()[-1] in TW and not lm.group(2):
            locs[lm.group(3)] = (
                TW[lm.group(1).split()[-1]],
                lm.group(1).split()[-1],
                int(lm.group(4), 0) if lm.group(4) else 0,
            )
            decl_types.append(lm.group(1).split()[-1])
            decl_lines.add(l)
            continue
        if lm and lm.group(1).split()[-1] not in (
            "double",
            "float",
            "longdouble",
            "return",
            "void",
            "longlong",
            "ulonglong",
            "undefined8",
            "undefined6",
            "undefined5",
            "undefined7",
            "undefined3",
            "pthread_t",
            "integer_t",
            "__darwin_ct_rune_t",
        ):
            locs[lm.group(3)] = (4, "int", int(lm.group(4), 0) if lm.group(4) else 1)
            decl_types.append(lm.group(1).split()[-1])
            decl_lines.add(l)
            continue
        if lm:
            raise Skip("local type " + l.strip())
        dm = re.fullmatch(r"([A-Za-z_][\w ]*?)\s*(\**)\s*(\w+);", l)
        if dm and dm.group(1).split()[-1] in TW and dm.group(1) != "return":
            tinfo[dm.group(3)] = (
                len(dm.group(2)),
                TW[dm.group(1).split()[-1]] if len(dm.group(2)) < 2 else 4,
                dm.group(1).split()[-1],
            )
            decl_types.append(dm.group(1).split()[-1])
            decl_lines.add(l)
        elif dm and dm.group(1) != "return" and dm.group(2):
            tinfo[dm.group(3)] = (1, 4, "int")
            decl_lines.add(l)
    lines = [
        l
        for l in lines
        if l not in decl_lines
        and not DECL.match(l)
        and not (re.fullmatch(r"[\w ]+?\s*\**\s*local_\w+\s*(?:\[\w+\])?;", l) and not l.startswith("return"))
    ]
    merged = []
    for l in lines:
        if l.startswith("else") and merged and merged[-1] == "}":
            merged[-1] = "} " + l
        else:
            merged.append(l)
    lines = merged
    joined = []
    for l in lines:
        if joined and (
            joined[-1].count("(") != joined[-1].count(")") or (joined[-1][-1] not in ";{}:" and joined[-1] != "else")
        ):
            joined[-1] += " " + l
        else:
            joined.append(l)
    lines = [re.sub(r"\s+;$", ";", l) for l in joined]
    if re.search(r"\b(?:UNRECOVERED|unaff_\w+|extraout_\w+)\b|(?<!&)\bstack0x", " ".join(lines)):
        raise Skip("construct")
    tmps = {}

    def tmp(name):
        if name not in tmps:
            used = set(tmps.values())
            idx = 0
            while idx in used:
                idx += 1
            if idx >= 250:
                raise Skip("tmps")
            tmps[name] = idx
        return tmps[name]

    def free_hidden():
        for name in [n for n in tmps if re.fullmatch(r"_(?:a|c|s|m|b|d|t|ret)\d*", n)]:
            del tmps[name]

    def strip_casts(e):
        e = e.strip()
        while True:
            m = re.match(
                r"^\(\s*(?:undefined\d?|int|uint|short|ushort|char|byte|bool|void|code|ulong|long|size_t|\w+)\s*\**\s*\)\s*(.*)$",
                e,
            )
            if m and not re.match(r"^\(\s*\w+\s*\)\s*$", e):
                e = m.group(1).strip()
                continue
            if e.startswith("(") and e.endswith(")") and balanced(e[1:-1]):
                e = e[1:-1].strip()
                continue
            return e

    def balanced(s):
        d = 0
        for c in s:
            d += (c == "(") - (c == ")")
            if d < 0:
                return False
        return d == 0

    def crc(name):
        import zlib

        return zlib.crc32(name.encode()) & 0xFFFFFFFF

    ivars = {}

    def ivar_off(name):
        off = 0x10 + 4 * (crc(name) % 4096)
        if off in ivars.values() and ivars.get(name) != off:
            raise Skip("ivar collision")
        ivars[name] = off
        return off

    def num(s):
        s = s.strip()
        if re.fullmatch(r"-?0x[0-9a-fA-F]+U?", s):
            return int(s.rstrip("U"), 16) & 0xFFFFFFFF
        if re.fullmatch(r"-?\d+U?", s):
            return int(s.rstrip("U")) & 0xFFFFFFFF
        if s in ("false", "true"):
            return 1 if s == "true" else 0
        m = re.fullmatch(r"'(?:\\x([0-9a-fA-F]{2})|\\([0nrtabfv\\'\"])|(.))'", s)
        if m:
            if m.group(1):
                return int(m.group(1), 16)
            if m.group(2):
                return {"0": 0, "n": 10, "r": 13, "t": 9, "a": 7, "b": 8, "f": 12, "v": 11, "\\": 92, "'": 39, '"': 34}[
                    m.group(2)
                ]
            return ord(m.group(3))
        return None

    def loc_off(name):
        return pofs[name] if name in pofs else int(name[6:], 16)

    def base_of(name):
        """(operand kind for the plain value, field kind, address kind, index, stars, width) of a param or temporary"""
        if name in ps:
            return (
                1,
                2,
                6,
                ps[name][0],
                ps[name][1],
                8 if ps[name][3] == "double" and ps[name][1] == 1 else ps[name][2],
                ps[name][3],
            )
        if name in tmps and name in tinfo:
            st, w, ty = tinfo[name]
            return (7, 9, 10, tmps[name], st, w, ty)
        if name in tmps:
            return (7, 9, 10, tmps[name], 0, 4, "int")
        return None

    SIGNED = {"short", "char"}

    def field(name, off, w, ty=None):
        b = base_of(name)
        if ty is None:
            ty = b[6]
        return (b[1], b[3], off & 0xFFFFFFFF, w + (16 if ty in SIGNED and w < 4 else 0))

    def operand(e):
        e = strip_casts(e)
        n = num(e)
        if n is not None:
            return (0, n, 0, 0)
        if re.fullmatch(FLIT, e):
            import struct

            return (0, struct.unpack("<I", struct.pack("<f", float(e.rstrip("f"))))[0], 0, 0)
        sm_ = re.fullmatch(r"&stack0x([0-9a-f]{8})", e)
        if sm_:
            v = int(sm_.group(1), 16)
            v = v - 2**32 if v >= 2**31 else v
            return (12, -v & 0xFFFFFFFF, 0, 0)
        is_ = re.fullmatch(r"in_stack_([0-9a-f]{8})", e)
        if is_:
            return (11, -int(is_.group(1), 16) & 0xFFFFFFFF, 0, 4)
        if re.fullmatch(r"in_[A-Za-z]\w*", e):
            tmp(e)
        if e in locs and not locs[e][2]:
            w, ty, _ = locs[e]
            return (11, loc_off(e), 0, w + (16 if ty in SIGNED and w < 4 else 0))
        m = re.fullmatch(r"&(\w+)", e)
        if m and m.group(1) in locs:
            return (12, loc_off(m.group(1)), 0, 0)
        m = re.fullmatch(r"(local_\w+)\[(\w+)\]", e)
        if m and m.group(1) in locs and locs[m.group(1)][2] and num(m.group(2)) is not None:
            w, ty, _ = locs[m.group(1)]
            return (11, loc_off(m.group(1)) - num(m.group(2)) * w, 0, w + (16 if ty in SIGNED and w < 4 else 0))
        m = re.fullmatch(r"(local_\w+)", e)
        if m and m.group(1) in locs and locs[m.group(1)][2]:
            return (12, loc_off(e), 0, 0)
        b = base_of(e) if re.fullmatch(r"\w+", e) else None
        if b:
            return (b[0], b[3], 0, 0)
        m = re.fullmatch(r"(\w+)->(_\w+)", e)
        if m and base_of(m.group(1)):
            return field(m.group(1), ivar_off(m.group(2)), 4, "int")
        m = re.fullmatch(r"&?(?:cfstr_|sel_|cls_|s_|PTR_s_)\w+|\"[^\"]*\"", e)
        if m:
            return (0, crc(e.lstrip("&")), 0, 0)
        m = re.fullmatch(r"\*(\w+)", e)
        if m and base_of(m.group(1)):
            bb = base_of(m.group(1))
            return field(m.group(1), 0, bb[5] if bb[4] else 4)
        m = re.fullmatch(r"(\w+)\[(-?\w+)\]", e)
        if m and base_of(m.group(1)) and base_of(m.group(1))[4] and num(m.group(2)) is not None:
            bb = base_of(m.group(1))
            return field(m.group(1), num(m.group(2)) * bb[5], bb[5])
        m = re.fullmatch(r"\(\*\(\s*(\w+)\s*\*\*\)\s*\((.+)\)\)\[(-?\w+)\]", e)
        if m and m.group(1) in TW and num(m.group(3)) is not None:
            w = TW[m.group(1)]
            pt = newtmp("t")
            ops.append(("STORE", (7, pt, 0, 0), operand("*(undefined4 *)(" + m.group(2) + ")")))
            return (9, pt, (num(m.group(3)) * w) & 0xFFFFFFFF, w + (16 if m.group(1) in SIGNED and w < 4 else 0))
        m = re.fullmatch(r"(\w+)\[(.+)\]", e)
        if (
            m
            and base_of(m.group(1))
            and base_of(m.group(1))[4]
            and num(m.group(2)) is None
            and not m.group(2).strip().startswith(("0x", "-0x"))
        ):
            bb = base_of(m.group(1))
            sz = bb[5]
            ix = expr(m.group(2))
            if sz != 1:
                t1 = newtmp("t")
                ops.append(("ARITH", ARITH["*"], t1, ix, (0, sz, 0, 0)))
                ix = (7, t1, 0, 0)
            t2 = newtmp("t")
            ops.append(("ARITH", ARITH["+"], t2, operand(m.group(1)), ix))
            return (9, t2, 0, sz + (16 if bb[6] in SIGNED and sz < 4 else 0))
        m = re.fullmatch(r"\*\(\s*(\w+)\s*\*+\)\s*\((.+)\)", e)
        if m and m.group(1) in TW:
            w = TW[m.group(1)]
            inner = strip_casts(m.group(2))
            mm = re.fullmatch(r"(\w+)\s*\+\s*(-?\w+)", inner.replace("(int)", ""))
            if mm and base_of(mm.group(1)):
                bb = base_of(mm.group(1))
                scaled = bb[4] and "(int)" not in m.group(2)
                off = num(mm.group(2))
                if off is None:
                    if scaled or not re.fullmatch(r"\w+", mm.group(2)):
                        raise Skip("off")
                    tv = newtmp("t")
                    ops.append(("ARITH", ARITH["+"], tv, operand(mm.group(1)), operand(mm.group(2))))
                    return (9, tv, 0, w + (16 if m.group(1) in SIGNED and w < 4 else 0))
                return field(mm.group(1), off * (bb[5] if scaled else 1), w, m.group(1))
        m = re.fullmatch(r"\(?\(int\)(\w+)\)?\s*\+\s*(\w+)", e)
        if m and base_of(m.group(1)) and num(m.group(2)) is not None:
            bb = base_of(m.group(1))
            return (bb[2], bb[3], num(m.group(2)), 0)
        m = re.fullmatch(r"(\w+)\s*\+\s*(-?\w+)", e)
        if m and base_of(m.group(1)) and num(m.group(2)) is not None:
            bb = base_of(m.group(1))
            return (bb[2], bb[3], num(m.group(2)) * (bb[5] if bb[4] else 1), 0)
        m = re.fullmatch(r"&(?:PTR_)?(?:PTR_|FUN_|LAB_|DAT_|s_\w*?_)?(?:[A-Za-z_]*_)?([0-9a-f]{8})", e)
        if m and e.startswith("&"):
            return (4, int(m.group(1), 16), 0, 0)
        m = re.fullmatch(r"(?:_)?DAT_([0-9a-f]{8})", e)
        if m:
            return (3, int(m.group(1), 16), 4, 0)
        m = re.fullmatch(r"PTR_(?:\w*?_)?([0-9a-f]{8})\s*\+\s*(\w+)", e)
        if m and num(m.group(2)) is not None:
            return (5, int(m.group(1), 16), num(m.group(2)), 0)
        m = re.fullmatch(r"\*\(\s*(\w+)\s*\*+\)\s*PTR_(?:\w*?_)?([0-9a-f]{8})", e)
        if m and m.group(1) in TW:
            return (
                13,
                int(m.group(2), 16),
                0,
                TW[m.group(1)] + (16 if m.group(1) in SIGNED and TW[m.group(1)] < 4 else 0),
            )
        m = re.fullmatch(r"\*\(\s*(\w+)\s*\*+\)\s*\(\s*PTR_(?:\w*?_)?([0-9a-f]{8})\s*\+\s*(\w+)\)", e)
        if m and m.group(1) in TW and num(m.group(3)) is not None:
            return (
                13,
                int(m.group(2), 16),
                num(m.group(3)),
                TW[m.group(1)] + (16 if m.group(1) in SIGNED and TW[m.group(1)] < 4 else 0),
            )
        m = re.fullmatch(r"FUN_([0-9a-f]{8})", e)
        if m:
            return (4, int(m.group(1), 16), 0, 0)
        m = re.fullmatch(r"PTR_(?:\w*?_)?([0-9a-f]{8})", e)
        if m:
            return (5, int(m.group(1), 16), 0, 0)
        m = re.fullmatch(r"\*\*\(\s*(\w+)\s*\*+\)\s*(.+)", e)
        if m and m.group(1) in TW:
            w = TW[m.group(1)] + (16 if m.group(1) in SIGNED and TW[m.group(1)] < 4 else 0)
            pv = expr("*(int *)" + (m.group(2) if re.fullmatch(r"\w+", m.group(2)) else m.group(2)))
            t = newtmp("d")
            ops.append(("STORE", (7, t, 0, 0), pv))
            return (9, t, 0, w)
        m = re.fullmatch(r"\*\(\s*(\w+)\s*\*+\)\s*(\w+)", e)
        if m and m.group(1) in TW and base_of(m.group(2)):
            w = TW[m.group(1)] + (16 if m.group(1) in SIGNED and TW[m.group(1)] < 4 else 0)
            return field(m.group(2), 0, w, "int")
        m = re.fullmatch(r"\*\(\s*(\w+)\s*\*+\)\s*\((.+)\)", e)
        if m and m.group(1) in TW:
            w = TW[m.group(1)] + (16 if m.group(1) in SIGNED and TW[m.group(1)] < 4 else 0)
            inner = m.group(2).strip()
            off = 0
            mm = re.fullmatch(r"(.+) \+ (-?\w+)", inner)
            if mm and num(mm.group(2)) is not None:
                inner, off = mm.group(1), num(mm.group(2))
            base = expr(inner)
            if base[0] == 1:
                return (2, base[1], off, w)
            if base[0] != 7:
                t = newtmp("b")
                ops.append(("STORE", (7, t, 0, 0), base))
                base = (7, t, 0, 0)
            return (9, base[1], off, w)
        m = re.fullmatch(r"(local_\w+)\[(.+)\]", e)
        if m and m.group(1) in locs and locs[m.group(1)][2] and balanced(m.group(2)) and num(m.group(2)) is None:
            w, ty, _ = locs[m.group(1)]
            iv = expr(m.group(2))
            mt = newtmp("m")
            ops.append(("ARITH", ARITH["*"], mt, iv, (0, w, 0, 0)))
            at = newtmp("m")
            ops.append(("ARITH", ARITH["+"], at, (12, loc_off(m.group(1)), 0, 0), (7, mt, 0, 0)))
            return (9, at, 0, w + (16 if ty in SIGNED and w < 4 else 0))
        m = re.fullmatch(r"(.+\])\[(-?\w+)\]", e)
        if m and num(m.group(2)) is not None and balanced(m.group(1)):
            base = expr(m.group(1))
            if base[0] != 7:
                t = newtmp("b")
                ops.append(("STORE", (7, t, 0, 0), base))
                base = (7, t, 0, 0)
            return (9, base[1], num(m.group(2)) * 4 & 0xFFFFFFFF, 4)
        m = re.fullmatch(r"\*\(\s*(\w+)\s*\*+\)\s*(\w+(?:\[-?\w+\])+)", e)
        if m and (m.group(1) in TW or m.group(1) not in ("undefined8",)):
            w = TW.get(m.group(1), 4)
            w = w + (16 if m.group(1) in SIGNED and w < 4 else 0)
            if w & 15 > 4:
                raise Skip("wide deref")
            base = expr(m.group(2))
            if base[0] != 7:
                t = newtmp("b")
                ops.append(("STORE", (7, t, 0, 0), base))
                base = (7, t, 0, 0)
            return (9, base[1], 0, w)
        m = re.fullmatch(r"\*(\w+\[-?\w+\])", e)
        if m:
            base = expr(m.group(1))
            if base[0] != 7:
                t = newtmp("b")
                ops.append(("STORE", (7, t, 0, 0), base))
                base = (7, t, 0, 0)
            return (9, base[1], 0, 4)
        m = re.fullmatch(r"\*(?:_)?DAT_([0-9a-f]{8})", e)
        if m:
            return (13, int(m.group(1), 16), 0, 4)
        raise Skip("operand: " + e)

    ops = []
    stack = []
    CMP = {"!=": 0, "==": 1, "<": 2, "<=": 3, ">": 4, ">=": 5, "u<": 6, "u<=": 7, "u>": 8, "u>=": 9}
    ARITH = {
        "+": 0,
        "-": 1,
        "*": 2,
        "&": 3,
        "|": 4,
        "^": 5,
        "<<": 6,
        ">>": 7,
        "u>>": 8,
        "sext16": 9,
        "zext16": 10,
        "sext8": 11,
        "zext8": 12,
        "/": 36,
        "%": 38,
    }
    PREC = [["|"], ["^"], ["&"], ["<<", ">>"], ["+", "-"], ["*", "/", "%"]]
    UTYPES = (
        "uint",
        "ushort",
        "byte",
        "uchar",
        "ulong",
        "undefined",
        "undefined4",
        "undefined2",
        "undefined1",
        "size_t",
    )

    def is_unsigned(text):
        if re.search(r"\((?:uint|ushort|byte|ulong|uchar|size_t)\)", text):
            return True
        for ident in re.findall(r"\b(param_\d+|local_\w+|[a-z]{1,3}Var\d+|\w+Var\d*)\b", text):
            if ident in ps:
                return ps[ident][3] in UTYPES and not ps[ident][1]
            if ident in tinfo:
                return tinfo[ident][2] in UTYPES and not tinfo[ident][0]
            if ident in locs:
                return locs[ident][1] in UTYPES
        return False

    def newtmp(tag):
        return tmp("_%s%d" % (tag, len(ops)))

    FNAMES = ("float", "longdouble")

    def fname(n):
        if n in ps:
            return ps[n][3] in FNAMES and not ps[n][1]
        if n in tinfo:
            return tinfo[n][2] in FNAMES and not tinfo[n][0]
        if n in locs:
            return locs[n][1] in FNAMES
        return False

    FLIT = r"-?\d+\.\d*(?:[eE][-+]?\d+)?f?|-?\d+[eE][-+]?\d+f?"

    def isf(text):
        text = text.strip()
        while text.startswith("(") and text.endswith(")") and balanced(text[1:-1]):
            text = text[1:-1].strip()
        if re.fullmatch(FLIT, text):
            return True
        if re.match(r"\((?:float|longdouble)\)", text):
            return True
        if re.match(r"\((?:int|uint|short|ushort|char|byte|uchar|long|ulong|undefined\d?|bool)\)", text):
            return False
        if re.match(r"\*\(\s*float\s*\*\)", text):
            return True
        for opn in ("+", "-", "*", "/"):
            f = find_binop_any(text, opn)
            if f is not None:
                return isf(text[:f]) or isf(text[f + 3 :])
        return bool(re.fullmatch(r"\w+", text)) and fname(text)

    def find_binop_any(text, opn):
        depth = 0
        best = None
        for i, c in enumerate(text):
            depth += (c == "(") - (c == ")")
            if depth == 0 and text[i : i + 3] == " " + opn + " ":
                best = i
        return best

    def find_binop(text, level):
        best = None
        depth = 0
        for i, c in enumerate(text):
            depth += (c == "(") - (c == ")")
            if depth:
                continue
            for opn in sorted(PREC[level], key=len, reverse=True):
                if text[i : i + len(opn) + 2] == " " + opn + " ":
                    best = (i, opn)
        return best

    DLIT = r"-?\d+\.\d*(?:[eE][-+]?\d+)?|-?\d+[eE][-+]?\d+"

    def dvar_name(n):
        return n in dvars or (n in ps and ps[n][3] == "double" and ps[n][1] == 0)

    def dptr_name(n):
        return (n in ps and ps[n][3] == "double" and ps[n][1] == 1) or (
            n in tinfo and tinfo[n][2] == "double" and tinfo[n][0] == 1
        )

    def bump4(op):
        k, x, y, w = op
        if k in (2, 9, 13):
            return (k, x, (y + 4) & 0xFFFFFFFF, w)
        if k == 3:
            return (3, x + 4, y, w)
        if k == 11:
            return (11, (x - 4) & 0xFFFFFFFF, y, w)
        raise Skip("dbump %d" % k)

    def dload_ops(text):
        """(low, high) operands of a double in memory, or None"""
        text = text.strip()
        m = re.fullmatch(r"\*\(\s*double\s*\*\)\s*(.+)", text)
        if m:
            inner = m.group(1).strip()
            lo = (
                operand("*(undefined4 *)(" + inner + ")")
                if not re.fullmatch(r"\w+", inner) or inner.startswith("PTR_") is False
                else operand("*(undefined4 *)" + inner)
            )
            return lo, bump4(lo)
        m = re.fullmatch(r"\*(\w+)", text)
        if m and dptr_name(m.group(1)):
            lo = operand("*(undefined4 *)" + m.group(1))
            return lo, bump4(lo)
        m = re.fullmatch(r"(\w+)\[(\w+)\]", text)
        if m and dptr_name(m.group(1)) and num(m.group(2)) is not None:
            lo = operand("*(undefined4 *)((int)%s + %d)" % (m.group(1), num(m.group(2)) * 8))
            return lo, bump4(lo)
        return None

    def isd(text):
        text = text.strip()
        while text.startswith("(") and text.endswith(")") and balanced(text[1:-1]):
            text = text[1:-1].strip()
        if re.match(r"\(double\)", text) or re.match(r"ABS\(", text) and isd(text[4:-1]):
            return True
        if re.match(r"\*\(\s*double\s*\*\)", text):
            return True
        if re.fullmatch(r"\*(\w+)", text) and dptr_name(text[1:]):
            return True
        mm = re.fullmatch(r"(\w+)\[(\w+)\]", text)
        if mm and dptr_name(mm.group(1)):
            return True
        best = None
        for opn in ("+", "-", "*", "/"):
            f = find_binop_any(text, opn)
            if f is not None and (
                best is None
                or (opn in "+-" and (best[1] in "*/" or f > best[0]))
                or (opn in "*/" and best[1] in "*/" and f > best[0])
            ):
                best = (f, opn)
        if best is not None:
            return isd(text[: best[0]]) or isd(text[best[0] + 3 :])
        if text.startswith("-") and not re.fullmatch(DLIT, text):
            return isd(text[1:])
        return bool(re.fullmatch(r"\w+", text)) and dvar_name(text)

    def dtmp():
        return newtmp("d"), newtmp("t")

    def dimm(v):
        import struct

        bits = struct.unpack("<Q", struct.pack("<d", v))[0]
        lo = newtmp("d")
        ops.append(("STORE", (7, lo, 0, 0), (0, bits & 0xFFFFFFFF, 0, 0)))
        hi = newtmp("t")
        ops.append(("STORE", (7, hi, 0, 0), (0, bits >> 32, 0, 0)))
        return (7, lo, hi, 0)

    def dcopy(parts):
        lo_op, hi_op = parts
        if lo_op[0] == 7 and hi_op[0] == 7:
            return (7, lo_op[1], hi_op[1], 0)
        lo = newtmp("d")
        ops.append(("STORE", (7, lo, 0, 0), lo_op))
        hi = newtmp("t")
        ops.append(("STORE", (7, hi, 0, 0), hi_op))
        return (7, lo, hi, 0)

    def dop(code, a, b):
        lo, hi = dtmp()
        ops.append(("DARITH", code, lo, hi, a, b))
        return (7, lo, hi, 0)

    def dexpr(text):
        text = text.strip()
        while text.startswith("(") and text.endswith(")") and balanced(text[1:-1]):
            text = text[1:-1].strip()
        if re.fullmatch(DLIT, text):
            return dimm(float(text))
        if re.fullmatch(r"\w+", text) and dvar_name(text):
            return dcopy(wide_parts(text))
        dm = dload_ops(text)
        if dm:
            return dcopy(dm)
        cm = re.fullmatch(r"\(double\)\s*(.+)", text)
        if cm:
            inner = cm.group(1).strip()
            if isd(inner):
                return dexpr(inner)
            if isf(inner):
                return dop(67, expr(inner), (0, 0, 0, 0))
            code = 66 if (is_unsigned(inner) or re.match(r"\((?:uint|ulong|undefined4)\)", inner)) else 65
            return dop(code, expr(inner), (0, 0, 0, 0))
        am = re.fullmatch(r"ABS\((.+)\)", text)
        if am:
            return dop(64, dexpr(am.group(1)), (0, 0, 0, 0))
        best = None
        for opn in ("+", "-", "*", "/"):
            f = find_binop_any(text, opn)
            if f is not None and (
                best is None
                or (opn in "+-" and (best[1] in "*/" or f > best[0]))
                or (opn in "*/" and best[1] in "*/" and f > best[0])
            ):
                best = (f, opn)
        if best is not None:
            f, opn = best
            l = dexpr(text[:f])
            r = dexpr(text[f + 3 :])
            return dop({"+": 60, "-": 61, "*": 62, "/": 63}[opn], l, r)
        if text.startswith("-") and not re.fullmatch(DLIT, text):
            return dop(61, dimm(0.0), dexpr(text[1:]))
        raise Skip("dexpr: " + text)

    def dstore(lhs, rhs):
        if re.fullmatch(r"\w+", lhs) and dvar_name(lhs):
            parts = wide_parts(lhs)
        else:
            parts = dload_ops(lhs)
        P = dexpr(rhs)
        ops.append(("STORE", parts[0], (7, P[1], 0, 0)))
        ops.append(("STORE", parts[1], (7, P[2], 0, 0)))

    def expr(text):
        text = text.strip()
        um_ = re.fullmatch(
            r"\(int\)\(\s*(\w+)\s*-\s*\(double\)\(-\(ulonglong\).+? & 0x41e0000000000000\)\)\s*\^\s*\(uint\).+? \* -0x80000000",
            text,
        )
        if um_ and dvar_name(um_.group(1)):
            sd_ = newtmp("s")
            ops.append(("DARITH", 70, sd_, -1, dexpr(um_.group(1)), (0, 0, 0, 0)))
            return (7, sd_, 0, 0)
        if text.startswith('"') and text.endswith('"') and text.count('"') == 2:
            return operand(text)
        while text.startswith("(") and text.endswith(")") and balanced(text[1:-1]):
            text = text[1:-1].strip()
        parts_c = split_top(text, ",")
        if len(parts_c) > 1 and not text.startswith(("CONCAT", '"')):
            for pc in parts_c[:-1]:
                stmt0(pc.strip() + ";")
            return expr(parts_c[-1])
        am = re.fullmatch(r"(\w+) = (.+)", text)
        if am and (am.group(1) in tmps or am.group(1) in tinfo or am.group(1) in ps):
            stmt0(text + ";")
            return operand(am.group(1))
        cm = re.fullmatch(r"CONCAT(\d)(\d)\((.*)\)", text)
        if cm:
            nh, nl = int(cm.group(1)), int(cm.group(2))
            if nh + nl > 4:
                raise Skip("concat64")
            parts = split_args(cm.group(3))
            if len(parts) != 2:
                raise Skip("concat args")
            hi, lo = expr(parts[0]), expr(parts[1])

            def mk(code, a, b):
                t = newtmp("a")
                ops.append(("ARITH", ARITH[code], t, a, b))
                return (7, t, 0, 0)

            hm = mk("&", hi, (0, (1 << (8 * nh)) - 1, 0, 0))
            hs = mk("<<", hm, (0, 8 * nl, 0, 0))
            lm_ = mk("&", lo, (0, (1 << (8 * nl)) - 1, 0, 0))
            return mk("|", hs, lm_)
        sub = re.fullmatch(r"(\w+)\._(\d)_(\d)_", text)
        if sub:
            base = expr(sub.group(1))
            off, nb = int(sub.group(2)), int(sub.group(3))
            t1 = newtmp("a")
            ops.append(("ARITH", ARITH[">>"], t1, base, (0, 8 * off, 0, 0)))
            t2 = newtmp("a")
            ops.append(("ARITH", ARITH["&"], t2, (7, t1, 0, 0), (0, (1 << (8 * nb)) - 1, 0, 0)))
            return (7, t2, 0, 0)
        for opn in ("!=", "==", "<=", ">=", "<", ">"):
            depth = 0
            for i, c in enumerate(text):
                depth += (c == "(") - (c == ")")
                if (
                    depth == 0
                    and text[i : i + len(opn) + 2] == " " + opn + " "
                    and not (opn in ("<", ">") and text[i : i + 4] in (" << ", " >> "))
                ):
                    cname = opn
                    if opn in ("<", "<=", ">", ">=") and (
                        is_unsigned(text[:i]) or is_unsigned(text[i + len(opn) + 2 :])
                    ):
                        cname = "u" + opn
                    if isd(text[:i]) or isd(text[i + len(opn) + 2 :]):
                        dl_, dr_ = dexpr(text[:i]), dexpr(text[i + len(opn) + 2 :])
                        t = newtmp("s")
                        ops.append(("DARITH", 80 + CMP[opn], t, -1, dl_, dr_))
                        return (7, t, 0, 0)
                    l = expr(text[:i])
                    r = expr(text[i + len(opn) + 2 :])
                    t = newtmp("s")
                    if isf(text[:i]) or isf(text[i + len(opn) + 2 :]):
                        ops.append(("ARITH", 40 + CMP[opn], t, l, r))
                    else:
                        ops.append(("ARITH", 13 + CMP[cname], t, l, r))
                    return (7, t, 0, 0)
        for level in range(len(PREC)):
            f = find_binop(text, level)
            if f:
                i, opn = f
                l = expr(text[:i])
                r = expr(text[i + len(opn) + 2 :])
                lb = base_of(text[:i].strip()) if re.fullmatch(r"\w+", text[:i].strip()) else None
                if lb and lb[4] and opn in ("+", "-") and lb[5] != 1:
                    st = newtmp("m")
                    ops.append(("ARITH", ARITH["*"], st, r, (0, lb[5] if lb[4] == 1 else 4, 0, 0)))
                    r = (7, st, 0, 0)
                code = ARITH[opn]
                if opn == ">>" and is_unsigned(text[:i]):
                    code = ARITH["u>>"]
                if opn in ("+", "-", "*", "/") and (isf(text[:i]) or isf(text[i + len(opn) + 2 :])):
                    code = {"+": 30, "-": 31, "*": 32, "/": 33}[opn]
                elif opn == "/":
                    code = 37 if is_unsigned(text[:i]) else 36
                elif opn == "%":
                    code = 39 if is_unsigned(text[:i]) else 38
                t = newtmp("a")
                ops.append(("ARITH", code, t, l, r))
                return (7, t, 0, 0)
        fm = re.fullmatch(r"\((?:float|longdouble)\)\s*(.+)", text)
        if fm:
            inner = fm.group(1).strip()
            if isd(inner):
                sd_ = newtmp("f")
                ops.append(("DARITH", 69, sd_, -1, dexpr(inner), (0, 0, 0, 0)))
                return (7, sd_, 0, 0)
            if isf(inner) or re.match(r"\*|\w+\[", inner):
                return expr(inner)
            t = newtmp("f")
            ops.append(("ARITH", 34, t, expr(inner), (0, 0, 0, 0)))
            return (7, t, 0, 0)
        im = re.fullmatch(r"\((?:int|uint|long|ulong|short|ushort|undefined4)\)\s*(.+)", text)
        if (
            im
            and isd(im.group(1))
            and not re.fullmatch(r"\w+", im.group(1).strip())
            or (im and re.fullmatch(r"\w+", im.group(1).strip()) and dvar_name(im.group(1).strip()))
        ):
            sd_ = newtmp("f")
            ops.append(("DARITH", 68, sd_, -1, dexpr(im.group(1)), (0, 0, 0, 0)))
            return (7, sd_, 0, 0)
        if im and isf(im.group(1)) and not re.fullmatch(r"\w+", im.group(1).strip()):
            t = newtmp("f")
            ops.append(("ARITH", 35, t, expr(im.group(1)), (0, 0, 0, 0)))
            return (7, t, 0, 0)
        m = re.fullmatch(r"\((short|ushort|char|byte|uchar|undefined2|undefined1|bool)\)\s*(.+)", text)
        if m:
            inner = expr(m.group(2))
            code = {
                "short": "sext16",
                "ushort": "zext16",
                "undefined2": "zext16",
                "char": "sext8",
                "byte": "zext8",
                "uchar": "zext8",
                "undefined1": "zext8",
                "bool": "zext8",
            }[m.group(1)]
            t = newtmp("c")
            ops.append(("ARITH", ARITH[code], t, inner, (0, 0, 0, 0)))
            return (7, t, 0, 0)
        text = (
            re.sub(r"\(\s*(\w+)\s*\*\*+\s*\)", lambda mm: mm.group(0) if mm.group(1) in TW else "(int *)", text)
            if "**)" in text.replace(" ", "")
            else text
        )
        um = re.fullmatch(r"([-~])\s*(.+)", text)
        if um and not re.fullmatch(r"-\d+|-0x[0-9a-f]+|" + FLIT, text):
            inner = expr(um.group(2))
            t = newtmp("u")
            if um.group(1) == "-":
                ops.append(("ARITH", ARITH["-"], t, (0, 0, 0, 0), inner))
            else:
                ops.append(("ARITH", ARITH["^"], t, inner, (0, 0xFFFFFFFF, 0, 0)))
            return (7, t, 0, 0)
        vcx = (
            parse_vcall(re.sub(r"^\([\w \*]+\)\s*", "", text))
            if "(**(code **)" in text and text.rstrip().endswith(")")
            else None
        )
        if vcx:
            c = mkcall("_t%d" % len(ops), None, vcx[1], vcx[0])
            ops.append(("CALL",) + c[1:])
            return (7, tmp("_t%d" % (len(ops) - 1)), 0, 0)
        icm = re.fullmatch(r"(?:\([\w \*]+\)\s*)?(_?[A-Za-z_][\w:]*)\s*\((.*)\)", text)
        if (
            icm
            and not icm.group(1).startswith(
                ("PTR_", "DAT_", "param_", "CONCAT", "local_", "SUB", "ZEXT", "SEXT", "POPCOUNT")
            )
            and icm.group(1) not in tmps
            and icm.group(1)
            not in (
                "sizeof",
                "code",
                "int",
                "uint",
                "short",
                "float",
                "bool",
                "char",
                "byte",
                "ushort",
                "longdouble",
                "undefined",
                "undefined1",
                "undefined2",
                "undefined4",
            )
        ):
            c = mkcall("_t%d" % len(ops), icm.group(1), icm.group(2))
            ops.append(("CALL",) + c[1:])
            return (7, tmp("_t%d" % (len(ops) - 1)), 0, 0)
        nm = re.fullmatch(r"!\s*(.+)", text)
        if nm and not text.startswith("!="):
            t = newtmp("n")
            ops.append(("ARITH", 13 + CMP["=="], t, expr(re.sub(r"^\(bool\)", "", nm.group(1))), (0, 0, 0, 0)))
            return (7, t, 0, 0)
        pm = re.fullmatch(r"\*PTR_(?:\w*?_)?([0-9a-f]{8})", text)
        if pm:
            return (13, int(pm.group(1), 16), 0, 4)
        wc = re.fullmatch(
            r"\((?:int3|uint3|undefined3|int|uint|long|ulong|undefined4|undefined|size_t|code \*|void \*|int \*|char \*|undefined4 \*|uint \*)\)\s*(.+)",
            text,
        )
        if wc:
            return expr(wc.group(1))
        return operand(text)

    def split_args(raw):
        args = []
        raw = raw.strip()
        if raw:
            depth = 0
            cur = ""
            q = False
            for c in raw:
                if c == '"':
                    q = not q
                if c == "," and depth == 0 and not q:
                    args.append(cur)
                    cur = ""
                    continue
                if not q:
                    depth += (c == "(") - (c == ")")
                cur += c
            args.append(cur)
        return args

    def parse_vcall(text):
        """(slot, argument text) of (**(code **)(*obj + slot))(args), or None"""
        text = text.strip()
        pre = "(**(code **)"
        if not text.startswith(pre):
            return None
        rest = text[len(pre) :]
        dpre = "**(undefined4 **)("
        if rest.startswith(dpre):
            depth = 1
            for k in range(len(dpre), len(rest)):
                depth += (rest[k] == "(") - (rest[k] == ")")
                if depth == 0:
                    break
            zt = rest[len(dpre) : k]
            after = rest[k + 1 :]
            if depth != 0 or not after.startswith(")(") or not after.endswith(")"):
                return None
            recv = "*(undefined4 **)(" + zt + ")"
            argtext = after[2:-1]
            return 0, (argtext if argtext.strip() else recv)
        if rest.startswith("("):
            depth = 0
            for k, ch in enumerate(rest):
                depth += (ch == "(") - (ch == ")")
                if depth == 0:
                    break
            inner, after = rest[1:k], rest[k + 1 :]
        else:
            m = re.match(r"(\*+\w+)(.*)", rest)
            if not m:
                return None
            inner, after = m.group(1), m.group(2)
        after = after.replace(") (", ")(", 1) if after.startswith(") (") else after
        if not after.startswith(")(") or not after.endswith(")"):
            return None
        argtext = after[2:-1]
        mm = re.fullmatch(r"(.+) \+ (-?\w+)", inner)
        slot = 0
        if mm:
            slot = num(mm.group(2))
            if slot is None:
                raise Skip("slot")
        return slot, argtext

    def wide_parts(t):
        t = t.strip()
        if t in wide:
            return (7, tmp(t + "_lo"), 0, 0), (7, tmp(t + "_hi"), 0, 0)
        if t in ps and ps[t][3] in WT and not ps[t][1]:
            return (1, ps[t][0], 0, 0), (1, ps[t][0] + 1, 0, 0)
        cm = re.fullmatch(r"CONCAT44\((.+)\)", t)
        if cm:
            pr = split_args(cm.group(1))
            if len(pr) == 2:
                return expr(pr[1]), expr(pr[0])
            return None
        m = re.fullmatch(r"\*\(\s*(?:undefined8|ulonglong|longlong)\s*\*\)\s*(.+)", t)
        if m:
            lo = operand("*(undefined4 *)" + m.group(1))
            if lo[0] not in (2, 3, 9, 13):
                return None
            return lo, (lo[0], lo[1], (lo[2] + 4) & 0xFFFFFFFF, lo[3])
        return None

    def mkcall(dst_name, name, argtext, vslot=None):
        args = split_args(argtext)
        if name == "_objc_msgSend":
            if len(args) < 2:
                raise Skip("msgsend")
            recv, sel = args[0].strip(), args[1].strip()
            sm = re.fullmatch(r"sel_(\w+)", sel)
            cm = re.fullmatch(r"cls_(\w+)", recv)
            if sm and cm:
                name = "objc:+%s %s" % (cm.group(1), sm.group(1))
                args = args[2:]
            elif sm:
                name = "objc:-%s" % sm.group(1)
                args = [args[0]] + args[2:]
            elif cm:
                name = "objc:+%s *" % cm.group(1)
                args = args[1:]
            else:
                name = "objc:-*"
                args = args
        if len(args) > 16:
            raise Skip("nargs")
        if dst_name and (dst_name in ps or dst_name.startswith(("DAT_", "_DAT_"))):
            hidden = "_pd%d" % len(ops)
            pending.append((dst_name, hidden))
            dst_name = hidden
        dst = tmp(dst_name) if dst_name else -1
        eargs = []
        for x in args:
            wp = wide_parts(x)
            if wp:
                eargs.extend(wp)
            elif isd(x):
                dx = dexpr(x)
                eargs.extend([(7, dx[1], 0, 0), (7, dx[2], 0, 0)])
            else:
                eargs.append(expr(x))
        if len(eargs) > 16:
            raise Skip("nargs")
        return ("V" if vslot is not None else "C", vslot, name, eargs, dst)

    def close_one():
        i, extra = stack.pop()
        if ops[i][0] == "ELSE":
            ops[i] = ("ELSE", len(ops) - 1 - i) + ops[i][2:]
        else:
            ops[i] = ("IF",) + (len(ops) - 1 - i,) + ops[i][2:]
        return extra

    def split_top(text, op):
        parts = []
        depth = 0
        cur = ""
        i = 0
        while i < len(text):
            c = text[i]
            if c == "(":
                depth += 1
            elif c == ")":
                depth -= 1
            if depth == 0 and text.startswith(op, i):
                parts.append(cur)
                cur = ""
                i += len(op)
                continue
            cur += c
            i += 1
        parts.append(cur)
        return parts

    unsigned_ctx = any(("u" == v[0] or v.startswith(("undefined", "byte", "size_t"))) for v in decl_types) or any(
        v[0] == "u" or v.startswith("undefined") for v in param_types
    )

    def leaf(text):
        text = text.strip()
        if text in ("true", "1"):
            return CMP["=="], (0, 0, 0, 0), (0, 0, 0, 0)
        while text.startswith("(") and text.endswith(")") and balanced(text[1:-1]):
            text = text[1:-1].strip()
        for opn in ("!=", "==", "<=", ">=", "<", ">"):
            depth = 0
            for i, c in enumerate(text):
                depth += (c == "(") - (c == ")")
                if (
                    depth == 0
                    and text.startswith(opn, i)
                    and not (opn in ("<", ">") and text[i : i + 2] in ("<=", ">="))
                ):
                    if i == 0:
                        continue
                    cname = opn
                    if opn in ("<", "<=", ">", ">=") and (is_unsigned(text[:i]) or is_unsigned(text[i + len(opn) :])):
                        cname = "u" + opn
                    if isd(text[:i]) or isd(text[i + len(opn) :]):
                        dl_, dr_ = dexpr(text[:i]), dexpr(text[i + len(opn) :])
                        ft = newtmp("s")
                        ops.append(("DARITH", 80 + CMP[opn], ft, -1, dl_, dr_))
                        return CMP["!="], (7, ft, 0, 0), (0, 0, 0, 0)
                    if isf(text[:i]) or isf(text[i + len(opn) :]):
                        fl_, fr_ = expr(text[:i]), expr(text[i + len(opn) :])
                        ft = newtmp("s")
                        ops.append(("ARITH", 40 + CMP[opn], ft, fl_, fr_))
                        return CMP["!="], (7, ft, 0, 0), (0, 0, 0, 0)
                    return CMP[cname], expr(text[:i]), expr(text[i + len(opn) :])
        neg = False
        if text.startswith("!"):
            neg, text = True, text[1:].strip()
            while text.startswith("(") and text.endswith(")") and balanced(text[1:-1]):
                text = text[1:-1].strip()
        nanm = re.fullmatch(r"NAN\((.+)\)", text)
        if nanm:
            ni_ = nanm.group(1).strip()
            dd_ = dexpr(ni_) if isd(ni_) else dop(67, expr(ni_), (0, 0, 0, 0))
            ft = newtmp("s")
            ops.append(("DARITH", 71, ft, -1, dd_, (0, 0, 0, 0)))
            return (CMP["=="] if neg else CMP["!="]), (7, ft, 0, 0), (0, 0, 0, 0)
        if re.fullmatch(r"(?:\(bool\))?\(?[\w.]+\)?|\(bool\)\*?\w+|\*?\w+(?:\[-?\w+\])?", text):
            return (CMP["=="] if neg else CMP["!="]), expr(text.replace("(bool)", "")), (0, 0, 0, 0)
        raise Skip("leaf: " + text)

    def emit_cond(text):
        """Appends ops evaluating the condition and returns the (cmp, a, b) the IF must test."""
        text = text.strip()
        while text.startswith("(") and text.endswith(")") and balanced(text[1:-1]):
            text = text[1:-1].strip()
        cparts = split_top(text, ",")
        if len(cparts) > 1:
            for pc in cparts[:-1]:
                stmt0(pc.strip() + ";")
            text = cparts[-1].strip()
        ors = split_top(text, "||")
        if len(ors) == 1:
            ands = split_top(text, "&&")
            if len(ands) == 1:
                return leaf(text)
            t = tmp("_c%d" % len(ops))
            ops.append(("STORE", (7, t, 0, 0), (0, 1, 0, 0)))
            for a in ands:
                c, x, y = emit_cond(a)
                ops.append(("IF", 1, c ^ 1 if c < 2 else {2: 5, 3: 4, 4: 3, 5: 2, 6: 9, 7: 8, 8: 7, 9: 6}[c], x, y))
                ops.append(("STORE", (7, t, 0, 0), (0, 0, 0, 0)))
            return 0, (7, t, 0, 0), (0, 0, 0, 0)
        t = tmp("_c%d" % len(ops))
        ops.append(("STORE", (7, t, 0, 0), (0, 0, 0, 0)))
        for o in ors:
            c, x, y = emit_cond(o)
            ops.append(("IF", 1, c, x, y))
            ops.append(("STORE", (7, t, 0, 0), (0, 1, 0, 0)))
        return 0, (7, t, 0, 0), (0, 0, 0, 0)

    labels = {}
    gotos = []
    for pn, (pi, pst, pw, pty) in list(ps.items()):
        if ("&" + pn) in body:
            pofs[pn] = 0x2000 + 4 * pi
            if pst:
                pw, pty = 4, "int"
            locs[pn] = (4 if pw > 4 else pw, pty, 0)
            ops.append(
                (
                    "STORE",
                    (11, pofs[pn], 0, (4 if pw > 4 else pw) + (16 if pty in SIGNED and pw < 4 else 0)),
                    (1, pi, 0, 0),
                )
            )
    pending = []

    def stmt0(l):
        stmt1(l)
        while pending:
            dn, hidden = pending.pop()
            ld = operand(dn)
            ops.append(("STORE", ld, (7, tmp(hidden), 0, 0)))

    def stmt1(l):
        gm = re.fullmatch(r"goto\s+(\w+);", l)
        if gm:
            gotos.append((len(ops), gm.group(1)))
            ops.append(("JMP", 0))
            return
        lm = re.fullmatch(r"(LAB_\w+):", l)
        if lm:
            labels[lm.group(1)] = len(ops)
            return
        sm = re.fullmatch(r"switch\s*\((.+)\)\s*\{", l)
        if sm:
            v = expr(sm.group(1))
            t = newtmp("w")
            ops.append(("STORE", (7, t, 0, 0), v))
            ops.append(("JMP", 0))
            stack.append(("S", t, [], [], len(ops) - 1, [None]))
            return
        cm = re.fullmatch(r"case\s+(.+):", l)
        if cm:
            top = [e for e in stack if e[0] == "S"]
            if not top:
                raise Skip("case outside switch")
            val = num(cm.group(1))
            if val is None:
                raise Skip("case value")
            top[-1][2].append((val, len(ops)))
            return
        if l == "default:":
            top = [e for e in stack if e[0] == "S"]
            if not top:
                raise Skip("default outside switch")
            top[-1][5][0] = len(ops)
            return
        if l in ("break;", "continue;"):
            for e in reversed(stack):
                if l == "break;" and e[0] == "S":
                    e[3].append(len(ops))
                    ops.append(("JMP", 0))
                    return
                if e[0] in ("W", "D"):
                    (e[4] if e[0] == "W" else e[2]).append(len(ops)) if l == "break;" else (
                        e[5] if e[0] == "W" else e[3]
                    ).append(len(ops))
                    ops.append(("JMP", 0))
                    return
            raise Skip("break outside loop")
        if l == "return;":
            ops.append(("RET", None))
            return
        m = re.fullmatch(r"return\s+(.+);", l)
        if m:
            cm = re.fullmatch(r"(?:\([\w \*]+\)\s*)?(_?[A-Za-z_][\w:]*)\s*\((.*)\)", m.group(1).strip())
            if (
                cm
                and not cm.group(1).startswith(("PTR_", "DAT_", "param_"))
                and "FUN_" in cm.group(1) + "FUN_"
                and not re.fullmatch(r"\w+", m.group(1))
            ):
                c = mkcall("_ret", cm.group(1), cm.group(2))
                ops.append(("CALL",) + c[1:])
                ops.append(("RET", operand("_ret")))
                return
            wr = wide_parts(m.group(1))
            ops.append(("RET", wr[0] if wr else expr(m.group(1))))
            return
        m = re.fullmatch(r"\}\s*else\s+if\s*\((.+)\)\s*\{", l)
        if m:
            if not stack:
                raise Skip("else")
            i, extra = stack.pop()
            if ops[i][0] != "IF":
                raise Skip("else2")
            ops[i] = ("IF", len(ops) - i) + ops[i][2:]
            ops.append(("ELSE", 0))
            stack.append((len(ops) - 1, extra))
            c, x, y = emit_cond(m.group(1))
            ops.append(("IF", 0, c, x, y))
            stack.append((len(ops) - 1, 1))
            return
        if l == "} else {":
            if not stack:
                raise Skip("else")
            i, extra = stack.pop()
            if ops[i][0] != "IF":
                raise Skip("else2")
            ops[i] = ("IF", len(ops) - i) + ops[i][2:]
            ops.append(("ELSE", 0))
            stack.append((len(ops) - 1, extra))
            return
        if l.startswith("if (") and not l.endswith("{"):
            depth = 0
            for k, ch in enumerate(l):
                depth += (ch == "(") - (ch == ")")
                if depth == 0 and k >= 3:
                    break
            cond, rest = l[4:k], l[k + 1 :].strip()
            if rest and rest != "{":
                c, x, y = emit_cond(cond)
                ops.append(("IF", 0, c, x, y))
                i = len(ops) - 1
                stmt(rest)
                ops[i] = ("IF", len(ops) - 1 - i) + ops[i][2:]
                return
        m = re.fullmatch(r"if\s*\((.+)\)\s*\{", l)
        if m:
            c, x, y = emit_cond(m.group(1))
            ops.append(("IF", 0, c, x, y))
            stack.append((len(ops) - 1, 0))
            return
        if l == "do {":
            stack.append(("D", len(ops), [], []))
            return
        m = re.fullmatch(r"\}\s*while\s*\((.+)\);", l)
        if m:
            if not stack or stack[-1][0] != "D":
                raise Skip("dowhile")
            _, start, brk, cnt = stack.pop()
            for ci in cnt:
                ops[ci] = ("JMP", len(ops) - (ci + 1))
            c, x, y = emit_cond(m.group(1))
            ops.append(("IF", 1, c, x, y))
            ops.append(("JMP", start - (len(ops) + 1)))
            for bi in brk:
                ops[bi] = ("JMP", len(ops) - (bi + 1))
            return
        m = re.fullmatch(r"while\s*\((.+)\)\s*\{", l)
        if m:
            start = len(ops)
            c, x, y = emit_cond(m.group(1))
            ops.append(("IF", 0, c, x, y))
            stack.append(("W", len(ops) - 1, start, None, [], []))
            return
        m = re.fullmatch(r"for\s*\((.*);(.*);(.*)\)\s*\{", l)
        if m:
            if m.group(1).strip():
                stmt(m.group(1).strip() + ";")
            start = len(ops)
            if m.group(2).strip():
                c, x, y = emit_cond(m.group(2))
            else:
                c, x, y = 1, (0, 0, 0, 0), (0, 0, 0, 0)
            ops.append(("IF", 0, c, x, y))
            stack.append(("W", len(ops) - 1, start, m.group(3).strip() or None, [], []))
            return
        if l == "}":
            if not stack:
                raise Skip("brace")
            if stack[-1][0] == "W":
                _, i, start, inc, brk, cnt = stack.pop()
                for ci in cnt:
                    ops[ci] = ("JMP", len(ops) - (ci + 1))
                if inc:
                    stmt(inc + ";")
                ops.append(("JMP", start - (len(ops) + 1)))
                ops[i] = ("IF", len(ops) - 1 - i) + ops[i][2:]
                for bi in brk:
                    ops[bi] = ("JMP", len(ops) - (bi + 1))
                return
            if stack[-1][0] == "S":
                _, t, cases, brk, j0, dflt = stack.pop()
                ops.append(("JMP", 0))
                brk.append(len(ops) - 1)
                ops[j0] = ("JMP", len(ops) - (j0 + 1))
                for val, idx in cases:
                    ops.append(("IF", 1, 1, (7, t, 0, 0), (0, val, 0, 0)))
                    ops.append(("JMP", idx - (len(ops) + 1)))
                if dflt[0] is not None:
                    ops.append(("JMP", dflt[0] - (len(ops) + 1)))
                for bi in brk:
                    ops[bi] = ("JMP", len(ops) - (bi + 1))
                return
            if stack[-1][0] == "D":
                raise Skip("brace do")
            while close_one():
                pass
            return
        m = re.fullmatch(r"(?:(\w+)\s*=\s*)?(?:\([\w \*]+\)\s*)?(\(\*\*\(code \*\*\).*);", l)
        if m:
            vc = parse_vcall(m.group(2))
            if vc:
                c = mkcall(m.group(1), None, vc[1], vc[0])
                ops.append(("CALL",) + c[1:])
                return
        m = re.fullmatch(r"(?:(\w+)\s*=\s*)?(?:\([\w \*]+\)\s*)?(\(\*\(code \*\).*\));", l)
        if m:
            tx = m.group(2)
            d = 0
            for k, ch in enumerate(tx):
                d += (ch == "(") - (ch == ")")
                if d == 0:
                    break
            inner, after = tx[1:k], tx[k + 1 :].strip()
            if after.startswith("(") and after.endswith(")") and inner.startswith("*(code *)"):
                target = inner[len("*(code *)") :]
                c = mkcall(m.group(1), "<indirect>", target + ("," + after[1:-1] if after[1:-1].strip() else ""))
                ops.append(("CALL",) + c[1:])
                return
        m = re.fullmatch(r"(?:(\w+)\s*=\s*)?(?:\([\w \*]+\)\s*)?\(\*(\w+)\)\((.*)\);", l)
        if m and (m.group(2) in tmps or m.group(2) in tinfo):
            c = mkcall(m.group(1), "<indirect>", m.group(2) + ("," + m.group(3) if m.group(3).strip() else ""))
            ops.append(("CALL",) + c[1:])
            return
        m = re.fullmatch(r"(?:(\w+)\s*=\s*)?(?:\([\w \*]+\)\s*)?(_?[A-Za-z_][\w:]*)\s*\((.*)\);", l)
        if m and not m.group(2).startswith(("PTR_", "DAT_", "param_")):
            c = mkcall(m.group(1), m.group(2), m.group(3))
            ops.append(("CALL",) + c[1:])
            return
        m = re.fullmatch(r"(.+?)\s*=\s*(.+);", l)
        if m:
            lhs, rhs = m.group(1).strip(), m.group(2).strip()
            if isd(lhs) and (dvar_name(lhs) or dload_ops(lhs)):
                dstore(lhs, rhs)
                return
            lwm = re.fullmatch(r"\*\(\s*(?:undefined8|ulonglong|longlong)\s*\*\)\s*(.+)", lhs)
            if lhs in wide or lwm:
                rp = wide_parts(rhs)
                if rp is None:
                    rp = (expr(rhs), (0, 0, 0, 0))
                if lhs in wide:
                    dl, dh = (7, tmp(lhs + "_lo"), 0, 0), (7, tmp(lhs + "_hi"), 0, 0)
                else:
                    dl = operand("*(undefined4 *)" + lwm.group(1))
                    if dl[0] not in (2, 3, 9, 13):
                        raise Skip("wide lhs")
                    dh = (dl[0], dl[1], (dl[2] + 4) & 0xFFFFFFFF, dl[3])
                ops.append(("STORE", dl, rp[0]))
                ops.append(("STORE", dh, rp[1]))
                return
            vcr = parse_vcall(re.sub(r"^\([\w \*]+\)\s*", "", rhs)) if "(**(code **)" in rhs else None
            if vcr:
                c = mkcall("_t%d" % len(ops), None, vcr[1], vcr[0])
                ops.append(("CALL",) + c[1:])
                rhs = "_t%d" % (len(ops) - 1)
            cm = re.fullmatch(r"(?:\([\w \*]+\)\s*)?(_?[A-Za-z_][\w:]*)\s*\((.*)\)", rhs)
            if cm and not cm.group(1).startswith(("PTR_", "DAT_", "param_")) and cm.group(1) not in tmps:
                c = mkcall("_t%d" % len(ops), cm.group(1), cm.group(2))
                ops.append(("CALL",) + c[1:])
                rhs = "_t%d" % (len(ops) - 1)
            fm_ = re.fullmatch(r"\((?:int|uint|undefined4|long)\)\s*(\w+)", rhs)
            if fm_ and fname(fm_.group(1)):
                rhs = fm_.group(1)
            if re.fullmatch(r"\w+", lhs) and lhs not in ps and not lhs.startswith(("DAT_", "_DAT_")):
                ops.append(("STORE", (7, tmp(lhs), 0, 0), expr(rhs)))
                return
            sl = re.fullmatch(r"(\w+)\._(\d)_(\d)_", lhs)
            if sl and sl.group(1) not in ps:
                off, nb = int(sl.group(2)), int(sl.group(3))
                msk = ((1 << (8 * nb)) - 1) << (8 * off)
                old = expr(sl.group(1))
                keep = newtmp("k")
                ops.append(("ARITH", ARITH["&"], keep, old, (0, (~msk) & 0xFFFFFFFF, 0, 0)))
                val = expr(rhs)
                vm_ = newtmp("k")
                ops.append(("ARITH", ARITH["&"], vm_, val, (0, (1 << (8 * nb)) - 1, 0, 0)))
                vs = newtmp("k")
                ops.append(("ARITH", ARITH["<<"], vs, (7, vm_, 0, 0), (0, 8 * off, 0, 0)))
                nw = newtmp("k")
                ops.append(("ARITH", ARITH["|"], nw, (7, keep, 0, 0), (7, vs, 0, 0)))
                ops.append(("STORE", (7, tmp(sl.group(1)), 0, 0), (7, nw, 0, 0)))
                return
            ld = operand(lhs)
            if ld[0] not in (1, 2, 3, 9, 11, 13):
                raise Skip("lhs %s k%d" % (lhs, ld[0]))
            ops.append(("STORE", ld, expr(rhs)))
            return
        raise Skip("stmt: " + l)

    def stmt(l):
        stmt0(l)
        free_hidden()

    for l in lines:
        stmt(l)
    if stack:
        raise Skip("unclosed")
    for i, name in gotos:
        if name not in labels:
            raise Skip("label")
        ops[i] = ("JMP", labels[name] - (i + 1))
    return ops, sum(2 if v[3] in WT and not v[1] else 1 for v in ps.values())


def fmt(x):
    k, a, b, c = x
    b = (b + 2**31) % 2**32 - 2**31
    return "{%d, %d, %d, %d}" % (k, a, b, c)


NONE = "{8, 0, 0, 0}"


def row(op):
    k = op[0]
    if k == "STORE":
        return "    {0, %s, %s, {%s}, 0, -1, NULL, 0, 0, 0}," % (fmt(op[1]), fmt(op[2]), NONE)
    if k == "IF":
        return "    {1, %s, %s, {%s}, 0, -1, NULL, 0, %d, %d}," % (fmt(op[3]), fmt(op[4]), NONE, op[1], op[2])
    if k == "ELSE":
        return "    {2, %s, %s, {%s}, 0, -1, NULL, 0, %d, 0}," % (NONE, NONE, NONE, op[1])
    if k == "CALL":
        slot, name, args, dst = op[1], op[2], op[3], op[4]
        al = ", ".join(fmt(a) for a in args) or NONE
        return "    {%d, %s, %s, {%s}, %d, %d, %s, %d, 0, 0}," % (
            4 if slot is not None else 3,
            NONE,
            NONE,
            al,
            len(args),
            dst,
            '"%s"' % name.replace("FUN_", "sub_") if name else "NULL",
            slot or 0,
        )
    if k == "ARITH":
        return "    {6, %s, %s, {%s}, 0, %d, NULL, 0, 0, %d}," % (fmt(op[3]), fmt(op[4]), NONE, op[2], op[1])
    if k == "DARITH":
        return "    {8, %s, %s, {%s}, 0, %d, NULL, 0, %d, %d}," % (fmt(op[4]), fmt(op[5]), NONE, op[2], op[3], op[1])
    if k == "JMP":
        return "    {7, %s, %s, {%s}, 0, -1, NULL, 0, %d, 0}," % (NONE, NONE, NONE, op[1])
    if k == "RET":
        return "    {5, %s, %s, {%s}, 0, -1, NULL, 0, 0, 0}," % (fmt(op[1]) if op[1] else NONE, NONE, NONE)


rows = []
for p in sorted(glob.glob(D + "/*.c")):
    a = os.path.basename(p)[4:12]
    if os.environ.get("VMONLY") and a not in os.environ["VMONLY"].split():
        continue
    if a in cited and not os.environ.get("VMONLY"):
        continue
    try:
        ops, np_ = build(p, a)
    except Skip as e:
        if os.environ.get("VMREASONS"):
            sys.stderr.write("skip %s %s\n" % (a, e))
        continue
    except (KeyError, IndexError, ValueError, TypeError) as e:
        if os.environ.get("VMREASONS"):
            sys.stderr.write("skip %s crash: %s %r\n" % (a, type(e).__name__, e))
        continue
    if not ops:
        if os.environ.get("VMREASONS"):
            sys.stderr.write("skip %s empty\n" % a)
        continue
    rows.append((a, ops, np_))
for a, ops, np_ in rows:
    print("static const RVmOp kOps_%s[] = {" % a)
    for op in ops:
        print(row(op))
    print("};")
print("const RVmPort kRVmPorts[] = {")
for a, ops, np_ in rows:
    print("    {0x%s, %d, kOps_%s, %d}, /* FUN_%s */" % (a, len(ops), a, np_, a))
print("};")
print(len(rows), "functions", file=sys.stderr)
