#include "RLeaf130.h"
#include <string.h>

static float rf(const RGuest70 *g, uint32_t a)
{
    uint32_t w = g->rd32(a);
    float f;
    memcpy(&f, &w, 4);
    return f;
}

void REmitPairs(const RGuest70 *g, uint32_t p1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6,
                uint32_t a7, int32_t count, uint32_t scratch, RCall8 conv, RCall8 emit)
{
    if (count == 0 || 8 < count) count = 8;
    uint32_t in = scratch + 0x40;
    g->wr32(in, a2);
    g->wr32(in + 4, a3);
    g->wr32(in + 8, a4);
    g->wr32(in + 12, a5);
    g->wr32(in + 16, a6);
    g->wr32(in + 20, a7);
    conv(in, scratch, (uint32_t)count, 0, 0, 0, 0, 0);
    for (int32_t i = 0; i < count; i++)
        emit(p1, g->rd32(scratch + (uint32_t)i * 8), g->rd32(scratch + (uint32_t)i * 8 + 4), 0, 0, 0, 0, 0);
}

void REqualRangeStride18(const RGuest70 *g, uint32_t first, uint32_t last, uint32_t keyp, RCall8 cmp, RCall8 lo,
                         RCall8 hi, uint32_t out[2])
{
    uint32_t local = first;
    int32_t len = (int32_t)((uint32_t)((int32_t)(last - first) >> 3) * 0xaaaaaaabu);
    for (;;) {
        int32_t len5 = len;
        if (len5 < 1) {
            out[0] = out[1] = local;
            return;
        }
        int32_t half = len5 >> 1;
        uint32_t mid = local + (uint32_t)half * 0x18;
        if ((cmp(g->rd32(mid + 4), g->rd32(keyp), 0, 0, 0, 0, 0, 0) & 0xff) != 0) {
            local = mid + 0x18;
            len = len5 - half - 1;
            continue;
        }
        if ((cmp(g->rd32(keyp), g->rd32(mid + 4), 0, 0, 0, 0, 0, 0) & 0xff) != 0) {
            len = half;
            continue;
        }
        out[0] = lo(local, mid, keyp, 0, 0, 0, 0, 0);
        out[1] = hi(mid + 0x18, local + (uint32_t)len5 * 0x18, keyp, 0, 0, 0, 0, 0);
        return;
    }
}

void RStrokePolylines(const RGuest70 *g, uint32_t p, uint32_t ctx, int16_t dx, int16_t dy, const RCgOps130 *cg)
{
    cg->setStroke(ctx, 1.0f, 1.0f);
    cg->setFill(ctx, 1.0f, 1.0f);
    cg->lineWidth(ctx, 1.0f);
    uint32_t n = (uint32_t)((int32_t)(g->rd32(p + 0x20) - g->rd32(p + 0x1c)) >> 2) * 0xaaaaaaabu;
    uint32_t off = 0;
    for (uint32_t i = 0; i < n; i++) {
        uint32_t pts = g->rd32(g->rd32(p + 0x1c) + off);
        cg->moveTo(ctx, rf(g, pts) - (float)(int)dx, (float)(int)dy - rf(g, pts + 4));
        for (uint32_t u = 1;; u++) {
            uint32_t e = g->rd32(p + 0x1c) + off;
            uint32_t begin = g->rd32(e), end = g->rd32(e + 4);
            if (!(u < (uint32_t)((int32_t)(end - begin) >> 3))) break;
            uint32_t pt = begin + u * 8;
            cg->lineTo(ctx, rf(g, pt) - (float)(int)dx, (float)(int)dy - rf(g, pt + 4));
        }
        off += 0xc;
    }
    cg->drawPath();
}

int16_t RFindChunk(const RGuest70 *g, uint32_t p, int16_t skipText, int16_t skipWave, uint32_t scratch, RCall8 fetch,
                   RVcall75 vcall)
{
    g->wr32(scratch, 0x003489c0);
    g->wr16(scratch + 4, 0);
    g->wr32(scratch + 8, 0);
    for (;;) {
        int16_t s = (int16_t)fetch(p, scratch, scratch + 8, 0x3f3f504f, 0, 0, 0, 0);
        if (s == 0) return 0;
        uint32_t c = g->rd32(scratch + 8);
        if (c != 0 && g->rd16(c + 0x34) != 0) continue;
        if (c == 0) return 0;
        uint32_t type = g->rd32(c + 8);
        if (type == 0x74545854) {
            if (skipText != 0) continue;
        } else if (type == 0x74574156 && skipWave != 0 && g->rd16(c + 0x44) == 0) {
            continue;
        }
        if ((int16_t)vcall(c, 0x50, 0, 0, 0, 0, 0) != 0) return 1;
    }
}

void RCreateWindowAtPoint(const RGuest70 *g, uint32_t p, uint32_t dat, uint32_t scratch, RCall8 getPoint, RCall8 find,
                          RCall8 create, RCall8 lookup)
{
    uint32_t pt = getPoint(dat, 0, 0, 0, 0, 0, 0, 0);
    int16_t x = (int16_t)pt, y = (int16_t)(pt >> 16);
    if (!(g->rd16(p + 100) <= x && x < g->rd16(p + 0x68) && g->rd16(p + 0x66) <= y && y < g->rd16(p + 0x6a))) return;
    g->wr32(scratch, pt);
    int32_t a = g->rd16(p + 0x102);
    int16_t s =
        (int16_t)find((uint32_t)a, (uint32_t)(g->rd16(p + 0x102) - 1 + (int32_t)g->rd16(p + 0x104)), 0, 0, 0, 0, 0, 0);
    s = (int16_t)create(0x800000, (uint32_t)(int32_t)s, scratch, 0, 0, 0, 0, 0);
    uint32_t w = lookup((uint32_t)(int32_t)s, 0, 0, 0, 0, 0, 0, 0);
    g->wr32(w + 0x2c, 0x13a53e);
    g->wr32(w + 200, g->rd32(p + 0x10c));
    uint32_t q = g->rd32(p + 0x10c) + 2;
    g->wr16(q, (int16_t)(g->rd16(q) + 1));
    g->wr8(w + 0xc0, 1);
    uint32_t right = g->rd32(p + 0x68);
    g->wr32(w + 0xb8, g->rd32(p + 100));
    g->wr32(w + 0xbc, right);
}
