#include "RLeaf133.h"
#include <string.h>

static uint32_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}
static uint16_t ld(const RGuest70 *g, uint32_t a)
{
    return (uint16_t)g->rd16(a);
}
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

static uint8_t bitLength(const RGuest70 *g, uint32_t a)
{
    if (a == 0 || ld(g, a) == 0) return 0;
    uint32_t bit = 0x80000000u, n = 0x20;
    for (; (ld(g, a) & bit) == 0 && 1 < n; n--)
        bit >>= 1;
    return (uint8_t)n;
}

uint32_t RPutPairedRecord(const RGuest70 *g, uint32_t p, uint32_t rec, uint32_t extra, uint32_t scratch, RCall8 put509,
                          RCall8 put4ff, RCall8 put9b4, RCall8 putbb6)
{
    uint32_t a = ld(g, rec) != 0 ? ld(g, rec) + rec : 0;
    uint32_t b = ld(g, rec + 2) != 0 ? ld(g, rec + 2) + rec : 0;
    uint8_t l1 = bitLength(g, a), l2 = bitLength(g, b);
    g->wr8(scratch, l1);
    g->wr8(scratch + 1, l2);
    if (put509(p, a, extra, 0, 0, 0, 0, 0) == 0 && put4ff(p, b, extra, 0, 0, 0, 0, 0) == 0 &&
        put9b4(p, 4, l1, 0, 0, 0, 0, 0) == 0 && put9b4(p, 4, l2, 0, 0, 0, 0, 0) == 0 &&
        putbb6(p, ld(g, rec + 4) + rec, l1, l2, extra, 0, 0, 0) == 0) {
        g->wr32(p + 4, 0);
        return 0;
    }
    return g->rd32(p + 4);
}

uint32_t RAccumulateEntries(const RGuest70 *g, uint32_t p, uint32_t count, int16_t fromEnd, uint32_t out, uint32_t flag,
                            uint32_t k)
{
    uint32_t n = (uint32_t)((int32_t)(g->rd32(p + 8) - g->rd32(p + 4)) >> 2) * 0xaaaaaaabu;
    uint32_t limit = n * k;
    if (count < limit) limit = count;
    uint32_t used = limit / k;
    if (fromEnd != 0) used = n - limit / k;
    uint32_t e = g->rd32(p + 4) + 8;
    float prod = 1.0f, sum = 0.0f;
    int16_t s5 = 0, s6 = 0;
    uint32_t i = 0, last;
    do {
        last = i;
        s5 = (int16_t)(s5 + g->rd16(e - 8));
        s6 = (int16_t)(s6 + g->rd16(e - 6));
        prod = prod * rf(g, e - 4);
        sum = sum + rf(g, e);
        i = last + 1;
        e += 12;
    } while (i < used);
    int covered;
    if (fromEnd == 0) {
        last += 2;
        covered = last < n;
    } else {
        covered = i != 1;
    }
    if (!covered) g->wr16(flag, 1);
    wf(g, out + 8, sum);
    wf(g, out + 4, prod);
    g->wr16(out + 2, s6);
    g->wr16(out, s5);
    return 1;
}

uint32_t RPutPagedRecord(const RGuest70 *g, uint32_t p, uint32_t a2, uint32_t out, uint32_t a4, uint32_t scratch,
                         RCall8 eff8, RCall8 ef40, RCall8 f076, RCall8 f2f5e, RCall8 f27fa, RCall8 f0726, RCall8 f31f6)
{
    uint32_t l10 = scratch, zero6 = scratch + 0x10, l20 = scratch + 0x20, l24 = scratch + 0x24;
    uint32_t l14 = scratch + 0x30, l18 = scratch + 0x32, l1c = scratch + 0x34;
    eff8(p, l10, 0, 0, 0, 0, 0, 0);
    g->wr32(zero6, 0);
    g->wr16(zero6 + 4, 0);
    if (f076(p, 6, zero6, 0, 0, 0, 0, 0) == 0) {
        ef40(p, 0x10, 0, 0, 0, 0, 0, 0);
        if (f2f5e(p, a2, l14, a4, 0, 0, 0, 0) == 0) {
            uint32_t at = g->rd32(l10) + g->rd32(p + 0x18);
            g->wr16(at, (int16_t)(g->rd16(l14) - (int16_t)at));
            ef40(p, 0x10, 0, 0, 0, 0, 0, 0);
            if (f27fa(p, a2, l18, a4, 0, 0, 0, 0) == 0) {
                at = g->rd32(l10) + g->rd32(p + 0x18);
                g->wr16(at + 2, (int16_t)(g->rd16(l18) - (int16_t)at));
                ef40(p, 0x10, 0, 0, 0, 0, 0, 0);
                uint32_t r = f0726(a2, 4, l20, 0, 0, 0, 0, 0);
                g->wr32(p + 4, r);
                if (r == 0) {
                    r = f0726(a2, 4, l24, 0, 0, 0, 0, 0);
                    g->wr32(p + 4, r);
                    if (r == 0 && f31f6(p, a2, l1c, rb(g, l20), rb(g, l24), a4, 0, 0) == 0) {
                        g->wr16(g->rd32(p + 0x18) + 4 + g->rd32(l10),
                                (int16_t)(g->rd16(l1c) - ((int16_t)g->rd32(p + 0x18) - (int16_t)g->rd32(l10))));
                        g->wr32(out, g->rd32(l10) + g->rd32(p + 0x18));
                        g->wr32(p + 4, 0);
                        return 0;
                    }
                }
            }
        }
    }
    return g->rd32(p + 4);
}
