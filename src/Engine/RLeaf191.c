#include "RLeaf191.h"

static int16_t s16(const RGuest70 *g, uint32_t a)
{
    return (int16_t)g->rd16(a);
}
static uint8_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}

int RDisplayMeets(const RGuest70 *g, uint32_t req, uint32_t out, RCall8 getMainDevice, RCall8 hasDepth)
{
    uint32_t main = getMainDevice(0, 0, 0, 0, 0, 0, 0, 0);
    uint32_t rec = g->rd32(main);
    g->wr32(out, main);
    g->wr16(out + 4, (int16_t)(s16(g, rec + 0x28) - s16(g, rec + 0x24)));
    g->wr16(out + 6, (int16_t)(s16(g, rec + 0x26) - s16(g, rec + 0x22)));
    g->wr16(out + 8, (int16_t)g->rd16(g->rd32(g->rd32(rec + 0x16)) + 0x20));
    if (g->rd32(req + 4) == 0xffffffffu && s16(g, req + 8) == -1) return 1;
    uint16_t d = g->rd16(req + 8);
    if (d < 0x11) {
        if (d > 8) d = 0x10;
    } else {
        d = 0x20;
    }
    uint32_t dev = getMainDevice(0, 0, 0, 0, 0, 0, 0, 0);
    if ((int16_t)hasDepth(dev, (uint32_t)(int32_t)(int16_t)d, 0, 0, 0, 0, 0, 0) != 0) g->wr16(out + 8, (int16_t)d);
    uint16_t w = g->rd16(req + 4), h = g->rd16(req + 6), rd = g->rd16(req + 8);
    int wOk = w == 0xffff || w <= g->rd16(out + 4);
    int hOk = h == 0xffff || h <= g->rd16(out + 6);
    int dOk = rd == 0xffff || rd <= g->rd16(out + 8);
    return wOk && hOk && dOk;
}

uint32_t RDrawMeasuredText(const RGuest70 *g, uint32_t p, uint32_t chars, uint32_t length, uint32_t p4, uint32_t p5,
                           int16_t p6, int16_t p7, uint32_t p8, int16_t p9, uint32_t p10, uint32_t gGlobal,
                           RCall8 createString, RCallPair151 measure, RCall8 plain, RCall8 styled, RCall8 release)
{
    if (g->rd32(p + 0x1c) != 0 && rb(g, p + 4) != 0 && 1 < length) {
        uint32_t str = createString(chars, length, 0, 0, 0, 0, 0, 0);
        if (str != 0) {
            uint64_t m = measure(g->rd32(p + 0x1c), str, gGlobal, 0);
            if ((int32_t)(uint32_t)(m >> 32) < 1) {
                plain(p, p4, 0, 0, 0, 0, 0, 0);
            } else {
                styled(p, str, p4, p5, (uint32_t)(int32_t)p6, (uint32_t)(int32_t)p7, p8, (uint32_t)(int32_t)p9);
            }
            release(str, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    g->wr32(p + 0x10, p10);
    return 0;
}

int32_t RReleaseWindowRecord(const RGuest70 *g, uint32_t p, int16_t p2, RCall8 clearList, RCall8 probe, RCall8 enter,
                             RCall8 closeF, RCall8 leave, RCall8 finish)
{
    uint32_t n = 0, list = p + 0x34;
    for (uint32_t node = g->rd32(list); node != list; node = g->rd32(node))
        n++;
    uint32_t result = n != 0;
    clearList(list, 0, 0, 0, 0, 0, 0, 0);
    uint32_t obj = g->rd32(p + 0x28);
    if (obj == 0) return (int16_t)result;
    uint32_t local = 0;
    if (s16(g, p + 0x2e) == 0) {
        if (p2 != 0) {
            uint32_t u = probe(obj, 0, 0, 0, 0, 0, 0, 0);
            if (u != 0) result = u;
            obj = g->rd32(p + 0x28);
        }
    } else {
        local = enter(1, 0, 0, 0, 0, 0, 0, 0);
        obj = g->rd32(p + 0x28);
    }
    uint32_t r =
        closeF(obj, s16(g, p + 0x30) != 0 && s16(g, p + 0x2e) == 0, (uint32_t)(int32_t)s16(g, p + 0x2e), 0, 0, 0, 0, 0);
    if (s16(g, p + 0x2e) != 0) leave(local, 0, 0, 0, 0, 0, 0, 0);
    if (r == 0) finish(p + 4, p + 0x20, 0, 0, 0, 0, 0, 0);
    if (result == 0) result = r;
    g->wr16(p + 0x30, 0);
    g->wr32(p + 0x28, 0);
    return (int16_t)result;
}
