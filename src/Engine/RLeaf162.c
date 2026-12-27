#include "RLeaf162.h"

static int16_t ld(const RGuest70 *g, uint32_t a)
{
    return (int16_t)g->rd16(a);
}

uint64_t RPathBoundsCached(const RGuest70 *g, uint32_t p, RCall8 isEmpty, RPathBounds162 bounds)
{
    if (ld(g, p + 0x14) == 0) {
        uint32_t path = g->rd32(p + 4);
        if (path == 0 || (uint8_t)isEmpty(path, 0, 0, 0, 0, 0, 0, 0) != 0) {
            g->wr16(p + 0x12, 0);
            g->wr16(p + 0x10, 0);
            g->wr16(p + 0xe, 0);
            g->wr16(p + 0xc, 0);
        } else {
            double r[4];
            bounds(path, r);
            int16_t maxY = (int16_t)(int32_t)(r[1] + r[3]), maxX = (int16_t)(int32_t)(r[0] + r[2]);
            int16_t minY = (int16_t)(int32_t)r[1], minX = (int16_t)(int32_t)r[0];
            g->wr16(p + 0x12, (int16_t)(maxY + ld(g, p + 10)));
            g->wr16(p + 0x10, (int16_t)(maxX + ld(g, p + 8)));
            g->wr16(p + 0xe, (int16_t)(minY + ld(g, p + 10)));
            int16_t w = (int16_t)(ld(g, p + 0x18) * 2 + ld(g, p + 0x16));
            g->wr16(p + 0xc, (int16_t)(minX + ld(g, p + 8) - w));
            g->wr16(p + 0x10, (int16_t)(ld(g, p + 0x10) + w));
            g->wr16(p + 0xe, (int16_t)(ld(g, p + 0xe) - w));
            g->wr16(p + 0x12, (int16_t)(ld(g, p + 0x12) + w));
        }
        g->wr16(p + 0x14, 1);
    }
    return (uint64_t)g->rd32(p + 0xc) | ((uint64_t)g->rd32(p + 0x10) << 32);
}

void RDestroyOwner(const RGuest70 *g, uint32_t p, uint32_t vtbl, uint32_t scratch, RCall8 nameOf, RCall8 conv,
                   RCall8 release, RCall8 drop, RCall8 current, RVcall75 vcall, RCall8 disposeRes, RCall8 freeObj,
                   RCall8 base, RCall8 freeH, RCall8 deleteP)
{
    g->wr32(p, vtbl);
    if (ld(g, p + 0xc) != 0) {
        uint32_t name = nameOf(g->rd32(p + 8), 0, 0, 0, 0, 0, 0, 0);
        conv(scratch, name, 0, 0x8000100, 1, 0, 0, 0);
        release(scratch, 0, 0, 0, 0, 0, 0, 0);
        drop(scratch, 0, 0, 0, 0, 0, 0, 0);
    }
    if (g->rd32(p + 0x14) != 0) {
        uint32_t obj = current(0, 0, 0, 0, 0, 0, 0, 0);
        vcall(obj, 0x10, 0, 0, 0, 0, 0);
        disposeRes(g->rd32(p + 0x10), 0, 0, 0, 0, 0, 0, 0);
        g->wr32(p + 0x14, 0);
    }
    g->wr32(p + 0x10, 0);
    if (g->rd32(p + 0x18) != 0) {
        freeObj(g->rd32(p + 0x18), 0, 0, 0, 0, 0, 0, 0);
        g->wr32(p + 0x18, 0);
    }
    if (g->rd32(p + 0x1c) != 0) {
        freeObj(g->rd32(p + 0x1c), 0, 0, 0, 0, 0, 0, 0);
        g->wr32(p + 0x1c, 0);
    }
    for (uint32_t i = 0; i != 0xe; i++) {
        uint32_t c = g->rd32(p + (i + 0x29) * 4);
        if (c == 0) continue;
        if (ld(g, c + 0xc) != 0) {
            vcall(c, 0x18, 0, 0, 0, 0, 0);
            c = g->rd32(p + (i + 0x29) * 4);
            if (c == 0) continue;
        }
        vcall(c, 4, 0, 0, 0, 0, 0);
    }
    base(p, 0, 0, 0, 0, 0, 0, 0);
    if (g->rd32(p + 0x7c) != 0) freeH(g->rd32(p + 0x7c), 0, 0, 0, 0, 0, 0, 0);
    deleteP(p, 0, 0, 0, 0, 0, 0, 0);
}
