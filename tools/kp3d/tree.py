import re, json

d = open("Archive.plist", "rb").read()
toks = []
i = 0
# strings: 0x97 0x98 <len> <bytes>  (len as 1 byte if <0x80 else 0x81 + 2 LE)
for m in re.finditer(rb"\x97\x98", d):
    p = m.end()
    b = d[p]
    if b == 0x81:
        n = int.from_bytes(d[p + 1 : p + 3], "little")
        q = p + 3
    elif b < 0x80:
        n = b
        q = p + 1
    else:
        continue
    toks.append((m.start(), d[q : q + n].decode("utf-8", "replace")))
json.dump(toks, open("toks.json", "w"))
print(len(toks))
ent = []
for k, (off, s) in enumerate(toks):
    if s.startswith("Contents"):
        ent.append((off, s, [t for _, t in toks[k + 1 : k + 8]]))
for e in ent[:3]:
    print(e)
for e in ent[3:40]:
    print(e[1], "|", e[2][:4])

toks = [(o, s) for o, s in toks]
starts = [k for k, (o, s) in enumerate(toks) if s.startswith("Contents") and o >= 8423]
# an entry's own path token = first occurrence; subsequent repeats of path (rare) ignored
ents = []
seen = set()
for a, k in enumerate(starts):
    o, s = toks[k]
    if s in seen:
        continue
    seen.add(s)
    end = starts[a + 1] if a + 1 < len(starts) else len(toks)
    body = [t for _, t in toks[k + 1 : end]]
    if "SymLinkData" in body:
        ty = "link"
        tgt = body[body.index("SymLinkData") + 1]
    elif "Forks" in body:
        ty = "file"
        tgt = None
    else:
        ty = "dir"
        tgt = None
    ents.append({"path": s, "type": ty, "target": tgt, "off": o})
json.dump(ents, open("tree.json", "w"), indent=0)
import collections

print(collections.Counter(e["type"] for e in ents))
