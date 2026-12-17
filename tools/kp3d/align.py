import json, re

ents = json.load(open("tree2.json"))
fl = [e["path"] for e in ents if e["type"] == "file"]


# logical files: Archive.zp part (records 0..57) + KPS3 part
def logical(base, idx, lo=None, hi=None):
    out = []
    cur = None
    for i, p, k, n in idx:
        if lo is not None and not (lo <= i <= hi):
            continue
        b = open(f"{base}/{i:06d}.bin", "rb").read()
        if cur is None:
            cur = [[i], bytearray(b)]
        else:
            cur[0].append(i)
            cur[1] += b
        if n != 1048576:
            out.append(cur)
            cur = None
    if cur:
        out.append(cur)
    return out


A = logical("records", json.load(open("records/index.json")), 0, 57)
B = logical("app_records", json.load(open("app_records/index.json")))
L = [("zp", x[0][0], bytes(x[1])) for x in A] + [("kps", x[0][0], bytes(x[1])) for x in B]


def kind(b):
    if b[:4] == b"\xca\xfe\xba\xbe":
        return "fat"
    if b[:5] == b"<?xml":
        return "xml"
    if b[:4] == b"\x89PNG":
        return "png"
    if b[:2] in (b"MM", b"II"):
        return "tiff"
    if b[:4] == b"icns":
        return "icns"
    if b[:4] == b"MHWK":
        return "mhwk"
    if b[:4] == b"%PDF":
        return "pdf"
    if b[:2] == b"\xfe\xff":
        return "str16"
    if b[:8] == b"bplist00":
        return "bplist"
    return "oth"


def expect(p):
    e = p.rsplit(".", 1)[-1].lower() if "." in p.rsplit("/", 1)[-1] else ""
    return e


import sys

n = min(len(fl), len(L))
bad = 0
for i in range(n):
    p = fl[i]
    k = kind(L[i][2])
    e = expect(p)
    ok = {
        "icns": "icns",
        "tiff": "tiff",
        "tif": "tiff",
        "png": "png",
        "pdf": "pdf",
        "plist": "xml bplist",
        "xml": "xml",
        "nib": "",
    }.get(e)
    if ok is not None and ok and k not in ok.split():
        print("MISMATCH", i, p[-70:], k, L[i][0], L[i][1], len(L[i][2]))
        bad += 1
        if bad > 6:
            break
print(len(fl), len(L))
print("----")
for i in range(0, 52):
    print(i, fl[i][-75:], "|", kind(L[i][2]), len(L[i][2]))
