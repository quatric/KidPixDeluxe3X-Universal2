#include "RLeaf194.h"
#include <string.h>

static float bitsf(uint32_t u)
{
    float f;
    memcpy(&f, &u, 4);
    return f;
}
static uint32_t fbits(float f)
{
    uint32_t u;
    memcpy(&u, &f, 4);
    return u;
}

void RProgressIndicatorDraw(const RGuest70 *g, uint32_t self, const uint32_t f[4], uint32_t scratch, RMsg113 msg,
                            RCall8 superDraw, RCall8 stret, RCall8 draw)
{
    superDraw(self, f[0], f[1], f[2], f[3], 0, 0, 0);
    stret(scratch, self, 0, 0, 0, 0, 0, 0);
    if (g->rd32(self + 80) == 0) return;
    uint32_t ctx = msg(0, "currentContext", 0, 0);
    msg(ctx, "saveGraphicsState", 0, 0);
    float h = bitsf(g->rd32(self + 92));
    int32_t shift = (int32_t)g->rd32(self + 96), count = (int32_t)g->rd32(self + 100);
    if (shift < count) {
        g->wr32(scratch + 0x10, fbits(h * (float)shift));
    } else {
        g->wr32(self + 96, 0);
        g->wr32(scratch + 0x10, fbits(h * 0.0f));
    }
    g->wr32(scratch + 0x14, 0);
    g->wr32(scratch + 0x18, fbits(h));
    g->wr32(scratch + 0x1c, fbits(h));
    draw(g->rd32(self + 84), scratch, scratch + 0x10, 2, 0x3f800000, 0, 0, 0);
    if (shift < count) g->wr32(self + 96, (uint32_t)(shift + 1));
    msg(ctx, "restoreGraphicsState", 0, 0);
}

void RInitTrackRecord(const RGuest70 *g, uint32_t p, uint32_t src, RVcall75 vcall, RCall8 getInfo, RCall8 reset,
                      RDoubleCall111 getA, RDoubleCall111 getB, RCall8 setA, RCall8 setB, RCall8 setup)
{
    if (src == 0) {
        g->wr32(p + 4, 0x414f424a);
        g->wr32(p + 8, 1);
        g->wr32(p + 0x14, 0x10000);
        g->wr32(p + 0x18, 0x10000);
        uint32_t info = getInfo(0, 0, 0, 0, 0, 0, 0, 0);
        g->wr16(p + 0x20, (int16_t)g->rd16(info + 6));
        uint32_t m = g->rd32(p + 0x3c);
        reset(m, 0, 0, 0, 0, 0, 0, 0);
        setA(m, fbits((float)getA(m)), 0, 0, 0, 0, 0, 0);
        setB(m, fbits((float)getB(m)), 0, 0, 0, 0, 0, 0);
        vcall(p, 0x44, 0, 0, 0, 0, 0);
        uint32_t base = m + g->rd32(g->rd32(m) - 12);
        uint32_t w[2] = {g->rd32(base + 0x64), g->rd32(base + 0x68)};
        double rate;
        memcpy(&rate, w, 8);
        double d = ((double)(float)getB(m) / rate) * 1000.0;
        double c = d;
        if (c >= 4294967295.0) c = 4294967295.0;
        if (c <= 0.0) c = 0.0;
        g->wr32(p + 0x1c, (uint32_t)c);
        return;
    }
    g->wr32(p + 0x40, src);
    g->wr32(p + 4, g->rd32(src + 4));
    g->wr32(p + 8, g->rd32(src + 8));
    g->wr32(p + 0x14, g->rd32(src + 0x14));
    g->wr32(p + 0x18, g->rd32(src + 0x18));
    for (uint32_t o = 0x20; o <= 0x2a; o += 2)
        g->wr16(p + o, (int16_t)g->rd16(src + o));
    g->wr32(p + 0x1c, g->rd32(src + 0x1c));
    g->wr16(p + 0x2c, (int16_t)g->rd16(src + 0x2c));
    g->wr32(p + 0x30, g->rd32(src + 0x30));
    g->wr32(p + 0x34, g->rd32(src + 0x34));
    setup(p, (uint32_t)(int32_t)(int16_t)g->rd16(src + 0xd4), g->rd32(src + 0xd8), g->rd32(src + 0xdc), 0, 0, 0, 0);
    vcall(p, 0x44, 0, 0, 0, 0, 0);
}
