#include "RLeaf152.h"

uint32_t RInvokeWithParam(const RGuest70 *g, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t targetOff, uint32_t vt1,
                          uint32_t vt2, uint32_t gAddr, uint32_t scratch, RCall8 alloc, RCall8 reg, RVcall75 vcall,
                          RCall8 cleanup)
{
    g->wr32(scratch, 0);
    g->wr32(scratch + 4, 0);
    g->wr32(scratch + 8, 0);
    g->wr32(scratch + 12, g->rd32(gAddr));
    g->wr32(gAddr, scratch);
    uint32_t target = g->rd32(g->rd32(p2 + 0xc) + targetOff);
    uint32_t o = alloc(0xc, 0, 0, 0, 0, 0, 0, 0);
    g->wr32(scratch + 20, o);
    g->wr32(o, vt1);
    g->wr32(o + 4, 1);
    if (g->rd32(gAddr) != 0) {
        g->wr32(scratch + 16, o);
        reg(g->rd32(gAddr), scratch + 16, 0, 0, 0, 0, 0, 0);
    }
    g->wr32(o, vt2);
    g->wr32(o + 8, p3);
    g->wr32(o + 4, g->rd32(o + 4) + 1);
    vcall(target, 0x10, p1, scratch + 20, 0, 0, 0);
    uint32_t c = g->rd32(o + 4);
    g->wr32(o + 4, c - 1);
    if (c - 1 == 0) vcall(o, 4, 0, 0, 0, 0, 0);
    cleanup(scratch, 0, 0, 0, 0, 0, 0, 0);
    return p1;
}
