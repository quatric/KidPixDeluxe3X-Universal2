#include "RLeaf121.h"

static uint32_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}

uint32_t RWheelStep(const RGuest70 *g, uint32_t p, int16_t wheel, int16_t delta, uint32_t pt, uint32_t dat,
                    uint32_t gAddr, RCall8 get, RVcall75 vcall, RCall8 busy)
{
    if (get(dat, 0, 0, 0, 0, 0, 0, 0) == 0) return 0;
    uint32_t owner = get(dat, 0, 0, 0, 0, 0, 0, 0);
    if ((int16_t)vcall(owner, 0x148, 0, 0, 0, 0, 0) != 0) return 0;
    if ((busy(0, 0, 0, 0, 0, 0, 0, 0) & 0xff) != 0) return 0;
    int32_t last = g->rd16(p + 0x6a) - 1;
    int16_t x = (int16_t)pt, y = (int16_t)(pt >> 16);
    int16_t left = (int16_t)g->rd32(p + 0x254);
    int16_t right = (int16_t)(g->rd16(p + 0x258 + (uint32_t)last * 8) + 0x14);
    int16_t top = g->rd16(p + 0x256);
    int16_t bottom = (int16_t)(g->rd16(p + 0x25a + (uint32_t)last * 8) + 0x1e);
    if (!(left <= x && x < right && top <= y && y < bottom)) return 0;
    if ((int16_t)g->rd32(p + 0x6f0) != 0) return 1;
    if (wheel == g->rd16(gAddr)) delta = (int16_t)-delta;
    vcall(p, 0x68, delta < 1, 0, 0, 0, 0);
    return 1;
}

void RListenerAdd(const RGuest70 *g, uint32_t p, uint32_t a, uint32_t b, uint32_t scratch, RCall8 thrower,
                  RCall8 append, RVcall75 vcall)
{
    if (a == 0) {
        thrower(0xffffffce, 0, 0, 0, 0, 0, 0, 0);
        return;
    }
    uint32_t it = g->rd32(p + 4);
    for (;;) {
        if (it == g->rd32(p + 8)) {
            g->wr32(scratch, a);
            g->wr32(scratch + 4, b);
            append(p + 4, scratch, 0, 0, 0, 0, 0, 0);
            if (rb(g, p + 0x10) == 0) {
                vcall(p, 0x10, 0x1fcc0c, p, 0, 0, 0);
                g->wr8(p + 0x10, 1);
            }
        }
        if (a == g->rd32(it) && b == g->rd32(it + 4)) break;
        it += 8;
    }
}

void RListenerRemove(const RGuest70 *g, uint32_t p, uint32_t a, uint32_t b, RCall8 erase, RCall8 empty, RVcall75 vcall)
{
    uint32_t it = g->rd32(p + 4);
    while (it != g->rd32(p + 8)) {
        if (g->rd32(it) == a && g->rd32(it + 4) == b) {
            erase(p + 4, it, 0, 0, 0, 0, 0, 0);
            break;
        }
        it += 8;
    }
    if (rb(g, p + 0x10) != 0 && (empty(p + 4, 0, 0, 0, 0, 0, 0, 0) & 0xff) != 0) {
        vcall(p, 0x14, 0x1fcc0c, p, 0, 0, 0);
        g->wr8(p + 0x10, 0);
    }
}

void RRestartTimer121(const RGuest70 *g, uint32_t p, uint32_t alloc, uint32_t mode, uint32_t scratch, RCall8 reset,
                      RCall8 invalidate, RCall8 release, double (*now)(void), RTimerCreate118 create,
                      uint32_t (*current)(void), RCall8 add)
{
    reset(p, 0, 0, 0, 0, 0, 0, 0);
    if (g->rd32(p + 0x238) != 0) {
        invalidate(g->rd32(p + 0x238), 0, 0, 0, 0, 0, 0, 0);
        release(g->rd32(p + 0x238), 0, 0, 0, 0, 0, 0, 0);
        g->wr32(p + 0x238, 0);
    }
    g->wr32(scratch, 0);
    g->wr32(scratch + 4, g->rd32(p + 0x2c));
    g->wr32(scratch + 8, 0);
    g->wr32(scratch + 12, 0);
    g->wr32(scratch + 16, 0);
    uint32_t t = create(alloc, now() + 0.5, 0.0, 0, 0, 0x44d04, scratch);
    g->wr32(p + 0x238, t);
    if (t != 0) add(current(), t, mode, 0, 0, 0, 0, 0);
}
