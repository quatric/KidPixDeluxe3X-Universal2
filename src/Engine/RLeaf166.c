#include "RLeaf166.h"

static uint8_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}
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

static void addPoint(const RGuest70 *g, uint32_t vec, float x, float y, uint32_t scratch, RCall8 push)
{
    uint32_t begin = g->rd32(vec);
    uint32_t n = (g->rd32(vec + 4) - begin) >> 3;
    g->wr32(scratch, fbits(x));
    g->wr32(scratch + 4, fbits(y));
    if (n >= 2) {
        uint32_t p1 = begin - 0x10 + n * 8, p2 = begin - 8 + n * 8;
        float a = rf(g, p1);
        int xs = a == rf(g, p2) && a == x;
        float b = rf(g, p1 + 4);
        int ys = b == rf(g, p2 + 4) && b == y;
        if (xs || ys) {
            g->wr32(p2, fbits(x));
            g->wr32(p2 + 4, fbits(y));
            return;
        }
    }
    push(vec, scratch, 0, 0, 0, 0, 0, 0);
}

void RAppendPolylinePoints(const RGuest70 *g, uint32_t vec, float x1, float y1, float x2, float y2, uint32_t scratch,
                           RCall8 push)
{
    addPoint(g, vec, x1, y1, scratch, push);
    addPoint(g, vec, x2, y2, scratch, push);
}

uint64_t RStyleEntryLookup(const RGuest70 *g, uint32_t table, uint32_t count, int16_t idx, uint32_t obj, uint32_t out,
                           uint32_t defaultEntry)
{
    uint32_t ent;
    if ((rb(g, out + 4) & 2) == 0) {
        int16_t s = 0;
        if (obj == 0 || (s = (int16_t)g->rd16(obj + 0x28)) < 1 || (int16_t)count < s) {
            g->wr32(out + 4, g->rd32(out + 4) & 0xfffffff2);
        } else {
            idx = (int16_t)(s - 1);
            uint32_t u7 = rb(g, obj + 0x33) & 1;
            uint32_t u3 = g->rd32(out + 4);
            uint32_t u8 = (uint32_t)(rb(g, obj + 0x34) & 1) << 2;
            g->wr32(out + 4, (u3 & 0xfffffff2) | u7 | u8 | ((uint32_t)(rb(g, obj + 0x35) & 1) << 3));
        }
        ent = table + (uint32_t)((int32_t)idx * 8);
        g->wr32(out, g->rd32(ent + 4));
    } else {
        uint32_t it = table + count * 8, off = count * 8, c = count;
        ent = defaultEntry;
        for (; c != 0; c--) {
            uint32_t k = it - 4;
            it -= 8;
            if (g->rd32(out) == g->rd32(k)) {
                ent = off + table - 8;
                break;
            }
            off -= 8;
        }
    }
    return (uint64_t)g->rd32(ent) | ((uint64_t)g->rd32(ent + 4) << 32);
}

void RRenderSampleSteps(const RGuest70 *g, uint32_t p, uint32_t limit, uint32_t scratch, RVcall75 vcall, RCall8 init,
                        RCall8 pos, RCall8 busy, RCall8 render)
{
    uint32_t rec = scratch, out = scratch + 0x40;
    init(rec, 0, 0, 0, 0, 0, 0, 0);
    g->wr32(out, 0);
    uint32_t lock1 = p + 0x1c4;
    uint8_t held = (uint8_t)vcall(lock1, 8, 0, 0, 0, 0, 0);
    uint32_t cur = pos(p + 0x14, 0, 0, 0, 0, 0, 0, 0);
    if (cur < limit) {
        uint32_t step = g->rd32(p + 0x10);
        if (held) vcall(lock1, 0xc, 0, 0, 0, 0, 0);
        for (uint32_t k = 0; k < (limit - cur) / step; k++) {
            if ((uint8_t)busy(p + 0x15c, 0, 0, 0, 0, 0, 0, 0) != 0) return;
            if (rb(g, p + 0x218) == 0) return;
            if (rb(g, p + 0x219) != 0) return;
            uint32_t lock2 = p + 0x16c;
            uint8_t h2 = (uint8_t)vcall(lock2, 8, 0, 0, 0, 0, 0);
            g->wr32(rec, g->rd32(p + 0x1c));
            g->wr32(rec + 4, g->rd32(p + 0x20));
            render(p, out, rec, g->rd32(p + 0x10), 0, 0, 0, 0);
            if (h2) vcall(lock2, 0xc, 0, 0, 0, 0, 0);
        }
    } else if (held) {
        vcall(lock1, 0xc, 0, 0, 0, 0, 0);
    }
}
