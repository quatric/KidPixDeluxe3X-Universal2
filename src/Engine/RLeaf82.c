#include "RLeaf82.h"

static uint8_t rd8(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3) * 8));
}
#define C1(f, a)    (f)((a), 0, 0, 0, 0, 0, 0, 0)
#define C2(f, a, b) (f)((a), (b), 0, 0, 0, 0, 0, 0)

void RDtorArrayMember(const RGuest70 *g, uint32_t obj, RCall8 arrdel, RCall8 sub, RCall8 base, RCall8 del)
{
    g->wr32(obj, 0x358468);
    uint32_t p = g->rd32(obj + 8 * 4);
    if (p != 0) C1(arrdel, p);
    C1(sub, obj + 0x28);
    C1(base, obj);
    C1(del, obj);
}

uint32_t RDupTagRecord(const RGuest70 *g, uint32_t p, RCall8 alloc, RCall8 copy)
{
    uint32_t n = (uint32_t)rd8(g, p + 0x18) * 5 + 0x19;
    uint32_t q = C1(alloc, n);
    if (q == 0) return 0;
    copy(q, p, n, 0, 0, 0, 0, 0);
    return q;
}

uint32_t RReleaseLockFile(const RGuest70 *g, uint32_t obj, RCall8 flock_, RCall8 close_, RCall8 unlink_)
{
    uint32_t fd = g->rd32(obj + 8);
    if (fd != 0xffffffffu) {
        uint32_t r = C2(flock_, fd, 0xc);
        C1(close_, fd);
        g->wr32(obj + 8, 0xffffffffu);
        if (r != 0xffffffffu) {
            C1(unlink_, g->rd32(obj));
            g->wr8(obj + 4, 0);
        }
    }
    return rd8(g, obj + 4) ^ 1u;
}

void RRemoveDeviceListener(const RGuest70 *g, uint32_t obj, RCall8 call)
{
    call(g->rd32(obj + 4), 0xffffffffu, 0xff, 0x2a2a2a2a, obj + 0x10, 0, 0, 0);
}

uint8_t RSingletonFlagAt28(RCall8 single, RCall8 call)
{
    uint32_t i = single(0, 0, 0, 0, 0, 0, 0, 0);
    return (uint8_t)C1(call, i + 0x28);
}

uint32_t RLazyNamedGuard(const RGuest70 *g, uint32_t global, uint32_t name, RCall8 alloc, RCall8 ctor)
{
    if (g->rd32(global) == 0) {
        uint32_t p = C1(alloc, 0x54);
        C2(ctor, p, name);
        g->wr32(global, p);
    }
    return g->rd32(global);
}

void RRecomputeBuffers(const RGuest70 *g, uint32_t obj, uint32_t v, RCall8 call, RVcall75 vc)
{
    g->wr32(obj + 0xa8, v);
    vc(obj, 0x1c, 0, 0, 0, 0, 0);
    g->wr32(obj + 0xc8, 0);
    g->wr32(obj + 0xcc, 0);
    vc(obj, 0x14, obj + 0xc8, obj + 0xcc, 0, 0, 0);
    g->wr32(obj + 0xcc, 0);
    C2(call, obj, g->rd32(obj + 0xc8) / g->rd32(obj + 0x5c));
}

void RDtorFreeBuffer(const RGuest70 *g, uint32_t obj, RCall8 free_, RCall8 base, RCall8 del)
{
    g->wr32(obj, 0x358aa8);
    uint32_t p = g->rd32(obj + 0x34);
    if (p != 0) {
        C1(free_, p);
        g->wr32(obj + 0x34, 0);
        g->wr32(obj + 0x38, 0);
        g->wr32(obj + 0x3c, 0);
    }
    C1(base, obj);
    C1(del, obj);
}

void RDtorThreeMembers(const RGuest70 *g, uint32_t obj, RCall8 call, RCall8 base, RCall8 del, RVcall75 vc)
{
    g->wr32(obj, 0x358c68);
    C1(call, g->rd32(obj + 0xd4));
    C1(call, g->rd32(obj + 0xd8));
    uint32_t q = g->rd32(obj + 0xdc);
    if (q != 0) vc(q, 4, 0, 0, 0, 0, 0);
    C1(base, obj);
    C1(del, obj);
}

void RCtorAudioUnit(const RGuest70 *g, uint32_t obj, uint32_t a, RCall8 base, RCall8 sub)
{
    base(obj, a, 1, 1, 0, 0, 0, 0);
    g->wr32(obj, 0x358d28);
    g->wr32(obj + 8, 0x358e18);
    C1(sub, obj + 0xec);
    g->wr8(obj + 0x308, 0);
}

void RCtorFileInput(const RGuest70 *g, uint32_t obj, uint32_t a, uint32_t name, RCall8 base)
{
    base(obj, a, 1, 0, name, 0, 0, 0);
    g->wr32(obj, 0x358e88);
    g->wr32(obj + 8, 0x358f7c);
    g->wr32(obj + 0x180, 0x358f90);
    g->wr32(obj + 0x1a4, 0);
}

uint32_t RForwardComposite(uint32_t obj, uint32_t p2, uint32_t p3, uint32_t p4, RCall8 a, RCall8 b, RCall8 c, RCall8 d)
{
    uint32_t i = C2(a, obj, 0);
    uint32_t u = b(obj + 0xec, p2, p3, p4, 0, 0, 0, 0);
    uint32_t t = C1(c, i + 0x5c);
    C2(d, t, u);
    return 0;
}

uint32_t RNewIfSource(const RGuest70 *g, uint32_t obj, RCall8 alloc, RCall8 ctor)
{
    uint32_t src = g->rd32(obj + 0x1a4);
    if (src == 0) return 0;
    uint32_t p = C1(alloc, 100);
    ctor(p, obj, src, 0, 0, 0, 0, 0);
    return p;
}

uint32_t RForwardPair(const RGuest70 *g, uint32_t obj, uint32_t p, RCall8 a, RCall8 get, RCall8 b, RCall8 c)
{
    C2(a, obj + 8, p);
    uint32_t v = g->rd32(p);
    C2(b, get(0, 0, 0, 0, 0, 0, 0, 0), v);
    v = g->rd32(p);
    c(get(0, 0, 0, 0, 0, 0, 0, 0), v, obj + 0x18, 0, 0, 0, 0, 0);
    return 0;
}

uint32_t RFillMissingMember(const RGuest70 *g, uint32_t obj, RCall8 a, RCall8 b, RCall8 c)
{
    uint32_t r = C1(a, obj);
    uint32_t u = C2(b, obj, 0);
    if (g->rd32(obj + 0x128) == 0) g->wr32(obj + 0x128, C1(c, u));
    return r;
}

uint32_t RStoreMember128(uint32_t obj, RCall8 a, RCall8 b, RCall8 c)
{
    uint32_t r = C1(a, obj);
    uint32_t u = C2(b, obj, 2);
    C2(c, obj + 0x128, u);
    return r;
}

void RReleaseTwoGlobals(const RGuest70 *g, uint32_t first, uint32_t second, RCall8 f)
{
    C1(f, g->rd32(first));
    C1(f, g->rd32(second));
}

int RInitOnce(const RGuest70 *g, uint32_t obj, RVcall75 vc)
{
    int i = 0;
    if (rd8(g, obj + 0xd) == 0) {
        i = (int)vc(obj, 0x14, 0, 0, 0, 0, 0);
        if (i == 0) {
            g->wr8(obj + 0xd, 1);
            vc(obj, 0xbc, 0, 0, 0, 0, 0);
        }
    }
    return i;
}

uint32_t RForwardAfter(uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5, RCall8 a, RCall8 b, RCall8 c)
{
    uint32_t u = C2(a, p1, p3);
    b(u, p4, p5, 0, 0, 0, 0, 0);
    c(p1, p2, 1, p3, 0, 0, 0, 0);
    return 0;
}
