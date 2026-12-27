#include "RLeaf164.h"
#include <string.h>

static double rd(const RGuest70 *g, uint32_t a)
{
    uint64_t u = (uint64_t)g->rd32(a) | ((uint64_t)g->rd32(a + 4) << 32);
    double d;
    memcpy(&d, &u, 8);
    return d;
}
static void wd(const RGuest70 *g, uint32_t a, double d)
{
    uint64_t u;
    memcpy(&u, &d, 8);
    g->wr32(a, (uint32_t)u);
    g->wr32(a + 4, (uint32_t)(u >> 32));
}

void RDestroyCustomWindow(const RGuest70 *g, uint32_t p, uint32_t vt0, uint32_t vt4, uint32_t scratch,
                          RCall8 removeNotify, RCall8 freeObj, RCall8 removeTimer, RCall8 disposeRgn, RCall8 base,
                          RCall8 deleteP)
{
    g->wr32(p, vt0);
    g->wr32(p + 4, vt4);
    if (g->rd32(p + 0x34) != 0) {
        g->wr32(scratch, 0);
        g->wr32(scratch + 4, 2);
        removeNotify(g->rd32(p + 0x34), scratch, 0, 0, 0, 0, 0, 0);
        g->wr32(p + 0x34, 0);
    }
    if (g->rd32(p + 0x28) != 0) freeObj(g->rd32(p + 0x28), 0, 0, 0, 0, 0, 0, 0);
    g->wr32(p + 0x28, 0);
    if (g->rd32(p + 0x2c) != 0) removeTimer(g->rd32(p + 0x2c), 0, 0, 0, 0, 0, 0, 0);
    g->wr32(p + 0x2c, 0);
    g->wr32(p + 0x30, 0);
    if (g->rd32(p + 0x20) != 0) disposeRgn(g->rd32(p + 0x20), 0, 0, 0, 0, 0, 0, 0);
    g->wr32(p + 0x20, 0);
    base(p, 0, 0, 0, 0, 0, 0, 0);
    deleteP(p, 0, 0, 0, 0, 0, 0, 0);
}

int32_t RLabelExtraWidth(const RGuest70 *g, uint32_t p, uint32_t scratch, RCall8 save, RCall8 restore, RCall8 bounds,
                         RCall8 layout, RCall8 themeDims)
{
    if (g->rd32(p + 0x1c) == 0) return 0;
    save(0, 0, 0, 0, 0, 0, 0, 0);
    bounds(g->rd32(p + 0x10), scratch, 0, 0, 0, 0, 0, 0);
    layout(p, 0, 0, 0, 0, 0, 0, 0);
    int32_t left = (int16_t)g->rd16(scratch + 2), right = (int16_t)g->rd16(scratch + 6);
    int32_t st = (int32_t)themeDims(g->rd32(p + 0x1c), 200, 1, 0, scratch + 8, scratch + 12, 0, 0);
    int32_t r = 0;
    if (st == 0) {
        int32_t w = (int16_t)g->rd16(scratch + 10);
        r = (w - right) + 0x20 + left;
    }
    restore(0, 0, 0, 0, 0, 0, 0, 0);
    return r;
}

uint32_t RCountedStreamRead(const RGuest70 *g, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4, RCall8 check,
                            RVcall75 vcall, RCall8 fail)
{
    uint32_t s = g->rd32(p1 + 0xa8);
    if (s == 0) {
        fail(0xffffff8e, 0, 0, 0, 0, 0, 0, 0);
        return 0;
    }
    check(0, 0, 0, 0, 0, 0, 0, 0);
    if ((uint8_t)g->rd32(p1 + 0xbc) != 0) g->wr8(p1 + 0xbc, 0);
    vcall(s, 0x10, p1 + 4, p2, p3, p4, 0);
    if ((uint8_t)check(0, 0, 0, 0, 0, 0, 0, 0) != 0) g->wr32(p2, 0);
    wd(g, p1 + 4, (double)g->rd32(p2) + rd(g, p1 + 4));
    return g->rd32(p2) == 0 ? 0xffffffd9u : 0;
}
