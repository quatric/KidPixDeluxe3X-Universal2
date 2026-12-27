#include "RLeaf104.h"

#define C0(f)                     (f)(0, 0, 0, 0, 0, 0, 0, 0)
#define C1(f, a)                  (f)((a), 0, 0, 0, 0, 0, 0, 0)
#define C2(f, a, b)               (f)((a), (b), 0, 0, 0, 0, 0, 0)
#define C3(f, a, b, c)            (f)((a), (b), (c), 0, 0, 0, 0, 0)
#define C4(f, a, b, c, d)         (f)((a), (b), (c), (d), 0, 0, 0, 0)
#define V0(vc, s, sl)             (vc)((s), (sl), 0, 0, 0, 0, 0)
#define V1(vc, s, sl, a)          (vc)((s), (sl), (a), 0, 0, 0, 0)
#define V2(vc, s, sl, a, b)       (vc)((s), (sl), (a), (b), 0, 0, 0)
#define V4(vc, s, sl, a, b, c, d) (vc)((s), (sl), (a), (b), (c), (d), 0)
static uint32_t sx(int16_t s)
{
    return (uint32_t)(int32_t)s;
}
static uint8_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}

void RInitNamedNode(const RGuest70 *g, uint32_t p, uint32_t name, uint32_t c, uint32_t d, uint32_t e, int16_t s6,
                    int16_t s7, int16_t s8, RCall8 copy, RCall8 link)
{
    g->wr32(p, 0x355a20);
    g->wr32(p + 4, e);
    g->wr16(p + 0x10, s6);
    g->wr32(p + 0x14, (name == 0 || rb(g, name) == 0) ? 0 : C1(copy, name));
    g->wr16(p + 0x18, s8);
    g->wr32(p + 8, c);
    g->wr32(p + 0xc, d);
    if (d != 0) g->wr32(d + 8, p);
    if (g->rd32(p + 8) != 0) g->wr32(g->rd32(p + 8) + 0xc, p);
    if (s7 != 0) C0(link);
}

void RResetGroup(const RGuest70 *g, uint32_t a, uint32_t b, RCall8 f, RCall8 gg, RVcall75 vc)
{
    if (a == 0 || b == 0) return;
    uint32_t end = g->rd32(b + 8);
    for (uint32_t it = g->rd32(b + 4); it != end; it += 4)
        V0(vc, g->rd32(it), 0x54);
    g->wr32(b + 8, g->rd32(b + 4));
    if (g->rd16(b) != 0) {
        uint32_t i = g->rd32(a + 8);
        if (g->rd16(i + 0x7a) != 0) {
            C2(f, i, 0);
            i = g->rd32(a + 8);
        }
        if (g->rd16(i + 0x78) != 0) C1(gg, i);
        g->wr16(b, 0);
    }
}

static void copyTen(const RGuest70 *g, uint32_t dst, uint32_t src)
{
    for (uint32_t k = 0; k < 40; k += 4)
        g->wr32(dst + k, g->rd32(src + k));
}
void RFetchTenTwice(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t r, uint32_t s, RCall8 f, RCall8 tail)
{
    C4(f, g->rd32(p + 0x158), q, 2, 0);
    copyTen(g, r, q);
    copyTen(g, s, q);
    C0(tail);
}
void RFetchTenPublish(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t r, uint32_t s, RCall8 f, RCall8 gg,
                      RCall8 tail)
{
    C4(f, g->rd32(p + 0x20), q, 1, 0);
    copyTen(g, s, q);
    copyTen(g, r, q);
    C4(gg, g->rd32(p + 0x20), r, 2, 0);
    C4(gg, g->rd32(p + 0x18), r, 2, 0);
    C0(tail);
}
void RFetchTenCached(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t c, RCall8 addl, RCall8 f)
{
    if (rb(g, p + 0x2c) == 0) {
        C4(addl, g->rd32(p + 0x14), 8, 0x1fcff2, p);
        C4(f, p, p + 0x30, 2, c);
        g->wr8(p + 0x2c, 1);
    }
    copyTen(g, q, p + 0x30);
}

void RReleaseSlots(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg)
{
    if (p != 0) {
        if (g->rd16(p) != 0) C3(gg, sx(g->rd16(p)), 1, 1);
        g->wr16(p, 0);
        return;
    }
    uint32_t n = C0(f);
    if (n == 0) return;
    uint32_t a = g->rd32(n + 0x10), b = g->rd32(n + 0x14);
    for (;;) {
        uint32_t nx = b;
        if (a == 0) {
            if (nx == 0) return;
        } else {
            if (nx == 0) return;
            C3(gg, sx(g->rd16(n + 0x38)), 1, 1);
        }
        a = g->rd32(nx + 0x10);
        b = g->rd32(nx + 0x14);
        n = nx;
    }
}

uint32_t RVisitTree(const RGuest70 *g, uint32_t p, uint32_t a, RCall8 f, RVcall75 vc)
{
    uint32_t head = g->rd32(p + 8);
    if (head != 0) {
        for (uint32_t it = g->rd32(head); it != head; it = g->rd32(it)) {
            uint32_t o = g->rd32(it + 8);
            if ((int16_t)V1(vc, o, 0xcc, 0x20) == 0 && (int16_t)V1(vc, o, 0xcc, 0x10) == 0 &&
                (int16_t)V0(vc, o, 0x58) != 0) {
                uint32_t u = RVisitTree(g, o, a, f, vc);
                a = C2(f, o, u);
            }
        }
    }
    return a;
}

void RRunQuery(const RGuest70 *g, uint32_t p, RCall8 chk, RCall8 alt, RCall8 pri, RCall8 q, RCall8 refresh)
{
    uint32_t b = p + 0x134;
    if (rb(g, p + 0x290) != 0) {
        if ((uint8_t)C2(chk, b, 1) == 0)
            C2(alt, b, 2);
        else
            C2(pri, b, 2);
    }
    int32_t i = (int32_t)C1(q, p + 0x210);
    g->wr32(p + 0x294, (uint32_t)i);
    if (i != -0x72 && i != 0) {
        C1(refresh, p);
        g->wr32(p + 0x294, C1(q, p + 0x210));
    }
    if (rb(g, p + 0x290) != 0) {
        if ((uint8_t)C2(chk, b, 3) == 0)
            C2(alt, b, 0);
        else
            C2(pri, b, 0);
    }
}

void RNotifyBoxes(const RGuest70 *g, uint32_t a, int16_t n, uint32_t pp, uint32_t cursor, RVcall75 vc)
{
    if (a == 0) return;
    uint32_t cur = g->rd32(cursor);
    for (int16_t s = 0; s < n; s++, a += 0xb8) {
        uint32_t i = g->rd32(a + 0x98);
        if (i != 0 && g->rd32(i + 0x158) == g->rd32(pp)) {
            uint32_t u = (uint16_t)(g->rd16(i + 0x150) + 2) | ((uint32_t)(uint16_t)(g->rd16(i + 0x152) + 2) << 16);
            uint32_t q = g->rd32(i + 0x1b0);
            if (q != 0) {
                V4(vc, q, 0x20, 0xffff, u, 0, cur);
                V2(vc, q, 0x24, 0xffff, u);
            }
        }
    }
}

void RDtorWindow(const RGuest70 *g, uint32_t p, const uint32_t vts[5], uint32_t offOwner, const uint32_t *offs,
                 unsigned n, RCall8 pre, uint32_t preArg, RCall8 e, RCall8 f, RCall8 gg, RCall8 hh, RCall8 tail,
                 RVcall75 vc)
{
    g->wr32(p, vts[0]);
    g->wr32(p + 0x14, vts[1]);
    g->wr32(p + 0x48, vts[2]);
    g->wr32(p + 0x50, vts[3]);
    g->wr32(p + 0x55c, vts[4]);
    if (g->rd32(p + offOwner) != 0 && g->rd32(p + 0x214) != 0) C2(f, g->rd32(p + 0x214), g->rd32(p + offOwner));
    if (g->rd16(p + 0x220) == 0) {
        for (unsigned k = 0; k < n; k++) {
            uint32_t q = g->rd32(p + offs[k]);
            if (q != 0) {
                V0(vc, q, 4);
                g->wr32(p + offs[k], 0);
            }
        }
        if (pre != 0) C1(pre, preArg);
        C0(e);
    }
    C1(gg, p + 0x55c);
    C1(hh, p);
    C0(tail);
}

void RInitCounters(const RGuest70 *g, uint32_t p, uint32_t gAddr)
{
    g->wr32(p, 0x362be8);
    g->wr32(p + 4, g->rd32(gAddr));
    g->wr32(p + 8, 0);
    g->wr8(p + 0xc, 0);
    for (uint32_t o = 0x10; o <= 0x24; o += 4)
        g->wr32(p + o, 0);
    g->wr8(p + 0x28, 0);
    for (uint32_t o = 0x2c; o <= 0x3c; o += 4)
        g->wr32(p + o, 0);
    g->wr8(p + 0x40, 0);
    g->wr8(p + 0x41, 0);
    for (uint32_t o = 0x44; o <= 0x68; o += 4)
        g->wr32(p + o, 0);
}

void RInitIndex(const RGuest70 *g, uint32_t p)
{
    g->wr32(p, 0x34b740);
    g->wr16(p + 6, 0);
    g->wr16(p + 10, 0);
    g->wr32(p + 0x18, 0);
    g->wr16(p + 0x1c, 0);
    g->wr16(p + 0x1e, 0);
    g->wr16(p + 0x28, 0);
    g->wr16(p + 0x64, 1);
    g->wr16(p + 0x66, 0);
    g->wr32(p + 0x68, 0);
    g->wr8(p + 0x6c, 0);
    g->wr16(p + 0x34, 1);
    g->wr32(p + 0x4c, 0);
    g->wr32(p + 0x48, 0);
    g->wr32(p + 0x50, 0);
    g->wr32(p + 0x54, 0);
    g->wr32(p + 0x5c, 0);
    g->wr32(p + 0x60, 0);
    g->wr16(p + 0x10, 0);
    g->wr16(p + 0xc, 0);
    g->wr16(p + 0xe, 0);
    g->wr16(p + 0x12, 0);
    g->wr32(p + 4, g->rd32(p + 0xc));
    g->wr32(p + 8, g->rd32(p + 0x10));
}

void RInitFlags(const RGuest70 *g, uint32_t p, uint32_t b, int16_t c, uint32_t d, uint32_t e, RCall8 f)
{
    g->wr32(p + 4, b);
    g->wr16(p + 8, c);
    g->wr32(p + 0xc, d);
    g->wr16(p + 0x10, 0);
    g->wr32(p + 0x14, 0);
    g->wr32(p + 0x18, 0);
    g->wr32(p + 0x1c, e);
    g->wr16(p + 0x28, 2);
    g->wr16(p + 0x2a, 7);
    g->wr8(p + 0x2c, 0);
    g->wr8(p + 0x2d, 1);
    g->wr8(p + 0x2e, 0);
    g->wr8(p + 0x2f, 1);
    g->wr16(p + 0x30, 0);
    g->wr8(p + 0x32, 0);
    g->wr8(p + 0x33, 0);
    g->wr8(p + 0x34, 0);
    g->wr8(p + 0x35, 0);
    g->wr32(p, 0x34bd38);
    C1(f, p + 0x38);
}

void RInitSelection(const RGuest70 *g, uint32_t p, uint32_t gAddr, uint32_t hAddr)
{
    g->wr32(p, 0x34d8e8);
    g->wr32(p + 4, 0);
    g->wr16(p + 0xe, 0);
    g->wr16(p + 0xc, 0);
    g->wr16(p + 0x10, 1);
    g->wr16(p + 0x12, 0);
    g->wr32(p + 0x14, 1);
    g->wr32(p + 0x18, 0);
    g->wr32(p + 0x1c, 0);
    g->wr32(p + 0x20, 0);
    g->wr32(p + 0x24, 0);
    g->wr16(p + 0x28, 0);
    g->wr16(p + 0x32, 0);
    uint32_t u = g->rd32(gAddr + 4);
    g->wr32(p + 0x2a, g->rd32(gAddr));
    g->wr32(p + 0x2e, u);
    g->wr32(p + 8, 0);
    g->wr32(p + 0x34, 0);
    g->wr16(p + 0x38, 0);
    g->wr32(p + 0x14, 0x100);
    u = g->rd32(hAddr + 0x40);
    g->wr32(p + 0x20, u);
    g->wr32(p + 0x18, u);
    g->wr16(p + 0x3a, 0);
}

void RInitPageState(const RGuest70 *g, uint32_t p, int16_t b, uint32_t appAddr)
{
    g->wr32(p, 0x34d7c8);
    g->wr32(p + 4, 0);
    g->wr32(p + 8, 0);
    for (uint32_t o = 0xc; o <= 0x1a; o += 2)
        g->wr16(p + o, 0);
    g->wr16(p + 0x1c, 1);
    g->wr16(p + 0x1e, 1);
    g->wr16(p + 0x20, 1);
    g->wr16(p + 0x22, b);
    g->wr16(p + 0x24, 1);
    g->wr16(p + 0x26, 300);
    g->wr16(p + 0x28, 1);
    g->wr32(p + 0x2c, 1);
    g->wr32(p + 0x30, 1);
    g->wr32(p + 0x58, g->rd32(g->rd32(appAddr) + 4));
}

void RShowRowsClamped(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 gg, RCall8 k, RCall8 m)
{
    if (b == 0) b = g->rd32(p + 0x200);
    int16_t t = (int16_t)C2(f, g->rd32(p + 500), b);
    int32_t n = t;
    for (int16_t s = 0; s < g->rd16(p + 0x6a); s++) {
        uint32_t u = C2(gg, g->rd32(p + 500), (uint32_t)n);
        if (u != 0) C1(k, u);
        n++;
    }
    int16_t d = (int16_t)(g->rd16(p + 0x68) - g->rd16(p + 0x6c));
    int16_t s = 0;
    if (-1 < d) s = d;
    n = t + s;
    for (; s < g->rd16(p + 0x6a); s++) {
        uint32_t u = C2(gg, g->rd32(p + 500), (uint32_t)n);
        if (u != 0) C1(m, u);
        n++;
    }
}

void RSizeBuffers(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t r, RCall8 reallocf)
{
    uint32_t u;
    if (g->rd32(q + 8) == 0x6c70636d && (rb(g, q + 0xc) & 0x20) != 0)
        u = g->rd32(q + 0x1c);
    else
        u = 1;
    if (g->rd32(p + 0x10) < u) {
        uint32_t v = C2(reallocf, g->rd32(p + 8), u * 0xc + 4);
        g->wr32(p + 0x10, u);
        g->wr32(p + 8, v);
    }
    u = u * ((r * g->rd32(q + 0x18) + 0xf) & 0xfffffff0u);
    if (g->rd32(p + 0x18) < u) {
        if (rb(g, p + 4) != 0) {
            g->wr8(p + 4, 0);
            g->wr32(p + 0xc, 0);
        }
        uint32_t v = C2(reallocf, g->rd32(p + 0xc), u);
        g->wr32(p + 0x18, u);
        g->wr32(p + 0xc, v);
    }
    g->wr32(p, 0);
    g->wr32(p + 0x14, r);
}

void RUpdateSlot(const RGuest70 *g, uint32_t p, int16_t b, RCall8 f, RCall8 h, RCall8 k, RVcall75 vc)
{
    int16_t s = g->rd16(p + 0x62);
    if (s == -1) return;
    b = (int16_t)(b - g->rd16(p + 0x6c));
    if (b < 0 || g->rd16(p + 0x6a) <= b || g->rd16(p + 0x68) < 1) {
        uint32_t q = g->rd32(p + 0x70);
        if (q != 0) {
            V0(vc, q, 4);
            g->wr32(p + 0x70, 0);
        }
    } else if (g->rd32(p + 0x70) == 0) {
        int16_t i = (int16_t)C3(f, g->rd32(p + 0x220), sx((int16_t)(b + s)), 0);
        g->wr32(p + 0x70, C1(h, sx(i)));
    } else {
        C4(k, g->rd32(p + 0x70), sx((int16_t)(b + s)), 0, 1);
    }
}

void RCopyToHandle(const RGuest70 *g, uint32_t p, uint32_t out, RCall8 f, RCall8 gg, RCall8 hh, RCall8 lock,
                   RCall8 unlock, RCall8 movef)
{
    if (g->rd16(p + 0xa6) != 0 && g->rd32(p + 0xdc) != 0) {
        if ((g->rd16(g->rd32(p + 0xdc) + 6) & 7) != 5) {
            uint32_t u = C1(f, g->rd32(p + 0xe0));
            int16_t s = (int16_t)C1(gg, u);
            if (s == 0) return;
            uint32_t i = C1(hh, sx(s));
            g->wr32(out, i);
            if (i == 0) return;
            uint32_t src = g->rd32(p + 0xe0);
            uint32_t m = C1(lock, i);
            C3(movef, m, src, sx(s));
            C0(unlock);
            return;
        }
        uint32_t u = C1(f, g->rd32(p + 0xe0));
        int16_t s = (int16_t)C1(gg, u);
        C3(movef, g->rd32(p + 0xdc), g->rd32(p + 0xe0), sx(s));
    }
    g->wr32(out, 0);
}

void RMoveToScaled(const RGuest70 *g, uint32_t p, int16_t b, int16_t c, RCall8 sc, RCall8 mv, RVcall75 vc)
{
    V0(vc, p, 0x34);
    if ((int16_t)g->rd32(p + 0x58) == 0) {
        c = (int16_t)(g->rd16(p + 0x26) - g->rd16(p + 0x2a) + c);
    } else {
        c = (int16_t)C2(sc, (uint32_t)((int32_t)c - g->rd16(p + 0x2a)), g->rd32(p + 0x60));
        c = (int16_t)(c + g->rd16(p + 0x26));
    }
    if (g->rd16(p + 0x56) == 0) {
        b = (int16_t)((int16_t)g->rd32(p + 0x24) - (int16_t)g->rd32(p + 0x28) + b);
    } else {
        b = (int16_t)C2(sc, (uint32_t)((int32_t)b - (int16_t)g->rd32(p + 0x28)), g->rd32(p + 0x5c));
        b = (int16_t)(b + (int16_t)g->rd32(p + 0x24));
    }
    C2(mv, sx(b), sx(c));
    V0(vc, p, 0x38);
}

void RSetPoint(const RGuest70 *g, uint32_t q, uint32_t r, RVcall75 vc)
{
    if (q == 0) return;
    uint32_t i = g->rd32(q + 0x20);
    if (i == 0) return;
    uint32_t o = g->rd32(i + 200);
    if (o == 0) return;
    uint32_t a = g->rd32(r + 4);
    g->wr32(q + 0x10, g->rd32(r));
    g->wr32(q + 0x14, a);
    g->wr16(i + 0x60, (int16_t)g->rd32(r));
    g->wr16(g->rd32(q + 0x20) + 0x62, g->rd16(r + 2));
    i = g->rd32(q + 0x20);
    g->wr32(i + 0xa0, g->rd32(r));
    g->wr32(i + 0xa4, g->rd32(r + 4));
    g->wr32(o + 0x20, g->rd32(r));
    g->wr32(o + 0x24, g->rd32(r + 4));
    V0(vc, o, 0x2c);
}

int RShowAll(const RGuest70 *g, uint32_t p, int16_t b, uint16_t c, RVcall75 vc)
{
    uint32_t end = g->rd32(p + 0xc);
    for (uint32_t it = g->rd32(p + 8); it != end; it += 4) {
        uint32_t o = g->rd32(it);
        if (o != 0) {
            if (b == 0)
                V0(vc, o, 0x54);
            else
                V1(vc, o, 0x58, c);
        }
    }
    uint32_t q = g->rd32(p + 4);
    if (q != 0) {
        if (b == 0) {
            V0(vc, q, 0x54);
        } else {
            V1(vc, q, 0x58, c);
            q = g->rd32(p + 4);
            if (g->rd16(q + 0x34) == 0) V0(vc, q, 0x40);
        }
    }
    int16_t s = g->rd16(p + 0x7e);
    g->wr16(p + 0x7e, b);
    return s;
}

uint32_t RAdvanceTo(const RGuest70 *g, uint32_t p, uint16_t b, RCall8 f, RCall8 h)
{
    g->wr32(p + 0x38, g->rd32(p + 0x38) + 1);
    uint32_t i;
    if (b == 0xffff) {
        i = g->rd32(p + 0x14);
        b = (uint16_t)(g->rd16(i + 0x30) - 1);
    } else {
        i = g->rd32(p + 0x14);
    }
    if ((uint16_t)g->rd16(i + 0x30) < b) {
        g->wr32(p + 4, 7);
    } else {
        if (b < (uint16_t)g->rd16(p + 0x28)) {
            C2(f, g->rd32(p + 0xc), g->rd32(p + 0x10));
            g->wr16(p + 0x28, 0);
            g->wr32(p + 0x2c, 0);
            g->wr32(p + 0x34, 0);
        }
        g->wr32(p + 4, 0);
        do {
            if (b <= (uint16_t)g->rd16(p + 0x28)) break;
        } while (C1(h, p) == 0);
    }
    g->wr32(p + 0x38, g->rd32(p + 0x38) - 1);
    return g->rd32(p + 4);
}
