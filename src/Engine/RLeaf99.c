#include "RLeaf99.h"

#define C0(f)               (f)(0, 0, 0, 0, 0, 0, 0, 0)
#define C1(f, a)            (f)((a), 0, 0, 0, 0, 0, 0, 0)
#define C2(f, a, b)         (f)((a), (b), 0, 0, 0, 0, 0, 0)
#define C3(f, a, b, c)      (f)((a), (b), (c), 0, 0, 0, 0, 0)
#define C4(f, a, b, c, d)   (f)((a), (b), (c), (d), 0, 0, 0, 0)
#define V0(vc, s, sl)       (vc)((s), (sl), 0, 0, 0, 0, 0)
#define V1(vc, s, sl, a)    (vc)((s), (sl), (a), 0, 0, 0, 0)
#define V2(vc, s, sl, a, b) (vc)((s), (sl), (a), (b), 0, 0, 0)
static uint32_t sx(int16_t s)
{
    return (uint32_t)(int32_t)s;
}
static uint8_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}
static uint32_t vbase(const RGuest70 *g, uint32_t o)
{
    return o + g->rd32(g->rd32(o) - 0xc);
}

void RDetachChildren(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 hh, RCall8 k, RVcall75 vc)
{
    uint32_t q = g->rd32(p + 0x3c);
    if (q != 0) {
        if ((uint8_t)C1(f, vbase(g, q)) != 0) {
            g->wr32(vbase(g, q) + 0x1c, 0);
            C2(gg, q, 0);
            C2(hh, q, 0);
        }
        V1(vc, p, 0x80, q);
        g->wr32(p + 0x3c, 0);
    }
    q = g->rd32(p + 0x44);
    if (q != 0) V0(vc, q, 4);
    g->wr32(p + 0x44, 0);
    q = g->rd32(p + 0x40);
    if (q != 0) {
        V0(vc, q, 8);
        g->wr32(g->rd32(p + 0x40) + 4, 0);
        C1(k, g->rd32(p + 0x40));
        g->wr32(p + 0x40, 0);
    }
}

uint32_t RSetTimerTarget(const RGuest70 *g, uint32_t p, int32_t b, RCall8 now, RCall8 get)
{
    if (p == 0 || g->rd32(p) != 0x4954736b) {
        g->wr32(C0(get) + 0x50, 0x2714);
        return 0x2714;
    }
    g->wr32(p + 0x18, (uint32_t)b);
    if (b == 0) {
        g->wr32(p + 0x20, 0);
    } else {
        uint32_t t = C0(now);
        if (b != -1) t += (uint32_t)b;
        g->wr32(p + 0x20, t);
        if (g->rd32(C0(get) + 0x60) == 0 || g->rd32(p + 0x20) < g->rd32(C0(get) + 0x60))
            g->wr32(C0(get) + 0x60, g->rd32(p + 0x20));
    }
    g->wr32(C0(get) + 0x50, 0);
    return 0;
}

uint32_t RGrowTable(const RGuest70 *g, uint32_t p, int32_t b, RCall8 reallocf, RCall8 memsetf)
{
    int32_t i = (int32_t)g->rd32(p + 0x10) + 1;
    uint32_t r = C2(reallocf, g->rd32(p + 0x24), (uint32_t)(b + i) * 0x24);
    if (r == 0) {
        g->wr32(p + 8, 2);
        return 2;
    }
    g->wr32(p + 0x24, r);
    g->wr32(p + 0x10, (uint32_t)(b + i - 1));
    C3(memsetf, (uint32_t)i * 0x24 + g->rd32(p + 0x24), 0, (uint32_t)b * 0x24);
    int32_t n = (int32_t)g->rd32(p + 0x10);
    uint32_t off = (uint32_t)n * 0x24;
    for (; i <= n; n--) {
        g->wr32(g->rd32(p + 0x24) + off, g->rd32(p + 0xc));
        g->wr32(p + 0xc, (uint32_t)n);
        off -= 0x24;
    }
    g->wr32(p + 8, 0);
    return 0;
}

void RShowRows(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h, RCall8 k, RCall8 m)
{
    C1(f, g->rd32(p + 500));
    int16_t t = (int16_t)C2(gg, g->rd32(p + 500), g->rd32(p + 0x200));
    int32_t n = t;
    for (int16_t s = 0; s < g->rd16(p + 0x6a); s++) {
        uint32_t u = C2(h, g->rd32(p + 500), (uint32_t)n);
        if (u != 0) C1(k, u);
        n++;
    }
    int16_t s = (int16_t)(g->rd16(p + 0x68) - g->rd16(p + 0x6c));
    n = t + s;
    for (; s < g->rd16(p + 0x6a); s++) {
        uint32_t u = C2(h, g->rd32(p + 500), (uint32_t)n);
        if (u != 0) C1(m, u);
        n++;
    }
    g->wr16(p + 0x230, 1);
    g->wr16(p + 0x22a, 0);
}

void RTickAndDispatch(const RGuest70 *g, uint32_t p, uint32_t global, uint32_t g2, RCall8 f, RCall8 gg, RCall8 get,
                      RVcall75 vc)
{
    if ((int16_t)V0(vc, p, 0x44) != 0) {
        C1(f, 1);
        uint32_t u = C0(gg);
        uint32_t end = g->rd32(global + 4);
        for (uint32_t it = g->rd32(global); it != end; it += 4) {
            uint32_t q = g->rd32(it);
            if ((rb(g, q + 4) & 8) != 0) V1(vc, q, 8, u);
        }
    }
    if (g->rd16(p + 0x244) != 0) {
        V2(vc, p, 0x98, 0, C1(get, g2));
        g->wr16(p + 0x244, 0);
        g->wr16(p + 0x242, 0);
    }
}

void RFindActiveEntry(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h)
{
    g->wr16(p + 0x1f9aa, 0);
    for (int32_t n = 1;; n++) {
        uint32_t r = g->rd32(p + 0x3c);
        int32_t cnt = 0;
        for (uint32_t it = g->rd32(r + 0xc); r + 0xc != it; it = g->rd32(it))
            cnt++;
        if (cnt < n) break;
        uint32_t u = C2(f, r + 8, (uint32_t)n);
        if ((int16_t)C4(gg, u, 0xffffffff, 0xffff, 10) != 0 && g->rd32(C2(h, g->rd32(p + 0x3c), u) + 0xc) != 0) {
            g->wr16(p + 0x1f9aa, 1);
            return;
        }
    }
}

uint32_t RAttachItem(const RGuest70 *g, uint32_t p, uint32_t cb, RCall8 f, RCall8 gg, RCall8 hh, RVcall75 vc)
{
    if (g->rd32(p + 0xec) == 0) {
        uint32_t i = C1(f, p);
        g->wr32(p + 0xec, i);
        if (i != 0) {
            vc(p, 0x68, 0x17, 0, cb, i, 0);
            uint32_t q = V0(vc, g->rd32(p + 0xec), 8);
            if ((uint8_t)C2(gg, p + 0xf0, q) == 0) {
                for (uint32_t k = 0; k < 10; k++)
                    g->wr32(p + 0xf0 + k * 4, g->rd32(q + k * 4));
                C4(hh, p, 8, 1, 0);
            }
        }
    }
    return 0;
}

void RRemoveChainEntry(const RGuest70 *g, uint32_t p, int16_t b, uint16_t c, RCall8 f, RVcall75 vc)
{
    uint32_t q = g->rd32(p + 0x14);
    for (;;) {
        if (q == 0) return;
        if (g->rd16(q + 0x10) == b) break;
        q = g->rd32(q + 0xc);
    }
    if (q == g->rd32(p + 0x14)) g->wr32(p + 0x14, g->rd32(q + 0xc));
    C3(f, q, 0, c);
    if (g->rd32(p + 0x14) == 0) {
        if (g->rd16(p + 0x1a) == 0) g->wr16(p + 0x1a, g->rd16(q + 0x18));
    } else if (g->rd16(q + 0x18) != 0) {
        return;
    }
    V0(vc, q, 4);
}
