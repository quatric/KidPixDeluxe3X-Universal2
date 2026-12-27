#include "RLeaf112.h"
#include <math.h>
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

uint32_t RCountdownStep(const RGuest70 *g, uint32_t p, uint8_t flags, int32_t n, RFloatCall111 getF, RFloatVcall111 vf)
{
    double l1 = getF(p), l2 = vf(p, 0x98), l3 = vf(p, 0x9c);
    uint32_t u = RDoubleToU32(l1 * (l2 + l3));
    if ((flags & 0x10) == 0) {
        g->wr8(p + 0x100, 1);
        return 0;
    }
    if (rb(g, p + 0x100) != 0) {
        g->wr32(p + 0xfc, u);
        g->wr8(p + 0x100, 0);
    }
    if ((int32_t)g->rd32(p + 0xfc) < 1) return 1;
    g->wr32(p + 0xfc, g->rd32(p + 0xfc) - (uint32_t)n);
    return 0;
}

void RResyncRatios(const RGuest70 *g, uint32_t p, RFloatCall111 get[5], RCall8 set[5])
{
    uint32_t o = g->rd32(p + 0x3c);
    uint32_t i = g->rd32(g->rd32(o) - 0xc);
    float r1 = (float)(rd(g, o + i + 100) / rd(g, o + i + 0x3c));
    float r2 = (float)(rd(g, o + i + 0x3c) / rd(g, o + i + 100));
    if (!(r1 == rf(g, p + 0x48)) || r2 != rf(g, p + 0x4c)) {
        float v[5], k[5];
        for (int j = 0; j < 5; j++) {
            v[j] = get[j](o);
            k[j] = rf(g, p + 0x4c);
        }
        wf(g, p + 0x48, r1);
        wf(g, p + 0x4c, r2);
        for (int j = 0; j < 5; j++) {
            float r = v[j] * k[j] * rf(g, p + 0x48);
            uint32_t w;
            memcpy(&w, &r, 4);
            set[j](o, w, 0, 0, 0, 0, 0, 0);
        }
    }
}

void RInitRateRecord(const RGuest70 *g, uint32_t p, uint32_t vt, uint32_t a, uint32_t b,
                     uint32_t (*chk)(uint32_t, uint32_t), uint32_t (*same)(uint32_t, uint32_t))
{
    g->wr32(p, vt);
    for (uint32_t k = 0; k < 40; k += 4) {
        g->wr32(p + 0x44 + k, g->rd32(a + k));
        g->wr32(p + 0x6c + k, g->rd32(b + k));
    }
    g->wr8(p + 0x94, (uint8_t)((chk(a, b) & 0xff) ^ 1));
    wd(g, p + 0x98, rd(g, a) / rd(g, b));
    g->wr32(p + 0xa8, 0);
    wd(g, p + 0xa0, rd(g, b) / rd(g, a));
    g->wr8(p + 0xbc, 1);
    g->wr32(p + 0xc0, 0);
    wd(g, p + 0xac, 0.0);
    wd(g, p + 0xb4, 0.0);
    g->wr32(p + 0xc4, 0x7f);
    g->wr32(p + 0xc8, 0);
    g->wr32(p + 0xcc, 0);
    g->wr8(p + 0xd0, (uint8_t)same(a, b));
}

void RSampleBezier(const RGuest70 *g, uint32_t in, uint32_t out, int32_t n)
{
    static const int c[3] = {1, 2, 1};
    for (int32_t j = 0; j < n; j++) {
        double t = (double)j / (double)(n - 1), x = 0.0, y = 0.0;
        for (int k = 0; k < 3; k++) {
            double w = pow(1.0 - t, (double)(2 - k)) * (double)c[k] * pow(t, (double)k);
            x = (double)(int32_t)g->rd32(in + k * 8) * w + x;
            y = (double)(int32_t)g->rd32(in + 4 + k * 8) * w + y;
        }
        g->wr32(out + j * 8, (uint32_t)(int32_t)x);
        g->wr32(out + 4 + j * 8, (uint32_t)(int32_t)y);
    }
}
