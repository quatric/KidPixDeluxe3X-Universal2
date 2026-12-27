#include "RLeaf124.h"

static uint32_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}
static uint16_t ld(const RGuest70 *g, uint32_t a)
{
    return (uint16_t)g->rd16(a);
}
static int16_t sw(uint16_t u)
{
    return (int16_t)(uint16_t)((u << 8) | (u >> 8));
}

int16_t RSwapHeaderCall(const RGuest70 *g, uint32_t p1, uint32_t src, uint32_t scratch, uint32_t c, uint32_t d,
                        uint32_t e, RCall8 call)
{
    for (uint32_t i = 0; i < 12; i++)
        g->wr16(scratch + i * 2, sw(ld(g, src + i * 2)));
    g->wr16(scratch + 24, 0);
    g->wr16(scratch + 26, sw(ld(g, src + 0x18)));
    g->wr16(scratch + 28, sw(ld(g, src + 0x1c)));
    return (int16_t)call(p1, scratch, c, d, e, 0, 0, 0);
}

void RSyncEnableEdge(const RGuest70 *g, uint32_t p, uint32_t want, RCall8 state, RCall8 a, RCall8 b, RCall8 c, RCall8 d)
{
    int16_t s = (int16_t)state(0, 0, 0, 0, 0, 0, 0, 0);
    int ready = s == 0;
    int on = g->rd32(p + 0x128) != 0 && ready;
    uint32_t wanted = want != 0 ? (rb(g, p + 0x124) ^ 1) : 0;
    if (on != (wanted != 0)) {
        uint32_t h = p == 0 ? 0 : p + 0x108;
        if (on) {
            a(h, 0, 0, 0, 0, 0, 0, 0);
            b(h, 0, 0, 0, 0, 0, 0, 0);
        } else {
            c(h, 0, 0, 0, 0, 0, 0, 0);
            d(h, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    g->wr8(p + 0x124, s != 0);
}

uint32_t RPutFlaggedRecord(const RGuest70 *g, uint32_t p, uint32_t rec, uint32_t scratch, RCall8 put)
{
    uint32_t flags = rb(g, rec + 10);
    g->wr32(scratch, (g->rd32(scratch) & 0xffffff00u) | flags);
    if (put(p, 1, scratch, 0, 0, 0, 0, 0) != 0) return g->rd32(p + 4);
    if ((flags & 1) != 0) {
        g->wr32(scratch, g->rd32(rec));
        if (put(p, 4, scratch, 0, 0, 0, 0, 0) != 0) return g->rd32(p + 4);
    }
    if ((flags & 2) != 0) {
        g->wr32(scratch, g->rd32(rec + 4));
        if (put(p, 4, scratch, 0, 0, 0, 0, 0) != 0) return g->rd32(p + 4);
    }
    if ((flags & 4) != 0) {
        g->wr32(scratch, (g->rd32(scratch) & 0xffff0000u) | ld(g, rec + 8));
        if (put(p, 2, scratch, 0, 0, 0, 0, 0) != 0) return g->rd32(p + 4);
    }
    for (uint32_t i = 0; i < rb(g, rec + 11); i++) {
        uint32_t e = rec + 12 + i * 12;
        g->wr32(scratch, g->rd32(e));
        if (put(p, 4, scratch, 0, 0, 0, 0, 0) != 0) break;
        g->wr32(scratch, (g->rd32(scratch) & 0xffff0000u) | (uint16_t)((int32_t)g->rd32(e + 4) >> 1));
        if (put(p, 2, scratch, 0, 0, 0, 0, 0) != 0) break;
        g->wr32(scratch, (g->rd32(scratch) & 0xffff0000u) | (uint16_t)((int32_t)g->rd32(e + 8) >> 1));
        if (put(p, 2, scratch, 0, 0, 0, 0, 0) != 0) break;
        if (i + 1 == rb(g, rec + 11)) {
            g->wr32(p + 4, 0);
            return 0;
        }
    }
    if (rb(g, rec + 11) == 0) {
        g->wr32(p + 4, 0);
        return 0;
    }
    return g->rd32(p + 4);
}
