#include "RLeaf141.h"

static int16_t ld(const RGuest70 *g, uint32_t a)
{
    return (int16_t)g->rd16(a);
}
static uint16_t sw16(uint16_t u)
{
    return (uint16_t)((u << 8) | (u >> 8));
}

uint32_t RShapeHitTest(const RGuest70 *g, uint32_t p1, uint32_t pt, uint32_t tableAddr, RCall8 hitMask)
{
    int16_t idx;
    if (ld(g, p1 + 0x3e) == -1) {
        idx = ld(g, p1 + 0x40);
        if (idx == -1) return 0;
    } else {
        idx = ld(g, p1 + 0x40);
    }
    uint32_t res = g->rd32(g->rd32(tableAddr) + 0x104 + (uint32_t)((int32_t)idx * 4));
    int16_t s = ld(g, p1 + 0xde);
    if (s != 0) {
        uint32_t q = p1 + 0xde;
        do {
            if (s != -1) {
                int16_t y = (int16_t)((int16_t)(pt >> 16) - ld(g, q + 4));
                int16_t x = (int16_t)((int16_t)pt - ld(g, q + 2));
                if (x > -1 && y > -1) {
                    uint32_t bm = g->rd32(res + 4 + (uint32_t)((int32_t)s * 4)) + res;
                    if (x < (int32_t)sw16((uint16_t)g->rd16(bm)) && y < (int32_t)sw16((uint16_t)g->rd16(bm + 2)) &&
                        (int32_t)hitMask(bm, (uint32_t)(int32_t)x, (uint32_t)(int32_t)y, 0, 0, 0, 0, 0) > 0)
                        return 1;
                }
            }
            s = ld(g, q + 6);
            q += 6;
        } while (s != 0);
    }
    return 0;
}

void RIntroSortFinish(const RGuest70 *g, uint32_t first, uint32_t last, RCall8 cmp, uint32_t scratch, RCall8 loop,
                      RCall8 tail)
{
    if (first == last) return;
    uint32_t depth = 0;
    for (int32_t n = (int32_t)(last - first) >> 2; n != 1; n >>= 1)
        depth++;
    loop(first, last, depth * 2, 0, 0, 0, 0, 0);
    if (((int32_t)(last - first) >> 2) < 0x11) {
        tail(first, last, 0, 0, 0, 0, 0, 0);
    } else {
        uint32_t cur = first + 0x40;
        tail(first, cur, 0, 0, 0, 0, 0, 0);
        for (; last != cur; cur += 4) {
            g->wr32(scratch, g->rd32(cur));
            uint32_t p = cur;
            for (;;) {
                uint32_t prev = p - 4;
                if ((uint8_t)cmp(scratch, prev, 0, 0, 0, 0, 0, 0) == 0) break;
                g->wr32(p, g->rd32(prev));
                p = prev;
            }
            g->wr32(p, g->rd32(scratch));
        }
    }
}

static void loc1(const RGuest70 *g, uint32_t scratch, RCall8 mainBundle, RCall8 localized, RCall8 release,
                 uint32_t *outLoc)
{
    uint32_t s = g->rd32(scratch);
    *outLoc = 0;
    if (s != 0) {
        uint32_t b = mainBundle(0, 0, 0, 0, 0, 0, 0, 0);
        *outLoc = localized(b, s, s, 0, 0, 0, 0, 0);
        release(s, 0, 0, 0, 0, 0, 0, 0);
    }
}

void RLocalizeMenu(const RGuest70 *g, uint32_t menu, uint16_t item, uint8_t flag, uint32_t scratch, RCall8 count,
                   RCall8 copy, RCall8 mainBundle, RCall8 localized, RCall8 release, RCall8 set, RCall8 copyTitle,
                   RCall8 setTitle)
{
    uint16_t last = item;
    uint32_t loc;
    int title = 0;
    if (item == 0xffff) {
        last = (uint16_t)count(menu, 0, 0, 0, 0, 0, 0, 0);
        item = 1;
    } else if (item == 0) {
        title = 1;
    }
    if (!title) {
        for (; item <= last; item++) {
            copy(menu, item, scratch, 0, 0, 0, 0, 0);
            loc1(g, scratch, mainBundle, localized, release, &loc);
            if (g->rd32(scratch) != 0) {
                set(menu, item, loc, 0, 0, 0, 0, 0);
                release(loc, 0, 0, 0, 0, 0, 0, 0);
            }
        }
        if (flag == 0) return;
    }
    copyTitle(menu, scratch, 0, 0, 0, 0, 0, 0);
    loc1(g, scratch, mainBundle, localized, release, &loc);
    if (g->rd32(scratch) != 0) {
        setTitle(menu, loc, 0, 0, 0, 0, 0, 0);
        release(loc, 0, 0, 0, 0, 0, 0, 0);
    }
}
