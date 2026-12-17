import zlib, json, sys, os, re

src, start, out = sys.argv[1], int(sys.argv[2]), sys.argv[3]
os.makedirs(out, exist_ok=True)
d = open(src, "rb").read()


def z(p):
    do = zlib.decompressobj()
    try:
        o = do.decompress(d[p : p + (2 << 20)])
    except Exception:
        return None
    if not do.eof:
        return None
    return o, len(d[p : p + (2 << 20)]) - len(do.unused_data)


r = z(start)
recs = [(start, "z", r[0])]
pos = start + r[1]
hdr = re.compile(rb"[\x00\xff]\x00", re.S)
while pos < len(d):
    if len(d) - pos <= 9:
        print("TRAILER", d[pos:].hex())
        break
    flag = d[pos]
    if flag not in (0, 0xFF) or d[pos + 1] != 0:
        print("BAD", pos, d[pos : pos + 32].hex(), len(recs))
        break
    prev = int.from_bytes(d[pos + 2 : pos + 5], "big")
    p = pos + 9
    if prev != len(recs[-1][2]):
        print("sizemismatch", pos, prev, len(recs[-1][2]))
    r = z(p) if d[p] == 0x78 else None
    if r:
        recs.append((pos, "z", r[0]))
        pos = p + r[1]
        continue
    q = p
    while True:
        m = hdr.search(d, q + 1)
        if not m:
            q = len(d)
            break
        q = m.start()
        if int.from_bytes(d[q + 2 : q + 5], "big") == q - p:
            break
    recs.append((pos, "r", d[p:q]))
    pos = q
print(len(recs), pos, len(d))
idx = []
for i, (p, k, o) in enumerate(recs):
    open(f"{out}/{i:06d}.bin", "wb").write(o)
    idx.append((i, p, k, len(o)))
json.dump(idx, open(out + "/index.json", "w"))
