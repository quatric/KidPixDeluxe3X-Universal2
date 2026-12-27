#include "RLeaf116.h"

void RDequePushBack(const RGuest70 *g, uint32_t p, uint32_t src, RCall8 grow, RCall8 next)
{
    uint32_t w0 = g->rd32(src), w1 = g->rd32(src + 4), w2 = g->rd32(src + 8), w3 = g->rd32(src + 12);
    grow(p, 1, 0, 0, 0, 0, 0, 0);
    uint32_t slot = g->rd32(p + 0x24);
    g->wr32(slot + 4, next(p, 0, 0, 0, 0, 0, 0, 0));
    uint32_t dst = g->rd32(p + 0x18);
    if (dst != 0) {
        g->wr32(dst + 8, w2);
        g->wr32(dst + 12, w3);
        g->wr32(dst, w0);
        g->wr32(dst + 4, w1);
    }
    slot = g->rd32(p + 0x24) + 4;
    g->wr32(p + 0x24, slot);
    uint32_t v = g->rd32(slot);
    g->wr32(p + 0x1c, v);
    g->wr32(p + 0x20, v + 0x200);
    g->wr32(p + 0x18, v);
}

void RCommandDispatch(const RGuest70 *g, uint32_t p, uint32_t ev, uint32_t dat, RCall8 a, RCall8 b, RCall8 c, RCall8 d,
                      RCall8 e)
{
    uint32_t s = g->rd32(ev + 8);
    if (s == 0x756d7769 || s == 0x756d7772 || s == 0x756d7775 || s == 0x756d7770) {
        g->wr16(p + 0xffa6, 1);
        a(dat, 0, 0, 0, 0, 0, 0, 0);
        b(0, 0, 0, 0, 0, 0, 0, 0);
    } else if (s == 0x19df) {
        c(0, 0, 0, 0, 0, 0, 0, 0);
    } else if (s == 0x19e0) {
        d(0, 0, 0, 0, 0, 0, 0, 0);
    } else if (s == 0x19de) {
        e(0, 0, 0, 0, 0, 0, 0, 0);
    }
}

static uint32_t swap16(uint16_t u)
{
    return (uint16_t)((u << 8) | (u >> 8));
}

void RGlyphBoxes(const RGuest70 *g, uint32_t p, uint32_t gAddr)
{
    uint32_t t = g->rd32(g->rd32(gAddr) + 0x104 + (uint32_t)((int32_t)g->rd16(p + 0x40) * 4));
    if (g->rd16(p + 0xde) == 0) return;
    uint32_t s = p + 0xe4, d = g->rd32(p + 200);
    int16_t more;
    do {
        g->wr16(d + 2, g->rd16(s - 2));
        int16_t x = g->rd16(s - 4);
        g->wr16(d, x);
        uint32_t e = t + g->rd32(t + 4 + (uint32_t)((int32_t)g->rd16(s - 6) * 4));
        g->wr16(d + 4, (int16_t)(swap16((uint16_t)g->rd16(e)) + (uint16_t)x));
        g->wr16(d + 6, (int16_t)(swap16((uint16_t)g->rd16(e + 2)) + (uint16_t)g->rd16(d + 2)));
        more = g->rd16(s);
        s += 6;
        d += 8;
    } while (more != 0);
}

RRange116 REqualRange(const RGuest70 *g, uint32_t first, uint32_t last, uint32_t keyp, RCall8 lo, RCall8 hi)
{
    uint32_t local = first;
    int32_t len = (int32_t)(last - first) >> 2;
    RRange116 r;
    for (;;) {
        int32_t len5 = len;
        uint32_t low = local;
        if (len5 < 1) {
            r.lo = low;
            r.hi = local;
            return r;
        }
        int32_t half = len5 >> 1;
        uint32_t mid = local + (uint32_t)half * 4;
        uint32_t u = g->rd32(g->rd32(mid)), key = g->rd32(g->rd32(keyp));
        if (key <= u) {
            if (key < u) {
                len = half;
                continue;
            }
            r.lo = lo(local, mid, keyp, 0, 0, 0, 0, 0);
            r.hi = hi(mid + 4, local + (uint32_t)len5 * 4, keyp, 0, 0, 0, 0, 0);
            return r;
        }
        local = mid + 4;
        len = len5 - half - 1;
    }
}

int RLessByShort(const RGuest70 *g, uint32_t pm, uint32_t a, uint32_t b, RCall8 direct, RIndirect116 call)
{
    if (a == 0 || b == 0) return a == 0 && b != 0;
    int16_t sa, sb;
    if ((pm & 1) == 0) {
        sa = (int16_t)direct(a, 0, 0, 0, 0, 0, 0, 0);
        sb = (int16_t)call(pm, b);
    } else {
        sa = (int16_t)call(g->rd32(pm + g->rd32(a) - 1), a);
        sb = (int16_t)call(g->rd32(pm + g->rd32(b) - 1), b);
    }
    return sa < sb;
}
