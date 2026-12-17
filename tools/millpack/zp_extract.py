import zlib, sys, re, os

zp, listing, out = sys.argv[1], sys.argv[2], sys.argv[3]
os.makedirs(out, exist_ok=True)
data = open(zp, "rb").read()
files = []
for line in open(listing):
    m = re.match(r"(\S+) entry=.* size=(\d+)", line)
    if m:
        files.append([m.group(1), int(m.group(2)), []])
        continue
    m = re.match(r"  (\d+) (\d+)", line)
    if m:
        files[-1][2].append((int(m.group(1)), int(m.group(2))))
for k, size, segs in files:
    buf = bytearray()
    kinds = ""
    for o, l in segs:
        s = data[o : o + l]
        try:
            d = zlib.decompressobj()
            x = d.decompress(s)
            if not d.eof:
                raise Exception
            buf += x
            kinds += "z"
        except Exception:
            buf += s[:-9]
            kinds += "r"
    ok = len(buf) == size
    open(f"{out}/{k}.bin", "wb").write(buf)
    print(k, size, len(buf), "OK" if ok else "MISMATCH", kinds, bytes(buf[:12]))
