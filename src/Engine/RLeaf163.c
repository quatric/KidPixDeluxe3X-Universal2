#include "RLeaf163.h"

void RMoveBoundsEdge(const RGuest70 *g, uint32_t p1, uint32_t p2, uint32_t gAddr, uint32_t scratch, RVcall75 vcall,
                     RCall8 unionFn, RCall8 apply, RCall8 setPair, RCall8 finish)
{
    uint32_t o = g->rd32(p1 + 200);
    uint32_t r = scratch, old = scratch + 8, pair = scratch + 16;
    /* the vcall writes the rectangle (two words) through the address in a */
    vcall(o, 0x30, r, 0, 0, 0, 0);
    int16_t kind = (int16_t)vcall(o, 0x6c, 0, 0, 0, 0, 0);
    int16_t a = (int16_t)g->rd16(p1 + 0x60), b = (int16_t)g->rd16(p1 + 0x62);
    switch (kind) {
    case 0:
        g->wr16(r, a);
        g->wr16(r + 2, b);
        break;
    case 1:
        g->wr16(r, a);
        g->wr16(r + 6, b);
        break;
    case 2:
        g->wr16(r + 4, a);
        g->wr16(r + 2, b);
        break;
    case 3:
        g->wr16(r + 4, a);
        g->wr16(r + 6, b);
        break;
    default:
        break;
    }
    int16_t o0 = (int16_t)g->rd16(o + 0x100), o1 = (int16_t)g->rd16(o + 0x102), o2 = (int16_t)g->rd16(o + 0x104),
            o3 = (int16_t)g->rd16(o + 0x106);
    g->wr16(old, (int16_t)(o0 - 1));
    g->wr16(old + 2, (int16_t)(o1 - 1));
    g->wr16(old + 4, (int16_t)(o2 + 1));
    g->wr16(old + 6, (int16_t)(o3 + 1));
    g->wr32(o + 0x100, g->rd32(r));
    g->wr32(o + 0x104, g->rd32(r + 4));
    unionFn(r, old, 0, 0, 0, 0, 0, 0);
    apply(p2, r, 0, 0, 0, 0, 0, 0);
    g->wr32(pair, g->rd32(gAddr));
    g->wr32(pair + 4, g->rd32(gAddr + 4));
    setPair(p2, pair, 0, 0, 0, 0, 0, 0);
    g->wr8(p1 + 0x70, 1);
    finish(p1, p2, 0, 0, 0, 0, 0, 0);
}
