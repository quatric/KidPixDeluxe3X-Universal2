import zlib, sys, os, json

src, out = sys.argv[1], sys.argv[2]
data = open(src, "rb").read()


def z(p):
    d = zlib.decompressobj()
    try:
        o = d.decompress(data[p : p + (2 << 20)])
    except Exception:
        return None
    if not d.eof:
        return None
    return o, len(data[p : p + (2 << 20)]) - len(d.unused_data)


o, l = z(0)
recs = [(0, "z", o)]
pos = l
while pos < len(data):
    if data[pos] != 0xFF or data[pos + 1] != 0:
        print("BAD", pos, data[pos : pos + 24].hex(), len(recs))
        break
    prev = int.from_bytes(data[pos + 2 : pos + 5], "big")
    p = pos + 9
    assert prev == len(recs[-1][2]), (pos, prev, len(recs[-1][2]))
    r = z(p)
    if r:
        recs.append((pos, "z", r[0]))
        pos = p + r[1]
        continue
    # raw: find next header whose prev-size == distance
    q = p
    while True:
        q = data.find(b"\xff\x00", q + 1)
        if q < 0:
            q = len(data)
            break
        if int.from_bytes(data[q + 2 : q + 5], "big") == q - p:
            break
    recs.append((pos, "r", data[p:q]))
    pos = q
print(len(recs), "records, end", pos, len(data))
idx = []
for i, (p, k, o) in enumerate(recs):
    open(f"{out}/{i:06d}.bin", "wb").write(o)
    idx.append((i, p, k, len(o)))
json.dump(idx, open(out + "/index.json", "w"))
