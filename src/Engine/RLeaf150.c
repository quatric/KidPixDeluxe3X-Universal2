#include "RLeaf150.h"

static float rf(const RGuest70 *g, uint32_t a)
{
    union
    {
        uint32_t u;
        float f;
    } c;
    c.u = g->rd32(a);
    return c.f;
}

void RStrokeCurves(const RGuest70 *g, uint32_t p, uint32_t ctx, int16_t dx, int16_t dy, const RCgOps130 *cg,
                   RCurveTo150 curveTo)
{
    cg->setStroke(ctx, 1.0f, 1.0f);
    cg->setFill(ctx, 1.0f, 1.0f);
    cg->lineWidth(ctx, 1.0f);
    uint32_t off = 0;
    float fy = (float)(int32_t)dy, fx = (float)(int32_t)dx;
    for (uint32_t i = 0; i < (uint32_t)(((int32_t)(g->rd32(p + 0x30) - g->rd32(p + 0x2c)) >> 2) * 0xaaaaaaabu); i++) {
        uint32_t first = g->rd32(g->rd32(p + 0x2c) + off);
        cg->moveTo(ctx, rf(g, first) - fx, fy - rf(g, first + 4));
        uint32_t k = 1, o = 0;
        for (;;) {
            uint32_t ent = off + g->rd32(p + 0x2c);
            uint32_t base = g->rd32(ent);
            if ((uint32_t)(((int32_t)(g->rd32(ent + 4) - base) >> 3) * 0xaaaaaaabu) <= k) break;
            uint32_t nx = base + o + 0x18;
            curveTo(ctx, rf(g, o + base + 0x10) - fx, fy - rf(g, o + base + 0x14), rf(g, nx + 8) - fx,
                    fy - rf(g, nx + 12), rf(g, nx) - fx, fy - rf(g, nx + 4));
            k++;
            o += 0x18;
        }
        off += 0xc;
    }
    cg->drawPath();
}
