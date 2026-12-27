#include "RLeaf114.h"
#include <string.h>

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

void RDeallocPlayer(const RGuest70 *g, uint32_t self, RVcall75 vc, RCall8 superDealloc)
{
    uint32_t pl = g->rd32(self + 4);
    vc(pl, 0x9c, 0, 0, 0, 0, 0);
    pl = g->rd32(self + 4);
    if (pl != 0) vc(pl, 4, 0, 0, 0, 0, 0);
    uint32_t cb = g->rd32(self + 8);
    if (cb != 0) vc(cb, 4, 0, 0, 0, 0, 0);
    superDealloc(self, 0, 0, 0, 0, 0, 0, 0);
}

int RAllKeysAccepted(const RGuest70 *g, uint32_t p, int16_t count, uint32_t scratch, uint32_t (*mods)(void), RCall8 cb)
{
    for (int16_t i = 0; i != count; i++, p += 2) {
        g->wr16(scratch, g->rd16(p));
        uint32_t m = mods();
        if (cb(0, (uint16_t)g->rd16(scratch), scratch, m, 0, 0, 0, 0) != 0) return 0;
    }
    return 1;
}

void RCopyKeys(const RGuest70 *g, uint32_t p, uint32_t out, RCall8 next, RCall8 count)
{
    if (rb(g, p + 0x20) == 0) {
        for (uint32_t n = g->rd32(p + 0x14); n != p + 0xc; n = next(n, 0, 0, 0, 0, 0, 0, 0), out += 4)
            g->wr32(out, g->rd32(n + 0x10));
    } else {
        uint32_t n = count(p + 0x24, 0, 0, 0, 0, 0, 0, 0);
        for (uint32_t k = 0; k < n; k++)
            g->wr32(out + 4 * k, k);
    }
}

void RRecomputeScrollScale(const RGuest70 *g, uint32_t p, RFloatCall111 getA, RFloatCall111 getB, RCall8 node,
                           RCall8 set)
{
    float l4 = getA(p), l5 = getB(p);
    float s = (l4 - l5) * 0.0009765625f;
    uint32_t pair = g->rd32(node(p, 0, 0, 0, 0, 0, 0, 0) + 0xc);
    float y = rf(g, pair + 4), x = rf(g, pair);
    wf(g, p + 0x140, ((float)(int)g->rd16(p + 0x132) - x) / s);
    wf(g, p + 0x144, ((float)(int)g->rd16(p + 0x134) - y) / s);
    g->wr32(p + 0x148, 0);
    set(node(p, 0, 0, 0, 0, 0, 0, 0), 2, 0, 0, 0, 0, 0, 0);
}

void RDeliverText(const RGuest70 *g, uint32_t self, const char *text, uint32_t slot, RCall8 getTarget,
                  void (*send)(uint32_t, uint32_t, const char *))
{
    uint32_t t = getTarget(g->rd32(self + 4), 0, 0, 0, 0, 0, 0, 0);
    send(t, slot, text != NULL ? text : "");
}
