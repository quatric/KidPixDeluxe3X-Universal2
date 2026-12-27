#include "RLeaf85.h"

#define C1(f, a)    (f)((a), 0, 0, 0, 0, 0, 0, 0)
#define C2(f, a, b) (f)((a), (b), 0, 0, 0, 0, 0, 0)

void RSlot50Fwd(uint32_t obj, uint32_t argaddr, uint32_t b, uint32_t flag, RVcall75 vc)
{
    vc(obj, 0x50, obj + 0x20, argaddr, b, flag, 0);
}
void RSetFromGlobalPlus(const RGuest70 *g, uint32_t obj, uint32_t global)
{
    g->wr32(obj + 0x48, g->rd32(g->rd32(global) + 0x90) + g->rd32(obj + 0x4c));
}
void RSetInnerByte26(const RGuest70 *g, uint32_t obj, uint8_t v)
{
    g->wr8(g->rd32(obj + 8) + 0x26, v);
}
void RSlot98Const(uint32_t obj, RVcall75 vc)
{
    vc(obj, 0x98, 0x2718, 0, 0, 0, 0);
}
void RSlot54Holder(const RGuest70 *g, uint32_t holder, uint32_t a, RVcall75 vc)
{
    vc(g->rd32(holder), 0x54, a, 0, 4, 0, 0);
}
void RSlot24Global(const RGuest70 *g, uint32_t global, RVcall75 vc)
{
    vc(g->rd32(global), 0x24, 0, 0, 0, 0, 0);
}
void RSlot24Member3c(const RGuest70 *g, uint32_t obj, RVcall75 vc)
{
    vc(g->rd32(obj + 0x3c), 0x24, 0, 0, 0, 0, 0);
}
void RCallPairArg(uint32_t p, RCall8 a, RCall8 b)
{
    C1(a, p);
    b(0, 0, 0, 0, 0, 0, 0, 0);
}
void RSlot30ThenCopy(const RGuest70 *g, uint32_t obj, uint32_t global, RVcall75 vc)
{
    vc(obj + 0x34, 0x30, 0xffffffffu, 0, 0, 0, 0);
    g->wr32(obj + 0x7c, g->rd32(global));
}
void RRegisterShort(const RGuest70 *g, uint32_t p, uint32_t global)
{
    g->wr16(p, 1);
    g->wr32(global, p);
}
void RCopyQwordThen(const RGuest70 *g, uint32_t p, RCall8 a)
{
    g->wr32(p, g->rd32(p + 8));
    g->wr32(p + 4, g->rd32(p + 12));
    a(0, 0, 0, 0, 0, 0, 0, 0);
}
void RBaseThenVptr(const RGuest70 *g, uint32_t obj, uint32_t vt, RCall8 base)
{
    C1(base, obj);
    g->wr32(obj, vt + 8);
}
void RBase2ThenVptr(const RGuest70 *g, uint32_t obj, uint32_t a, uint32_t b, uint32_t vt, RCall8 base)
{
    base(obj, a, b, 0, 0, 0, 0, 0);
    g->wr32(obj, vt + 8);
}
void RBaseZeroThenVptr(const RGuest70 *g, uint32_t obj, uint32_t a, uint32_t vt, RCall8 base)
{
    base(obj, a, 0, 0, 0, 0, 0, 0);
    g->wr32(obj, vt + 8);
}
void RBaseThenSlot10Quarter(uint32_t obj, uint32_t a, RCall8 base, RVcall75 vc)
{
    C2(base, obj, a);
    vc(obj + 0x80, 0x10, 0, 0x3fd00000, 0, 0, 0);
}
void RSlot10MinusOneThen(uint32_t obj, uint32_t off, RCall8 a, RVcall75 vc)
{
    vc(obj + off, 0x10, 0, 0xbff00000, 0, 0, 0);
    a(0, 0, 0, 0, 0, 0, 0, 0);
}
void RCallMemberThenFlag(const RGuest70 *g, uint32_t obj, RCall8 f)
{
    C2(f, g->rd32(obj + 0x3c), 0);
    g->wr16(obj + 0x24, 1);
}
uint32_t RTwoSlotsMember48(const RGuest70 *g, uint32_t obj, uint32_t a, uint32_t c, uint32_t d, RVcall75 vc)
{
    uint32_t s = g->rd32(obj + 0x48);
    vc(s, 0xc, a, 0, 0, 0, 0);
    vc(s, 8, d, c, 0, 0, 0);
    return 0;
}
int16_t RSlot24Member1f4(const RGuest70 *g, uint32_t obj, int16_t s, uint32_t c, RVcall75 vc)
{
    return (int16_t)vc(g->rd32(obj + 500), 0x24, (uint32_t)(uint16_t)s, c, 0, 0, 0);
}
int16_t RSlot100Short(uint32_t obj, uint32_t a, RVcall75 vc)
{
    return (int16_t)vc(obj, 100, a, 0, 0, 0, 0);
}
int16_t RSlot18Byte(uint32_t obj, uint8_t b, RVcall75 vc)
{
    return (int16_t)vc(obj, 0x18, b, 0, 0, 0, 0);
}
int RSlot8Short(uint32_t obj, int16_t s, RVcall75 vc)
{
    return (int16_t)vc(obj, 8, (uint32_t)(int32_t)s, 0, 0, 0, 0);
}
void RBaseSaveWordThen(const RGuest70 *g, uint32_t obj, uint32_t global, RCall8 base, RCall8 a)
{
    C1(base, obj);
    g->wr32(global, g->rd32(obj + 0xc));
    a(0, 0, 0, 0, 0, 0, 0, 0);
}
void RSetTwoBytesThen(const RGuest70 *g, uint32_t obj, uint8_t b, RCall8 a)
{
    g->wr8(obj + 0xfa70, b);
    g->wr8(g->rd32(obj + 0x3c) + 4, b);
    a(0, 0, 0, 0, 0, 0, 0, 0);
}
void RCallWithArgAddr(const RGuest70 *g, uint32_t obj, uint32_t argaddr, RCall8 f)
{
    uint32_t t = g->rd32(obj + 0x54);
    if (t != 0) f(t, argaddr, 4, 0, obj + 0x58, 0, 0, 0);
}
uint64_t RInflatedRect(const RGuest70 *g, uint32_t global)
{
    uint32_t a = g->rd32(global), b = g->rd32(global + 4);
    uint16_t w0 = (uint16_t)((int16_t)a - 1), w1 = (uint16_t)((int16_t)(a >> 16) - 1);
    uint16_t w2 = (uint16_t)((int16_t)b + 1), w3 = (uint16_t)((int16_t)(b >> 16) + 1);
    return (uint64_t)w0 | (uint64_t)w1 << 16 | (uint64_t)w2 << 32 | (uint64_t)w3 << 48;
}
