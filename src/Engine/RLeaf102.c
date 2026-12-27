#include "RLeaf102.h"

#define C0(f)                (f)(0, 0, 0, 0, 0, 0, 0, 0)
#define C1(f, a)             (f)((a), 0, 0, 0, 0, 0, 0, 0)
#define C2(f, a, b)          (f)((a), (b), 0, 0, 0, 0, 0, 0)
#define C3(f, a, b, c)       (f)((a), (b), (c), 0, 0, 0, 0, 0)
#define C4(f, a, b, c, d)    (f)((a), (b), (c), (d), 0, 0, 0, 0)
#define C5(f, a, b, c, d, e) (f)((a), (b), (c), (d), (e), 0, 0, 0)
#define V0(vc, s, sl)        (vc)((s), (sl), 0, 0, 0, 0, 0)
#define V1(vc, s, sl, a)     (vc)((s), (sl), (a), 0, 0, 0, 0)
#define V2(vc, s, sl, a, b)  (vc)((s), (sl), (a), (b), 0, 0, 0)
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

void RCopyFive(const RGuest70 *g, uint32_t dst, uint32_t src)
{
    for (uint32_t k = 0; k < 20; k += 4)
        g->wr32(dst + k, g->rd32(src + k));
}

uint32_t RQueryInterface(const RGuest70 *g, uint32_t p, uint32_t req, uint32_t out, unsigned n, const uint32_t *ids,
                         const uint32_t *offs, uint32_t slot, RVcall75 vc)
{
    uint32_t id = g->rd32(req + 4);
    for (unsigned k = 0; k < n; k++) {
        if (id == ids[k]) {
            g->wr32(out, p + offs[k]);
            V0(vc, p, slot);
            return 0;
        }
    }
    g->wr32(out, 0);
    return 8;
}

void RReleaseCallback(const RGuest70 *g, uint32_t p, RCall8 ic)
{
    uint32_t v = g->rd32(p + 4) - 1;
    g->wr32(p + 4, v);
    if (v == 0) C2(ic, g->rd32(p + 8), p);
}

void RDtorCounted(const RGuest70 *g, uint32_t p, RCall8 freef, RCall8 tail)
{
    g->wr32(p, 0x34bba8);
    int16_t s = (int16_t)(g->rd16(p + 0x10) - 1);
    g->wr16(p + 0x10, s);
    if (s < 1 && g->rd32(p + 0x28) != 0) {
        C1(freef, g->rd32(p + 0x28));
        g->wr32(p + 0x28, 0);
        g->wr32(p + 0x2c, 0);
    }
    C0(tail);
}

uint32_t RMatchStatus(const RGuest70 *g, uint32_t p, uint32_t o1, uint32_t o2, int32_t b, RCall8 f, RVcall75 vc)
{
    int32_t i = (int32_t)C2(f, vbase(g, p), 0);
    if (i == b) {
        g->wr32(o1, V0(vc, p, 0x1c));
        g->wr32(o2, 0);
    }
    return i == b;
}

void RRefreshTarget(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RVcall75 vc)
{
    uint32_t t = g->rd32(p + 4);
    if (rb(g, t + 0xd) != 0) {
        if (b == 0) b = g->rd32(t + 0xa4);
        if ((uint8_t)V0(vc, p, 0x10) == 0) b = 0;
        C3(f, p + 0x5c, p + 0x34, b);
    }
}

uint32_t RDispatchEntries(const RGuest70 *g, uint32_t p, uint32_t e, uint32_t n, RCall8 f, RVcall75 vc)
{
    for (uint32_t k = 0; k < n; k++, e += 32) {
        if (g->rd32(e + 12) == 1)
            vc(p, 0x44, g->rd32(e + 8), g->rd32(e), g->rd32(e + 4), g->rd32(e + 20), g->rd32(e + 16));
        C2(f, p + 0xb8, e);
    }
    return 0;
}

void RCopyConstruct(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t vt, RCall8 f, RCall8 gg)
{
    g->wr32(p, vt + 8);
    C1(f, p + 8);
    g->wr32(p + 4, g->rd32(q + 4));
    C2(gg, p + 8, q + 8);
}

void RDtorLinked(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 tail)
{
    g->wr32(p, 0x355a20);
    uint32_t i = g->rd32(p + 8);
    if (i != 0) g->wr32(i + 0xc, g->rd32(p + 0xc));
    if (g->rd32(p + 0xc) != 0) g->wr32(g->rd32(p + 0xc) + 8, i);
    g->wr32(p + 0xc, 0);
    g->wr32(p + 8, 0);
    if (g->rd32(p + 0x14) != 0) C1(f, g->rd32(p + 0x14));
    C0(tail);
}

uint32_t RFindHandler(const RGuest70 *g, uint32_t vecAddr, uint32_t out, uint16_t b, RVcall75 vc)
{
    uint32_t v = g->rd32(vecAddr);
    uint32_t it = g->rd32(v + 4);
    for (;;) {
        if (g->rd32(v + 8) == it) {
            g->wr32(out, 0);
            return 0;
        }
        uint32_t o = g->rd32(it);
        uint32_t r = V1(vc, o, 0x74, b);
        it += 4;
        if (r != 0) {
            g->wr32(out, r);
            return o;
        }
    }
}

uint32_t RForwardSlot3c(uint32_t q, RVcall75 vc)
{
    if (q == 0) return 0xffffd96e;
    return V0(vc, q, 0x3c);
}

void RClearAndNotify(const RGuest70 *g, uint32_t q, RVcall75 vc)
{
    if (g->rd16(q + 0x18) != 0) {
        g->wr16(q + 0x18, 0);
        V0(vc, g->rd32(q + 8), 0x14);
    }
}

void RSetAndNotify(const RGuest70 *g, uint32_t p, uint32_t b, RVcall75 vc)
{
    if (b != g->rd32(p + 0x14)) {
        g->wr32(p + 0x14, b);
        V1(vc, p, 0x2c, 0);
    }
}

void RInitEmptyRing(const RGuest70 *g, uint32_t p)
{
    g->wr32(p, 0x34da10);
    g->wr8(p + 4, 0);
    g->wr32(p + 8, p + 8);
    g->wr32(p + 0xc, p + 8);
    g->wr32(p + 0x10, 0);
    g->wr32(p + 0x1c, 0);
    g->wr16(p + 0x1a, 0);
    g->wr16(p + 0x18, 0);
    g->wr16(p + 0x16, 0);
    g->wr16(p + 0x14, 0);
}

uint32_t RUuidFromBytes(const RGuest70 *g, uint32_t p, uint32_t n, uint32_t out, RCall8 mk)
{
    if (n <= 0xf) return 0;
    if (out != 0) g->wr32(out, 0x10);
    return C4(mk, g->rd32(p), g->rd32(p + 4), g->rd32(p + 8), g->rd32(p + 12));
}

void RInitCursor(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c)
{
    g->wr32(p, 0x363a60);
    g->wr32(p + 0x14, b);
    g->wr32(p + 8, c);
    g->wr32(p + 0xc, c + 0x3c);
    g->wr32(p + 0x10, 0xffffffff);
    g->wr32(p + 0x20, 0);
    g->wr32(p + 0x1c, 0);
    g->wr32(p + 0x24, 0);
    g->wr32(p + 0x18, 0);
    g->wr32(p + 4, 0);
    g->wr16(p + 0x28, 0);
    g->wr32(p + 0x2c, 0);
    g->wr32(p + 0x34, 0);
    g->wr32(p + 0x38, 0);
    g->wr32(p + 0x30, 0);
}

void RReleasePair102(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 f, RCall8 gg, RCall8 h, RCall8 k)
{
    if ((int16_t)C2(f, g->rd32(p), g->rd32(p + 4)) == 0) return;
    uint32_t i = C2(gg, g->rd32(p), g->rd32(p + 4));
    if (i != 0) C2(h, i, 0);
    C3(k, g->rd32(p), g->rd32(p + 4), 0);
    uint32_t a = g->rd32(global);
    g->wr32(p + 4, g->rd32(global + 4));
    g->wr32(p, a);
}

int RAllocRead(const RGuest70 *g, uint32_t p, uint32_t o1, uint32_t o2, RCall8 mallocf, RCall8 f, RVcall75 vc)
{
    uint32_t n = V0(vc, p, 8);
    g->wr32(o2, n);
    uint32_t m = C1(mallocf, n + 4);
    g->wr32(o1, m);
    if (m == 0) return -1;
    g->wr32(m + g->rd32(o2) - 1, 0x46454542);
    return (int16_t)C3(f, p, m, o2);
}

int RLoadAndRef(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t d, uint32_t e, RCall8 f, RCall8 gg,
                RVcall75 vc)
{
    int i = (int)C5(f, p, b, c, d, e);
    if (i == 0) {
        i = (int)C4(gg, p, p + 0x28, 4, 0);
        if (i == 0) {
            V0(vc, g->rd32(p + 0x28), 8);
            g->wr16(e, 1);
        }
    }
    return i;
}

void RDtorEntries(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 freef, RCall8 tail)
{
    g->wr32(p, 0x363b48);
    C2(f, p, 0);
    uint32_t arr = g->rd32(p + 0x18);
    for (uint32_t k = 0; k < (uint16_t)g->rd16(p + 0x14); k++)
        C1(freef, g->rd32(arr + 4 + k * 8));
    C1(freef, g->rd32(p + 0x18));
    C0(tail);
}

void RInitSurface(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f, RCall8 gg, RCall8 h)
{
    g->wr32(p, 0x357980);
    uint32_t u =
        C5(f, sx((int16_t)(g->rd16(q + 4) - g->rd16(q))), sx((int16_t)(g->rd16(q + 6) - g->rd16(q + 2))), 0x20, 0, 0);
    g->wr32(p + 4, u);
    C1(gg, u);
    g->wr32(p + 8, C1(h, g->rd32(p + 4)));
    g->wr16(p + 0xc, 1);
}
