#include "RLeaf159.h"

static int16_t ld(const RGuest70 *g, uint32_t a)
{
    return (int16_t)g->rd16(a);
}

/* FUN_0024296e: a is clipped to b; empty results are zeroed and return 0 */
static int intersect(const RGuest70 *g, uint32_t a, uint32_t b)
{
    if (ld(g, a) < ld(g, b)) g->wr16(a, ld(g, b));
    if (ld(g, a + 2) < ld(g, b + 2)) g->wr16(a + 2, ld(g, b + 2));
    if (ld(g, b + 4) < ld(g, a + 4)) g->wr16(a + 4, ld(g, b + 4));
    if (ld(g, b + 6) < ld(g, a + 6)) g->wr16(a + 6, ld(g, b + 6));
    if (ld(g, a + 4) <= ld(g, a) || ld(g, a + 6) <= ld(g, a + 2)) {
        for (uint32_t o = 0; o < 8; o += 2)
            g->wr16(a + o, 0);
        return 0;
    }
    return 1;
}

void RBlitClipped(const RGuest70 *g, uint32_t p1, int16_t p2, int16_t p3, int16_t p4, uint32_t p6, int16_t p7,
                  int16_t p8, uint32_t scratch, RCall8 get, RCall8 mapPt, RCall8 portPixMap, RCall8 pixBase,
                  RCall8 copy)
{
    uint32_t R = scratch, T = scratch + 8, C = scratch + 16, pt = scratch + 24, out = scratch + 28;
    for (uint32_t o = 0; o < 8; o += 2) {
        g->wr16(R + o, 0);
        g->wr16(T + o, 0);
    }
    uint32_t region = get(g->rd32(p1 + 0x10), 0, 0, 0, 0, 0, 0, 0);
    int16_t n = ld(g, region + 0xe);
    if (n == 0) return;
    g->wr16(R + 2, p8);
    g->wr16(R, p7);
    g->wr16(R + 6, (int16_t)(p8 + p3));
    g->wr16(R + 4, (int16_t)(p7 + p2));
    g->wr16(C + 6, (int16_t)((ld(g, p1 + 0x2a) + ld(g, p1 + 0x30)) - ld(g, p1 + 0x26)));
    g->wr16(C + 4, (int16_t)((ld(g, p1 + 0x28) + ld(g, p1 + 0x32)) - ld(g, p1 + 0x24)));
    g->wr16(C + 2, (int16_t)((ld(g, p1 + 0x2a) + ld(g, p1 + 0x2c)) - ld(g, p1 + 0x26)));
    g->wr16(C, (int16_t)((ld(g, p1 + 0x28) + ld(g, p1 + 0x2e)) - ld(g, p1 + 0x24)));
    if (!intersect(g, R, C)) return;
    uint32_t pm = portPixMap(g->rd32(p1 + 4), 0, 0, 0, 0, 0, 0, 0);
    uint32_t rp = region + 8 + (uint32_t)((int32_t)n * 8);
    int32_t depth = (int16_t)((uint16_t)g->rd16(g->rd32(pm) + 4) & 0x7fff);
    do {
        n = (int16_t)(n - 1);
        for (uint32_t o = 0; o < 8; o += 2)
            g->wr16(T + o, ld(g, rp + o));
        if (intersect(g, T, R)) {
            int16_t w = (int16_t)(ld(g, T + 4) - ld(g, T)), h = (int16_t)(ld(g, T + 6) - ld(g, T + 2));
            g->wr16(pt, ld(g, T));
            g->wr16(pt + 2, ld(g, T + 2));
            mapPt(p1, out, pt, 0, 0, 0, 0, 0);
            uint32_t base = pixBase(portPixMap(g->rd32(p1 + 4), 0, 0, 0, 0, 0, 0, 0), 0, 0, 0, 0, 0, 0, 0);
            copy(base + (uint32_t)((int32_t)ld(g, out) * depth) + (uint32_t)(int32_t)ld(g, out + 2),
                 (uint32_t)(((int32_t)ld(g, T + 2) - p8) * p4 + (int32_t)p6 + ((int32_t)ld(g, T) - p7)),
                 (uint32_t)depth, (uint32_t)(int32_t)p4, (uint32_t)(int32_t)w, (uint32_t)(int32_t)h, 0, 0);
        }
        rp -= 8;
    } while (n != 0);
}
