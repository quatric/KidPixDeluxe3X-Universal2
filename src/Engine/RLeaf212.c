#include "RLeaf212.h"
#include <math.h>
#include <string.h>

static float F(uint32_t v)
{
    float f;
    memcpy(&f, &v, 4);
    return f;
}
static uint32_t cnt(const RGuest70 *g, uint32_t vec)
{
    return (uint32_t)((int32_t)(g->rd32(vec + 4) - g->rd32(vec)) >> 3);
}
static void put(const RGuest70 *g, uint32_t at, uint32_t x, uint32_t y)
{
    g->wr32(at, x);
    g->wr32(at + 4, y);
}

void RFlattenFeedA(const RGuest70 *g, uint32_t self, uint32_t ax, uint32_t ay, uint32_t bx, uint32_t by, uint32_t out,
                   uint32_t scratchA, uint32_t scratchB, RCall8 push, float (*lineY)(uint32_t self),
                   float (*edgeLen)(uint32_t self, float x1, float y1, float x2, float y2))
{
    put(g, scratchA, ax, ay);
    put(g, scratchB, bx, by);
    uint32_t work = self + 8;
    uint32_t n = cnt(g, work);
    float d = fabsf(F(ay) - lineY(self));
    uint32_t pt;
    if (!(d < 2.0f)) {
        if (n == 0) {
            uint32_t m = cnt(g, out);
            if (m == 0) {
                push(work, scratchA, 0, 0, 0, 0, 0, 0);
            } else {
                push(work, g->rd32(out) + m * 8 - 8, 0, 0, 0, 0, 0, 0);
                push(work, scratchB, 0, 0, 0, 0, 0, 0);
            }
            return;
        }
        if (n < 2) {
            push(work, scratchA, 0, 0, 0, 0, 0, 0);
            return;
        }
        push(work, scratchB, 0, 0, 0, 0, 0, 0);
        uint32_t base = g->rd32(self + 8);
        uint32_t p1 = base + n * 8, p15 = base + n * 8 - 8, p2 = base + n * 8 - 16;
        float f13 = F(g->rd32(p15 + 4)), f3 = F(g->rd32(p15)), f4 = F(g->rd32(p2));
        float f5 = F(g->rd32(p1 + 4)), f6 = F(g->rd32(p1)), f7 = F(g->rd32(p2 + 4));
        float l11 = edgeLen(self, F(g->rd32(p2)), F(g->rd32(p2 + 4)), F(g->rd32(p15)), F(g->rd32(p15 + 4)));
        float l12 = edgeLen(self, F(g->rd32(p15)), F(g->rd32(p15 + 4)), F(g->rd32(p1)), F(g->rd32(p1 + 4)));
        float m = (((f5 - f13) * (f3 - f4) - (f6 - f3) * (f13 - f7)) / l11) / l12;
        if (0.0f <= m && m < F(g->rd32(self + 0x14))) return;
        pt = p15;
    } else {
        if (n != 0) push(out, g->rd32(self + 8) + n * 8 - 8, 0, 0, 0, 0, 0, 0);
        push(out, scratchA, 0, 0, 0, 0, 0, 0);
        pt = scratchB;
    }
    push(out, pt, 0, 0, 0, 0, 0, 0);
    g->wr32(self + 0xc, g->rd32(self + 8));
}

void RFlattenFeedB(const RGuest70 *g, uint32_t self, uint32_t ax, uint32_t ay, uint32_t bx, uint32_t by, uint32_t out,
                   uint32_t scratchA, uint32_t scratchB, RCall8 push, float (*lineY)(uint32_t self),
                   float (*dist)(uint32_t self, float x0, float y0, float ax, float ay, float x1, float y1))
{
    put(g, scratchA, ax, ay);
    put(g, scratchB, bx, by);
    uint32_t work = self + 8;
    if (cnt(g, work) == 0) {
        uint32_t m = cnt(g, out);
        if (m != 0) push(work, g->rd32(out) + m * 8 - 8, 0, 0, 0, 0, 0, 0);
    }
    if (cnt(g, out) == 0) push(out, scratchA, 0, 0, 0, 0, 0, 0);
    uint32_t pt;
    for (uint32_t k = 1;; k++) {
        uint32_t base = g->rd32(self + 8);
        if (cnt(g, work) <= k) {
            push(work, scratchA, 0, 0, 0, 0, 0, 0);
            return;
        }
        float l = dist(self, F(g->rd32(base)), F(g->rd32(base + 4)), F(ax), F(ay), F(g->rd32(base + k * 8)),
                       F(g->rd32(base + k * 8 + 4)));
        if (fabsf(F(ay) - lineY(self)) < 2.0f) {
            push(out, g->rd32(self + 8) + cnt(g, work) * 8 - 8, 0, 0, 0, 0, 0, 0);
            push(out, scratchA, 0, 0, 0, 0, 0, 0);
            pt = scratchB;
            break;
        }
        if (F(g->rd32(self + 0x14)) <= l && l != F(g->rd32(self + 0x14))) {
            pt = g->rd32(self + 8) + cnt(g, work) * 8 - 8;
            break;
        }
    }
    push(out, pt, 0, 0, 0, 0, 0, 0);
    g->wr32(self + 0xc, g->rd32(self + 8));
}
