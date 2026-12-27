#include "RLeaf106.h"
#include <string.h>

static int16_t sh(uint32_t w, int hi)
{
    return (int16_t)(hi ? w >> 16 : w & 0xffff);
}
static void putRect(const RGuest70 *g, uint32_t out, int16_t a, int16_t b, int16_t c, int16_t d)
{
    g->wr16(out, a);
    g->wr16(out + 2, b);
    g->wr16(out + 4, c);
    g->wr16(out + 6, d);
}
static uint32_t rd8(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}

double RGuestDouble(const RGuest70 *g, uint32_t a)
{
    uint64_t v = (uint64_t)g->rd32(a) | (uint64_t)g->rd32(a + 4) << 32;
    double d;
    memcpy(&d, &v, 8);
    return d;
}
void RGuestPutDouble(const RGuest70 *g, uint32_t a, double d)
{
    uint64_t v;
    memcpy(&v, &d, 8);
    g->wr32(a, (uint32_t)v);
    g->wr32(a + 4, (uint32_t)(v >> 32));
}

uint64_t RPackShortPair(uint32_t a, uint16_t b)
{
    return (uint64_t)a << 32 | b;
}

uint32_t RNameByIndex(const RGuest70 *g, uint32_t table, uint32_t obj, int castOk, int *bad)
{
    if (!castOk) {
        *bad = 1;
        return 0;
    }
    *bad = 0;
    return g->rd32(table + 4 * g->rd32(obj + 8));
}

void RDeleteBlockA(const RGuest70 *g, uint32_t p, RVcall75 vc, RCall8 del)
{
    if (p == 0) return;
    if (g->rd32(p + 4) != 0) vc(p, 8, g->rd32(g->rd32(p)), g->rd32(p + 4), 0, 0, 0);
    del(p, 0, 0, 0, 0, 0, 0, 0);
}

void RDeleteBlockB(const RGuest70 *g, uint32_t p, RVcall75 vc, RCall8 del)
{
    if (p == 0) return;
    if (g->rd32(p + 0x14) != 0) vc(p + 0x10, 8, g->rd32(g->rd32(p + 0x10)), g->rd32(p + 0x14), 0, 0, 0);
    del(p, 0, 0, 0, 0, 0, 0, 0);
}

void RDestroyRing(const RGuest70 *g, uint32_t head, RVcall75 vc, RCall8 del)
{
    uint32_t n = g->rd32(head);
    while (head != n) {
        uint32_t next = g->rd32(n);
        vc(n + 8, 0, 0, 0, 0, 0, 0);
        del(n, 0, 0, 0, 0, 0, 0, 0);
        n = next;
    }
}

uint32_t RLazyRingHead(const RGuest70 *g, uint32_t gAddr, uint32_t vt, RCall8 alloc)
{
    if (g->rd32(gAddr) == 0) {
        uint32_t n = alloc(0x20, 0, 0, 0, 0, 0, 0, 0);
        g->wr32(gAddr, n);
        g->wr32(n, vt + 8);
        g->wr32(n + 0x18, 0);
        g->wr32(n + 8, 0);
        g->wr32(n + 0xc, 0);
        g->wr32(n + 0x10, n + 8);
        g->wr32(n + 0x14, n + 8);
        g->wr32(n + 0x1c, 0);
    }
    return g->rd32(gAddr);
}

void RZeroRectCall(const RGuest70 *g, uint32_t buf, uint32_t a, uint32_t b, RCall8 f)
{
    putRect(g, buf, 0, 0, 0, 0);
    f(a, b, buf, 0, 0, 0, 0, 0);
}

void RInsetRect(const RGuest70 *g, uint32_t out, uint32_t p, uint32_t gAddr)
{
    uint32_t i = g->rd32(p + 0x80);
    int16_t dh = (int16_t)(g->rd16(i + 0xae) - g->rd16(i + 0xaa));
    int16_t dw = (int16_t)(g->rd16(i + 0xac) - g->rd16(i + 0xa8));
    uint32_t w0 = g->rd32(gAddr), w1 = g->rd32(gAddr + 4);
    putRect(g, out, (int16_t)(dw + sh(w0, 0) - 1), (int16_t)(dh + sh(w0, 1) - 1), (int16_t)(sh(w1, 0) - dw + 1),
            (int16_t)(sh(w1, 1) - dh + 1));
}

void RGrowRect(const RGuest70 *g, uint32_t out, uint32_t q, uint64_t r)
{
    int16_t r0 = (int16_t)r, r1 = (int16_t)(r >> 16), r2 = (int16_t)(r >> 32), r3 = (int16_t)(r >> 48);
    putRect(g, out, (int16_t)(r0 - 3), (int16_t)(r1 - 3), (int16_t)((r2 + g->rd16(q + 0xa4) - 3) - g->rd16(q + 0xa0)),
            (int16_t)((r3 + g->rd16(q + 0xa6) - 3) - g->rd16(q + 0xa2)));
}

uint64_t RBoxCorners(const RGuest70 *g, uint32_t p)
{
    uint32_t base = g->rd32(g->rd32(p + 0x24));
    uint32_t u2 = g->rd32(base), u1 = g->rd32(base + 4);
    uint16_t hi1 = (uint16_t)(u1 >> 16);
    if (g->rd16(p + 0x18) != 0) hi1 = (uint16_t)(hi1 + 0xf);
    uint32_t low = (uint32_t)(u2 & 0xffff) << 16 | (u2 >> 16);
    uint32_t high = (uint32_t)(u1 & 0xffff) << 16 | hi1;
    return (uint64_t)high << 32 | low;
}

uint32_t RGuardedHook(const RGuest70 *g, uint32_t flagAddr, uint32_t hookAddr, uint32_t a, uint32_t b, RCall8 init,
                      RCall8 hook)
{
    if (rd8(g, flagAddr) == 0) {
        g->wr8(flagAddr, 1);
        g->wr8(flagAddr, (uint8_t)init(0, 0, 0, 0, 0, 0, 0, 0));
    }
    if (g->rd32(hookAddr) == 0 || a == 0) return 0;
    return hook(a, b, 0, 0, 0, 0, 0, 0);
}

uint32_t RCallAtOffset64(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, RCall64_106 base,
                         uint32_t (*f1)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))
{
    uint64_t v = base() + ((uint64_t)d << 32 | c);
    return f1(a, b, (uint32_t)v, (uint32_t)(v >> 32), e);
}

void RCallIfFlagged(const RGuest70 *g, uint32_t p, uint32_t buf, float t, uint32_t c, void (*mk)(uint32_t, double),
                    RCall8 f)
{
    if (rd8(g, p + 0xfa) == 0) return;
    mk(buf, (double)t);
    f(g->rd32(p + 0x1c), buf, c, 0, 0, 0, 0, 0);
}

uint32_t RTimePair(const RGuest70 *g, uint32_t buf, uint32_t a, double t, int32_t n, RCall8 f)
{
    RGuestPutDouble(g, buf, t);
    RGuestPutDouble(g, buf + 8, t + (double)(uint32_t)n);
    return f(a, buf, 0, 0, 0, 0, 0, 0);
}

void RStoreRatios(const RGuest70 *g, uint32_t p)
{
    uint32_t o = g->rd32(p + 0x3c);
    uint32_t b = o + g->rd32(g->rd32(o) - 0xc);
    double x = RGuestDouble(g, b + 100), y = RGuestDouble(g, b + 0x3c);
    float fa = (float)(x / y), fb = (float)(y / x);
    uint32_t wa, wb;
    memcpy(&wa, &fa, 4);
    memcpy(&wb, &fb, 4);
    g->wr32(p + 0x48, wa);
    g->wr32(p + 0x4c, wb);
}

int32_t RClampedTime(const RGuest70 *g, uint32_t p, double t, uint32_t (*ok)(uint32_t, double),
                     int32_t (*g2)(double, uint32_t))
{
    if ((uint8_t)ok(p, t) == 0) return 0;
    return (int32_t)g->rd32(p + 0x14) + g2(t - RGuestDouble(g, p), g->rd32(p + 0x1c));
}

void RStepOrRestart(const RGuest70 *g, uint32_t p, double t, uint32_t unit, RCall8 step, RVcall75 vc)
{
    if (t <= 2.0 && (int32_t)g->rd32(p + 0x6c) < 10) {
        g->wr32(p + 0x6c, g->rd32(p + 0x6c) + 1);
        uint64_t bits;
        memcpy(&bits, &t, 8);
        step(p, (uint32_t)bits, (uint32_t)(bits >> 32), 0, 0, 0, 0, 0);
        return;
    }
    step(p, unit, 0x3f800000, 0, 0, 0, 0, 0);
    vc(p, 0x48, 0, 0, 0, 0, 0);
}
