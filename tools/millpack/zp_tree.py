# Rebuilds what a Mill installer's YAPackTask tasks install, from Archive.zp and the JSON that zplist_json writes:
# directories, regular files (each fork's segments: zlib streams, or stored data with a 9-byte trailer) and symlinks.
# usage: python3 -I zp_tree.py Archive.zp zplist.json <out folder>
import json, os, sys, zlib

zp, listing, out = sys.argv[1:4]
data = open(zp, "rb").read()
j = json.load(open(listing))
props = j["YAAllObjectsPropertiesKey"]
bad = 0


def seg(o, l):
    s = data[o : o + l]
    d = zlib.decompressobj()
    try:
        x = d.decompress(s)
        if d.eof:
            return x
    except zlib.error:
        pass
    return s[:-9]


for t in j["YAAllTasksRepresentationsKey"]:
    if t.get("PluginClassName") != "YAPackTask":
        continue
    key = t["PluginClassProperties"]["YAPluginClassUniquieKey"]
    base = os.path.join(out, t["kInstallSubpathKey"])
    if key not in props:
        continue  # an empty task (an updater's folder with nothing in it)
    for f in props[key]["FilesList"]:
        p = os.path.join(base, f["EntryPath"]) if f["EntryPath"] else base
        a = f["Attributes"]
        ty = a.get("NSFileType")
        if ty == "NSFileTypeDirectory":
            os.makedirs(p, exist_ok=True)
            continue
        os.makedirs(os.path.dirname(p), exist_ok=True)
        if ty == "NSFileTypeSymbolicLink":
            if os.path.lexists(p):
                os.remove(p)
            os.symlink(f["SymLinkData"], p)
            continue
        buf = b""
        rsrc = b""
        for fk in f.get("Forks", []):
            b = b"".join(seg(int(s["OffsLO"]), int(s["Length"])) for s in fk["Segments"])
            if fk["ForkName"]:
                rsrc += b
            else:
                buf += b
        open(p, "wb").write(buf)
        if rsrc:
            open(p + "/..namedfork/rsrc", "wb").write(rsrc)
        if "NSFilePosixPermissions" in a:
            os.chmod(p, a["NSFilePosixPermissions"] & 0o777)
        if len(buf) != int(a.get("NSFileSize", len(buf))):
            bad += 1
            print("SIZE", p, a.get("NSFileSize"), len(buf))
print("done,", bad, "size mismatches")
