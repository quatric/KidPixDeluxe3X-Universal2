#include "RLeaf193.h"

static int16_t s16(const RGuest70 *g, uint32_t a)
{
    return (int16_t)g->rd16(a);
}
static uint8_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}

static void post(const RGuest70 *g, uint32_t p, uint32_t rec, uint32_t ptr, RCall8 op)
{
    for (uint32_t i = 0; i < 0x24; i += 4)
        g->wr32(rec + i, 0);
    g->wr16(rec + 4, (int16_t)0xffff);
    g->wr32(rec + 8, 0x44ee);
    g->wr32(rec + 0x1c, ptr);
    op(6, p, rec, 0, 0, 0, 0, 0);
}

uint32_t RScrollMouseMove(const RGuest70 *g, uint32_t p, uint32_t pt, uint32_t scratch, RCall8 op)
{
    int16_t x = (int16_t)pt, y = (int16_t)(pt >> 16);
    g->wr32(scratch + 0x40, pt);
    if (s16(g, p + 0x82) == 0 &&
        (x < s16(g, p + 0x6c) || s16(g, p + 0x70) <= x || y < s16(g, p + 0x6e) || s16(g, p + 0x72) <= y)) {
        if ((int16_t)op(1, g->rd32(p + 0x68), scratch + 0x40, 0, 0, 0, 0, 0) == 0) op(2, p, 0, 0, 0, 0, 0, 0);
    } else if (g->rd32(p + 0x80) != 0) {
        if (s16(g, p + 0x82) == 0 && (int16_t)op(3, p, scratch + 0x40, 0, 0, 0, 0, 0) == 0) return 1;
        uint32_t made = op(4, (uint32_t)(int32_t)x, (uint32_t)(int32_t)y, 0, 0, 0, 0, 0);
        g->wr32(scratch + 0x44, made);
        g->wr32(p + 0x74, op(5, scratch + 0x44, 0, 0, 0, 0, 0, 0));
        post(g, p, scratch, p + 0x74, op);
    }
    return 1;
}

uint32_t RScrollMouseUp(const RGuest70 *g, uint32_t p, uint32_t pt, uint32_t scratch, uint32_t constPtr, RCall8 op)
{
    int16_t x = (int16_t)pt, y = (int16_t)(pt >> 16);
    g->wr32(scratch + 0x40, pt);
    if (s16(g, p + 0x80) != 0) {
        int hit = 0;
        if (s16(g, p + 0x82) != 0)
            hit = 1;
        else if (s16(g, p + 0x6c) <= x && x < s16(g, p + 0x70) && s16(g, p + 0x6e) <= y && y < s16(g, p + 0x72) &&
                 (int16_t)op(3, p, scratch + 0x40, 0, 0, 0, 0, 0) != 0)
            hit = 1;
        if (hit) {
            uint32_t made = op(4, (uint32_t)(int32_t)x, (uint32_t)(int32_t)y, 0, 0, 0, 0, 0);
            g->wr32(scratch + 0x44, made);
            op(7, p, op(5, scratch + 0x44, 0, 0, 0, 0, 0, 0), 0, 0, 0, 0, 0);
            g->wr16(p + 0x80, 0);
            return 1;
        }
    }
    post(g, p, scratch, constPtr, op);
    g->wr16(p + 0x80, 0);
    return 1;
}

void RSetPageCountLabel(const RGuest70 *g, uint32_t p, uint16_t a, uint16_t b, uint32_t scratch, RCall8 releaseFont,
                        RCall8 makeFont, RCall8 getFmt, RCall8 format, RCall8 del, RCall8 alloc, RCall8 refresh)
{
    int big = a > 99 || b > 99;
    if (big != (s16(g, p + 0xa4) != 0)) {
        if (g->rd32(p + 0xa0) != 0) releaseFont(g->rd32(p + 0xa0), 0, 0, 0, 0, 0, 0, 0);
        g->wr32(p + 0xa0, makeFont(big ? 11 : 13, 0, 0, 0, 0, 0, 0, 0));
        g->wr16(p + 0xa4, (int16_t)big);
    }
    uint32_t fmt = getFmt(scratch, 0, 0, 0, 0, 0, 0, 0);
    uint32_t text = scratch + 0x20;
    for (uint32_t i = 0; i < 12; i += 4)
        g->wr32(text + i, 0);
    format(text, 12, fmt, a, b, 0, 0, 0);
    if (g->rd32(p + 0x94) != 0) del(g->rd32(p + 0x94), 0, 0, 0, 0, 0, 0, 0);
    uint32_t n = 0;
    while (rb(g, text + n) != 0)
        n++;
    uint32_t buf = alloc((n + 1) & 0xffff, 0, 0, 0, 0, 0, 0, 0);
    g->wr32(p + 0x94, buf);
    for (uint32_t i = 0; i <= n; i++)
        g->wr8(buf + i, rb(g, text + i));
    refresh(p, 0, 0, 0, 0, 0, 0, 0);
}
