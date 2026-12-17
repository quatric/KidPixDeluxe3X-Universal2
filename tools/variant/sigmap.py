# Maps the functions of one i386 build of Kid Pix 3D onto another by masked byte signatures, so that
# the port's FUN_xxxxxxxx names (from 2.2.4 build 1137) can be found in another edition's executable.
# Masked: call/jmp rel32 operands and every 4-byte value that looks like an address or a PIC displacement
# (|v| in 0x100..0x400000), since those move between builds. Each source function is anchored on its longest
# unmasked run, its candidates in the target text are verified over the whole masked body, and among several
# the one nearest the running address delta wins.
# usage: python3 -I sigmap.py <index.tsv> <src i386> <dst i386> <out.tsv>
import sys, struct, bisect

idx, srcp, dstp, outp = sys.argv[1:5]
src = open(srcp, "rb").read()
dst = open(dstp, "rb").read()
BASE = 0x1000  # __TEXT vmaddr, fileoff 0 in both


def mask(b):
    m = bytearray(len(b))
    for i in range(len(b)):
        if b[i] in (0xE8, 0xE9) and i + 5 <= len(b):
            m[i + 1 : i + 5] = b"\1\1\1\1"
    for i in range(len(b) - 3):
        v = struct.unpack_from("<i", b, i)[0]
        if 0x100 <= abs(v) < 0x400000:
            m[i : i + 4] = b"\1\1\1\1"
    return m


def same(off, b, m):
    if off < 0 or off + len(b) > len(dst):
        return False
    d = dst[off : off + len(b)]
    for i in range(len(b)):
        if not m[i] and d[i] != b[i]:
            return False
    return True


funcs = []
for line in open(idx):
    a, n, name = line.split("\t")[:3]
    funcs.append((int(a, 16), int(n), name))
funcs.sort()
delta = 0x10
out = []
hit = amb = miss = 0
for a, n, name in funcs:
    b = src[a - BASE : a - BASE + n]
    m = mask(b)
    # longest unmasked run as the anchor
    best = (0, 0)
    i = 0
    while i < n:
        if m[i]:
            i += 1
            continue
        j = i
        while j < n and not m[j]:
            j += 1
        if j - i > best[1]:
            best = (i, j - i)
        i = j
    s, l = best
    if l < 6 or n < 8:
        # too little fixed code: try the expected place only
        off = a - BASE + delta
        if same(off, b, m):
            out.append((name, a, off + BASE, n, "near"))
            hit += 1
        else:
            out.append((name, a, 0, n, "none"))
            miss += 1
        continue
    anchor = bytes(b[s : s + l])
    cands = []
    p = dst.find(anchor)
    while p >= 0 and len(cands) < 4000:
        if same(p - s, b, m):
            cands.append(p - s)
        p = dst.find(anchor, p + 1)
    if not cands:
        out.append((name, a, 0, n, "none"))
        miss += 1
        continue
    want = a - BASE + delta
    c = min(cands, key=lambda x: abs(x - want))
    kind = "unique" if len(cands) == 1 else "nearest%d" % len(cands)
    if len(cands) == 1 or abs(c - want) < 0x400:
        delta = c - (a - BASE)
    if len(cands) > 1:
        amb += 1
    else:
        hit += 1
    out.append((name, a, c + BASE, n, kind))
# second pass: a function with no anchor, or none found, tried at the deltas of its matched neighbours on both sides
for i, (name, a, c, n, k) in enumerate(out):
    if k != "none":
        continue
    b = src[a - BASE : a - BASE + n]
    m = mask(b)
    ds = set()
    for j in (range(i - 1, max(-1, i - 8), -1), range(i + 1, min(len(out), i + 8))):
        for q in j:
            if out[q][4] in ("unique", "near"):
                ds.add(out[q][2] - out[q][1])
                break
    for d in ds:
        if same(a - BASE + d, b, m):
            out[i] = (name, a, a + d, n, "neighbour")
            miss -= 1
            hit += 1
            break
with open(outp, "w") as f:
    f.write("# name\t2.2.4 address\tmatched address\tbytes\thow\n")
    for name, a, c, n, k in out:
        f.write("%s\t%08x\t%08x\t%d\t%s\n" % (name, a, c, n, k))
print("functions", len(funcs), "unique/near", hit, "ambiguous", amb, "unmatched", miss)
