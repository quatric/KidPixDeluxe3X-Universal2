#include "RLeaf156.h"
#include <math.h>
#include <string.h>

static uint8_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}
static double rd(const RGuest70 *g, uint32_t a)
{
    uint64_t u = (uint64_t)g->rd32(a) | ((uint64_t)g->rd32(a + 4) << 32);
    double d;
    memcpy(&d, &u, 8);
    return d;
}

static void build(const RGuest70 *g, uint32_t p, uint32_t base, double d1, double d2, void (*init)(uint32_t base),
                  RDoubleCall111 lo, RDoubleCall111 hi, RSegment156 segment)
{
    init(base);
    double a = lo(p), b = hi(p);
    float fa = (float)a, fb = (float)b;
    double dv = (double)fa;
    float c = ceilf(fb - fa);
    int32_t i1 = (int32_t)((double)c * d1 + dv);
    int32_t i2 = (int32_t)(dv + (double)c * d2);
    if ((int32_t)a != i1) segment(base, (int32_t)a, i1, 0.0, 1.0);
    segment(base, i1, i2, 1.0, 1.0);
    if (i2 != (int32_t)b) segment(base, i2, (int32_t)b, 1.0, 0.0);
    (void)g;
}

void RBuildEnvelopeOnce(const RGuest70 *g, uint32_t p, void (*init)(uint32_t base), RDoubleCall111 lo,
                        RDoubleCall111 hi, RSegment156 segment)
{
    if (rb(g, p + 0x13c) != 0) return;
    g->wr8(p + 0x13c, 1);
    double d1 = rd(g, p + 0x10c), d2 = rd(g, p + 0x114);
    uint8_t flag = (d1 != 0.0 || isnan(d1) || d2 != 1.0) ? 1 : 0;
    g->wr8(p + 0x13d, flag);
    if (flag) build(g, p, p + 0x11c, d1, d2, init, lo, hi, segment);
}

void RBuildEnvelopeGuarded(const RGuest70 *g, uint32_t p, void (*init)(uint32_t base), RDoubleCall111 lo,
                           RDoubleCall111 hi, RSegment156 segment)
{
    if (rb(g, p + 0x14c) != 0) return;
    g->wr8(p + 0x14c, 1);
    build(g, p, p + 300, rd(g, p + 0x11c), rd(g, p + 0x124), init, lo, hi, segment);
}
