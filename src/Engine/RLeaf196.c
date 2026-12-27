#include "RLeaf196.h"
#include <string.h>

static uint8_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}

uint32_t RDispatchEventKind(const RGuest70 *g, uint32_t p, uint32_t ev, uint32_t out, uint32_t gAddr, RVcall75 vcall,
                            RCall8 check, RCall8 cb)
{
    if ((int16_t)g->rd16(p + 0x26) != 0) return (uint16_t)vcall(p, 0x28, ev, out, 0, 0, 0);
    switch (g->rd32(ev)) {
    case 0:
        vcall(p, 0x20, ev, out, 0, 0, 0);
        g->wr16(out, 1);
        return 0;
    case 1:
    case 2:
    case 4:
        return (uint16_t)vcall(p, 0x20, ev, out, 0, 0, 0);
    case 3:
        break;
    default:
        return 1;
    }
    if ((int16_t)g->rd16(ev + 8) == 0) {
        if ((int16_t)g->rd16(p + 0x24) != 0) return 0;
        g->wr16(out, 0);
        return 0;
    }
    uint32_t sentinel = p + 0x10, node = g->rd32(sentinel);
    for (;; node = g->rd32(node)) {
        if (node == sentinel) break;
        uint32_t item = g->rd32(node + 8);
        if ((int16_t)g->rd16(ev + 8) == (int16_t)g->rd16(item)) {
            if ((int16_t)g->rd16(item + 0x16) != 0) {
                for (;;) {
                    uint32_t dat = g->rd32(gAddr);
                    if (dat != 0 &&
                        (int16_t)check(dat, (uint32_t)(int32_t)(int16_t)g->rd16(item + 0x14), 0, 0, 0, 0, 0, 0) != 0)
                        return 1;
                    if ((int16_t)vcall(p, 0x18, (uint32_t)(int32_t)(int16_t)g->rd16(item + 0x14), 0, 0, 0, 0) == 0)
                        return 0;
                }
            }
            break;
        }
    }
    uint32_t r = 0;
    if (g->rd32(p + 0x20) != 0) r = cb(ev, 0, 0, 0, 0, 0, 0, 0);
    g->wr16(out, 0);
    return (uint16_t)r;
}

void RPumpSamples(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t scratch, RCall8 hook, RCall8 write,
                  RCall8 advance)
{
    if (g->rd32(p + 100) == 0 || g->rd32(p + 0x108) == 0 || rb(g, p + 0xd9) == 0) return;
    hook(p + 0xa0, b, 0, 0, 0, 0, 0, 0);
    g->wr8(p + 0xd8, 0);
    if (rb(g, p + 0xd9) == 0) return;
    if (g->rd32(p + 0x10c) == 0) {
        uint32_t h = g->rd32(p + 0x108);
        g->wr32(p + 0x10c, h);
        if (h != 0) {
            g->wr32(p + 0x110, g->rd32(h));
            g->wr32(p + 0x114, g->rd32(h + 4));
        }
    }
    for (;;) {
        uint32_t remaining = g->rd32(p + 0x114), limit = g->rd32(p + 0x170);
        uint32_t size = remaining < limit ? remaining : limit;
        uint32_t frames = size / g->rd32(p + 0x80);
        g->wr32(scratch, 1);
        g->wr32(scratch + 4, g->rd32(p + 0x84));
        g->wr32(scratch + 8, size);
        g->wr32(scratch + 0xc, g->rd32(p + 0x110));
        g->wr32(scratch + 0x10, frames);
        if (write(g->rd32(p + 100), p + 0x24, scratch + 0x10, scratch, 0, 0, 0, 0) != 0) break;
        advance(p + 0x104, g->rd32(p + 0x80) * frames, 1, 0, 0, 0, 0, 0);
        uint32_t w[2] = {g->rd32(p + 0x24), g->rd32(p + 0x28)};
        double total;
        memcpy(&total, w, 8);
        total += (double)frames;
        memcpy(w, &total, 8);
        g->wr32(p + 0x24, w[0]);
        g->wr32(p + 0x28, w[1]);
        if (rb(g, p + 0xd9) == 0 || rb(g, p + 0xd8) != 0 || g->rd32(p + 0x10c) == 0) return;
    }
}
