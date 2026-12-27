#include "RLeaf148.h"

static float bitsf(uint32_t u)
{
    union
    {
        uint32_t u;
        float f;
    } c;
    c.u = u;
    return c.f;
}
static uint32_t fbits(float f)
{
    union
    {
        uint32_t u;
        float f;
    } c;
    c.f = f;
    return c.u;
}
static float rf(const RGuest70 *g, uint32_t a)
{
    return bitsf(g->rd32(a));
}
static void wf(const RGuest70 *g, uint32_t a, float f)
{
    g->wr32(a, fbits(f));
}

void RScaleStridedRecords(const RGuest70 *g, uint32_t p, uint32_t a, uint32_t b, RDouble2_118 get)
{
    uint32_t cur = p + 4, end = cur + g->rd32(p) * 12;
    float f = (float)get(a, b);
    for (; cur != end; cur += 12) {
        uint32_t n = g->rd32(cur), s = g->rd32(cur + 8), m = g->rd32(cur + 4) >> 2;
        if (m != 0 && s != 0) {
            uint32_t e = s + m * 4;
            for (uint32_t k = 0; k < n; k++) {
                uint32_t q = s;
                for (; q != e; q += n * 4) {
                    wf(g, q, f * rf(g, q));
                    q += n * 4;
                    wf(g, q, f * rf(g, q));
                    q += n * 4;
                    wf(g, q, f * rf(g, q));
                    q += n * 4;
                    wf(g, q, f * rf(g, q));
                }
                s += 4;
                e += 4;
            }
        }
    }
}

void RClampTransformedPoint(const RGuest70 *g, uint32_t p, uint32_t pt, uint32_t scratch, RRectFn148 maxX,
                            RRectFn148 minX, RRectFn148 maxY, RRectFn148 minY, RVcall75 vcall)
{
    uint32_t m = g->rd32(p + 4);
    float px = rf(g, pt), py = rf(g, pt + 4);
    float x = rf(g, m) * px + rf(g, m + 8) * py + rf(g, m + 16);
    float y = px * rf(g, m + 4) + py * rf(g, m + 12) + rf(g, m + 20);
    float rx, ry;
    if (x <= (float)maxX())
        rx = (float)minX() <= x ? x : (float)minX();
    else
        rx = (float)maxX();
    if (y <= (float)maxY())
        ry = (float)minY() <= y ? y : (float)minY();
    else
        ry = (float)maxY();
    wf(g, scratch, rx);
    wf(g, scratch + 4, ry);
    vcall(p, 0xc, scratch, 0, 0, 0, 0);
}
