#include "RLeaf83.h"

#define C0(f)       (f)(0, 0, 0, 0, 0, 0, 0, 0)
#define C1(f, a)    (f)((a), 0, 0, 0, 0, 0, 0, 0)
#define C2(f, a, b) (f)((a), (b), 0, 0, 0, 0, 0, 0)

void RFreeBlock48(const RGuest70 *g, uint32_t obj, RCall8 a, RCall8 free_)
{
    if (g->rd32(obj + 0x48) == 0) return;
    C0(a);
    uint32_t p = g->rd32(obj + 0x48);
    if (p != 0) {
        C1(free_, p);
        g->wr32(obj + 0x48, 0);
        g->wr16(obj + 0x4c, 0);
    }
}

void RResetArray208(const RGuest70 *g, uint32_t obj, RCall8 arrdel)
{
    g->wr32(obj + 0x24c, 0xffffffffu);
    uint32_t p = g->rd32(obj + 0x208);
    if (p != 0) {
        C1(arrdel, p);
        g->wr32(obj + 0x208, 0);
    }
}

void RCallWithGlobalPick(const RGuest70 *g, uint32_t a, uint32_t b, uint32_t c, int16_t s, uint32_t pa, uint32_t pb,
                         RCall8 call)
{
    call(a, b, c, g->rd32(s != 0 ? pb : pa), 0, 0, 0, 0);
}

void RDtorSubArray(const RGuest70 *g, uint32_t obj, RCall8 arrdel, RCall8 sub, RCall8 base)
{
    g->wr32(obj, 0x34bc80);
    uint32_t p = g->rd32(obj + 7 * 4);
    if (p != 0) {
        C1(arrdel, p);
        g->wr32(obj + 7 * 4, 0);
    }
    C1(sub, obj + 0xc);
    C0(base);
}

void RDtorGated(const RGuest70 *g, uint32_t obj, RCall8 a, RCall8 b, RCall8 c)
{
    g->wr32(obj, 0x34baa8);
    if (g->rd16(obj + 0x19 * 4) != 0) C1(a, obj);
    g->wr32(obj + 0x18 * 4, 0);
    C1(b, obj);
    if (c) C0(c);
}

void RForwardSummedPoint(const RGuest70 *g, uint32_t obj, RCall8 a, RCall8 b)
{
    uint32_t hi = (uint16_t)(int16_t)(g->rd16(obj + 0x62) + g->rd16(obj + 0x66));
    uint32_t lo = (uint16_t)(int16_t)(g->rd16(obj + 0x60) + g->rd16(obj + 100));
    C2(a, g->rd32(obj + 200), (hi << 16) | lo);
    C0(b);
}

void RCallIfLinked(const RGuest70 *g, uint32_t obj, RCall8 get, RCall8 call)
{
    if (g->rd32(obj + 0x54) == 0) return;
    uint32_t i = C1(get, obj);
    if (i != 0 && g->rd32(i + 0x48) != 0) C0(call);
}

uint32_t RCallLinkedExtra(const RGuest70 *g, uint32_t obj, uint32_t extra, RCall8 get, RCall8 call)
{
    uint32_t i = C1(get, obj);
    if (i != 0) {
        uint32_t w = g->rd32(i + 0x48);
        if (w != 0) C2(call, w, extra);
    }
    return 0;
}

uint32_t RNewOrOther(const RGuest70 *g, uint32_t obj, RCall8 alloc, RCall8 ctor, RCall8 other)
{
    if (g->rd16(obj + 0xb4) == 0x4653) {
        uint32_t p = C1(alloc, 0x23c);
        C2(ctor, p, obj + 0x34);
        return p;
    }
    return C0(other);
}

void RResetThenRedraw(const RGuest70 *g, uint32_t obj, int16_t s, uint32_t global, RCall8 a, RCall8 b)
{
    uint32_t p = g->rd32(obj + 0xcc);
    if (p == 0) return;
    C2(a, p, 0);
    if (s != 0) {
        g->wr32(global, 1);
        C2(b, obj, 0);
        g->wr32(global, 0);
    }
}

void RThenPaneSlot24(const RGuest70 *g, uint32_t obj, RCall8 a, RVcall75 vc)
{
    C1(a, obj);
    vc(g->rd32(obj + 0xac), 0x24, 0, 0, 0, 0, 0);
}

void RPaneSelect(const RGuest70 *g, uint32_t obj, int16_t s, RVcall75 vc)
{
    uint32_t p = g->rd32(obj + 0xac);
    if (p == 0) return;
    vc(p, 0x10, (uint32_t)(int32_t)s, 0, 0, 0, 0);
    vc(g->rd32(obj + 0xac), 0x3c, (uint32_t)(int32_t)s, 1, 0, 0, 0);
}

void RDtorDeleteMember(const RGuest70 *g, uint32_t obj, RCall8 delete_, RCall8 base)
{
    g->wr32(obj, 0x34d888);
    uint32_t p = g->rd32(obj + 0x10 * 4);
    if (p != 0) C1(delete_, p);
    C1(base, obj);
    C1(delete_, obj);
}

uint32_t RInitWithApp(uint32_t p, uint32_t global, RCall8 get, RCall8 f)
{
    uint32_t u = C1(get, global);
    f(p, u, 4, 0, 0, 0, 0, 0);
    return p;
}

void RForwardWithApp(const RGuest70 *g, uint32_t obj, uint32_t s, uint32_t global, RCall8 get, RCall8 f)
{
    uint32_t u = C1(get, global);
    f(u, g->rd32(obj + 4), s, 0, 0, 0, 0, 0);
}

void RRegisterHandler(const RGuest70 *g, uint32_t obj, uint32_t handler, RCall8 a, RCall8 b)
{
    a(g->rd32(obj + 0x10), g->rd32(obj + 0x14), handler, 0, 0, 0, 0, 0);
    C0(b);
}

void RCallFixedGlobal(RCall8 call)
{
    C1(call, 0x37a618);
}
