#include "RLeaf197.h"

static uint8_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}

static void memmoveG(const RGuest70 *g, uint32_t dst, uint32_t src, uint32_t n)
{
    if (dst < src) {
        for (uint32_t i = 0; i < n; i++)
            g->wr8(dst + i, rb(g, src + i));
    } else {
        for (uint32_t i = n; i > 0; i--)
            g->wr8(dst + i - 1, rb(g, src + i - 1));
    }
}

void RVectorRangeInsert(const RGuest70 *g, uint32_t vec, uint32_t pos, uint32_t first, uint32_t last, RCall8 alloc,
                        RCall8 copyRange, RCall8 copyBack, RCall8 del, RCall8 lengthError)
{
    if (last == first) return;
    uint32_t bytes = last - first;
    uint32_t cnt = (uint32_t)((int32_t)bytes >> 2);
    uint32_t end = g->rd32(vec + 4);
    if ((uint32_t)((int32_t)(g->rd32(vec + 8) - end) >> 2) < cnt) {
        uint32_t size = (uint32_t)((int32_t)(end - g->rd32(vec)) >> 2);
        if (0x3fffffffu - size < cnt) lengthError(0, 0, 0, 0, 0, 0, 0, 0);
        uint32_t add = cnt <= size ? size : cnt;
        uint32_t cap = size + add;
        if (cap < size) cap = 0x3fffffff;
        uint32_t nb = alloc(vec, cap, 0, 0, 0, 0, 0, 0);
        uint32_t p = copyRange(g->rd32(vec), pos, nb, 0, 0, 0, 0, 0);
        memmoveG(g, p, first, bytes);
        uint32_t ne = copyRange(pos, g->rd32(vec + 4), p + bytes, 0, 0, 0, 0, 0);
        if (g->rd32(vec) != 0) del(g->rd32(vec), 0, 0, 0, 0, 0, 0, 0);
        g->wr32(vec, nb);
        g->wr32(vec + 4, ne);
        g->wr32(vec + 8, nb + cap * 4);
        return;
    }
    uint32_t after = (uint32_t)((int32_t)(end - pos) >> 2);
    if (cnt < after) {
        copyRange(end - cnt * 4, end, end, 0, 0, 0, 0, 0);
        g->wr32(vec + 4, g->rd32(vec + 4) + cnt * 4);
        copyBack(pos, end - cnt * 4, end, 0, 0, 0, 0, 0);
    } else {
        uint32_t mid = after * 4 + first;
        memmoveG(g, end, mid, last - mid);
        uint32_t ne = (cnt - after) * 4 + g->rd32(vec + 4);
        g->wr32(vec + 4, ne);
        copyRange(pos, end, ne, 0, 0, 0, 0, 0);
        g->wr32(vec + 4, g->rd32(vec + 4) + after * 4);
        bytes = mid - first;
    }
    memmoveG(g, pos, first, bytes);
}
