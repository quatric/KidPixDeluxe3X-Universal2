#include "RLeaf169.h"

void RRefreshItemAttach(const RGuest70 *g, uint32_t p, uint32_t scratch, RCall8 getInst, RCall8 lookup, RCall8 make,
                        RCall8 wrap, RCall8 attach, RCall8 release, RCall8 discard, RCallPair151 layout, RCall8 apply)
{
    g->wr32(scratch, 0);
    uint32_t inst = getInst(0, 0, 0, 0, 0, 0, 0, 0);
    lookup(g->rd32(inst + 8), g->rd32(p + 0xc), (uint32_t)(int32_t)(int16_t)g->rd16(p + 0x10), scratch, 0, 0, 0, 0);
    uint32_t rec = g->rd32(scratch);
    if (rec == 0) return;
    uint32_t old = g->rd32(p + 0x14);
    uint32_t v = wrap(make(g->rd32(p + 8), rec, 0, 0, 0, 0, 0, 0), 0, 0, 0, 0, 0, 0, 0);
    g->wr32(p + 0x14, v);
    uint32_t oldPos = g->rd32(p + 0x18);
    uint32_t a = g->rd32(rec + 0x20), b = g->rd32(rec + 0x24);
    int32_t hi = (((int32_t)a >> 16) + ((int32_t)b >> 16)) / 2;
    int32_t lo = ((int32_t)(int16_t)a + (int32_t)(int16_t)b) / 2;
    g->wr32(p + 0x18, ((uint32_t)hi << 16) | ((uint32_t)lo & 0xffff));
    attach(g->rd32(p + 8), rec, old, 0, 0, 0, 0, 0);
    if (old != 0) {
        release(old, 0, 0, 0, 0, 0, 0, 0);
        discard(old, 0, 0, 0, 0, 0, 0, 0);
    }
    g->wr16(scratch + 4, 0);
    g->wr16(scratch + 6, 0);
    uint64_t r = layout(g->rd32(rec + 0x20), g->rd32(rec + 0x24), oldPos, scratch + 4);
    apply(rec, (uint32_t)r, (uint32_t)(r >> 32), 0, 0, 0, 0, 0);
}

int RCondTimedWait(const RGuest70 *g, uint32_t p, uint32_t lo, uint32_t hi, uint32_t scratch, RCall8 self, RCall8 equal,
                   RCall8 timedWait, RCall8 fail)
{
    uint32_t owner = g->rd32(p + 8);
    uint32_t me = self(0, 0, 0, 0, 0, 0, 0, 0);
    if (equal(me, owner, 0, 0, 0, 0, 0, 0) == 0) {
        fail(1, 0, 0, 0, 0, 0, 0, 0);
        return 0;
    }
    if (hi == 0 && lo < 0x3b9aca01) {
        g->wr32(scratch, 0);
        g->wr32(scratch + 4, lo);
    } else {
        uint64_t ns = ((uint64_t)hi << 32) | lo;
        g->wr32(scratch, (uint32_t)(ns / 1000000000u));
        g->wr32(scratch + 4, (uint32_t)(ns % 1000000000u));
    }
    g->wr32(p + 8, 0);
    uint32_t code = timedWait(p + 0x38, p + 0xc, scratch, 0, 0, 0, 0, 0);
    if (code == 0x3c || code == 0) {
        g->wr32(p + 8, self(0, 0, 0, 0, 0, 0, 0, 0));
        return code == 0x3c;
    }
    fail(code, 0, 0, 0, 0, 0, 0, 0);
    return 0;
}
