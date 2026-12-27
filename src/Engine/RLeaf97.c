#include "RLeaf97.h"

#define C0(f)                   (f)(0, 0, 0, 0, 0, 0, 0, 0)
#define C1(f, a)                (f)((a), 0, 0, 0, 0, 0, 0, 0)
#define C2(f, a, b)             (f)((a), (b), 0, 0, 0, 0, 0, 0)
#define C3(f, a, b, c)          (f)((a), (b), (c), 0, 0, 0, 0, 0)
#define C4(f, a, b, c, d)       (f)((a), (b), (c), (d), 0, 0, 0, 0)
#define C5(f, a, b, c, d, e)    (f)((a), (b), (c), (d), (e), 0, 0, 0)
#define C6(f, a, b, c, d, e, h) (f)((a), (b), (c), (d), (e), (h), 0, 0)
#define V0(vc, s, sl)           (vc)((s), (sl), 0, 0, 0, 0, 0)
#define V1(vc, s, sl, a)        (vc)((s), (sl), (a), 0, 0, 0, 0)
#define V2(vc, s, sl, a, b)     (vc)((s), (sl), (a), (b), 0, 0, 0)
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
static uint32_t tabEntry(const RGuest70 *g, RCall8 get)
{
    int16_t s = g->rd16(C0(get) + 0x18);
    uint32_t tbl = g->rd32(C0(get) + 0x1c);
    if (g->rd16(tbl) < s || s < 1) return 0;
    return g->rd32(g->rd32(tbl + 4) - 4 + (uint32_t)((int32_t)s * 8));
}

uint32_t RTableCall3Ok(const RGuest70 *g, uint32_t a, int16_t s1, int16_t s2, RCall8 get, RCall8 f)
{
    uint32_t q = tabEntry(g, get);
    if (q == 0) {
        g->wr32(C0(get), 0x2a73);
        return 0x2a73;
    }
    C4(f, q, a, sx(s1), sx(s2));
    g->wr32(C0(get), 0);
    return 0;
}
uint32_t RTableSlotStore(const RGuest70 *g, uint32_t slot, uint32_t a, RCall8 get, RVcall75 vc)
{
    uint32_t q = tabEntry(g, get);
    if (q == 0) {
        g->wr32(C0(get), 0x2a73);
        return 0x2a73;
    }
    uint32_t u = V1(vc, q, slot, a);
    g->wr32(C0(get), u);
    return u;
}
uint32_t RTableSlot44(const RGuest70 *g, uint32_t a, RCall8 get, RVcall75 vc)
{
    uint32_t q = tabEntry(g, get);
    if (q == 0) {
        g->wr32(C0(get), 0x2a73);
        return 0;
    }
    g->wr32(C0(get), 0);
    return V1(vc, q, 0x44, a);
}
uint32_t RTableCallClear(const RGuest70 *g, int16_t a, int16_t b, RCall8 get, RCall8 f)
{
    uint32_t q = tabEntry(g, get);
    if (q == 0) {
        g->wr32(C0(get), 0x2a73);
        return 0x2a73;
    }
    C3(f, q, sx(a), sx(b));
    g->wr16(q + 0x1c, 0);
    g->wr32(C0(get), 0);
    return 0;
}
void RResetPortState(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RVcall75 vc)
{
    uint32_t c = V0(vc, p + 0x118, 8);
    C1(f, p + 0x104);
    for (uint32_t k = 0; k < 16; k++)
        g->wr32(p + 0x24 + k * 4, 0);
    g->wr32(p + 0x5c, 1);
    g->wr8(p + 0xd9, 1);
    C1(gg, p);
    if ((c & 0xff) != 0) V0(vc, p + 0x118, 0xc);
}
void RToggleAndNotify(const RGuest70 *g, uint32_t p, uint32_t ga, uint32_t gb, uint32_t gc, RCall8 f, RVcall75 vc)
{
    uint32_t i = g->rd32(p + 4), n = V0(vc, p, 0x10), sel;
    g->wr32(p + 4, n);
    if ((i != 0) == (n != 0)) {
        V0(vc, p, 0x14);
        sel = ga;
    } else if (n != 0) {
        V0(vc, p, 0x18);
        sel = gb;
    } else {
        V0(vc, p, 0x1c);
        sel = gc;
    }
    C2(f, p, g->rd32(sel));
}
void RHighlightRows(const RGuest70 *g, uint32_t p, uint32_t x, uint32_t id, uint32_t r, uint32_t n, RCall8 f, RCall8 gg,
                    RCall8 h, RCall8 k, RCall8 m)
{
    C4(f, g->rd32(p + x), id, id, 1);
    uint32_t off = 0;
    if (g->rd32(p + r) != 0) {
        for (int16_t s = 0; s < g->rd16(p + n); s++) {
            uint32_t row = off + g->rd32(p + r);
            if (g->rd16(p + 0x70e) == (int16_t)C2(gg, row, 0)) {
                C2(h, row, 1);
                C1(k, row);
            } else {
                C2(h, row, 1);
                C2(m, row, 2);
            }
            off += 0xb8;
        }
    }
}
void RFindRowThenAct(const RGuest70 *g, uint32_t p, int16_t b, RCall8 gg, RCall8 h, RVcall75 vc)
{
    int16_t s = (int16_t)V1(vc, p, 0x38, sx(b));
    if (s < 0) {
        s = 0;
        uint32_t off = 0;
        if (g->rd32(p + 0x570) == 0) return;
        do {
            if (g->rd16(p + 0x574) <= s) return;
            int16_t t = (int16_t)C2(gg, off + g->rd32(p + 0x570), 0);
            s++;
            off += 0xb8;
            if (b == t) break;
        } while (1);
    }
    C0(h);
}
uint32_t RValidateAndSubmit(const RGuest70 *g, uint32_t p, uint32_t b, int16_t c, RCall8 f, RCall8 gg, RCall8 h)
{
    if (b == 0 || (C1(f, b) & 0xff) == 0) return 9;
    if (C1(gg, b) != 0) return 0x2847;
    uint32_t u = 1;
    if (g->rd32(p + 4) != 0)
        u = C6(h, g->rd32(p + 4), g->rd32(p + 8), sx(g->rd16(p + 0x12)), sx(g->rd16(p + 0x10)), b, sx(c));
    return u;
}
void RLoadAndBind(const RGuest70 *g, uint32_t p, uint16_t b, RCall8 f, RCall8 gg, RCall8 h, RCall8 k, RCall8 m,
                  RVcall75 vc)
{
    uint32_t i5 = 0;
    if (g->rd32(p + 0x40) == 0) i5 = C5(f, p, sx(g->rd16(p + 0xc)), g->rd32(p + 8), p + 0x40, p + 0x2c);
    if (C1(gg, 1) != 0 && g->rd16(p + 0x16) == 0 && i5 == 0) {
        uint32_t u = C1(h, g->rd32(p + 0x40));
        g->wr16(p + 0x4a, 1);
        i5 = C1(k, g->rd32(p + 0x40));
        g->wr32(p + 0x2c, i5);
        uint32_t u4 = C1(gg, 1);
        uint32_t u3 = C5(m, u4, u, i5, p, b);
        V2(vc, p, 0x14, u3, 0);
    }
}
void RDispatchQueue(const RGuest70 *g, uint32_t global, RCall8 f, RCall8 gg, RCall8 h, RCall8 k, RVcall75 vc)
{
    uint32_t i = C1(f, global);
    if (i == 0) {
        uint32_t u = C0(gg);
        C2(h, u, 100);
        return;
    }
    do {
        uint32_t q = g->rd32(i + 0x18);
        if (q == 0)
            C3(k, g->rd32(i + 0x14), i, 0);
        else
            V2(vc, q, 8, i, 0);
        i = C1(f, global);
    } while (i != 0);
}
void RLoadPictures(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h, RCall8 k, RVcall75 vc)
{
    if (g->rd32(p + 0xc4) == 0) {
        int16_t s = (int16_t)C3(f, 0x800000, 0x46f6, 0);
        g->wr32(p + 0xc4, C1(gg, sx(s)));
    }
    if (g->rd32(p + 0xc0) == 0) {
        uint32_t u = 0x46e5;
        if (g->rd32(p + 200) != 0x377) u = 0x46ef;
        int16_t s = (int16_t)C3(f, 0x800000, u, 0);
        g->wr32(p + 0xc0, C1(gg, sx(s)));
    }
    C2(h, g->rd32(p + 0xb0), 0x11);
    C2(k, g->rd32(p + 0xb0), 0x11);
    V2(vc, g->rd32(p + 0xac), 0x4c, 0x9f, 0xa0);
    V2(vc, g->rd32(p + 0xac), 0x50, 0x1d, 0x1e);
}
uint32_t RTrackAndRelease(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 f, RCall8 get, RCall8 gg, RVcall75 vc)
{
    if (g->rd16(p + 0x1c) != 0 && g->rd16(p + 0x32) != 0) {
        C2(f, p + 0x14, 1);
        uint32_t i = g->rd32(p + 0x10);
        uint32_t u = C1(get, global);
        if ((C2(gg, p, u) & 0xffff) != 0) {
            g->wr16(p + 0x34, g->rd32(p + 0x10) != i);
            return 1;
        }
        g->wr16(p + 0x34, 0);
        uint32_t q = g->rd32(p + 0x10);
        if (q != 0) {
            V0(vc, q, 0x20);
            g->wr32(p + 0x10, 0);
        }
    }
    return 0;
}
int RSyncAllItems(const RGuest70 *g, uint32_t p, uint32_t d, uint32_t e, RCall8 f, RCall8 gg, RCall8 h, RVcall75 vc)
{
    int i = (int)C5(f, p, 1, 0, d, e);
    uint32_t n = C1(gg, p + 0x28);
    for (uint32_t u = 0; u < n && i == 0; u++)
        i = (int)C5(f, p, 0, u, d, e);
    n = C1(gg, p + 0x50);
    for (uint32_t u = 0; u < n && i == 0; u++)
        i = (int)C5(f, p, 2, u, d, e);
    uint32_t j = C2(h, p, 0);
    if (j != g->rd32(p + 0xf0)) {
        g->wr32(p + 0xf0, j);
        g->wr32(p + 0xf4, 0);
        V0(vc, p + 0xec, 8);
    }
    return i;
}
void RRecalcWithGuard(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RVcall75 vc)
{
    uint32_t i = g->rd32(p + 0x24);
    uint32_t c = V0(vc, p, 0x94);
    if ((c & 0xff) != 0) V0(vc, p, 0x90);
    if ((i & 0xff) != 0) C1(f, p);
    vc(p, 0xdc, p + 0x3c, p + 0x64, p + 0x8c, 0, 0);
    if ((i & 0xff) != 0) C1(gg, p);
    if ((c & 0xff) != 0) V0(vc, p, 0x8c);
}
uint32_t RReleaseTrackingRegion(const RGuest70 *g, uint32_t p, RCall8 f, RVcall75 vc)
{
    if (g->rd32(p + 4) == 0 || g->rd32(p + 0x10) == 0) return 0;
    uint32_t i = g->rd32(p + 0x7c);
    uint32_t r = V0(vc, p, 0x94);
    if (r == 0) {
        if (i != 0) C1(f, i);
        if ((rb(g, p + 0x60) & 1) != 0) V0(vc, p, 0x38);
    } else {
        g->wr32(p + 0x7c, i);
    }
    return r;
}
uint32_t RNextSectionName(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 memchrf)
{
    uint32_t pc, i4, u, pv = 0;
    for (;;) {
        pc = b + g->rd32(p + 0x18);
        while (rb(g, pc) == ' ' || rb(g, pc) == '\t')
            pc++;
        i4 = pc - b;
        u = C2(f, p, b);
        pc = b + i4;
        if (rb(g, pc) == '[' && (pv = C3(memchrf, pc, 0x5d, g->rd32(p + 0x14) - i4)) != 0 &&
            (u == g->rd32(p + 0x14) || pv - b < u))
            break;
        g->wr32(p + 0x18, u);
        if (g->rd32(p + 0x14) <= u) return 0;
    }
    g->wr32(p + 0x18, i4 + 1);
    return pv - (pc + 1);
}
void RAdjustTextSize(const RGuest70 *g, uint32_t p, RCall8 get, RCall8 f, RCall8 gg, RCall8 size)
{
    int32_t i5 = (int32_t)g->rd32(p + 0x40);
    uint32_t tbl = g->rd32(C0(get) + 0x38), u;
    if (g->rd16(tbl) < i5 || i5 < 1)
        u = 0;
    else
        u = g->rd32((uint32_t)(i5 * 0xc) + g->rd32(tbl + 0xc) - 4);
    int16_t s1 = g->rd16(C1(f, u) + 2);
    int16_t s2 = (int16_t)C2(gg, sx(s1), g->rd32(p + 0x60));
    if (s1 != s2) C1(size, sx(s2));
}
int RSetHandleFlag(const RGuest70 *g, uint32_t a, int16_t b, RCall8 f, RCall8 gg, RCall8 h, RCall8 k, RCall8 m,
                   RCall8 n)
{
    uint32_t i = C1(f, a);
    int16_t s = -1;
    if (i != 0) {
        uint32_t j = C1(gg, i);
        s = g->rd16(j + 0xe);
        if (b != s) {
            g->wr16(j + 0xe, b);
            if (b != 0 && g->rd16(j + 0x10) != 0) {
                C1(h, i);
                C1(k, j);
                C1(m, i);
                if (g->rd32(C0(n)) == 0) g->wr16(j + 0x10, 0);
            }
        }
    }
    return s;
}
uint32_t RRemoveEntryFor(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 gg, RCall8 h, RVcall75 vc)
{
    uint32_t owner = g->rd32(b + 0xc);
    int32_t n = (int32_t)C3(f, owner, g->rd32(b + 0x10), ux(g, p + 0x16));
    uint32_t i1 = g->rd32(owner + 0x24);
    if (i1 != 0 && n != -1 && (i1 += (uint32_t)n * 0x24) != 0) {
        uint32_t q = g->rd32(i1 + 0x10);
        vc(q, 0x24, (uint32_t)n, i1, g->rd32(b + 0xc), 0, 0);
        C2(gg, g->rd32(b + 0xc), (uint32_t)n);
        uint32_t p3 = g->rd32(q + 0x24);
        if (p3 != 0 && ux(g, q + 0x16) < ux(g, b + 0x28)) {
            V0(vc, p3, 4);
            g->wr32(q + 0x24, 0);
        }
        return 0;
    }
    return C0(h);
}
void RSetWindowSize(const RGuest70 *g, uint32_t p, uint16_t b, uint16_t c, uint16_t d, uint32_t global, RCall8 f,
                    RCall8 gg, RCall8 h, RCall8 k)
{
    if ((int16_t)C0(f) == 0) return;
    if (ux(g, p + 0x84) <= c && ux(g, p + 0x86) <= d) {
        g->wr16(p + 0xa8, (int16_t)c);
        g->wr16(p + 0xaa, (int16_t)d);
        g->wr16(p + 0xac, (int16_t)b);
        C1(gg, p);
        if (g->rd32(global) != 0) g->wr16(g->rd32(global) + 0x34, 0);
        C0(h);
        return;
    }
    int16_t s = (int16_t)C3(k, sx(g->rd16(p + 0x90)), sx(g->rd16(p + 0x92)), sx(g->rd16(p + 0x94)));
    if (s != 0) C0(k);
}
void RRefreshCurrentItem(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h)
{
    uint32_t i = g->rd32(p + 300);
    if (i == 0) {
        g->wr16(p + 0x70, 0);
        return;
    }
    C0(f);
    if (g->rd16(i + 0x36) != 0 || g->rd16(p + 0x70) != 0) {
        g->wr16(p + 0x70, 0);
        uint32_t u2 = g->rd32(p + 300);
        uint32_t u3 = C0(f);
        C2(gg, u3, u2);
        C1(h, p);
        if (g->rd32(p + 0xf8) != 0) {
            g->wr32(g->rd32(p + 0xf8) + 0x168, 9);
            g->wr32(g->rd32(p + 0xf8) + 0x16c, 8);
        }
    }
}
void RMakeOffsetRect(const RGuest70 *g, uint32_t p, int16_t b, RCall8 f, RCall8 gg)
{
    uint32_t i = 0;
    if (g->rd32(p + 0x4c) != 0) i = C1(f, g->rd32(p + 0x4c));
    int16_t s1 = g->rd16(i + 4);
    uint32_t u3 = g->rd32(i + 4);
    g->wr16(p + 0x46, g->rd16(i + 6));
    g->wr16(p + 0x48, g->rd16(i + 8));
    g->wr16(p + 0x4a, g->rd16(i + 10));
    int16_t sy = (int16_t)-(int16_t)(u3 >> 16), sxx = (int16_t)-(int16_t)u3;
    g->wr16(p + 0x44, (int16_t)(sxx + s1));
    g->wr16(p + 0x48, (int16_t)(g->rd16(p + 0x48) + sxx));
    g->wr16(p + 0x46, (int16_t)(g->rd16(p + 0x46) + sy));
    g->wr16(p + 0x4a, (int16_t)(g->rd16(p + 0x4a) + sy));
    C4(gg, p + 0x44, sx(b), 0, 0);
}
void RMoveItemTo(const RGuest70 *g, uint32_t b, uint32_t q, RVcall75 vc)
{
    if (b == 0) return;
    uint32_t i1 = g->rd32(q + 4);
    g->wr32(b + 0xc, g->rd32(q));
    g->wr32(b + 0x10, i1);
    uint32_t t = g->rd32(b + 0x18);
    if (t != 0) {
        g->wr16(t + 0x60, (int16_t)g->rd32(q));
        g->wr16(t + 0x62, g->rd16(q + 2));
        t = g->rd32(b + 0x18);
        uint32_t i2 = g->rd32(q + 4);
        g->wr32(t + 0xa0, g->rd32(q));
        g->wr32(t + 0xa4, i2);
        uint32_t o = g->rd32(g->rd32(b + 0x18) + 200);
        V2(vc, o, 0x2c, 1, 0);
        i1 = g->rd32(q + 4);
        g->wr32(o + 0x20, g->rd32(q));
        g->wr32(o + 0x24, i1);
    }
}
void RDestroyViewEntries(const RGuest70 *g, uint32_t p, RVcall75 vc)
{
    uint32_t q = g->rd32(p + 0x168);
    if (q == 0) return;
    V0(vc, q, 4);
    g->wr32(p + 0x168, 0);
    uint32_t end = g->rd32(p + 0x9c), beg = g->rd32(p + 0x98);
    for (uint32_t it = beg; it != end; it += 16)
        V0(vc, it, 0);
    g->wr32(p + 0x9c, beg);
    end = g->rd32(p + 0xa8);
    beg = g->rd32(p + 0xa4);
    for (uint32_t it = beg; it != end; it += 16)
        V0(vc, it, 0);
    g->wr32(p + 0xa8, beg);
}
void RRefreshPlayer(const RGuest70 *g, uint32_t p, int16_t b, RCall8 f, RVcall75 vc)
{
    uint32_t q = g->rd32(p + 0x148);
    if (q == 0) return;
    if (b == 0) {
        V0(vc, q, 0x80);
        return;
    }
    if (g->rd16(p + 0x170) != -1 && g->rd32(p + 0x150) == 0) {
        uint32_t u = C2(f, g->rd32(p + 0xac), sx(g->rd16(p + 0x170)));
        V1(vc, q, 0xc0, u);
        V0(vc, g->rd32(p + 0x148), 0x98);
    }
}
int RForwardToPanel(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t d, RCall8 f, RCall8 gg, RVcall75 vc)
{
    if (g->rd32(p + 0x5c) != 0) {
        uint32_t q = g->rd32(g->rd32(p + 0x5c) + 0x58);
        uint32_t i = C1(f, p);
        if (i != 0 && (i = g->rd32(i + 0x48)) != 0) {
            int16_t s = (int16_t)C4(gg, i, b, c, d);
            if (s == 0) return 0;
            if (g->rd16(i + 0xff94) == 0 || q == 0) return s;
            V0(vc, q, 0x38);
            return s;
        }
    }
    return 0;
}
int RBuildTwoRowSets(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h, RCall8 k, RVcall75 vc)
{
    int i = (int)C1(f, p);
    C6(gg, 0x467d, 0, 1, 0, 0, 0);
    if (i == 0) {
        V1(vc, p, 0x48, 0x4650);
        g->wr32(p + 0xb0, C5(h, p + 0x34, g->rd32(p + 0x58), p + 0xb4, 0x4651, 0xc08000));
        g->wr32(p + 0xb8, C5(h, p + 0x34, g->rd32(p + 0x58), p + 0xbc, 0x4718, 0xc08000));
        uint32_t off = 0;
        for (int16_t s = 0; s < g->rd16(p + 0xbc); s++) {
            C1(k, off + g->rd32(p + 0xb8));
            off += 0xb8;
        }
    }
    V0(vc, p, 0x50);
    return i;
}
uint32_t RInitNameEditor(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t d, uint32_t global, RCall8 f,
                         RCall8 gg, RCall8 get, RCall8 strlenf, RCall8 strncpyf, RVcall75 vc)
{
    uint32_t u = C4(f, p, b, c, d);
    g->wr16(p + 0xee, (int16_t)C5(gg, 0x92e, 0xffffffff, 0, 0, 0xffffffff));
    uint32_t a = C1(get, global);
    g->wr16(p + 0xf2, (int16_t)C1(strlenf, g->rd32(a + 0x10)));
    g->wr16(p + 0xf0, 0);
    g->wr32(p + 0x300, 0);
    g->wr16(p + 0x302, 0);
    a = C1(get, global);
    C3(strncpyf, p + 0xf4, g->rd32(a + 0x10), 0xff);
    g->wr16(p + 0x3c, 0x10);
    g->wr16(p + 0x3e, 0x18);
    g->wr16(p + 0x40, 0x20);
    V1(vc, p, 0x94, 0x18);
    return u;
}
void RRestartTimer(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h, RVcall75 vc)
{
    uint32_t q = g->rd32(p + 0x10);
    if (q != 0) {
        V0(vc, q, 0x28);
        g->wr32(p + 0x10, 0);
    }
    if (g->rd16(p + 0xa4) == 0)
        C2(f, p + 0x30, 1);
    else
        C5(gg, p + 0x30, g->rd16(p + 0xaa) == 0 ? 3000 : 300, 0x544f7574, 0, 0);
    C2(h, p + 0x14, 1);
    g->wr16(p + 0x2e, 0);
}
void RSwapRecordFields(const RGuest70 *g, uint32_t p, RCall8 f)
{
    uint32_t i = g->rd32(p + 8);
    uint32_t t = g->rd32(i + 0x28);
    g->wr32(i + 0x28, g->rd32(p + 0xc));
    g->wr32(p + 0xc, t);
    static const uint32_t sw[4][2] = {{0x2c, 0x10}, {0x24, 0x16}, {0x32, 0x12}, {0x34, 0x14}};
    for (int k = 0; k < 4; k++) {
        int16_t v = g->rd16(i + sw[k][0]);
        g->wr16(i + sw[k][0], g->rd16(p + sw[k][1]));
        g->wr16(p + sw[k][1], v);
    }
    g->wr16(g->rd32(i + 0x4c) + 0x88, 1);
    C2(f, g->rd32(i + 0x3e), g->rd32(i + 0x42));
}
uint32_t RFindSection(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, RCall8 strlenf, RCall8 cmp, RCall8 h)
{
    uint32_t n = C1(strlenf, c);
    if (g->rd32(p + 0x1c) == 0 || g->rd32(p + 0x20) != n || C3(cmp, c, g->rd32(p + 0x1c) + b, n) != 0) {
        g->wr32(p + 0x18, 0);
        uint32_t s3;
        do {
            s3 = C2(h, p, b);
            if (s3 == 0) {
                g->wr32(p + 0x1c, 0);
                return 0;
            }
        } while (n != s3 || C3(cmp, c, b + g->rd32(p + 0x18), n) != 0);
        g->wr32(p + 0x1c, g->rd32(p + 0x18));
        g->wr32(p + 0x20, n);
    } else {
        g->wr32(p + 0x18, g->rd32(p + 0x1c));
    }
    return 1;
}
uint32_t RSetPenSizeChecked(const RGuest70 *g, uint32_t p, int16_t b, RCall8 f, RCall8 pen, RCall8 err, RVcall75 vc)
{
    uint32_t i = V0(vc, p, 0x34);
    if (i == 0) {
        uint16_t u = (uint16_t)g->rd16(p + 0x3e);
        g->wr16(p + 0x3e, b);
        uint32_t n = 1;
        if (b != 0) n = sx((int16_t)C2(f, sx(b), g->rd32(p + 0x5c)));
        C2(pen, n, n);
        V0(vc, p, 0x38);
        return u;
    }
    C1(err, i);
    return 0xffff;
}
