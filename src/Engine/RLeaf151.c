#include "RLeaf151.h"

static uint8_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}

void RMergeSortedLists(const RGuest70 *g, uint32_t p1, uint32_t p2, uint32_t scratch, RCall8 copy, RCall8 drop,
                       RCall8 less, RCall8 move)
{
    if (p1 == p2) return;
    uint32_t a = g->rd32(p1), b = g->rd32(p2);
    uint32_t ta = scratch, tb = scratch + 0x20;
    while (a != p1) {
        if (b == p2) return;
        copy(ta, a + 8, 0, 0, 0, 0, 0, 0);
        copy(tb, b + 8, 0, 0, 0, 0, 0, 0);
        uint32_t r = less(tb, ta, 0, 0, 0, 0, 0, 0);
        drop(tb, 0, 0, 0, 0, 0, 0, 0);
        drop(ta, 0, 0, 0, 0, 0, 0, 0);
        if ((uint8_t)r == 0) {
            a = g->rd32(a);
        } else {
            uint32_t next = g->rd32(b);
            move(a, b, 0, 0, 0, 0, 0, 0);
            b = next;
        }
    }
    if (b != p2) move(p1, b, 0, 0, 0, 0, 0, 0);
}

uint32_t RFindOrCreateNode(const RGuest70 *g, uint32_t p1, uint32_t key, uint32_t p3, uint32_t scratch,
                           RCallPair151 lower, RCall8 alloc, RCall8 insert)
{
    uint32_t k = g->rd32(key);
    uint64_t r = lower(g->rd32(p3), g->rd32(p3 + 4), k, (uint8_t)k);
    uint32_t lo = (uint32_t)r, hi = (uint32_t)(r >> 32);
    uint32_t node = 0;
    g->wr32(scratch, 0);
    if (lo == hi) {
        node = alloc(0x18, 0, 0, 0, 0, 0, 0, 0);
        g->wr32(scratch, node);
        if (node == 0) {
            g->wr32(scratch, 0);
        } else {
            g->wr32(node, k);
            g->wr32(node + 4, k);
            g->wr16(node + 8, (int16_t)g->rd16(key + 4));
            for (uint32_t i = 0; i < 6; i++)
                g->wr8(node + 10 + i, rb(g, key + 6 + i));
            g->wr32(node + 16, p1);
            g->wr32(node + 20, 0);
            insert(p3, lo, scratch, 0, 0, 0, 0, 0);
        }
    } else {
        g->wr32(scratch, g->rd32(lo));
    }
    return g->rd32(scratch);
}
