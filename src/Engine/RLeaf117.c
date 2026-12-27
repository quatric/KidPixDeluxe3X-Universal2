#include "RLeaf117.h"
#include <string.h>

static uint32_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}

void RForEachRun(const RGuest70 *g, uint32_t p, uint32_t a, uint32_t b, int shift, RFloat2_117 scale, RRunOp117 op)
{
    uint32_t n = g->rd32(p);
    float s = scale(a, b);
    for (uint32_t r = p + 4; r != p + n * 12 + 4; r += 12) {
        uint32_t count = g->rd32(r), units = g->rd32(r + 4) >> shift, at = g->rd32(r + 8);
        if (at == 0 || units == 0) continue;
        uint32_t end = at + (units << shift);
        for (uint32_t i = 0; i != count; i++) {
            op(at, end, count, s);
            at += 1u << shift;
            end += 1u << shift;
        }
    }
}

void RApplyScaledLimit(const RGuest70 *g, uint32_t p, RCall8 reset, float (*value)(uint32_t a), RCall8 apply)
{
    if (rb(g, p + 0xfa) == 0) return;
    if (rb(g, p + 0xfb) == 0) reset(g->rd32(p + 0x1c), 0, 0, 0, 0, 0, 0, 0);
    float f = value(g->rd32(p + 0x20));
    if (f <= 0.0f) f = 0.0f;
    uint32_t v = f >= 4294967296.0f ? 0xffffffffu : (uint32_t)f;
    uint32_t lim = g->rd32(p + 0x100);
    apply(g->rd32(p + 0x1c), v < lim ? v : lim, 0, 0, 0, 0, 0, 0);
}

uint32_t RRefreshScale(const RGuest70 *g, uint32_t p, uint32_t flags, uint32_t c, uint32_t d, uint32_t e,
                       RVcall75 vcall, RFloat2_117 value, RSetFloat117 set, RCall8 run)
{
    uint32_t o = g->rd32(p + 0x128);
    if ((rb(g, flags) & 0x10) != 0 || o == 0) return 0;
    if (g->rd32(p + 300) != g->rd32(o + 20)) {
        g->wr32(o + 20, g->rd32(p + 300));
        vcall(o, 0x10, e, 0, 0, 0, 0);
    }
    float f = value(p, 0), cur;
    uint32_t w = g->rd32(o + 4);
    memcpy(&cur, &w, 4);
    if (f != cur) {
        set(o, f);
        o = g->rd32(p + 0x128);
    }
    run(o, c, d, e, 0, 0, 0, 0);
    return 0;
}

void RPushScaledEntry(const RGuest70 *g, uint32_t p, double scale, uint32_t scratch, RCall8 back, RCall8 slow)
{
    uint32_t b = back(p + 0xc, 0, 0, 0, 0, 0, 0, 0), lo = g->rd32(b + 8), hi = g->rd32(b + 12);
    double base, scaled;
    uint64_t bits = ((uint64_t)hi << 32) | lo;
    memcpy(&base, &bits, 8);
    scaled = scale * base;
    uint32_t q0 = g->rd32(p + 0x3c), q1 = g->rd32(p + 0x40);
    uint32_t dst = g->rd32(p + 0x24);
    uint64_t sb;
    memcpy(&sb, &scaled, 8);
    if (dst == g->rd32(p + 0x2c) - 0x10) {
        g->wr32(scratch, q0);
        g->wr32(scratch + 4, q1);
        g->wr32(scratch + 8, (uint32_t)sb);
        g->wr32(scratch + 12, (uint32_t)(sb >> 32));
        slow(p + 0xc, scratch, 0, 0, 0, 0, 0, 0);
        return;
    }
    if (dst != 0) {
        g->wr32(dst, q0);
        g->wr32(dst + 4, q1);
        g->wr32(dst + 8, (uint32_t)sb);
        g->wr32(dst + 12, (uint32_t)(sb >> 32));
    }
    g->wr32(p + 0x24, g->rd32(p + 0x24) + 0x10);
}

void RTessEdge(const RGuest70 *g, int32_t kind, uint32_t v, uint32_t q, RCall8 begin, RTessVertex117 vertex, RCall8 end)
{
    uint32_t ctx = g->rd32(g->rd32(q) + 0x2c);
    if (kind == 4)
        begin(ctx, 0, 0, 0, 0, 0, 0, 0);
    else if (kind == 1 || kind == 2)
        vertex(ctx, (double)(int32_t)g->rd32(v), (double)(int32_t)g->rd32(v + 4), 0.0, v);
    else if (kind == 5)
        end(ctx, 0, 0, 0, 0, 0, 0, 0);
}
