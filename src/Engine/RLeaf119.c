#include "RLeaf119.h"
#include <math.h>

static uint32_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}

void REqualRangeCmp(const RGuest70 *g, uint32_t first, uint32_t last, uint32_t keyp, RCall8 cmp, RCall8 lo, RCall8 hi,
                    uint32_t out[2])
{
    uint32_t local = first;
    int32_t len = (int32_t)(last - first) >> 2;
    for (;;) {
        int32_t len5 = len;
        if (len5 < 1) {
            out[0] = out[1] = local;
            return;
        }
        int32_t half = len5 >> 1;
        uint32_t mid = local + (uint32_t)half * 4;
        if ((cmp(g->rd32(mid), g->rd32(keyp), 0, 0, 0, 0, 0, 0) & 0xff) != 0) {
            local = mid + 4;
            len = len5 - half - 1;
            continue;
        }
        if ((cmp(g->rd32(keyp), g->rd32(mid), 0, 0, 0, 0, 0, 0) & 0xff) != 0) {
            len = half;
            continue;
        }
        out[0] = lo(local, mid, keyp, 0, 0, 0, 0, 0);
        out[1] = hi(mid + 4, local + (uint32_t)len5 * 4, keyp, 0, 0, 0, 0, 0);
        return;
    }
}

void RRadialPaletteFill(const RGuest70 *g, uint32_t out, uint32_t a, uint32_t b, uint32_t scratch, RCall8 build)
{
    build(scratch, a, b, 0, 0, 0, 0, 0);
    for (int32_t y = -0x40; y != 0x40; y++) {
        uint32_t px = out;
        for (int32_t x = -0x40; x != 0x40; x++) {
            int32_t i = (int32_t)(sqrtf((float)x * (float)x + (float)y * (float)y) * 0.5f);
            if (i > 0xff) i = 0xff;
            i *= 3;
            g->wr8(px, (uint8_t)rb(g, scratch + i));
            g->wr8(px + 1, (uint8_t)rb(g, scratch + i + 1));
            g->wr8(px + 2, (uint8_t)rb(g, scratch + i + 2));
            px += 3;
        }
        out += 0x180;
    }
}

uint32_t RFindOrAddNode(const RGuest70 *g, uint32_t p, uint32_t key, uint32_t val, uint32_t scratch, RCall8 find,
                        RCall8 alloc, RCall8 insert)
{
    g->wr32(scratch, key);
    uint32_t hit = find(g->rd32(p + 0x14), g->rd32(p + 0x18), scratch, 0, 0, 0, 0, 0);
    if (hit != g->rd32(p + 0x18)) return g->rd32(hit);
    uint32_t n = alloc(0x1c, 0, 0, 0, 0, 0, 0, 0);
    if (n == 0) return 0;
    g->wr32(n, g->rd32(p + 0x10));
    g->wr32(n + 4, 0);
    g->wr32(n + 12, val);
    g->wr32(n + 8, key);
    g->wr32(n + 20, val);
    g->wr32(n + 16, key);
    g->wr8(n + 24, 0);
    g->wr32(scratch + 4, n);
    insert(p + 0x14, scratch + 4, 0, 0, 0, 0, 0, 0);
    return n;
}

void RFanOutQuadword(const RGuest70 *g, uint32_t p, uint32_t scratch, RVcall64_119 vcall, RCall8 set)
{
    if (g->rd32(p + 0x80) == 0 || g->rd32(p + 0x88) == 0 || g->rd32(p + 0x84) == 0 || g->rd32(p + 0x8c) == 0) return;
    uint64_t v = vcall(p, 0x30);
    g->wr32(scratch, (uint32_t)v);
    set(g->rd32(p + 0x84), scratch, 0, 0, 0, 0, 0, 0);
    g->wr32(scratch, ((uint32_t)(uint16_t)(v >> 48) << 16) | (uint16_t)v);
    set(g->rd32(p + 0x88), scratch, 0, 0, 0, 0, 0, 0);
    g->wr32(scratch, ((uint32_t)(uint16_t)(v >> 16) << 16) | (uint16_t)(v >> 32));
    set(g->rd32(p + 0x8c), scratch, 0, 0, 0, 0, 0, 0);
    g->wr32(scratch, (uint32_t)(v >> 32));
    set(g->rd32(p + 0x80), scratch, 0, 0, 0, 0, 0, 0);
    vcall(p, 0xdc);
    g->wr32(scratch, (uint32_t)vcall(p, 0xbc));
    for (uint32_t i = 0; i != 4; i++) {
        uint32_t t = g->rd32(p + 0xc8 + i * 4);
        if (t != 0) set(t, scratch, 0, 0, 0, 0, 0, 0);
    }
}

uint32_t RRemoveEntry(const RGuest70 *g, uint32_t p, uint32_t a, uint32_t b, RCall8 find, RCall8 find2, RCall8 fin,
                      RCall8 del, RCall8 erase, RCall8 erase2)
{
    uint32_t e = find(g->rd32(p + 4), g->rd32(p + 8), a & 0xffff, b, 0, 0, 0, 0);
    if (g->rd32(p + 8) == e) return 1;
    uint32_t h = find2(g->rd32(p + 0x1c), p + 0x14, a, b, 0, 0, 0, 0);
    if (h != p + 0x14) {
        uint32_t q = g->rd32(h + 0x14);
        g->wr16(q + 10, (int16_t)(g->rd16(q + 10) - 1));
        q = g->rd32(h + 0x14);
        if (g->rd16(q + 10) == 0) {
            fin(q, 0, 0, 0, 0, 0, 0, 0);
            del(q, 0, 0, 0, 0, 0, 0, 0);
        }
        erase(p + 0x10, h, 0, 0, 0, 0, 0, 0);
    }
    del(g->rd32(e), 0, 0, 0, 0, 0, 0, 0);
    erase2(p + 4, e, 0, 0, 0, 0, 0, 0);
    return 0;
}
