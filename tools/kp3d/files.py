import json, hashlib, plistlib, base64, sys

base = "app_records"
idx = json.load(open(base + "/index.json"))
files = []
cur = None
for i, p, k, n in idx:
    b = open(f"{base}/{i:06d}.bin", "rb").read()
    if cur is None:
        cur = [[i], bytearray(b)]
    else:
        cur[0].append(i)
        cur[1] += b
    if n != 1048576:
        files.append(cur)
        cur = None
if cur:
    files.append(cur)
print(len(files), "logical files")
crs = []
hashmap = {}
for fi, (ids, b) in enumerate(files):
    if b[:5] == b"<?xml" and b"<key>files</key>" in b[:400]:
        try:
            pl = plistlib.loads(bytes(b))
        except Exception as e:
            print("plist fail", fi, e)
            continue
        crs.append(fi)
        for key in ("files", "files2"):
            for path, v in pl.get(key, {}).items():
                h = v if isinstance(v, bytes) else v.get("hash") if isinstance(v, dict) else None
                if h and key == "files":
                    hashmap.setdefault(h.hex() if key == "files" else "", []).append((fi, path))
print("CodeResources at", crs)
out = []
for fi, (ids, b) in enumerate(files):
    h = hashlib.sha1(b).hexdigest()
    m = hashmap.get(h)
    out.append((fi, ids[0], len(b), m[0] if m else None))
json.dump(
    {"files": [(fi, ids, len(b)) for fi, (ids, b) in enumerate(files)], "matches": out, "cr": crs},
    open("files.json", "w"),
)
for fi, i0, n, m in out:
    print(fi, i0, n, m)
