#include "RLeaf79.h"

void RDeletingDtor(const RGuest70 *g, uint32_t obj, uint32_t vptr, uint32_t member, RCall8 release, RCall8 base,
                   RCall8 del)
{
    g->wr32(obj, vptr);
    uint32_t m = g->rd32(obj + member * 4);
    if (m != 0) release(m, 0, 0, 0, 0, 0, 0, 0);
    base(obj, 0, 0, 0, 0, 0, 0, 0);
    del(obj, 0, 0, 0, 0, 0, 0, 0);
}

uint32_t RGuardedSlot(const RGuest70 *g, uint32_t obj, uint32_t field, uint32_t slot, uint32_t dflt, RVcall75 vc)
{
    uint32_t p = g->rd32(obj + field);
    if (p == 0) return dflt;
    return vc(p, slot, 0, 0, 0, 0, 0);
}

void RFlagThenSlot(const RGuest70 *g, uint32_t obj, RVcall75 vc)
{
    g->wr16(obj + 0x34, 1);
    uint32_t p = g->rd32(obj + 0x3c);
    if (p != 0) vc(p, 0x18, 0, 0, 0, 0, 0);
}

uint8_t RVBaseSlot98(const RGuest70 *g, uint32_t obj, RVcall75 vc)
{
    uint32_t p = g->rd32(obj + 0xc);
    if (p == 0) return 0;
    p += g->rd32(g->rd32(p) - 0xc);
    return (uint8_t)vc(p, 0x98, 0, 0, 0, 0, 0);
}

uint32_t RLazyNewSingleton(const RGuest70 *g, uint32_t global, uint32_t size, RCall8 alloc, RCall8 ctor)
{
    if (g->rd32(global) == 0) {
        uint32_t p = alloc(size, 0, 0, 0, 0, 0, 0, 0);
        ctor(p, 0, 0, 0, 0, 0, 0, 0);
        g->wr32(global, p);
    }
    return g->rd32(global);
}

uint32_t RLazyMadeSingleton(const RGuest70 *g, uint32_t global, RCall8 make, RVcall75 vc)
{
    if (g->rd32(global) == 0) {
        uint32_t p = make(0, 0, 0, 0, 0, 0, 0, 0);
        g->wr32(global, p);
        vc(p + 0xc, 0x10, 0, 0, 0, 0, 0);
    }
    return g->rd32(global);
}
