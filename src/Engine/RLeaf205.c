#include "RLeaf205.h"

uint32_t RRemoveNamedEntry(const RGuest70 *g, uint32_t self, uint32_t name, int (*cmp)(uint32_t a, uint32_t b),
                           RCall8 freeStr, RCall8 eraseEntry, RCall8 eraseShort, RCall8 refresh, RCall8 invalidate,
                           RVcall75 vc)
{
    uint32_t result = 0;
    uint32_t off = 0;
    for (uint32_t i = 0;; i++, off += 4) {
        uint32_t vec = g->rd32(self + 0x248);
        if (!(i < (uint32_t)((int32_t)(g->rd32(vec + 4) - g->rd32(vec)) >> 2))) break;
        uint32_t entry = g->rd32(g->rd32(vec) + off);
        if (entry == 0) continue;
        if (cmp(name, entry) != 0) continue;
        freeStr(entry, 0, 0, 0, 0, 0, 0, 0);
        eraseEntry(vec, g->rd32(vec) + off, 0, 0, 0, 0, 0, 0);
        vec = g->rd32(self + 0x248);
        g->wr16(self + 0x68, (int16_t)((int32_t)(g->rd32(vec + 4) - g->rd32(vec)) >> 2));
        eraseShort(self + 0x24c, i * 2 + g->rd32(self + 0x24c), 0, 0, 0, 0, 0, 0);
        if (g->rd32(self + 0x64) != 0) refresh(g->rd32(self + 0x64), 0, 0, 0, 0, 0, 0, 0);
        uint32_t n = (uint32_t)((int32_t)(g->rd32(self + 0x250) - g->rd32(self + 0x24c)) >> 1);
        for (uint32_t k = 0; k < n; k++)
            g->wr16(g->rd32(self + 0x24c) + k * 2, 0);
        g->wr16(self + 0x232, (int16_t)0xffff);
        for (int16_t k = 0; k < (int16_t)g->rd16(self + 0x6a); k++)
            invalidate(g->rd32(self + (k * 2 + 0xdf) * 4), g->rd32(self + (k * 2 + 0xe0) * 4), 0, 0, 0, 0, 0, 0);
        g->wr16(self + 0x232, (int16_t)0xffff);
        vc(self, 0x6c, 7, 0, 0, 0, 0);
        result = 1;
    }
    return result;
}

void ROverlayControlSetup(const RGuest70 *g, uint32_t self, uint32_t app, uint32_t defaultRect, uint32_t gApp,
                          uint32_t handlerA, uint32_t handlerB, uint32_t centreSlot, uint32_t rectSlot, RCall8 create,
                          RCall8 fetch, RCall8 setup, RVcall75 vc)
{
    if (app != 0) {
        uint32_t doc = g->rd32(app + 0x80);
        if (doc != 0 && g->rd16(doc + 0xb4) != 0) return;
    }
    if ((int16_t)g->rd32(self + 0xec) != 0) vc(self, 0x80, 0, 0, 0, 0, 0);
    g->wr32(self + 0x108, g->rd32(self + 0x64));
    g->wr32(self + 0x10c, g->rd32(self + 0x68));
    int16_t k = (int16_t)create(0x800000, 0, 0, 0, 0, 0, 0, 0);
    g->wr16(self + 0xec, k);
    uint32_t rec = fetch((uint32_t)(int32_t)k, 0, 0, 0, 0, 0, 0, 0);
    g->wr32(rec + 0xcc, self);
    g->wr32(rec + 0x5c, 0x80200b);
    g->wr32(rec + 0x4c, 100);
    g->wr32(rec + 0x48, 0);
    g->wr32(rec + 0x28, handlerA);
    g->wr32(rec + 0x1c, handlerB);
    g->wr32(rec + 200, 0);
    uint32_t b0 = g->rd32(self + 0x64), b1 = g->rd32(self + 0x68);
    g->wr32(rec + 0xa0, b0);
    g->wr32(rec + 0xa4, b1);
    int16_t cx = (int16_t)(((int32_t)(int16_t)g->rd16(self + 0x66) + (int32_t)(int16_t)g->rd16(self + 0x6a)) / 2);
    int16_t cy = (int16_t)(((int32_t)(int16_t)b0 + (int32_t)(int16_t)b1) / 2);
    g->wr32(centreSlot, (uint32_t)(uint16_t)cy | ((uint32_t)(uint16_t)cx << 16));
    uint32_t d0 = g->rd32(defaultRect), d1 = g->rd32(defaultRect + 4);
    g->wr8(rec + 0xc0, 1);
    g->wr32(rec + 0xb8, d0);
    g->wr32(rec + 0xbc, d1);
    int16_t hw = (int16_t)((int16_t)(g->rd16(self + 0x6a) - g->rd16(self + 0x66)) / 2);
    int16_t hh = (int16_t)((int16_t)((int16_t)b1 - (int16_t)b0) / 2);
    int16_t l = (int16_t)d0, t = (int16_t)(d0 >> 16), r = (int16_t)d1, bt = (int16_t)(d1 >> 16);
    g->wr32(rectSlot, (uint32_t)(uint16_t)(l - hh) | ((uint32_t)(uint16_t)(t - hw) << 16));
    g->wr32(rectSlot + 4, (uint32_t)(uint16_t)(r + hh) | ((uint32_t)(uint16_t)(bt + hw) << 16));
    setup(rec, centreSlot, 4, (uint32_t)(int32_t)(int16_t)g->rd16(g->rd32(gApp) + 0x7c), rectSlot, 0, 0, 0);
}
