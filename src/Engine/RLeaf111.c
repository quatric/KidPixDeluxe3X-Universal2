#include "RLeaf111.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

static double rd(const RGuest70 *g, uint32_t a)
{
    uint64_t v = (uint64_t)g->rd32(a) | (uint64_t)g->rd32(a + 4) << 32;
    double d;
    memcpy(&d, &v, 8);
    return d;
}
static void wd(const RGuest70 *g, uint32_t a, double d)
{
    uint64_t v;
    memcpy(&v, &d, 8);
    g->wr32(a, (uint32_t)v);
    g->wr32(a + 4, (uint32_t)(v >> 32));
}
static uint32_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}
static uint32_t fbits(float f)
{
    uint32_t w;
    memcpy(&w, &f, 4);
    return w;
}
static float rf(const RGuest70 *g, uint32_t a)
{
    uint32_t w = g->rd32(a);
    float f;
    memcpy(&f, &w, 4);
    return f;
}

void RScaleByRatio(const RGuest70 *g, uint32_t p, uint32_t q, RVcall75 vc, RFloatVcall111 vf)
{
    if (q == 0) return;
    uint32_t pd = vc(q, 8, 0, 0, 0, 0, 0);
    float f = vf(q, 0x20);
    vc(p, 0x44, 0, 0, 0, fbits((float)((double)f * (rd(g, q + 4) / rd(g, pd)))), 0);
}

uint32_t RSeekSeconds(const RGuest70 *g, uint32_t p, int32_t n, RFloatCall111 getF, RCall8 set)
{
    uint32_t o = g->rd32(p + 0x3c);
    float f;
    if (n == -1)
        f = getF(o);
    else
        f = (float)(((double)(uint32_t)n) * 0.001 * rd(g, o + g->rd32(g->rd32(o) - 0xc) + 100));
    set(o, fbits(f), 0, 0, 0, 0, 0, 0);
    return 0;
}

uint32_t RScaledMillis(const RGuest70 *g, uint32_t p, RFloatCall111 getF)
{
    uint32_t o = g->rd32(p + 0x3c);
    uint32_t i = g->rd32(g->rd32(o) - 0xc);
    float l = getF(o);
    return RDoubleToU32(((double)l / rd(g, o + i + 100)) * 1000.0);
}

uint32_t RAdvanceClock(const RGuest70 *g, uint32_t p, double t, RCall8 rates, RCall8 sink)
{
    uint32_t pd = rates(p + 0xc, 0, 0, 0, 0, 0, 0, 0);
    double d = t * rd(g, pd + 8) + rd(g, pd);
    wd(g, p + 0x3c, d);
    if (0.01 <= d - rd(g, p + 0x34)) {
        wd(g, p + 0x34, d);
        sink(g->rd32(p), RDoubleToU32(d * 100.0), 0, 0, 0, 0, 0, 0);
    }
    return ~(uint32_t)-(int32_t)(rb(g, g->rd32(p) + 0x54) == 0) & 0xffffff80u;
}

int RRatesCompatible(const RGuest70 *g, uint32_t p1, uint32_t p2)
{
    double a = rd(g, p1);
    if (!(a <= 44100.0) || isnan(a)) return 1;
    double b = rd(g, p2);
    if (!(b <= 44100.0)) return 1;
    if (g->rd32(p1 + 8) != 0x6c70636d) return g->rd32(p1 + 8) == 0x6c70636d;
    if (a != b) {
        double r = (a <= b) ? b / a : a / b;
        return r == floor(r);
    }
    return 1;
}

uint32_t RClampedFromPair(const RGuest70 *g, uint32_t p, uint32_t scratch, RDoubleCall111 f)
{
    wd(g, scratch, rd(g, p + 0x10));
    wd(g, scratch + 8, rd(g, p + 8));
    return RDoubleToU32(f(scratch));
}

void RSetAndCheckLimit(const RGuest70 *g, uint32_t p, double t, RDoubleCall111 f, RCall8 over)
{
    wd(g, p + 8, t);
    uint32_t u = RDoubleToU32(f(p));
    if (g->rd32(p + 0x18) < u) over(0, 0, 0, 0, 0, 0, 0, 0);
}

int RBelowLimit111(const RGuest70 *g, uint32_t p, uint32_t scratch, uint32_t fAddr, RDoubleCall111 f)
{
    uint32_t u = RClampedFromPair(g, p, scratch, f);
    uint32_t w = g->rd32(p + 0x18);
    return (float)(u >> 16) * 65536.0f + (float)(u & 0xffff) <
           ((float)(w >> 16) * 65536.0f + (float)(w & 0xffff)) * rf(g, fAddr);
}

uint32_t RRateHook(const RGuest70 *g, uint32_t p, uint32_t tp, uint8_t flags, RFloatCall111 getF,
                   int16_t (*hook)(uint32_t, double, uint32_t))
{
    double t = rd(g, tp);
    float f = getF(p);
    if (g->rd32(p + 0x110) != 0 && hook(1, t / (double)f, g->rd32(p + 0x114)) != 0) {
        g->wr8(p + 0x119, 1);
        return 0xffffdd48;
    }
    return (flags & 4) ? 0xffffffd9 : 0;
}

float RReadDefaultLevel(const RGuest70 *g, uint32_t p, uint32_t (*lookup)(uint32_t, uint32_t), double (*toD)(uint32_t),
                        RCall8 rel)
{
    uint32_t h = g->rd32(p + 0x870);
    if (h != 0) {
        uint32_t s = lookup(h, 4);
        if (s != 0) {
            float r = (float)toD(s);
            rel(s, 0, 0, 0, 0, 0, 0, 0);
            return r;
        }
    }
    return 7.0f;
}

float RShowLevel(const RGuest70 *g, uint32_t p, float f, void (*put)(uint32_t, const char *, unsigned))
{
    uint32_t h = g->rd32(p + 0x870);
    if (h == 0) return f;
    char text[6] = {0};
    if (f != 0.0f) snprintf(text, 6, "%2.1f", (double)f);
    put(h, text, (unsigned)strlen(text));
    return f;
}
