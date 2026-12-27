#include "RLeaf109.h"
#include <math.h>
#include <string.h>

static float rf(const RGuest70 *g, uint32_t a)
{
    uint32_t w = g->rd32(a);
    float f;
    memcpy(&f, &w, 4);
    return f;
}
static void wf(const RGuest70 *g, uint32_t a, float f)
{
    uint32_t w;
    memcpy(&w, &f, 4);
    g->wr32(a, w);
}
static uint32_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}
static double rd(const RGuest70 *g, uint32_t a)
{
    uint64_t v = (uint64_t)g->rd32(a) | (uint64_t)g->rd32(a + 4) << 32;
    double d;
    memcpy(&d, &v, 8);
    return d;
}

void RFillRandom(const RGuest70 *g, uint32_t p, uint32_t count, uint32_t buf, RRandom109 rnd, RCall8 push)
{
    uint32_t n = g->rd32(p + 0xc) - ((g->rd32(p + 4) - g->rd32(p)) >> 2);
    if (count < n) n = count;
    while (n-- != 0) {
        wf(g, buf, (float)((double)rnd() * rd(g, p + 0x10)));
        push(p, buf, 0, 0, 0, 0, 0, 0);
    }
}

uint32_t RDoubleToU32(double d)
{
    if (d >= 4294967295.0) d = 4294967295.0;
    if (d <= 0.0) d = 0.0;
    return (uint32_t)d;
}

void RInitTimebase(const RGuest70 *g, uint32_t gb, uint32_t numer, uint32_t denom)
{
    g->wr32(gb, 1);
    g->wr32(gb + 4, numer);
    g->wr32(gb + 8, denom);
    g->wr32(gb + 0xc, denom);
    g->wr32(gb + 0x10, numer);
    g->wr32(gb + 0x14, 1);
    double r = ((double)denom / (double)numer) * 1000000000.0;
    uint64_t v;
    memcpy(&v, &r, 8);
    g->wr32(gb + 0x18, (uint32_t)v);
    g->wr32(gb + 0x1c, (uint32_t)(v >> 32));
}

uint32_t RChunkAppend(const RGuest70 *g, uint32_t p, uint32_t a, uint32_t b, RCall8 alloc)
{
    if (g->rd32(p + 0x1c) == 0) {
        uint32_t n = alloc(0x1ff8, 0, 0, 0, 0, 0, 0, 0);
        g->wr32(p + 0x1c, n);
        g->wr32(n, 0);
        g->wr32(n + 4, 0);
    }
    uint32_t c = g->rd32(p + 0x1c);
    if (g->rd32(c + 4) == 0x3fd) {
        uint32_t n = alloc(0x1ff8, 0, 0, 0, 0, 0, 0, 0);
        g->wr32(n, g->rd32(p + 0x1c));
        g->wr32(n + 4, 0);
        g->wr32(p + 0x1c, n);
        c = n;
    }
    uint32_t i = g->rd32(c + 4);
    g->wr32(c + 8 + i * 8, a);
    g->wr32(c + 0xc + i * 8, b);
    g->wr32(g->rd32(p + 0x1c) + 4, g->rd32(g->rd32(p + 0x1c) + 4) + 1);
    return c + 8 + i * 8;
}

void RFreeRecordChains(const RGuest70 *g, uint32_t p, RCall8 invoke, RCall8 fr)
{
    uint32_t c = g->rd32(p + 0x1c);
    while (c != 0) {
        for (uint32_t k = 0; k < (uint16_t)g->rd16(c + 4); k++) {
            uint32_t rec = c + 8 + k * 0x38;
            uint32_t fn = g->rd32(rec + 0x30);
            if (fn != 0) invoke(fn, g->rd32(rec + 0x34), g->rd32(rec + 0x28), g->rd32(rec + 0x2c), 0, 0, 0, 0);
        }
        uint32_t next = g->rd32(c);
        fr(c, 0, 0, 0, 0, 0, 0, 0);
        c = next;
    }
    c = g->rd32(p + 0x2c);
    while (c != 0) {
        uint32_t next = g->rd32(c);
        fr(c, 0, 0, 0, 0, 0, 0, 0);
        c = next;
    }
    fr(p, 0, 0, 0, 0, 0, 0, 0);
}

void RAppendMergedPoint(const RGuest70 *g, uint32_t p, float x, float y, uint32_t buf, RCall8 push)
{
    uint32_t base = g->rd32(p);
    uint32_t n = (g->rd32(p + 4) - base) >> 3;
    if (n > 1) {
        uint32_t a = base - 0x10 + n * 8, b = base - 8 + n * 8;
        int hit = 0;
        if (rf(g, a) == rf(g, b) && rf(g, a) == x)
            hit = 1;
        else {
            float ay = rf(g, a + 4);
            if (ay == rf(g, b + 4) && ay == y && !isnan(ay) && !isnan(y)) hit = 1;
        }
        if (hit) {
            wf(g, b, x);
            wf(g, b + 4, y);
            return;
        }
    }
    wf(g, buf, x);
    wf(g, buf + 4, y);
    push(p, buf, 0, 0, 0, 0, 0, 0);
}

static uint32_t entryOk(const RGuest70 *g, uint32_t h, uint32_t idx, uint32_t maskA, uint32_t *rec, uint32_t *e,
                        RCall8 deref)
{
    if (h == 0) return 0;
    *rec = deref(h, 0, 0, 0, 0, 0, 0, 0);
    if (g->rd32(*rec) != 0x524d4150) return 0;
    *e = *rec + (((idx & 0xffff) - 1) * 0x1e);
    return (rb(g, *e + 0x5b) & rb(g, maskA)) == 0;
}
static uint32_t packed(const RGuest70 *g, uint32_t e, uint32_t maskB)
{
    return (rb(g, maskB) & rb(g, e + 0x5b)) << 24 | rb(g, e + 0x58) | rb(g, e + 0x59) << 8 | rb(g, e + 0x5a) << 16;
}

uint32_t RMapEntryInfo(const RGuest70 *g, uint32_t idx, uint32_t h, uint32_t outA, uint32_t outB, uint32_t outC,
                       uint32_t maskA, uint32_t maskB, uint32_t errAddr, RCall8 deref)
{
    uint32_t rec = 0, e = 0;
    if (!entryOk(g, h, idx, maskA, &rec, &e, deref)) {
        g->wr32(errAddr, 0x28d5);
        return 0x28d5;
    }
    if (outA != 0) g->wr32(outA, g->rd32(rec + 0x18));
    if (outB != 0) g->wr32(outB, g->rd32(e + 0x54));
    if (outC != 0) g->wr32(outC, packed(g, e, maskB));
    g->wr32(errAddr, 0);
    return 0;
}

uint32_t RMapEntryValue(const RGuest70 *g, uint32_t idx, uint32_t h, uint32_t maskA, uint32_t maskB, uint32_t errAddr,
                        RCall8 deref, RCall8 lookup)
{
    uint32_t rec = 0, e = 0;
    if (!entryOk(g, h, idx, maskA, &rec, &e, deref)) {
        g->wr32(errAddr, 0x28d5);
        return 0xffff;
    }
    g->wr32(errAddr, 0);
    uint32_t t = deref(g->rd32(rec + 0x24), 0, 0, 0, 0, 0, 0, 0);
    if (g->rd16(t - 2 + (idx & 0xffff) * 2) < 0) return lookup(g->rd32(e + 0x5c), 0, 0, 0, 0, 0, 0, 0);
    return packed(g, e, maskB);
}
