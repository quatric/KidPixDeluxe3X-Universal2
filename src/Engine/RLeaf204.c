#include "RLeaf204.h"

static uint8_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}
static uint32_t rd32u(const RGuest70 *g, uint32_t a)
{
    return (uint32_t)rb(g, a) | ((uint32_t)rb(g, a + 1) << 8) | ((uint32_t)rb(g, a + 2) << 16) |
           ((uint32_t)rb(g, a + 3) << 24);
}

void RExpandIndexedPixels(const RGuest70 *g, uint32_t p, RCall8 alloc, RCall8 release)
{
    uint32_t pal = g->rd32(p + 0x34);
    if (pal == 0) return;
    uint32_t rec = g->rd32(p + 0x28);
    if (g->rd32(rec + 0x1c) != 0) return;
    uint32_t w = (uint16_t)g->rd16(rec + 8), h = (uint16_t)g->rd16(rec + 10);
    uint32_t pitch = (w * 4 + 0xf) & 0xfffffff0u;
    uint32_t out0 = alloc(h * pitch, 0, 0, 0, 0, 0, 0, 0);
    if (out0 == 0) return;
    g->wr16(rec + 0x10, 0x2005);
    uint8_t bpp = (uint8_t)g->rd32(p + 0x2c);
    uint32_t u = bpp >> 3;
    uint32_t src = g->rd32(p + 0x30) * 3 + pal;
    uint32_t out = out0;
    for (uint32_t y = 0; y < h; y++) {
        for (uint32_t x = 0; x < w; x++) {
            uint32_t idx = rd32u(g, src + u - 4) >> ((0x20 - bpp) & 0x1f);
            uint32_t e = idx * 3 + pal;
            g->wr8(out, rb(g, e));
            g->wr8(out + 1, rb(g, e + 1));
            g->wr8(out + 2, rb(g, e + 2));
            g->wr8(out + 3, 0xff);
            src += u;
            out += 4;
        }
        out += pitch - w * 4;
    }
    g->wr32(rec + 0xc, pitch);
    release(pal, 0, 0, 0, 0, 0, 0, 0);
    g->wr32(p + 0x34, 0);
    g->wr32(rec + 0x1c, out0);
}
