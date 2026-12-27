#include "RLeaf146.h"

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

void RForwardFloat(uint32_t p, RDoubleCall111 get, RSetFloat146 set)
{
    set(p, (float)get(p), 0);
}

void RForwardFloatExtra(uint32_t p, uint32_t extra, RDoubleCall111 get, RSetFloat146 set)
{
    set(p, (float)get(p), extra);
}

double RFloatOrFn(const RGuest70 *g, uint32_t p, RDoubleCall111 fn)
{
    if (rb(g, p + 0xfc) == 0) return (double)bitsf(g->rd32(g->rd32(p + 0x11c) + 0x5c));
    return fn(p);
}

void RFirstUseStart(const RGuest70 *g, uint32_t p, RVcall75 vcall, RDoubleCall111 get, RSetFloat146 set,
                    void (*after)(void))
{
    if (rb(g, p + 0x30) != 0) return;
    uint32_t base = p + g->rd32(g->rd32(p) - 0xc);
    if ((uint8_t)vcall(base, 0x88, 0, 0, 0, 0, 0) == 0) return;
    g->wr8(p + 0x30, 1);
    float f = (float)get(g->rd32(p + 0x20));
    set(g->rd32(p + 0x18), f, 0);
    after();
}

void RScaleRecords(const RGuest70 *g, uint32_t p, uint32_t a, uint32_t b, RDouble2_118 get, RApply146 apply)
{
    uint32_t cur = p + 4, end = cur + g->rd32(p) * 12;
    float f = (float)get(a, b);
    for (; cur != end; cur += 12) {
        uint32_t n = g->rd32(cur), s = g->rd32(cur + 8), m = g->rd32(cur + 4) >> 3;
        if (m != 0 && s != 0) {
            uint32_t t = s + m * 8;
            for (uint32_t k = 0; k < n; k++) {
                apply(s, t, n, f);
                t += 8;
                s += 8;
            }
        }
    }
}

void RArmDelayTimer(const RGuest70 *g, uint32_t p, uint32_t callback, uint32_t modeAddr, uint32_t scratch,
                    double (*now)(void), RTimerCreate118 create, uint32_t (*current)(void), RCall8 add)
{
    if (g->rd32(p + 0x24) != 0) return;
    g->wr32(scratch, 0);
    g->wr32(scratch + 4, p);
    g->wr32(scratch + 8, 0);
    g->wr32(scratch + 12, 0);
    g->wr32(scratch + 16, 0);
    uint32_t t = create(0, now() + 1.4, 0.0, 0, 0, callback, scratch);
    g->wr32(p + 0x24, t);
    if (t != 0) add(current(), t, g->rd32(modeAddr), 0, 0, 0, 0, 0);
}

int RArmFrameTimer(const RGuest70 *g, uint32_t p, uint32_t cbA, uint32_t cbB, uint32_t callback, uint32_t allocAddr,
                   uint32_t modeAddr, uint32_t scratch, double (*now)(void), RTimerCreate118 create,
                   uint32_t (*current)(void), RCall8 add)
{
    g->wr32(scratch, 0);
    g->wr32(scratch + 4, p);
    g->wr32(scratch + 8, cbA);
    g->wr32(scratch + 12, cbB);
    g->wr32(scratch + 16, 0);
    uint32_t t = create(g->rd32(allocAddr), now(), 0.005, 0, 0, callback, scratch);
    if (t != 0) {
        g->wr32(p + 0x44, t);
        add(current(), t, g->rd32(modeAddr), 0, 0, 0, 0, 0);
    }
    return t == 0;
}
