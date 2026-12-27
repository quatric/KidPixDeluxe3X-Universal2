#include "RLeaf142.h"

static uint8_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}

void RInsertReturn(const RGuest70 *g, uint32_t ctl, uint32_t scratch, RCall8 sizeOf, RCall8 alloc, RCall8 getData,
                   RCall8 setData, RCall8 release)
{
    uint32_t h2 = scratch, h1 = scratch + 8, size = scratch + 16, sel = scratch + 20;
    g->wr32(sel, 0);
    sizeOf(ctl, 5, 0x73656c65, size, 0, 0, 0, 0);
    alloc(h1, g->rd32(size), 0, 0, 0, 0, 0, 0);
    sizeOf(ctl, 5, 0x74657874, size, 0, 0, 0, 0);
    alloc(h2, g->rd32(size) + 1, 0, 0, 0, 0, 0, 0);
    getData(ctl, 5, 0x73656c65, 4, sel, size, 0, 0);
    getData(ctl, 5, 0x74657874, g->rd32(size), g->rd32(h1 + 4), size, 0, 0);
    uint32_t src = g->rd32(h1 + 4), dst = g->rd32(h2 + 4);
    int32_t s0 = (int16_t)g->rd16(sel), e0 = (int16_t)g->rd16(sel + 2), n = (int32_t)g->rd32(size);
    if (s0 > 0)
        for (int32_t i = 0; i < s0; i++)
            g->wr8(dst + (uint32_t)i, rb(g, src + (uint32_t)i));
    g->wr8(dst + (uint32_t)(int32_t)(int16_t)s0, 0xd);
    int32_t cnt = n - e0;
    if (cnt > 0)
        for (int32_t i = 0; i < cnt; i++)
            g->wr8(dst + (uint32_t)(s0 + 1 + i), rb(g, src + (uint32_t)(e0 + i)));
    setData(ctl, 5, 0x74657874, (uint32_t)((n + 1) - (e0 - s0)), dst, 0, 0, 0);
    uint16_t c = (uint16_t)(s0 + 1);
    g->wr32(sel, ((uint32_t)c << 16) | c);
    setData(ctl, 5, 0x73656c65, 4, sel, 0, 0, 0);
    release(h2, 0, 0, 0, 0, 0, 0, 0);
    release(h1, 0, 0, 0, 0, 0, 0, 0);
}

void RCreateIndicatorWindow(const RGuest70 *g, uint32_t p, int16_t idx, uint32_t tabAddr, uint32_t counterAddr,
                            uint32_t tokA, uint32_t tokB, uint32_t scratch, RCall8 dispose, RCall8 make, RCall8 lookup,
                            RCall8 setName, RVcall75 vcall, RCall8 curObj, RCall8 hide, RCall8 show, RCall8 after1,
                            RCall8 after2)
{
    uint32_t w = g->rd32(p + 0xb58);
    if (w != 0) {
        dispose(w, 0, 0, 0, 0, 0, 0, 0);
        g->wr32(g->rd32(p + 0xb58) + 0x5c, g->rd32(g->rd32(p + 0xb58) + 0x5c) & 0xffffdfff);
        g->wr8(g->rd32(p + 0xb58) + 0xd4, 1);
        g->wr32(p + 0xb58, 0);
    }
    int16_t id = (int16_t)make(0x4c00000, 0x138f, 0, 0, 0, 0, 0, 0);
    w = lookup((uint32_t)(int32_t)id, 0, 0, 0, 0, 0, 0, 0);
    g->wr32(p + 0xb58, w);
    g->wr32(w + 0x1c, tokA);
    g->wr32(g->rd32(p + 0xb58) + 0x28, tokB);
    g->wr32(g->rd32(p + 0xb58) + 0xcc, p);
    uint32_t tab = g->rd32(tabAddr);
    setName(g->rd32(p + 0xb58), g->rd32(tab + 0x60), 0, 0, 0, 0, 0, 0);
    uint32_t w2 = g->rd32(p + 0xb58);
    g->wr32(w2 + 0x5c, g->rd32(w2 + 0x5c) | 0x2000);
    w = g->rd32(p + 0xb58);
    int32_t i4 = idx;
    int16_t base = (int16_t)vcall(p, 0x14, 0, 0, 0, 0, 0);
    g->wr32(w + 200, (uint32_t)((int32_t)base + i4));
    g->wr32(scratch, curObj(0, 0, 0, 0, 0, 0, 0, 0));
    if (g->rd32(p + 0xb60) != 0) hide(g->rd32(p + 0xb60), 8, 0, 0, 0, 0, 0, 0);
    g->wr16(counterAddr, (int16_t)((int16_t)g->rd16(counterAddr) + 1));
    w = g->rd32(p + 0xb58);
    uint32_t y = g->rd32(p + 4 * (uint32_t)(i4 * 2 + 0x1e)), x = g->rd32(p + 4 * (uint32_t)(i4 * 2 + 0x1d));
    g->wr32(w + 0xa0, x);
    g->wr32(w + 0xa4, y);
    show(g->rd32(p + 0xb58), scratch, 4, (uint32_t)(int32_t)(int16_t)g->rd16(g->rd32(tab + 0x7c)), 0, 0, 0, 0);
    after1(p, 0, 0, 0, 0, 0, 0, 0);
    after2(p, 0, 0, 0, 0, 0, 0, 0);
}
