#include "RLeaf120.h"

static uint32_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}
static uint16_t ld(const RGuest70 *g, uint32_t a)
{
    return (uint16_t)g->rd16(a);
}
static void swp(const RGuest70 *g, uint32_t a)
{
    uint16_t u = ld(g, a);
    g->wr16(a, (int16_t)(uint16_t)((u << 8) | (u >> 8)));
}

void RSwapRecordTableOut(const RGuest70 *g, uint32_t p, RCall8 swap)
{
    for (uint16_t i = 0; i < ld(g, p + 2); i++) {
        uint32_t rec = p + 4 + (uint32_t)i * 8;
        uint32_t a = p + ld(g, rec + 4);
        uint16_t n = ld(g, a);
        for (uint16_t k = 0; k < n; k++) {
            swp(g, a + 2 + k * 4u);
            swp(g, a + 4 + k * 4u);
        }
        swp(g, a);
        uint32_t b = p + ld(g, rec + 6);
        n = ld(g, b);
        for (uint16_t k = 0; k < n; k++) {
            swp(g, b + 4 + k * 4u);
            swp(g, b + 2 + k * 4u);
        }
        swp(g, b);
        swap(rec, 0, 0, 0, 0, 0, 0, 0);
    }
    swp(g, p);
    swp(g, p + 2);
}

void RSwapRecordTableIn(const RGuest70 *g, uint32_t p, RCall8 swap)
{
    swp(g, p);
    swp(g, p + 2);
    for (uint16_t i = 0; i < ld(g, p + 2); i++) {
        uint32_t rec = p + 4 + (uint32_t)i * 8;
        swap(rec, 0, 0, 0, 0, 0, 0, 0);
        uint32_t a = p + ld(g, rec + 4);
        swp(g, a);
        for (uint16_t k = 0; k < ld(g, a); k++) {
            swp(g, a + 2 + k * 4u);
            swp(g, a + 4 + k * 4u);
        }
        uint32_t b = p + ld(g, rec + 6);
        swp(g, b);
        for (uint16_t k = 0; k < ld(g, b); k++) {
            swp(g, b + 4 + k * 4u);
            swp(g, b + 2 + k * 4u);
        }
    }
}

uint32_t RPutRecordsA(const RGuest70 *g, uint32_t p, uint32_t rec, int32_t n, uint32_t scratch, RCall8 put, RCall8 put8,
                      RCall8 put20)
{
    for (;;) {
        g->wr16(scratch, (int16_t)((ld(g, scratch) & 0xff00) | rb(g, rec)));
        if (put(p, 1, scratch, 0, 0, 0, 0, 0) != 0) break;
        if (rb(g, rec) != 0) {
            g->wr16(scratch, g->rd16(rec + 2));
            if (put(p, 2, scratch, 0, 0, 0, 0, 0) != 0) break;
            g->wr16(scratch, g->rd16(rec + 4));
            if (put(p, 2, scratch, 0, 0, 0, 0, 0) != 0 || put8(p, rec + 8, 0, 0, 0, 0, 0, 0) != 0 ||
                (n > 1 && put20(p, rec + 0x20, 1, 0, 0, 0, 0, 0) != 0))
                break;
        }
        uint32_t bits = g->rd32(p + 8) * 8 + g->rd32(p + 12);
        if ((bits & 7) != 0) bits = (bits + 8) - (bits & 7);
        g->wr32(p + 8, bits >> 3);
        g->wr32(p + 12, bits & 7);
        if (rb(g, rec) == 0) {
            g->wr32(p + 4, 0);
            return 0;
        }
        rec += 0x30;
    }
    return g->rd32(p + 4);
}

uint32_t RPutRecordsB(const RGuest70 *g, uint32_t p, uint32_t rec, uint32_t scratch, RCall8 put, RCall8 put18)
{
    for (;;) {
        uint32_t start = g->rd32(p + 8);
        g->wr32(scratch, g->rd32(scratch) & 0xffff0000u);
        if (put(p, 2, scratch, 0, 0, 0, 0, 0) != 0) break;
        g->wr32(scratch, (g->rd32(scratch) & 0xffff0000u) | ld(g, rec + 2));
        if (put(p, 2, scratch, 0, 0, 0, 0, 0) != 0 || put18(p, rec + 4, 0, 0, 0, 0, 0, 0) != 0) break;
        if (g->rd16(rec) == 0) {
            g->wr32(p + 4, 0);
            return 0;
        }
        uint32_t end = g->rd32(p + 8);
        g->wr32(p + 8, start);
        g->wr32(p + 12, 0);
        g->wr32(scratch, (end & 0xffff) - start);
        if (put(p, 4, scratch, 0, 0, 0, 0, 0) != 0) break;
        g->wr32(p + 8, end);
        g->wr32(p + 12, 0);
        if (g->rd16(rec) == 0) {
            g->wr32(p + 4, 0);
            return 0;
        }
        rec += 8;
    }
    return g->rd32(p + 4);
}
