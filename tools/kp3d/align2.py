import json, os, re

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


fl2 = [p for p in fl if p != "Contents/PkgInfo"]
print(len(fl2), len(L))
bad = 0
for i in range(min(len(fl2), len(L))):
    p = fl2[i]
    k = kind(L[i][2])
    e = expect(p)
    ok = {
        "icns": "icns",
        "tiff": "tiff",
        "tif": "tiff",
        "png": "png",
        "pdf": "pdf",
        "plist": "xml bplist oth",
        "xml": "xml",
        "mhwk": "mhwk",
    }.get(e)
    if ok and k not in ok.split():
        print("MISMATCH", i, p[-80:], k, len(L[i][2]))
        bad += 1
        if bad > 8:
            break
print("---tail")
for i in range(len(fl2) - 8, len(L)):
    print(i, (fl2[i] if i < len(fl2) else "-")[-60:], kind(L[i][2]), len(L[i][2]), L[i][1])
import os, re

root = os.path.join(os.path.dirname(os.path.abspath(__file__)), "../../../kidpix3d-work/orig/Kid Pix 3D.app")
ents = json.load(open("tree2.json"))
j = 0
nfiles = 0
extra = [
    "Contents/Resources/AdminGlobalDefaults.plist",
    "Contents/Resources/AdminUserDefaults.plist",
    "Contents/Resources/Application.icns",
    "Contents/Resources/Library.icns",
    "Contents/Resources/Page Document.icns",
    "Contents/Resources/Project Document.icns",
    "Contents/Resources/Template.icns",
]
for e in ents:
    p = e["path"]
    full = os.path.join(root, p)
    if e["type"] == "dir":
        os.makedirs(full, exist_ok=True)
for e in ents:
    p = e["path"]
    full = os.path.join(root, p)
    if e["type"] in ("link?", "link"):
        if p.endswith("/Versions/Current"):
            tgt = None
        continue
for e in ents:
    p = e["path"]
    full = os.path.join(root, p)
    if e["type"] != "file":
        continue
    os.makedirs(os.path.dirname(full), exist_ok=True)
    if p == "Contents/PkgInfo":
        open(full, "wb").write(b"APPL????")
        continue
    open(full, "wb").write(L[j][2])
    j += 1
    nfiles += 1
    if L[j - 1][2][:4] in (b"\\xca\\xfe\\xba\\xbe",):
        os.chmod(full, 0o755)
for q, pth in zip(range(j, j + 7), extra):
    full = os.path.join(root, pth)
    os.makedirs(os.path.dirname(full), exist_ok=True)
    open(full, "wb").write(L[q][2])
print("wrote", nfiles, "used L up to", j + 7, "of", len(L))
# symlinks
for e in ents:
    p = e["path"]
    if e["type"] in ("link?",):
        full = os.path.join(root, p)
        m = re.match(r"(.*\.framework)/(.*)$", p)
        if p.endswith("/Versions/Current"):
            t = None
            vdir = os.path.join(root, os.path.dirname(p))
            vs = [x for x in os.listdir(vdir) if x != "Current"]
            t = vs[0]
        else:
            t = "Versions/Current/" + m.group(2)
        if os.path.lexists(full):
            os.remove(full)
        os.symlink(t, full)
