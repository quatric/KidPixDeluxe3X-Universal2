#include "RLeaf182.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

static uint8_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}
static float bitsf(uint32_t u)
{
    float f;
    memcpy(&f, &u, 4);
    return f;
}
static uint32_t fbits(float f)
{
    uint32_t u;
    memcpy(&u, &f, 4);
    return u;
}
static void putStr(const RGuest70 *g, uint32_t dst, const char *s)
{
    for (;; s++, dst++) {
        g->wr8(dst, (uint8_t)*s);
        if (*s == 0) break;
    }
}
static uint32_t len(const RGuest70 *g, uint32_t s)
{
    uint32_t n = 0;
    while (rb(g, s + n) != 0)
        n++;
    return n;
}
static void catGuest(const RGuest70 *g, uint32_t dst, uint32_t src)
{
    uint32_t n = len(g, dst);
    for (uint32_t i = 0;; i++) {
        g->wr8(dst + n + i, rb(g, src + i));
        if (rb(g, src + i) == 0) break;
    }
}

void RLookupMapEntry(const RGuest70 *g, uint32_t out, uint32_t map, uint32_t key, RCall8 find, RCall8 count)
{
    for (uint32_t i = 0; i < 16; i += 4)
        g->wr32(out + i, 0);
    if (map == 0 || key == 0) return;
    uint32_t node = find(map, key, 0, 0, 0, 0, 0, 0);
    if (node == 0) return;
    uint32_t w = g->rd32(node);
    g->wr32(out + 4, w);
    if (w == 0) return;
    uint32_t str = g->rd32(node + 4);
    g->wr32(out, g->rd32(str - 0xc) != 0 ? str : 0);
    g->wr32(out + 8, count(node, 0, 0, 0, 0, 0, 0, 0));
    g->wr32(out + 12, g->rd32(node + 12));
}

void RZoomLabel(const RGuest70 *g, uint32_t out, uint32_t ctl, uint32_t value, uint32_t scratch, RCall8 split,
                RCall8 alloc, RCall8 name, RCall8 finish)
{
    for (uint32_t i = 0; i < 12; i += 4)
        g->wr32(out + i, 0);
    if (value == 0) return;
    split(value, ctl + 0x564, ctl + 0x568, 0, 0, 0, 0, 0);
    uint32_t buf = alloc(0x1e, 0, 0, 0, 0, 0, 0, 0);
    uint32_t unit = name(ctl + 0x5a4, rb(g, ctl + 0x568), 1, 0, 0, 0, 0, 0);
    if (rb(g, ctl + 0x568) == 0) {
        char tmp[40];
        snprintf(tmp, sizeof tmp, "%-2.1f", (double)bitsf(g->rd32(ctl + 0x564)));
        putStr(g, buf, tmp);
        uint32_t n = len(g, buf);
        g->wr8(buf + n, ' ');
        g->wr8(buf + n + 1, 0);
        catGuest(g, buf, unit);
    } else {
        g->wr8(buf, 0);
        catGuest(g, buf, unit);
    }
    g->wr32(scratch, buf);
    finish(out, scratch, 0, 0, 0, 0, 0, 0);
}

void RZoomLabelCurrent(const RGuest70 *g, uint32_t out, uint32_t ctl, uint32_t gInst, uint32_t scratch, RCall8 getCur,
                       RCall8 level, RDoubleCall111 current, RCall8 apply, RCall8 alloc, RCall8 name, RCall8 finish)
{
    for (uint32_t i = 0; i < 12; i += 4)
        g->wr32(out + i, 0);
    uint32_t cur = getCur(gInst, 0, 0, 0, 0, 0, 0, 0);
    if (cur == 0) return;
    uint32_t lvl = level(cur, 0xffffffffu, 0, 0, 0, 0, 0, 0);
    if (lvl == 0) return;
    uint32_t buf = alloc(0x1e, 0, 0, 0, 0, 0, 0, 0);
    float v = (float)current(0);
    g->wr32(ctl + 0x564, fbits(v));
    g->wr8(ctl + 0x568, 0);
    apply(lvl, fbits(v), 0, 0, 0, 0, 0, 0);
    char tmp[40];
    snprintf(tmp, sizeof tmp, "%-2.1f", (double)bitsf(g->rd32(ctl + 0x564)));
    putStr(g, buf, tmp);
    uint32_t n = len(g, buf);
    g->wr8(buf + n, ' ');
    g->wr8(buf + n + 1, 0);
    catGuest(g, buf, name(ctl + 0x5a4, rb(g, ctl + 0x568), 1, 0, 0, 0, 0, 0));
    g->wr32(scratch, buf);
    finish(out, scratch, 0, 0, 0, 0, 0, 0);
}

void RToggleTimer(const RGuest70 *g, uint32_t p, uint32_t vtbl, RCall8 alloc, RCall8 init, RDoubleCall111 rate,
                  RCall8 destroy)
{
    if (rb(g, p + 0x168) == 0) {
        if (g->rd32(p + 0x164) != 0) return;
        uint32_t obj = alloc(0x14, 0, 0, 0, 0, 0, 0, 0);
        init(obj, 0, 0, 0, 0, 0, 0, 0);
        g->wr32(obj + 8, p);
        g->wr32(obj + 12, 0);
        g->wr32(obj, vtbl);
        int32_t d = (int32_t)(2.0 / rate(0));
        g->wr32(obj + 16, d < 2 ? 1u : (uint32_t)d);
        g->wr32(p + 0x164, obj);
    } else {
        destroy(p, 0, 0, 0, 0, 0, 0, 0);
        g->wr32(p + 0x164, 0);
    }
}

void RSetupStream(const RGuest70 *g, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t scratch, uint32_t cb,
                  RVcall75 vcall, RCall8 setup, RCall8 attach, RCall8 freeF, RCall8 finish, RCall8 throwErr)
{
    if (p2 == 0) {
        throwErr(0xffffff8e, 0, 0, 0, 0, 0, 0, 0);
        return;
    }
    int flag = (int16_t)g->rd16(p2 + 0xd4) == -1 && g->rd32(p1 + 0x54) == 2 && p3 == 1;
    uint32_t stream = vcall(p1, 0x7c, p3, (uint32_t)flag, 0, 0, 0);
    g->wr32(p1 + 0x3c, stream);
    g->wr32(scratch + 20, cb);
    g->wr32(scratch + 24, p2);
    setup(scratch, scratch + 20, 8, 64000, 0, 0, 0, 0);
    g->wr32(scratch + 12, 1);
    g->wr32(scratch + 16, 0);
    attach(g->rd32(p1 + 0x3c), scratch, 0, 0, 0, 0, 0, 0);
    freeF(g->rd32(scratch), 0, 0, 0, 0, 0, 0, 0);
    finish(p1, p4, p2, 0, 0, 0, 0, 0);
}
