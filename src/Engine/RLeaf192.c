#include "RLeaf192.h"
#include <string.h>

static float bitsf(uint32_t u)
{
    float f;
    memcpy(&f, &u, 4);
    return f;
}
static uint8_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}
static void putD(const RGuest70 *g, uint32_t a, double d)
{
    uint32_t w[2];
    memcpy(w, &d, 8);
    g->wr32(a, w[0]);
    g->wr32(a + 4, w[1]);
}

void RLoadStartSounds(const RGuest70 *g, uint32_t p, uint32_t scratch, RCall8 open, RCall8 get, RCall8 alloc,
                      RCall8 ctor, RVcall75 vcall, RCall8 close)
{
    open(scratch, 0, 0, 0, 0, 0, 0, 0);
    uint32_t cfg = g->rd32(scratch);
    for (uint32_t i = 0; i < 4; i++) {
        g->wr16(scratch + 8, 0);
        if (get(cfg, i, scratch + 8, 0, 0, 0, 0, 0) == 0 && (int16_t)g->rd16(scratch + 8) != 0) {
            uint32_t id = (uint32_t)(int32_t)(int16_t)g->rd16(scratch + 8);
            uint32_t kind = i == 2 ? 1 : 2;
            uint32_t obj = alloc(0x44, 0, 0, 0, 0, 0, 0, 0);
            ctor(obj, id, kind, 0, 0, 0, 0, 0);
            g->wr32(p + 0x110 + i * 4, obj);
            if (obj != 0) vcall(obj, 8, 0, 0, 0, 0, 0);
        }
    }
    close(cfg, 0, 0, 0, 0, 0, 0, 0);
}

void RSetFloatWithRange(const RGuest70 *g, uint32_t p, uint32_t fBits, uint32_t u, uint32_t scratch, RVcall75 vcall,
                        RCall8 inRange, RCall8 pre, RCall8 set, RCall8 clearRange, RCall8 post)
{
    float f = bitsf(fBits);
    if (f == bitsf(g->rd32(p + 0x104))) return;
    int pending = 0, hit = 0;
    uint32_t sub = g->rd32(p + 0x1c);
    if (rb(g, p + 0xfa) != 0) {
        putD(g, scratch, (double)f);
        pending = 1;
        putD(g, scratch + 8, (double)((float)(u >> 16) * 65536.0f + (float)(u & 0xffff) + f));
        if ((uint8_t)inRange(sub, scratch, 0, 0, 0, 0, 0, 0) != 0) {
            pending = 0;
            hit = 1;
        }
    }
    uint32_t owner = p + g->rd32(g->rd32(p) - 12);
    uint8_t c = (uint8_t)vcall(owner, 0x94, 0, 0, 0, 0, 0);
    if (c == 0) {
        if (pending) {
            pending = 0;
            set(sub, fBits, 0, 0, 0, 0, 0, 0);
        }
    } else if (pending) {
        pre(sub, 0, 0, 0, 0, 0, 0, 0);
        set(sub, fBits, 0, 0, 0, 0, 0, 0);
    } else {
        pending = 0;
    }
    if (!hit) clearRange(g->rd32(p + 0x20), 0, 0, 0, 0, 0, 0, 0);
    if (pending) post(sub, 0, 0, 0, 0, 0, 0, 0);
    g->wr32(p + 0x104, fBits);
}

uint32_t RFindProcess(const RGuest70 *g, uint32_t p, uint32_t out, uint32_t scratch, RCall8 op)
{
    uint32_t cur = p + 0x18, prev = p + 0x20;
    for (;;) {
        int16_t s;
        do {
            s = (int16_t)op(1, cur, 0, 0, 0, 0, 0, 0);
        } while (s == -600);
        if (s != 0) return 0x2712;
        g->wr8(scratch, 0);
        if ((int16_t)op(2, cur, prev, scratch, 0, 0, 0, 0) != 0) return 4;
        if (rb(g, scratch) != 0) return 0x2712;
        if (g->rd32(prev) == 0 && g->rd32(prev + 4) == 0 && (int16_t)op(1, prev, 0, 0, 0, 0, 0, 0) != 0) return 0x2712;
        int toDict = 0;
        if (g->rd32(p) == 0 && g->rd32(p + 4) == 0) {
            toDict = 1;
        } else {
            if ((int16_t)op(2, p, cur, scratch, 0, 0, 0, 0) != 0) return 4;
            if (rb(g, scratch) == 0) toDict = 1;
        }
        if (!toDict) continue;
        uint32_t dict = op(3, cur, 0xffffffffu, 0, 0, 0, 0, 0);
        if (dict != 0) {
            uint32_t v = op(4, dict, 0, 0, 0, 0, 0, 0);
            if (v != 0) {
                uint32_t str = op(5, p + 8, 0, 0, 0, 0, 0, 0);
                if (op(6, str, v, 0, 0, 0, 0, 0) == 0) {
                    g->wr32(out, g->rd32(cur));
                    g->wr32(out + 4, g->rd32(cur + 4));
                    op(7, dict, 0, 0, 0, 0, 0, 0);
                    return 0;
                }
            }
            op(7, dict, 0, 0, 0, 0, 0, 0);
        }
    }
}
