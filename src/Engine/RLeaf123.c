#include "RLeaf123.h"
#include <string.h>

static uint32_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}
static float rf(const RGuest70 *g, uint32_t a)
{
    uint32_t w = g->rd32(a);
    float f;
    memcpy(&f, &w, 4);
    return f;
}
static void wf(const RGuest70 *g, uint32_t a, float f)
{
    uint32_t w;
    memcpy(&w, &f, 4);
    g->wr32(a, w);
}

uint32_t RFindWindowAt(const RGuest70 *g, uint32_t pt, uint32_t mask2, uint32_t mask, uint32_t want, int16_t invert,
                       uint32_t root, RIndirect2_123 hook, RCall8 hit)
{
    int16_t x = (int16_t)pt, y = (int16_t)(pt >> 16);
    uint32_t w = g->rd32(root + 0x10);
    for (; w != 0; w = g->rd32(w + 0x10)) {
        uint32_t flags = g->rd32(w + 0x5c);
        if (mask2 == 0 && flags == 0) continue;
        int pass;
        if (mask == 0)
            pass = 1;
        else if (invert == 0)
            pass = (mask & flags) == want;
        else
            pass = (mask & flags) != want;
        if (!pass) continue;
        int16_t s;
        if (g->rd32(w + 0x34) == 0) {
            if (x < g->rd16(w + 0xa0) || g->rd16(w + 0xa4) <= x || y < g->rd16(w + 0xa2) || g->rd16(w + 0xa6) <= y ||
                (flags & 0x100) != 0)
                continue;
            if (rb(g, w + 0xc1) == 0) return w;
            s = (int16_t)hit(w, pt, 0, 0, 0, 0, 0, 0);
        } else {
            s = (int16_t)hook(g->rd32(w + 0x34), w, pt);
        }
        if (s != 0) return w;
    }
    return 0;
}

void RInitStreamState(const RGuest70 *g, uint32_t self, uint32_t other, float f, uint8_t flag, uint32_t rect,
                      RCall8 alloc, RRectMid123 midY, RRectMid123 midX)
{
    uint32_t base = g->rd32(other);
    g->wr32(self, base);
    g->wr32(self + g->rd32(base - 0xc), g->rd32(other + 4));
    g->wr32(self + 4, 0);
    g->wr32(self + 8, 0);
    g->wr32(self + 12, 0);
    g->wr32(self + 24, 0);
    wf(g, self + 16, f);
    wf(g, self + 20, f * f);
    g->wr8(self + 28, flag);
    g->wr32(self + 4, alloc(0x18, 0, 0, 0, 0, 0, 0, 0));
    uint32_t block = alloc(0x10, 0, 0, 0, 0, 0, 0, 0);
    g->wr32(self + 8, block);
    for (uint32_t i = 0; i < 16; i += 4)
        g->wr32(block + i, g->rd32(rect + i));
    g->wr32(self + 12, alloc(8, 0, 0, 0, 0, 0, 0, 0));
    float my = midY(rf(g, rect), rf(g, rect + 4), rf(g, rect + 8), rf(g, rect + 12));
    float mx = midX(rf(g, rect), rf(g, rect + 4), rf(g, rect + 8), rf(g, rect + 12));
    uint32_t pf = g->rd32(self + 12);
    wf(g, pf + 4, my);
    wf(g, pf, mx);
}
