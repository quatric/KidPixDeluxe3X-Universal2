#include "RLeaf165.h"

static float bitsf(uint32_t u)
{
    union
    {
        uint32_t u;
        float f;
    } c;
    c.u = u;
    return c.f;
}
static uint32_t toUint(float f)
{
    if (f <= 0.0f) f = 0.0f;
    if (f >= 4294967296.0f) return 0xffffffffu;
    if (f >= 2147483648.0f) return (uint32_t)(int32_t)(f - 2147483648.0f) + 0x80000000u;
    return (uint32_t)(int32_t)f;
}

void RClampSampleRange(const RGuest70 *g, uint32_t p, RDoubleCall111 getLo, RDoubleCall111 getHi, RCall8 set)
{
    if (g->rd32(p + 0x54) != 2 || g->rd32(p + 0x40) == 0) return;
    uint32_t obj = g->rd32(p + 0x3c);
    float scale = bitsf(g->rd32(p + 0x4c));
    uint32_t lo = toUint(((float)getLo(obj) - 512.0f) * scale);
    uint32_t hi = toUint((float)getHi(obj) * scale);
    uint32_t n = hi - lo;
    if (n > 0x600) n = 0x600;
    uint32_t unit = g->rd32(obj + g->rd32(g->rd32(obj) - 0xc) + 0x54);
    set(g->rd32(p + 0x40), lo * unit, n * unit, 0, 0, 0, 0, 0);
}

uint32_t RStringTreeFind(const RGuest70 *g, uint32_t p1, uint32_t key, uint32_t scratch, RCall8 cmp, RCall8 copy,
                         RCall8 insert, RCall8 dispose)
{
    uint32_t node = g->rd32(p1 + 8), hint = p1 + 4;
    while (node != 0) {
        if ((int32_t)cmp(node + 0x10, key, 0, 0, 0, 0, 0, 0) < 0) {
            node = g->rd32(node + 0xc);
        } else {
            uint32_t l = g->rd32(node + 8);
            hint = node;
            node = l;
        }
    }
    if (p1 + 4 == hint || (int32_t)cmp(key, hint + 0x10, 0, 0, 0, 0, 0, 0) < 0) {
        copy(scratch, key, 0, 0, 0, 0, 0, 0);
        g->wr32(scratch + 4, 0);
        hint = insert(p1, hint, scratch, 0, 0, 0, 0, 0);
        dispose(scratch, 0, 0, 0, 0, 0, 0, 0);
    }
    return hint + 0x14;
}

void RAppendSampleChunk(const RGuest70 *g, uint32_t p1, uint32_t p2, uint32_t scratch, RCall8 ensure, RCall8 alloc,
                        RCall8 init1, RCall8 init2, RCall8 handle, RCall8 ok, RCall8 bind, RCall8 push, RCall8 fail)
{
    uint32_t u = g->rd32(p2 + 8) / g->rd32(p1 + 0x18);
    if (g->rd32(p1 + 0x28) < u + g->rd32(p1 + 0x2c)) ensure(p1, u, 0, 0, 0, 0, 0, 0);
    uint32_t o = alloc(0x1c, 0, 0, 0, 0, 0, 0, 0);
    g->wr32(o, 0);
    g->wr8(o + 4, 0);
    for (uint32_t k = 8; k <= 0x18; k += 4)
        g->wr32(o + k, 0);
    init1(o, p1, u, 0, 0, 0, 0, 0);
    init2(o, p1, u, 0, 0, 0, 0, 0);
    uint32_t h = handle(o, 0, 0, 0, 0, 0, 0, 0);
    if ((uint8_t)ok(h, 0, 0, 0, 0, 0, 0, 0) == 0) {
        fail(0xffffd591, 0, 0, 0, 0, 0, 0, 0);
        return;
    }
    bind(handle(o, 0, 0, 0, 0, 0, 0, 0), p2, 0, 0, 0, 0, 0, 0);
    g->wr32(scratch, o);
    push(p1 + 0x30, scratch, 0, 0, 0, 0, 0, 0);
    g->wr32(p1 + 0x2c, g->rd32(p1 + 0x2c) + u);
}
