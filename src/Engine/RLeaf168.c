#include "RLeaf168.h"

void RCreateMediaItem(const RGuest70 *g, uint32_t owner, uint32_t src, int16_t flag, uint32_t scratch, RCall8 alloc,
                      RCall8 ctor, RVcall75 vcall, RCall8 sizeFor, RCallPair151 pair, RCall8 setSize, RCall8 append,
                      RCall8 select)
{
    uint32_t lo = 0, hi = 0;
    uint32_t obj = alloc(0x24, 0, 0, 0, 0, 0, 0, 0);
    ctor(obj, src, owner, 0, 0, 0, 0, 0);
    uint32_t kind = g->rd32(src + 8);
    if (kind == 0x744d4f56 || kind == 0x74424d50 || kind == 0x744d424d) {
        lo = g->rd32(src + 0x20);
        hi = g->rd32(src + 0x24);
    } else if (kind == 0x74545854) {
        uint32_t t = g->rd32(src + 0x48);
        lo = g->rd32(t + 0xfa68);
        hi = g->rd32(t + 0xfa6c);
    } else if (kind == 0x74334441 || kind == 0x74535746 || kind == 0x74535741) {
        uint32_t a = vcall(src, 0x1c, 0, 0, 0, 0, 0);
        uint32_t b = sizeFor(1, 0, 0, 0, 0, 0, 0, 0);
        uint64_t r = pair(b, a, 0, 0);
        lo = (uint32_t)r;
        hi = (uint32_t)(r >> 32);
    }
    g->wr32(scratch, lo);
    g->wr32(scratch + 4, hi);
    g->wr32(scratch + 8, obj);
    setSize(obj, scratch, flag == 0, 0, 0, 0, 0, 0);
    append(owner + 0x74, scratch + 8, 0, 0, 0, 0, 0, 0);
    if (flag != 0) {
        int32_t n = ((int32_t)(g->rd32(owner + 0x78) - g->rd32(owner + 0x74)) >> 2) - 1;
        select(owner, (uint32_t)(int32_t)(int16_t)n, 0, 0, 0, 0, 0, 0);
    }
}

uint32_t RSaveChunkGroup(const RGuest70 *g, uint32_t self, uint32_t container, uint32_t scratch,
                         RAssertFail127 assertFail, RCall8 count, RCall8 mallocF, RCall8 getKeys, RCall8 freeF,
                         RCall8 err, RCall8 write)
{
    uint32_t result = 0;
    if (container == 0) assertFail(self, 0x100);
    uint32_t dict = g->rd32(self + 12);
    uint32_t n = count(dict, 0, 0, 0, 0, 0, 0, 0);
    if (n == 0) return 0;
    uint32_t buf = mallocF(n * 4, 0, 0, 0, 0, 0, 0, 0);
    if (buf == 0) return err(3, 0, 0, 0, 0, 0, 0, 0);
    getKeys(dict, buf, 0, 0, 0, 0, 0, 0);
    for (uint32_t i = 1; i < n; i++) {
        uint32_t k = g->rd32(buf + i * 4), j = i;
        while (j > 0 && g->rd32(buf + (j - 1) * 4) > k) {
            g->wr32(buf + j * 4, g->rd32(buf + (j - 1) * 4));
            j--;
        }
        g->wr32(buf + j * 4, k);
    }
    g->wr32(scratch, g->rd32(self + 4));
    g->wr32(scratch + 4, g->rd32(self + 8));
    g->wr32(scratch + 8, dict);
    g->wr32(scratch + 12, container);
    for (uint32_t i = 0; i != n; i++)
        if (write(scratch, buf + i * 4, i, 0, 0, 0, 0, 0) != 0) break;
    freeF(buf, 0, 0, 0, 0, 0, 0, 0);
    return result;
}
