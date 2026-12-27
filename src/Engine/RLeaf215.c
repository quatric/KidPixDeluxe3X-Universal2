#include "RLeaf215.h"

static uint8_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}

static void putStr(const RGuest70 *g, uint32_t dst, const uint8_t *s)
{
    uint32_t i = 0;
    for (; s[i] != 0; i++)
        g->wr8(dst + i, s[i]);
    g->wr8(dst + i, 0);
}

void RSplitBackslashString(const RGuest70 *g, uint32_t pstr, uint32_t out2, uint32_t out3)
{
    uint8_t A[262] = {0}, B[262] = {0}, C[262] = {0};
    uint32_t len = rb(g, pstr);
    for (uint32_t i = 0; i < len; i++)
        A[i] = rb(g, pstr + 1 + i);
    int s1 = 0, s2 = 0;
    uint32_t ib = 0, ic = 0, pos = 0;
    for (uint32_t i = 0; i < len; i++) {
        if (s1) {
            if (s2)
                C[ic++] = A[i];
            else if (A[i] == '\\')
                s2 = 1;
            else
                B[ib++] = A[i];
        } else if (A[i] == '\\') {
            pos = i;
            s1 = 1;
        }
    }
    if (s2) C[ic] = 0;
    if (s1) {
        B[ib] = 0;
        A[pos] = 0;
        if (s2) {
            putStr(g, pstr, A);
            putStr(g, out2, B);
            putStr(g, out3, C);
        } else {
            g->wr8(pstr, 0);
            putStr(g, out2, A);
            putStr(g, out3, B);
        }
    }
}

void RObjVectorRangeInsert(const RGuest70 *g, uint32_t vec, uint32_t pos, uint32_t first, uint32_t last, RCall8 alloc,
                           RCall8 moveOld, RCall8 copyNew, RCall8 copyBack, RCall8 assign, RCall8 destroy, RCall8 del,
                           RCall8 lengthError)
{
    if (last == first) return;
    uint32_t cnt = (uint32_t)((int32_t)(last - first) >> 2);
    uint32_t end = g->rd32(vec + 4);
    if ((uint32_t)((int32_t)(g->rd32(vec + 8) - end) >> 2) < cnt) {
        uint32_t size = (uint32_t)((int32_t)(end - g->rd32(vec)) >> 2);
        if (0x3fffffffu - size < cnt) lengthError(0, 0, 0, 0, 0, 0, 0, 0);
        uint32_t add = cnt <= size ? size : cnt;
        uint32_t cap = size <= add + size ? add + size : 0x3fffffff;
        uint32_t nb = alloc(vec, cap, 0, 0, 0, 0, 0, 0);
        uint32_t p = moveOld(g->rd32(vec), pos, nb, 0, 0, 0, 0, 0);
        p = copyNew(first, last, p, 0, 0, 0, 0, 0);
        uint32_t ne = moveOld(pos, g->rd32(vec + 4), p, 0, 0, 0, 0, 0);
        uint32_t oe = g->rd32(vec + 4);
        for (uint32_t e = g->rd32(vec); e != oe; e += 4)
            destroy(e, 0, 0, 0, 0, 0, 0, 0);
        if (g->rd32(vec) != 0) del(g->rd32(vec), 0, 0, 0, 0, 0, 0, 0);
        g->wr32(vec, nb);
        g->wr32(vec + 4, ne);
        g->wr32(vec + 8, nb + cap * 4);
        return;
    }
    uint32_t after = (uint32_t)((int32_t)(end - pos) >> 2);
    uint32_t mid;
    if (cnt < after) {
        moveOld(end - cnt * 4, end, end, 0, 0, 0, 0, 0);
        g->wr32(vec + 4, g->rd32(vec + 4) + cnt * 4);
        copyBack(pos, end - cnt * 4, end, 0, 0, 0, 0, 0);
        mid = last;
    } else {
        mid = first + after * 4;
        copyNew(mid, last, end, 0, 0, 0, 0, 0);
        uint32_t ne = (cnt - after) * 4 + g->rd32(vec + 4);
        g->wr32(vec + 4, ne);
        moveOld(pos, end, ne, 0, 0, 0, 0, 0);
        g->wr32(vec + 4, g->rd32(vec + 4) + after * 4);
    }
    assign(first, mid, pos, 0, 0, 0, 0, 0);
}
