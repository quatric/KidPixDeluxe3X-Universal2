#include "RLeaf161.h"
#include <string.h>

static double rd(const RGuest70 *g, uint32_t a)
{
    uint64_t u = (uint64_t)g->rd32(a) | ((uint64_t)g->rd32(a + 4) << 32);
    double d;
    memcpy(&d, &u, 8);
    return d;
}
static void wd(const RGuest70 *g, uint32_t a, double d)
{
    uint64_t u;
    memcpy(&u, &d, 8);
    g->wr32(a, (uint32_t)u);
    g->wr32(a + 4, (uint32_t)(u >> 32));
}

int32_t RAudioChunkStep(const RGuest70 *g, uint32_t p1, uint32_t p2, uint32_t scratch, RCall8 open, RCall8 ready,
                        RCall8 read, RCall8 check)
{
    g->wr32(scratch, 0);
    uint32_t owner = g->rd32(p1 + 4);
    uint32_t chunk = open(p1 + 0x20, g->rd32(owner + 0x1e8), g->rd32(p1 + 0x1c), 0, 0, 0, 0, 0);
    int32_t st = -0x27;
    if ((uint8_t)ready(owner, 0, 0, 0, 0, 0, 0, 0) != 0) {
        st = (int32_t)read(owner, scratch, p1 + 0x3c, g->rd32(p1 + 8), g->rd32(p1 + 0x1c), chunk, 0, 0);
        wd(g, p1 + 0x3c, (double)g->rd32(p1 + 0x1c) + rd(g, p1 + 0x3c));
    }
    if ((uint8_t)g->rd32(p1 + 0x14) != 0 || st == 0) {
        if ((uint8_t)check(chunk, 0, 0, 0, 0, 0, 0, 0) == 0) {
            g->wr8(g->rd32(p1 + 4) + 0x298, 1);
            st = -0x72;
        } else {
            g->wr8(p1 + 0x14, 0);
            if (st == 0) {
                g->wr32(p2 + 0x10, g->rd32(p2 + 0xc));
                g->wr32(p2 + 0x14, g->rd32(chunk + 0xc));
                g->wr32(p2 + 0x18, g->rd32(chunk + 8));
                g->wr32(p2 + 0x2c, g->rd32(p1 + 0x1c));
                g->wr32(p2 + 4, g->rd32(p1 + 0xc));
                uint32_t u = g->rd32(p1 + 0x18);
                g->wr32(p2 + 0x20, 0x736f756e);
                g->wr32(p2 + 0x24, 1);
                g->wr32(p2 + 0x30, 1);
                g->wr32(p2 + 0x1c, u);
                g->wr32(p2 + 0x34, 0);
                return 0;
            }
        }
    }
    for (uint32_t i = 0; i < 14; i++)
        g->wr32(p2 + 4 * i, 0);
    return st;
}

int32_t RTrackAdvance(const RGuest70 *g, uint32_t p1, uint32_t p2, uint32_t scratch, RCallD161 setPos, RCall8 reset,
                      RCall8 seek, RCall8 load, RCall8 apply, RCallD161 update)
{
    uint32_t s = g->rd32(p1 + 4);
    uint32_t player = g->rd32(g->rd32(s) + 0x24);
    if (player != 0) {
        setPos(player, rd(g, s + 8) * 0.98);
        s = g->rd32(p1 + 4);
    }
    reset(s + 0x28, g->rd32(s + 0x18), 0, 0, 0, 0, 0, 0);
    g->wr32(g->rd32(p1 + 4) + 0x18, 0);
    seek(g->rd32(p1 + 4) + 0x28, p2, 0, 0, 0, 0, 0, 0);
    g->wr32(scratch, 0);
    uint32_t t = g->rd32(p1 + 8);
    uint32_t flag = 1, kind;
    if (t != 0) {
        int16_t t0 = (int16_t)g->rd16(t), t3 = (int16_t)g->rd16(t + 6);
        flag = t3 == 1 || t3 == 3;
        kind = (t0 != 1 && t0 != 3) ? 0 : 1;
    } else {
        kind = 1;
    }
    int32_t r = (int32_t)load(p1, p2, kind, flag, 0, scratch, 0, 0);
    if (r == 0) {
        s = g->rd32(p1 + 4);
        player = g->rd32(g->rd32(s) + 0x24);
        if (player != 0) {
            int32_t v = (int32_t)apply(player, 0, 0, 0, 0, 0, 0, 0);
            if (v != 0) return v;
            s = g->rd32(p1 + 4);
        }
        g->wr32(s + 0x18, p2);
        g->wr32(g->rd32(p1 + 4) + 0x1c, g->rd32(scratch));
        uint32_t s2 = g->rd32(p1 + 4);
        double d = rd(g, s2 + 0x10) + rd(g, s2 + 8);
        wd(g, s2 + 0x10, d);
        player = g->rd32(g->rd32(g->rd32(p1 + 4)) + 0x24);
        if (player != 0) r = (int32_t)update(player, d);
    }
    return r;
}
