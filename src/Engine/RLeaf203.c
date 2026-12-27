#include "RLeaf203.h"

static uint32_t pack(int16_t x, int16_t y)
{
    return (uint32_t)(uint16_t)x | ((uint32_t)(uint16_t)y << 16);
}

void RPlaceCenteredItem(const RGuest70 *g, uint32_t self, uint32_t doc, uint32_t obj, uint32_t userRect, uint32_t rect,
                        RCall8 cast, RCall8 typeFor, RCall8 make, RCall8 accept, RCall8 lookup, RCall8 attach,
                        RCall8 finish)
{
    if (obj == 0) return;
    uint32_t c = cast(obj, 0, 0, 0, 0, 0, 0, 0);
    if (c == 0) return;
    uint32_t item = g->rd32(c + 0x14);
    if (userRect == 0) {
        uint32_t tl = g->rd32(self + 0x6c), br = g->rd32(self + 0x70);
        uint32_t it = g->rd32(item + 0x20), ib = g->rd32(item + 0x24);
        int16_t w = (int16_t)ib - (int16_t)it;
        int16_t h = (int16_t)(ib >> 16) - (int16_t)(it >> 16);
        int16_t x0 = (int16_t)tl, y0 = (int16_t)(tl >> 16);
        int16_t x = (int16_t)(x0 + (int16_t)(((int32_t)(int16_t)((int16_t)br - x0) - w) / 2));
        int16_t y = (int16_t)(y0 + (int16_t)(((int32_t)(int16_t)((int16_t)(br >> 16) - y0) - h) / 2));
        g->wr32(rect, pack(x, y));
        g->wr32(rect + 4, pack((int16_t)(x + w), (int16_t)(y + h)));
    } else {
        g->wr32(rect, g->rd32(userRect));
        g->wr32(rect + 4, g->rd32(userRect + 4));
    }
    uint32_t ty = typeFor(g->rd32(doc + 8), g->rd32(item + 8), 0, 0, 0, 0, 0, 0);
    uint32_t o = make((uint32_t)(int32_t)(int16_t)g->rd16(item + 0xc), g->rd32(item + 8), rect, 0, item, doc, 0, 0);
    if (o == 0) return;
    g->wr16(o + 0xc, (int16_t)ty);
    uint32_t ok = accept(item, o, g->rd32(rect), g->rd32(rect + 4), doc, 0, 0, 0);
    if ((int16_t)ok == 0) return;
    uint32_t follow = g->rd32(c + 0x18);
    if (follow != 0) {
        uint32_t l = lookup(g->rd32(doc + 8), 0, 0, 0, 0, 0, 0, 0);
        if (l != 0) attach(l, o, follow, 0, 0, 0, 0, 0);
    }
    finish(self, o, 0, 0, 0, 0, 0, 0);
}

void RPaletteWindowDestroy(const RGuest70 *g, uint32_t self, uint32_t v0, uint32_t v2, uint32_t v7,
                           uint32_t defaultPair, const RPaletteTeardownOps *ops)
{
    g->wr32(self, v0);
    g->wr32(self + 8, v2);
    g->wr32(self + 0x1c, v7);
    uint32_t inner = g->rd32(self + 0x64);
    if (inner != 0) {
        ops->releaseObj(inner, 0, 0, 0, 0, 0, 0, 0);
        g->wr32(self + 0x64, 0);
    }
    if (g->rd32(self + 0x220) != 0) g->wr32(self + 0x220, 0);
    g->wr32(self + 0x210, 0);
    g->wr32(self + 0x214, 0);
    g->wr32(self + 0x218, 0);
    g->wr16(self + 0x6c, 0);
    g->wr16(self + 0x70, 0);
    g->wr32(self + 0x78, 0);
    uint32_t arr = g->rd32(self + 0x20c);
    if (arr != 0) {
        ops->releaseInner(self, 0x1c, 0, 0, 0, 0, 0, 0);
        for (uint32_t i = 0; i != 0x20; i++) {
            if (g->rd32(arr + i * 4) != 0) {
                ops->freeSlot(g->rd32(self + (i + 99) * 4), 0, 0, 0, 0, 0, 0, 0);
                g->wr32(arr + i * 4, 0);
            }
            uint32_t lo = g->rd32(self + (i * 2 + 0x23) * 4), hi = g->rd32(self + (i * 2 + 0x24) * 4);
            if ((int16_t)ops->checkPair(lo, hi, 0, 0, 0, 0, 0, 0) != 0) {
                ops->disposePair(lo, hi, 1, 0, 0, 0, 0, 0);
                g->wr32(self + (i * 2 + 0x23) * 4, g->rd32(defaultPair));
                g->wr32(self + (i * 2 + 0x24) * 4, g->rd32(defaultPair + 4));
            }
        }
        if (g->rd32(self + 0x20c) != 0) ops->freeArray(g->rd32(self + 0x20c), 0, 0, 0, 0, 0, 0, 0);
        g->wr32(self + 0x20c, 0);
    }
    ops->tail1(self, 0, 0, 0, 0, 0, 0, 0);
    ops->tail2(self + 0x50, 0, 0, 0, 0, 0, 0, 0);
    ops->tail3(self + 0x50, 0, 0, 0, 0, 0, 0, 0);
    ops->tail4(self + 0x1c, 0, 0, 0, 0, 0, 0, 0);
    ops->tail5(self + 8, 0, 0, 0, 0, 0, 0, 0);
    ops->tail6(self, 0, 0, 0, 0, 0, 0, 0);
    ops->freeSelf(self, 0, 0, 0, 0, 0, 0, 0);
}
