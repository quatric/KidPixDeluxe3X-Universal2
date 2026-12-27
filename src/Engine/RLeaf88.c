#include "RLeaf88.h"

#define C0(f)          (f)(0, 0, 0, 0, 0, 0, 0, 0)
#define C1(f, a)       (f)((a), 0, 0, 0, 0, 0, 0, 0)
#define C2(f, a, b)    (f)((a), (b), 0, 0, 0, 0, 0, 0)
#define C3(f, a, b, c) (f)((a), (b), (c), 0, 0, 0, 0, 0)

void RCallStoredCallback(const RGuest70 *g, uint32_t p, RCall8 cb)
{
    if (g->rd32(p + 0x18) != 0) C3(cb, g->rd32(p + 0x1c), g->rd32(p), g->rd32(p + 4));
}
void RApplyThreeSettings(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 f, RCall8 h, RCall8 k)
{
    C3(f, p, g->rd32(p + 8), g->rd32(p + 0x1c) & 0xff);
    C2(h, p, g->rd32(p + 0xc));
    C2(k, p, g->rd32(global));
}
void RCtorWithWord54(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t vt, RCall8 base)
{
    C2(base, p, b);
    g->wr32(p, vt + 8);
    g->wr32(p + 0x54, c);
}
void RResetAndApply88(const RGuest70 *g, uint32_t p, uint32_t argaddr, RCall8 a, RCall8 b, RCall8 c)
{
    C1(a, p + 0x2c);
    C2(b, p + 0x84, argaddr);
    C2(c, p + 0x2c, g->rd32(p + 0x98) != 0);
}
void RResetAndApplyOne(uint32_t p, uint32_t argaddr, RCall8 a, RCall8 b, RCall8 c)
{
    C1(a, p + 0x2c);
    C2(b, p + 0x84, argaddr);
    C2(c, p + 0x2c, 1);
}
void RCtorEmbeddedBase(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t vt, RCall8 base)
{
    C3(base, p + 4, b, c);
    g->wr32(p, vt + 0xc);
    g->wr32(p + 4, vt + 0x44);
}
void RCtorChainedVptr(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t vt1, uint32_t vt2)
{
    g->wr32(p, vt1 + 8);
    g->wr32(p, vt2 + 8);
    g->wr32(p + 4, b);
}
void RSlotOfSecond(uint32_t q, uint32_t slot, RVcall75 vc)
{
    vc(q, slot, 0, 0, 0, 0, 0);
}
void RCtorTwoVptrs(const RGuest70 *g, uint32_t p, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t vt,
                   RCall8 base)
{
    base(p, a, b, c, d, 0, 0, 0);
    g->wr32(p, vt + 8);
    g->wr32(p + 8, vt + 0xec);
}
void RForwardIfSetThen(uint32_t a, uint32_t b, int16_t s, uint32_t d, RCall8 f, RCall8 h)
{
    if (d != 0) f(a, b, (uint32_t)(uint16_t)s, d, 0, 0, 0, 0);
    C0(h);
}
void RCtorTwoVptrsThen(const RGuest70 *g, uint32_t p, uint32_t index, uint32_t off, uint32_t vt, uint32_t pt, RCall8 f,
                       RCall8 h)
{
    g->wr32(p, vt + 0xc);
    g->wr32(p + index * 4, vt + off);
    C2(f, p, pt + 4);
    C0(h);
}
void RCallGlobalFunction(RCall8 f)
{
    C0(f);
}
void RBuildThenForward(const RGuest70 *g, uint32_t obj, uint32_t b, uint32_t c, uint32_t d, int16_t s, uint32_t e,
                       uint32_t scratch, RCall8 f, RCall8 h)
{
    f(scratch, c, d, (uint32_t)(uint16_t)s, e, 0, 0, 0);
    h(g->rd32(obj + 0x268), b, scratch, 1, 0, 0, 0, 0);
}
void RInitPortRects(const RGuest70 *g, uint32_t obj, int16_t x, int16_t y, int16_t z, RCall8 f, RCall8 a, RCall8 h)
{
    f(obj, (uint32_t)(int32_t)x, (uint32_t)(int32_t)y, (uint32_t)(int32_t)z, 0, 0, 0, 0);
    C1(a, obj);
    g->wr32(obj + 0x268, obj + 0x30);
    g->wr32(obj + 0x26c, obj + 0x14c);
    h(g->rd32(obj + 0x268) + 4, (uint32_t)(int32_t)x, (uint32_t)(int32_t)y, (uint32_t)(int32_t)z, 0, 1, 0, 0);
}
void RBuildThenUse(uint32_t a, uint32_t b, uint32_t c, uint32_t d, int16_t s5, int16_t s6, uint8_t b7, uint32_t scratch,
                   RCall8 f, RCall8 h)
{
    f(scratch, a, c, b, d, (uint32_t)(uint16_t)s5, (uint32_t)(uint16_t)s6, b7);
    C1(h, scratch);
}
uint8_t RResultToByteCall(uint32_t a, uint32_t argaddr, RCall8 f, RCall8 h)
{
    uint32_t u = C1(f, a);
    return (uint8_t)C2(h, argaddr, u);
}
void RSizeThenFill(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f, RCall8 h)
{
    uint32_t b = g->rd32(q), e = g->rd32(q + 4);
    C3(f, p, (uint32_t)((int32_t)(e - b) >> 4), q);
    g->wr32(p + 4, h(b, e, g->rd32(p), q & 0xff, 0, 0, 0, 0));
}
void RCtorBufferManager(const RGuest70 *g, uint32_t p, uint32_t name, RCall8 a, RCall8 b, RCall8 c)
{
    C1(a, p);
    C1(b, p + 0x58);
    C1(b, p + 0x94);
    g->wr8(p + 0xd0, 0);
    C2(c, p + 0xd4, name);
}
void RHideAndKillTimer(const RGuest70 *g, uint32_t p, RCall8 hide, RCall8 remove)
{
    C1(hide, g->rd32(p + 0xc));
    uint32_t t = g->rd32(p + 0x4c);
    if (t != 0) {
        C1(remove, t);
        g->wr32(p + 0x4c, 0);
    }
}
void RAdvanceThenCall(uint32_t a, RCall8 f, RCall8 h, RCall8 k)
{
    uint32_t i = C0(f);
    C2(h, a, i + 8);
    C0(k);
}
void RLoadLibraryDirs(const RGuest70 *g, uint32_t p, uint32_t name1, uint32_t name2, RCall8 f, RCall8 a, RCall8 b)
{
    f(g->rd32(p + 8), g->rd32(p + 4), name1, p + 0x28, 0x200, 0, 0, 0);
    f(g->rd32(p + 8), g->rd32(p + 4), name2, p + 0x228, 0x200, 0, 0, 0);
    C1(a, p);
    C2(b, p, 0xffff8003u);
}
void RSlotOnCode(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t code, uint32_t slot, RVcall75 vc)
{
    if (g->rd32(q + 8) == code) vc(p, slot, 0, 0, 0, 0, 0);
}
void RSlotOnCodeIfShort(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t code, uint32_t slot, RVcall75 vc)
{
    if (g->rd16(p + 0x48) != 0 && g->rd32(q + 8) == code) vc(p, slot, 0, 0, 0, 0, 0);
}
void RSlot24IfShort2f4(const RGuest70 *g, uint32_t p, RVcall75 vc)
{
    if (g->rd16(p + 0x2f4) != 0) vc(p, 0x24, 0, 0, 0, 0, 0);
}
void RDtorFreeMember(const RGuest70 *g, uint32_t p, RCall8 f)
{
    g->wr32(p, 0x355b28);
    if (g->rd32(p + 4) != 0) C1(f, g->rd32(p + 4));
    g->wr32(p + 4, 0);
    g->wr32(p, 0x355b68);
}
void RSortRecords(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t cb, RCall8 a, RCall8 h, RCall8 k)
{
    C1(a, p);
    uint32_t s = g->rd32(p + 0x48), e = g->rd32(p + 0x4c);
    if (s != e) {
        C2(h, b, (uint32_t)(((int32_t)(e - s) >> 3) * (int32_t)0xaaaaaaabu));
        k(s, e, b, cb, 0, 0, 0, 0);
    }
}
uint32_t RLookupWithTemp(const RGuest70 *g, uint32_t a, uint32_t global, uint32_t scratch, RCall8 f, RCall8 h, RCall8 k)
{
    C2(f, scratch, a);
    uint32_t u = C3(h, g->rd32(global), global, scratch);
    C1(k, scratch);
    return u;
}
int RSetupThenSlots(const RGuest70 *g, uint32_t p, int16_t x, int16_t y, int16_t z, uint32_t e, RCall8 f, RCall8 a,
                    RVcall75 vc)
{
    int16_t s = (int16_t)f(p, (uint32_t)(int32_t)x, (uint32_t)(int32_t)y, (uint32_t)(int32_t)z, 0, 0, 0, 0);
    C2(a, p, e);
    vc(p, 0x7c, (uint32_t)(int32_t)g->rd16(p + 0x6e), 0, 0, 0, 0);
    vc(p + 0x48, 0x30, 0x24, 0, 0, 0, 0);
    return s;
}
void RJoinWorker(const RGuest70 *g, uint32_t q, RCall8 lock, RCall8 destroy, RCall8 join)
{
    if ((g->rd32(q + 0x34) & 0xff) == 0) return;
    C1(lock, q + 0x38);
    C1(destroy, q + 0x38);
    C2(join, g->rd32(q + 100), 0);
}
void RSetAndForwardVbase(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f)
{
    g->wr32(p + 0xf4, b);
    C3(f, g->rd32(p + 0xf0), p + g->rd32(g->rd32(p) - 0xc) + 100, g->rd32(p + 0xf4));
}
void RForwardSelfCallback(const RGuest70 *g, uint32_t p, uint32_t cb, RCall8 f, RCall8 h)
{
    C3(f, g->rd32(p), p, cb);
    C0(h);
}
void RCallWithShortArg(uint16_t c, RCall8 f)
{
    C1(f, c);
}
void RCallWithSecond(uint32_t a, uint32_t b, RCall8 f)
{
    (void)a;
    C1(f, b);
}
void RStoreDoubleThen(const RGuest70 *g, uint32_t global, uint64_t bits, RCall8 f)
{
    g->wr32(global, (uint32_t)bits);
    g->wr32(global + 4, (uint32_t)(bits >> 32));
    C0(f);
}
