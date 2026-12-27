#include "RLeaf153.h"

static int8_t sb(const RGuest70 *g, uint32_t a)
{
    return (int8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}

void RTypedStateInit(const RGuest70 *g, uint32_t p, uint32_t kind, uint32_t vtbl, RCall8 alloc, const RCall8 ctors[5])
{
    static const uint32_t sizes[5] = {8, 0x18, 0x18, 0x24, 0x18};
    g->wr32(p, vtbl);
    g->wr32(p + 8, kind);
    for (uint32_t o = 0x10; o <= 0x28; o += 4)
        g->wr32(p + o, 0);
    if (kind < 1 || kind > 5) return;
    uint32_t obj = alloc(sizes[kind - 1], 0, 0, 0, 0, 0, 0, 0);
    ctors[kind - 1](obj, 0, 0, 0, 0, 0, 0, 0);
    g->wr32(p + 4, obj);
}

/* 0: ok (tm filled), else the error to report */
static uint32_t lookup(const RGuest70 *g, uint32_t p1, RStat153 stat, RLocalTime153 localTime, RCall8 errCode,
                       RTm153 *tm)
{
    uint32_t h = g->rd32(p1);
    if (h == 0 || g->rd32(h + 4) == 0) return 0x2843;
    for (;;) {
        int e = stat(g->rd32(h + 4));
        if (e == 0) break;
        if (e != 4) return errCode(0, 0, 0, 0, 0, 0, 0, 0);
        h = g->rd32(p1);
    }
    if (!localTime(tm)) return 0x2843;
    return 0;
}

void RFileModTime(const RGuest70 *g, uint32_t p1, uint32_t out, RStat153 stat, RLocalTime153 localTime, RCall8 errCode,
                  RCall8 setErr)
{
    RTm153 tm;
    uint32_t err = lookup(g, p1, stat, localTime, errCode, &tm);
    if (err == 0 && stat != 0) {
        g->wr8(out, (uint8_t)tm.sec);
        g->wr8(out + 1, (uint8_t)tm.min);
        g->wr8(out + 2, (uint8_t)tm.hour);
        g->wr8(out + 3, (uint8_t)tm.mday);
        g->wr8(out + 4, (uint8_t)(tm.mon + 1));
        g->wr8(out + 5, tm.year > 0x50 ? (uint8_t)(tm.year - 0x50) : 0);
    }
    setErr(err, 0, 0, 0, 0, 0, 0, 0);
}

uint32_t RFileModTimeEquals(const RGuest70 *g, uint32_t p1, uint32_t p2, RStat153 stat, RLocalTime153 localTime,
                            RCall8 errCode, RCall8 setErr)
{
    RTm153 tm;
    uint32_t err = lookup(g, p1, stat, localTime, errCode, &tm);
    if (err != 0) return (uint16_t)setErr(err, 0, 0, 0, 0, 0, 0, 0);
    if (sb(g, p2) == tm.sec && sb(g, p2 + 1) == tm.min && sb(g, p2 + 2) == tm.hour && sb(g, p2 + 3) == tm.mday &&
        sb(g, p2 + 4) == tm.mon + 1) {
        int y = tm.year > 0x50 ? tm.year - 0x50 : 0;
        return sb(g, p2 + 5) == y;
    }
    return 0;
}
