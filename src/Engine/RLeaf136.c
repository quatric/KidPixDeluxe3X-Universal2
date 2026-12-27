#include "RLeaf136.h"

static int16_t ld(const RGuest70 *g, uint32_t a)
{
    return (int16_t)g->rd16(a);
}

int32_t RSlotTableAppend(const RGuest70 *g, uint32_t p, uint32_t value, RCall8 alloc)
{
    int16_t s = ld(g, p + 4);
    uint32_t tbl;
    if (s < 0) {
        uint32_t old = g->rd32(p + 8);
        uint32_t n = old == 0 ? alloc(0, 0xc, 0, 0, 0, 0, 0, 0)
                              : alloc(old, (uint32_t)(((int32_t)ld(g, p) * 3 + 3) * 4), 0, 0, 0, 0, 0, 0);
        if (n == 0) return 0;
        g->wr32(p + 8, n);
        s = ld(g, p);
        tbl = n;
        uint32_t slot = tbl + (uint32_t)((int32_t)s * 8);
        int16_t tail = ld(g, p + 2);
        if (tail < 0)
            g->wr16(slot, -1);
        else {
            g->wr16(tbl + 2 + (uint32_t)((int32_t)tail * 8), s);
            g->wr16(slot, tail);
        }
        g->wr16(slot + 2, s);
        g->wr16(p + 2, s);
        g->wr32((uint32_t)((int32_t)s * 8) + 4 + g->rd32(p + 8), value);
        s = (int16_t)(ld(g, p) + 1);
        g->wr16(p, s);
        return s;
    }
    tbl = g->rd32(p + 8);
    uint32_t off = (uint32_t)((int32_t)s * 8);
    int16_t nx = ld(g, tbl + off);
    if (nx < 0)
        g->wr16(p + 4, -1);
    else {
        g->wr16(tbl + 2 + (uint32_t)((int32_t)nx * 8), nx);
        g->wr16(p + 4, nx);
        tbl = g->rd32(p + 8);
    }
    uint32_t slot = off + tbl;
    int16_t tail = ld(g, p + 2);
    if (tail < 0)
        g->wr16(slot, -1);
    else {
        g->wr16(tbl + 2 + (uint32_t)((int32_t)tail * 8), s);
        g->wr16(slot, tail);
    }
    g->wr16(slot + 2, s);
    g->wr16(p + 2, s);
    g->wr32(off + 4 + g->rd32(p + 8), value);
    return (int16_t)(ld(g, p + 2) + 1);
}

void RActOnRange(const RGuest70 *g, uint32_t p, int16_t lo, int16_t hi, uint16_t action, uint32_t gAddr, RCall8 stop,
                 RCall8 a, RCall8 c, RCall8 d, RCall8 e)
{
    if (lo == 0) return;
    if (hi == 0) hi = lo;
    uint32_t begin = g->rd32(p + 0x50), end = g->rd32(p + 0x54);
    for (uint32_t u = 0; u < (uint32_t)((int32_t)(end - begin) >> 2); u++) {
        uint32_t obj = g->rd32(begin + u * 4);
        int16_t v = ld(g, obj + 0x166);
        if ((lo != -1 || v == 0) && (v < lo || hi < v)) continue;
        uint32_t w = g->rd32(obj + 0x160);
        int reload = 0;
        switch (action) {
        case 0:
            if (w != 0) {
                stop(w, 2, 0, 0, 0, 0, 0, 0);
                reload = 1;
            }
            break;
        case 1:
            if (w != 0) {
                a(w, 0, 0, 0, 0, 0, 0, 0);
                reload = 1;
            }
            break;
        case 2:
            if (w == 0 || ld(g, w + 0x82) != 0) g->wr16(obj + 0x146, 1);
            if (g->rd32(gAddr) != 0) c(obj, 0, 0, 0, 0, 0, 0, 0);
            reload = 1;
            break;
        case 3:
            if (ld(g, p + 0x60) != 0 && g->rd32(p + 0x214) == obj) {
                g->wr16(p + 0x60, 0);
                g->wr16(p + 0x6c, 0);
                g->wr32(p + 0x214, 0);
            }
            d(obj, 0, 0, 0, 0, 0, 0, 0);
            reload = 1;
            break;
        case 4:
            if (ld(g, obj + 0x164) == 5) {
                e(p, obj, 0, 0, 0, 0, 0, 0);
                u--;
                reload = 1;
            }
            break;
        default:
            break;
        }
        if (reload) {
            begin = g->rd32(p + 0x50);
            end = g->rd32(p + 0x54);
        }
    }
}
