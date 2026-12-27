#include "RLeaf115.h"

static uint32_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}

void RClearOwnedTree(const RGuest70 *g, uint32_t p, RCall8 next, RCall8 fin, RCall8 del, RCall8 erase)
{
    uint32_t n = g->rd32(p + 0x21c);
    for (; n != p + 0x214; n = next(n, 0, 0, 0, 0, 0, 0, 0)) {
        uint32_t obj = g->rd32(n + 0x10);
        if (obj != 0) {
            fin(obj, 0, 0, 0, 0, 0, 0, 0);
            del(obj, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    erase(p + 0x210, g->rd32(p + 0x218), 0, 0, 0, 0, 0, 0);
    g->wr32(p + 0x21c, n);
    g->wr32(p + 0x218, 0);
    g->wr32(p + 0x220, n);
    g->wr32(p + 0x224, 0);
    g->wr16(p + 0x20c, 0);
}

void RFillBoundsRect(const RGuest70 *g, uint32_t p, RCall8 save, RVcall75 vc,
                     void (*fill)(uint32_t, float, float, float, float), RCall8 restore)
{
    uint32_t ctx = g->rd32(p + 0x30), o = g->rd32(p + 4);
    if (ctx == 0 || rb(g, o + 7) == 0) return;
    save(ctx, 0, 0, 0, 0, 0, 0, 0);
    uint32_t b = g->rd32(g->rd32(o) + 0x14);
    int32_t x0 = (int32_t)g->rd32(b + 0x1c), y0 = (int32_t)g->rd32(b + 0x20), x1 = (int32_t)g->rd32(b + 0x24),
            y1 = (int32_t)g->rd32(b + 0x28);
    vc(p, 0x40, g->rd32(o + 4), 0, 0, 0, 0);
    fill(ctx, (float)x0, (float)y0, (float)(x1 - x0), (float)(y1 - y0));
    restore(0, 0, 0, 0, 0, 0, 0, 0);
}
