#include "RLeaf158.h"

void RListMergeSort(const RGuest70 *g, uint32_t p, uint32_t cmpTok, uint32_t scratch, RCall8 splice, RCall8 merge,
                    RCall8 swap, RCall8 destroy)
{
    uint32_t first = g->rd32(p);
    if (first == p || p == g->rd32(first)) return;
    uint32_t counter = scratch, carry = scratch + 0x200;
    for (uint32_t c = counter; c != carry; c += 8) {
        g->wr32(c, c);
        g->wr32(c + 4, c);
    }
    g->wr32(carry, carry);
    g->wr32(carry + 4, carry);
    uint32_t fill = counter, q;
    for (;;) {
        splice(carry, g->rd32(carry), p, first, 0, 0, 0, 0);
        for (q = counter; q != fill && g->rd32(q) != q; q += 8) {
            merge(q, carry, cmpTok, 0, 0, 0, 0, 0);
            swap(carry, q, 0, 0, 0, 0, 0, 0);
        }
        swap(carry, q, 0, 0, 0, 0, 0, 0);
        if (q == fill) fill = q + 8;
        if (g->rd32(p) == p) break;
        first = g->rd32(p);
    }
    for (q = counter + 8; q != fill; q += 8)
        merge(q, q - 8, cmpTok, 0, 0, 0, 0, 0);
    swap(p, fill - 8, 0, 0, 0, 0, 0, 0);
    q = carry;
    do {
        q -= 8;
        destroy(q, 0, 0, 0, 0, 0, 0, 0);
    } while (q != counter);
    destroy(carry, 0, 0, 0, 0, 0, 0, 0);
}
