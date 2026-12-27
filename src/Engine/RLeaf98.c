#include "RLeaf98.h"

#define C0(f)                  (f)(0, 0, 0, 0, 0, 0, 0, 0)
#define C1(f, a)               (f)((a), 0, 0, 0, 0, 0, 0, 0)
#define C2(f, a, b)            (f)((a), (b), 0, 0, 0, 0, 0, 0)
#define C3(f, a, b, c)         (f)((a), (b), (c), 0, 0, 0, 0, 0)
#define C4(f, a, b, c, d)      (f)((a), (b), (c), (d), 0, 0, 0, 0)
#define C5(f, a, b, c, d, e)   (f)((a), (b), (c), (d), (e), 0, 0, 0)
#define V0(vc, s, sl)          (vc)((s), (sl), 0, 0, 0, 0, 0)
#define V1(vc, s, sl, a)       (vc)((s), (sl), (a), 0, 0, 0, 0)
#define V3(vc, s, sl, a, b, c) (vc)((s), (sl), (a), (b), (c), 0, 0)
static uint32_t sx(int16_t s)
{
    return (uint32_t)(int32_t)s;
}
static uint32_t ux(const RGuest70 *g, uint32_t a)
{
    return (uint16_t)g->rd16(a);
}
static uint8_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}
static uint32_t vbase(const RGuest70 *g, uint32_t o)
{
    return o + g->rd32(g->rd32(o) - 0xc);
}

static void dispatchThree(const RGuest70 *g, uint32_t p, uint32_t slot, uint32_t b, uint32_t c, uint32_t d, uint32_t e,
                          int wide, RCall8 f, RCall8 gg, RCall8 h, RVcall75 vc)
{
    uint32_t i = g->rd32(p + 0x5c);
    if (i == 0) return;
    for (uint32_t off = 0x30; off <= 0x34; off += 4) {
        uint32_t t = g->rd32(i + off);
        if (t != 0) {
            uint32_t j = C1(f, t);
            if (j != 0) {
                if (wide)
                    C5(gg, j, p, b, c, d);
                else
                    C4(gg, j, p, b, c);
            }
            i = g->rd32(p + 0x5c);
        }
    }
    uint32_t t = g->rd32(i + 0x38);
    if (t != 0) {
        uint32_t u = C1(h, t);
        if (wide)
            vc(p, slot, u, b, c, d, e);
        else
            V3(vc, p, slot, u, b, c);
    }
}
void RDispatchThree2(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, RCall8 f, RCall8 gg, RCall8 h, RVcall75 vc)
{
    dispatchThree(g, p, 4, b, c, 0, 0, 0, f, gg, h, vc);
}
void RDispatchThree4(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t d, uint32_t e, RCall8 f, RCall8 gg,
                     RCall8 h, RVcall75 vc)
{
    dispatchThree(g, p, 8, b, c, d, e, 1, f, gg, h, vc);
}

void RMoveOverlap(const RGuest70 *g, uint32_t a, uint32_t b, RCall8 movef)
{
    uint32_t e1 = a + 4, e2 = b + 4;
    uint32_t end1 = e1 + g->rd32(a) * 12, end2 = e2 + g->rd32(b) * 12;
    for (; e1 != end1 && e2 != end2; e1 += 12) {
        uint32_t d = g->rd32(e1 + 8), s = g->rd32(e2 + 8);
        if (d != s && d != 0 && s != 0) {
            uint32_t n1 = g->rd32(e1 + 4), n2 = g->rd32(e2 + 4);
            C3(movef, d, s, n1 <= n2 ? n1 : n2);
        }
        e2 += 12;
    }
}

int RRefreshAfterQuery(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t d, uint32_t e, RCall8 f,
                       RCall8 gg, RCall8 h, RVcall75 vc)
{
    int i = (int)C5(f, p, b, c, d, e);
    if (i == 0 && b == 1) {
        uint32_t q = vc(p, 0xb0, 1, 0, 0, 0, 0);
        for (uint32_t k = 0; k < 10; k++)
            g->wr32(p + 0x1e8 + k * 4, g->rd32(q + k * 4));
        if (rb(g, p + 0xd) != 0) {
            if (g->rd32(p + 0xf4) != 0) {
                C1(gg, g->rd32(p + 0xf4));
                g->wr32(p + 0xf4, 0);
            }
            C1(h, p);
        }
    }
    return i;
}

uint32_t RStatusMessage(const RGuest70 *g, uint32_t p, uint32_t q, RVcall75 vc)
{
    if (q == 0) return 0xffffffce;
    int16_t s = g->rd16(p + 2);
    if (s == -3) return g->rd32(p + 4) + 4u < 4u;
    if (s == -2) {
        V0(vc, q, 0x10);
        V0(vc, q, 4);
        return 0;
    }
    if (s == -4) return V0(vc, q, 8);
    return 0x80008002;
}

uint32_t RFillDefaultCallbacks(const RGuest70 *g, uint32_t p)
{
    static const uint32_t slot[8] = {0x50, 0x48, 0x18, 0x20, 0x28, 0x30, 0x38, 0x40};
    static const uint32_t fn[8] = {0x21535a, 0x21431a, 0x214260, 0x21427e, 0x21429c, 0x2142ba, 0x2142da, 0x2142fa};
    for (int k = 0; k < 8; k++)
        if (g->rd32(p + slot[k]) == 0) g->wr32(p + slot[k], fn[k]);
    return 1;
}

void RSetTrackedValue(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t global, RCall8 f, RCall8 gg, RCall8 hh,
                      RCall8 k, RVcall75 vc)
{
    uint32_t i = g->rd32(p + 0x128);
    uint32_t v = rb(g, global) != 0 ? b : 0;
    g->wr32(p + 0x128, v);
    C2(f, p, i);
    if (g->rd32(p + 0x128) != 0) V0(vc, p, 0xac);
    uint32_t on = rb(g, p + 0x124) != 0 && g->rd32(p + 0x128) != 0;
    C2(gg, p, on);
    if ((uint8_t)C1(hh, p) != 0 && v == 1) C2(k, p, 0);
}

void RResizeBuffer(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 reallocf, RCall8 movef, RVcall75 vc)
{
    if (g->rd32(p + 0x14) == 0) {
        g->wr32(p + 0xc, b);
        uint32_t r = 0;
        if (g->rd32(p + 8) != 0) r = C2(reallocf, g->rd32(p + 8), b);
        g->wr32(p + 8, r);
    } else {
        uint32_t old = g->rd32(p + 8), u = g->rd32(p + 0xc);
        g->wr32(p + 8, 0);
        g->wr32(p + 0x14, 0);
        g->wr32(p + 0xc, b);
        uint32_t n = V0(vc, p, 0xc);
        C3(movef, n, old, b <= u ? b : u);
    }
}

void RSetOptionalPair(const RGuest70 *g, uint32_t p, uint32_t b, int16_t s, uint32_t c, uint32_t d, uint32_t e,
                      RCall8 f, RVcall75 vc)
{
    uint32_t t = g->rd32(p + 0x40);
    g->wr32(t, c);
    t = g->rd32(p + 0x40);
    if (d == 0)
        g->wr8(t + 0xc, 0);
    else {
        g->wr32(t + 4, g->rd32(d));
        g->wr8(t + 0xc, 1);
    }
    t = g->rd32(p + 0x40);
    if (e == 0)
        g->wr8(t + 0xd, 0);
    else {
        g->wr32(t + 8, g->rd32(e));
        g->wr8(t + 0xd, 1);
    }
    if (C3(f, p, b, sx(s)) == 0) V0(vc, p, 0x50);
}

uint32_t RAssignRecord(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f, RCall8 gg, RCall8 h)
{
    if (p != q) {
        C2(f, p + 4, q + 4);
        for (uint32_t off = 8; off <= 0xc; off += 4) {
            if (g->rd32(p + off) != 0) C1(gg, g->rd32(p + off));
            g->wr32(p + off, g->rd32(q + off) == 0 ? 0 : C1(h, g->rd32(q + off)));
        }
        g->wr16(p + 0x10, g->rd16(q + 0x10));
        g->wr16(p + 0x12, g->rd16(q + 0x12));
    }
    return p;
}

uint32_t RSelectNameString(uint32_t a, uint32_t b, uint32_t c, const uint32_t strs[6], RCall8 f, RCall8 gg)
{
    if (c <= 6) {
        static const int idx[7] = {0, 1, 2, 3, 4, 4, 5};
        C3(f, a, strs[idx[c]], 1);
    } else {
        C3(gg, a, b + 0xec, c);
    }
    return a;
}

void RSetShownFlag(const RGuest70 *g, uint32_t p, uint8_t b, RCall8 f, RCall8 gg, RCall8 hh, RCall8 k, RCall8 m,
                   RVcall75 vc)
{
    if (rb(g, p + 0xfa) == b) return;
    uint32_t vb = vbase(g, p);
    uint8_t c2 = (uint8_t)V0(vc, vb, 0x88);
    uint8_t c3 = (uint8_t)C1(f, vb);
    g->wr8(p + 0xfa, b);
    if (b == 0) {
        if (c2) C1(gg, g->rd32(p + 0x1c));
    } else {
        if (c3) C1(hh, p);
        if (c2) C1(k, g->rd32(p + 0x1c));
    }
    if (c3) C0(m);
}

int RDispatchByKind(const RGuest70 *g, uint32_t global, uint32_t a, uint32_t b, uint32_t c, RVcall75 vc)
{
    uint32_t o = g->rd32(global);
    uint32_t slot = c <= 4 ? 0x44 + 4 * c : 0x40;
    return (int16_t)V3(vc, o, slot, a, b, c);
}

uint32_t RCheckedStart(const RGuest70 *g, uint32_t p, RCall8 get, RVcall75 vc)
{
    if (p == 0 || g->rd32(p + 4) != 0x414f424a) {
        g->wr32(C0(get), 0x29ff);
        return 0x29ff;
    }
    if (V1(vc, p, 0x50, 0xffffffff) == 0) {
        if (g->rd16(p + 0x2a) == 0)
            g->wr32(C0(get), 0x2a03);
        else {
            V0(vc, p, 0x68);
            g->wr32(C0(get), 0);
        }
        V0(vc, p, 0x3c);
    }
    return g->rd32(C0(get));
}

uint32_t RFlagMask(const RGuest70 *g, uint32_t p, RCall8 get, RVcall75 vc)
{
    if (p == 0 || g->rd32(p + 4) != 0x414f424a) {
        g->wr32(C0(get), 0x29ff);
        return 0xffff;
    }
    if (V1(vc, p, 0x50, 0xffffffff) != 0) return ux(g, C0(get));
    g->wr32(C0(get), 0);
    V0(vc, p, 0x3c);
    return (g->rd16(p + 0x2a) != 0) | (g->rd16(p + 0x26) != 0 ? 2 : 0) | (g->rd16(p + 0x28) != 0 ? 4 : 0) |
           (g->rd16(p + 0x24) != 0 ? 8 : 0) | (g->rd16(p + 0x22) != 0 ? 0x10 : 0);
}
