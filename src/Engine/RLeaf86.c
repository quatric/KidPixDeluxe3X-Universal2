#include "RLeaf86.h"

#define C1(f, a)    (f)((a), 0, 0, 0, 0, 0, 0, 0)
#define C2(f, a, b) (f)((a), (b), 0, 0, 0, 0, 0, 0)
#define C0(f)       (f)(0, 0, 0, 0, 0, 0, 0, 0)
static uint32_t vbase(const RGuest70 *g, uint32_t obj)
{
    return obj + g->rd32(g->rd32(obj) - 0xc);
}

void RBaseSlot24Clear(const RGuest70 *g, uint32_t p, RCall8 base, RVcall75 vc)
{
    C1(base, p);
    vc(p, 0x24, 0, 0, 0, 0, 0);
    g->wr16(p + 0x2a, 0);
}
int16_t RSlot24Short(uint32_t p, RVcall75 vc)
{
    return (int16_t)vc(p, 0x24, 0, 0, 0, 0, 0);
}
void RSlot14Scaled(const RGuest70 *g, uint32_t obj, uint32_t b, uint32_t c, RVcall75 vc)
{
    uint32_t w = g->rd32(obj + 0x10);
    vc(g->rd32(obj + 4), 0x14, w * g->rd32(obj + 0x14), c * w, b, 0, 0);
}
void RDecrementShortCalls(const RGuest70 *g, uint32_t q, RCall8 a)
{
    C1(a, g->rd32(q + 0x20));
    g->wr16(q + 0x4e, (int16_t)(g->rd16(q + 0x4e) - 1));
    C0(a);
}
void RLoadFrameworkIfOne(const RGuest70 *g, uint32_t obj, uint32_t name, RCall8 f)
{
    uint32_t w = g->rd32(obj + 0x70);
    if (g->rd16(w + 0x84) == 1) f(w, name, 1, 0, 0, 0, 0, 0);
}
uint32_t RFetchTypeBMP(const RGuest70 *g, uint32_t p, uint32_t scratch, RCall8 f)
{
    g->wr32(scratch, 0);
    f(p, 0x74424d50, 1, scratch, 0, 0, 0, 0);
    return g->rd32(scratch);
}
void RCtorEmbedded(const RGuest70 *g, uint32_t p, uint32_t bb, uint32_t c, RCall8 a, RCall8 b)
{
    g->wr32(p + 4, c);
    g->wr32(p, 0x34b7e8);
    C1(a, p + 8);
    C2(b, p + 8, bb);
}
void RIndexThenCall(const RGuest70 *g, uint32_t obj, RCall8 idx, RCall8 f)
{
    int16_t s = (int16_t)C2(idx, obj, (uint32_t)(int32_t)g->rd16(obj + 0xb4));
    f((uint32_t)(int32_t)s, 1, 0, 0, 0, 0, 0, 0);
}
void RSlot10IfSetThen(const RGuest70 *g, uint32_t obj, RVcall75 vc, RCall8 base)
{
    if (g->rd32(obj + 0xfc) != 0) vc(g->rd32(obj + 0x118), 0x10, 0, 0, 0, 0, 0);
    C0(base);
}
void RDtorTwoVptrs(const RGuest70 *g, uint32_t p, RCall8 f)
{
    g->wr32(p, 0x355aa8);
    C1(f, g->rd32(p + 4));
    g->wr32(p + 4, 0);
    g->wr32(p, 0x355b68);
}
void RCallIfSet86(const RGuest70 *g, uint32_t p, RCall8 f)
{
    if (g->rd32(p) != 0) C0(f);
}
void RDtorMembers(const RGuest70 *g, uint32_t p, RCall8 a, RCall8 b, RCall8 c)
{
    g->wr32(p, 0x357e18);
    C1(a, p);
    C2(b, p + 0x10, g->rd32(p + 0x18));
    C0(c);
}
int RCallOutByteIsZero(const RGuest70 *g, uint32_t a, uint32_t b, uint32_t c, uint32_t scratch, RCall8 f)
{
    g->wr8(scratch, 0);
    f(a, b, c, scratch, 0, 0, 0, 0);
    return (g->rd32(scratch) & 0xff) == 0;
}
int RCallOutByteIgnored(const RGuest70 *g, uint32_t a, uint32_t b, uint32_t c, uint32_t scratch, RCall8 f)
{
    g->wr8(scratch, 0);
    f(a, b, c, scratch, 0, 0, 0, 0);
    return 1;
}
int RQuickTimeNewEnough(const RGuest70 *g, uint32_t flag, uint32_t valaddr, RCall8 gestalt)
{
    if ((g->rd32(flag) & 0xff) == 0) {
        C2(gestalt, 0x7174696d, valaddr);
        g->wr8(flag, 1);
    }
    return g->rd32(valaddr) > 0x61fffffu;
}
void RVbaseThenOwner(const RGuest70 *g, uint32_t obj, RCall8 f, RCall8 h)
{
    C1(f, vbase(g, obj));
    uint32_t o = g->rd32(obj + 0xc);
    if (o != 0) C2(h, o, obj);
}
void ROwnerThenVbase(const RGuest70 *g, uint32_t obj, RCall8 f, RCall8 h)
{
    uint32_t o = g->rd32(obj + 0xc);
    if (o != 0) C2(f, o, obj);
    C1(h, vbase(g, obj));
}
void RVbaseInitUse(const RGuest70 *g, uint32_t obj, uint32_t off, uint32_t flag, uint32_t scratch, RCall8 init,
                   RCall8 use)
{
    uint32_t v = vbase(g, obj);
    init(scratch, g->rd32(v + off), flag, 1, 0, 0, 0, 0);
    C2(use, v, scratch);
}
void RVbaseCloseSeq(const RGuest70 *g, uint32_t obj, RCall8 a, RCall8 b, RVcall75 vc)
{
    C2(a, obj, 1);
    C1(b, vbase(g, obj));
    vc(vbase(g, obj), 0x80, 0, 0, 0, 0, 0);
}
void RCallIfShortSet(const RGuest70 *g, uint32_t global, RCall8 f)
{
    if (g->rd16(global) != 0) C0(f);
}
uint32_t RClearReturnedWord(const RGuest70 *g, RCall8 f)
{
    g->wr32(C0(f), 0);
    return 0;
}
uint32_t RFeedResult(RCall8 f, RCall8 h, uint32_t b)
{
    uint32_t u = C0(f);
    C2(h, u, b);
    return 0;
}
void RBaseThenSlot88(uint32_t p, int16_t s, RCall8 base, RVcall75 vc)
{
    C2(base, p, (uint32_t)(uint16_t)s);
    vc(p, 0x88, 0, 0, 0, 0, 0);
}
void RScaleThenSlot10(const RGuest70 *g, uint32_t obj, uint32_t in, uint32_t out, RVcall75 vc)
{
    g->wr32(out, g->rd32(in) * g->rd32(obj + 0x24));
    vc(g->rd32(obj + 0x58), 0x10, 0, 0, 0, 0, 0);
}
uint32_t RAddPointFrom(uint32_t u, uint32_t b)
{
    uint16_t hi = (uint16_t)((int16_t)u + (int16_t)(b >> 16));
    uint16_t lo = (uint16_t)((int16_t)(u >> 16) + (int16_t)b);
    return (uint32_t)hi << 16 | lo;
}
uint32_t RSubPointFrom(uint32_t u, uint32_t b)
{
    uint16_t hi = (uint16_t)((int16_t)(b >> 16) - (int16_t)u);
    uint16_t lo = (uint16_t)((int16_t)b - (int16_t)(u >> 16));
    return (uint32_t)hi << 16 | lo;
}
void RRecordThenTail(const RGuest70 *g, uint32_t obj, uint32_t b, uint32_t c, RCall8 a, RCall8 tail)
{
    a(obj, b, c * 0x18 + g->rd32(obj + 0x2c), 0, 0, 0, 0, 0);
    C0(tail);
}
void RBufferThenForward(uint32_t a, uint32_t b, uint32_t c, int16_t s, uint32_t scratch, RCall8 f, RCall8 h)
{
    f(b, scratch, 0, 0, 0, 0, 0, 0);
    h(a, scratch, c, (uint32_t)(int32_t)s, 0, 0, 0, 0);
}
void RInitThenForward(uint32_t a, uint32_t b, int16_t s, uint32_t scratch, RCall8 init, RCall8 h)
{
    C1(init, scratch);
    h(a, b, scratch, (uint32_t)(int32_t)s, 0, 0, 0, 0);
}
uint32_t RInitWithAppArg(uint32_t p, uint32_t global, RCall8 get, RCall8 f)
{
    C2(f, p, C1(get, global));
    return p;
}
void RForwardAppFirst(uint32_t b, uint32_t global, RCall8 get, RCall8 f)
{
    C2(f, C1(get, global), b);
}
void RForwardWordAndResult(const RGuest70 *g, uint32_t obj, RCall8 get, RCall8 f)
{
    C2(f, g->rd32(obj + 0x4c), C0(get));
}
void RForwardResult(RCall8 get, RCall8 f)
{
    C1(f, C0(get));
}
void RForwardColourBytes(uint32_t obj, uint32_t global, RCall8 get, RCall8 f)
{
    f(get(global, 0, 0, 0, 0, 0, 0, 0), obj + 0x40, obj + 0x41, obj + 0x42, obj + 0x43, 0, 0, 0);
}
