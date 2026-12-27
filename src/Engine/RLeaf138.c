#include "RLeaf138.h"

static uint8_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}
static int16_t ld(const RGuest70 *g, uint32_t a)
{
    return (int16_t)g->rd16(a);
}

uint32_t RFirstNonzeroResolve(const RGuest70 *g, uint32_t p1, uint32_t p2, RCall8 cb, RCall8 use)
{
    if (cb == 0) return 2;
    if (g->rd32(p1 + 20) != 0) return g->rd32(p1 + 20);
    if ((uint8_t)g->rd32(p1 + 16) == 0) {
        uint32_t start = g->rd32(p1 + 8), end = g->rd32(p1 + 4) + g->rd32(p1);
        for (uint32_t p = start; p != end; p++) {
            if (rb(g, p) != 0) {
                uint32_t n = p + 1 - start;
                uint32_t h = cb(0, n, 0, 0, 0, 0, 0, 0);
                if (h == 0) return 2;
                uint32_t r = use(p1, h, n, 0, 0, 0, 0, 0);
                if (r == 0) {
                    g->wr32(p2, h);
                    return 0;
                }
                return r;
            }
        }
    }
    return 2;
}

void RRelinkByKind(const RGuest70 *g, uint32_t p, int16_t flag, int16_t kind, RCall8 head, RCall8 unlink)
{
    if (ld(g, p + 0x38) == kind) return;
    for (uint32_t n = head(0, 0, 0, 0, 0, 0, 0, 0); n != 0; n = g->rd32(n + 0x10)) {
        if (kind != ld(g, n + 0x38)) continue;
        unlink((uint32_t)(int32_t)ld(g, p + 0x38), 0, 1, 0, 0, 0, 0, 0);
        int after = flag == 0 ? kind == 10 : kind != 1;
        if (after) {
            uint32_t u = g->rd32(n + 0x14);
            g->wr32(p + 0x10, n);
            g->wr32(p + 0x14, u);
            g->wr32(n + 0x14, p);
            g->wr32(g->rd32(p + 0x14) + 0x10, p);
        } else {
            uint32_t u = g->rd32(n + 0x10);
            g->wr32(p + 0x14, n);
            g->wr32(p + 0x10, u);
            g->wr32(n + 0x10, p);
            g->wr32(g->rd32(p + 0x10) + 0x14, p);
        }
        return;
    }
}

uint32_t RTreeFindOrInsert(const RGuest70 *g, uint32_t p1, uint32_t p2, uint32_t scratch, RCall8 insert)
{
    uint32_t key = g->rd32(p2);
    int16_t key2 = ld(g, p2 + 4);
    uint32_t node = g->rd32(p1 + 8), hint = p1 + 4;
    while (node != 0) {
        uint32_t nk = g->rd32(node + 0x10);
        if (nk < key || (nk == key && ld(g, node + 0x14) < key2)) {
            node = g->rd32(node + 0xc);
        } else {
            uint32_t l = g->rd32(node + 8);
            hint = node;
            node = l;
        }
    }
    int add;
    if (p1 + 4 == hint || key < g->rd32(hint + 0x10))
        add = 1;
    else
        add = !(key != g->rd32(hint + 0x10) || ld(g, hint + 0x14) <= key2);
    if (add) {
        g->wr32(scratch, key);
        g->wr16(scratch + 4, key2);
        g->wr32(scratch + 8, 0);
        hint = insert(p1, hint, scratch, 0, 0, 0, 0, 0);
    }
    return hint + 0x18;
}

int32_t RAddIdRecord(const RGuest70 *g, uint32_t p1, int16_t id, int16_t value, uint32_t kind, uint32_t scratch,
                     RCall8 alloc, RCall8 push)
{
    uint32_t count = g->rd32(p1 + 8);
    for (uint32_t i = 0; i < count; i++)
        if (id == ld(g, g->rd32(g->rd32(p1 + 0x24) + i * 4))) return -1;
    uint32_t r = alloc(10, 0, 0, 0, 0, 0, 0, 0);
    for (uint32_t o = 0; o < 10; o += 2)
        g->wr16(r + o, 0);
    g->wr16(r, id);
    if (kind == 0x74415458)
        g->wr16(r + 4, value);
    else if (kind == 0x7454484d)
        g->wr16(r + 2, value);
    g->wr32(scratch, r);
    push(p1 + 0x24, scratch, 0, 0, 0, 0, 0, 0);
    g->wr32(p1 + 8, count + 1);
    g->wr16(p1 + 0x20, 1);
    return 0;
}
