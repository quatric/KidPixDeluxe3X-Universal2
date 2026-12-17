"""Maps C++ classes of a stripped i386 Mach-O to their vtables using RTTI.

For each class name in the type_info name strings, finds the type_info object
(a pointer to the name at offset 4), then the vtable (the word before the first
virtual slot points at the type_info), and lists the vtable's function pointers.
Usage: vtables.py <thin i386 binary> <decomp index.tsv> [class substring]
"""

import struct, sys, re


def segments(d):
    ncmds = struct.unpack_from("<I", d, 16)[0]
    off, segs = 28, []
    for _ in range(ncmds):
        cmd, size = struct.unpack_from("<II", d, off)
        if cmd == 1:  # LC_SEGMENT
            name = d[off + 8 : off + 24].split(b"\0")[0].decode()
            vmaddr, vmsize, fileoff, filesize = struct.unpack_from("<IIII", d, off + 24)
            segs.append((name, vmaddr, vmsize, fileoff, filesize))
        off += size
    return segs


def main():
    path, index = sys.argv[1], sys.argv[2]
    want = sys.argv[3] if len(sys.argv) > 3 else ""
    d = open(path, "rb").read()
    segs = segments(d)

    def v2f(v):
        for _, va, vs, fo, fs in segs:
            if va <= v < va + vs and v - va < fs:
                return fo + v - va
        return None

    def f2v(f):
        for _, va, vs, fo, fs in segs:
            if fo <= f < fo + fs:
                return va + f - fo
        return None

    funcs = {}
    for line in open(index):
        p = line.rstrip("\n").split("\t")
        funcs[int(p[0], 16)] = p[2]
    # type_info name strings: N<len><name>...E or <len><name>
    names = {}
    for m in re.finditer(rb"(?:N(?:\d+[A-Za-z_][A-Za-z0-9_]*)+E|\d+[A-Za-z_][A-Za-z0-9_]*)\x00", d):
        s = m.group(0)[:-1].decode()
        body = s[1:-1] if s.startswith("N") and s.endswith("E") else s
        i, parts = 0, []
        while i < len(body) and body[i].isdigit():
            j = i
            while j < len(body) and body[j].isdigit():
                j += 1
            n = int(body[i:j])
            parts.append(body[j : j + n])
            i = j + n
        if parts and i == len(body):
            v = f2v(m.start())
            if v is not None:
                names[v] = "::".join(parts)
    # find type_info objects: word at +4 is the name's address
    typeinfo = {}
    for seg in segs:
        if seg[0] not in ("__DATA", "__TEXT"):
            continue
        _, va, vs, fo, fs = seg
        for o in range(fo, fo + fs - 7, 4):
            ptr = struct.unpack_from("<I", d, o + 4)[0]
            if ptr in names:
                typeinfo.setdefault(f2v(o), names[ptr])
    # vtables: a word equal to a type_info address, followed by function pointers
    out = {}
    for seg in segs:
        if seg[0] != "__DATA":
            continue
        _, va, vs, fo, fs = seg
        for o in range(fo, fo + fs - 7, 4):
            w = struct.unpack_from("<I", d, o)[0]
            if w in typeinfo:
                slots = []
                k = o + 4
                while k + 4 <= fo + fs:
                    f = struct.unpack_from("<I", d, k)[0]
                    if f in funcs or (v2f(f) is not None and 0x1000 <= f < 0x10000000 and segs[0][1] <= f):
                        slots.append(f)
                        k += 4
                    else:
                        break
                if slots:
                    out.setdefault(typeinfo[w], (f2v(o + 4), slots))
    for name in sorted(out):
        if want in name:
            addr, slots = out[name]
            print("%s  vtable %#x  %d slots" % (name, addr, len(slots)))
            for i, f in enumerate(slots):
                print("   %2d %#x %s" % (i, f, funcs.get(f, "?")))


main()
