#include "RLeaf87.h"
#include <string.h>

#define C0(f)       (f)(0, 0, 0, 0, 0, 0, 0, 0)
#define C1(f, a)    (f)((a), 0, 0, 0, 0, 0, 0, 0)
#define C2(f, a, b) (f)((a), (b), 0, 0, 0, 0, 0, 0)
static uint32_t vbase(const RGuest70 *g, uint32_t obj)
{
    return obj + g->rd32(g->rd32(obj) - 0xc);
}

void RCtorTwoVptrEmbedded(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t vt1, uint32_t vt2, RCall8 a,
                          RCall8 f)
{
    g->wr32(p, vt1 + 8);
    g->wr32(p + 4, b);
    g->wr32(p, vt2 + 8);
    C1(a, p + 8);
    C2(f, p + 8, c);
}
uint32_t RShiftPointBy(uint32_t p, int16_t s, RCall8 f)
{
    int16_t s1 = (int16_t)C2(f, (uint32_t)(int32_t)-s, (uint32_t)(int32_t)s);
    int16_t s2 = (int16_t)C2(f, (uint32_t)(int32_t)-s, (uint32_t)(int32_t)s);
    return (uint32_t)(uint16_t)((int16_t)(p >> 16) - s2) << 16 | (uint16_t)((int16_t)p - s1);
}
void RDtorTwoVptrsThen(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h)
{
    g->wr32(p, 0x355aa8);
    C1(f, g->rd32(p + 4));
    g->wr32(p + 4, 0);
    g->wr32(p, 0x355b68);
    C0(h);
}
void RLazyRegisterThen(const RGuest70 *g, uint32_t flag, uint32_t callback, uint32_t list, uint32_t argaddr, RCall8 reg,
                       RCall8 f)
{
    if ((g->rd32(flag) & 0xff) == 0) {
        C1(reg, callback);
        g->wr8(flag, 1);
    }
    C2(f, list, argaddr);
}
void RCallIfKindThree(const RGuest70 *g, uint32_t kind, uint32_t o, RCall8 f)
{
    uint32_t w = g->rd32(o + 0x58);
    if (g->rd32(kind) == 3 && w != 0) C1(f, w + 4);
}
void RSwapShortAround(const RGuest70 *g, uint32_t obj, RCall8 f)
{
    uint32_t in = g->rd32(obj + 8);
    int16_t u = g->rd16(in + 0x46);
    C2(f, in, (uint32_t)(int32_t)g->rd16(obj + 0xc));
    g->wr16(obj + 0xc, u);
}
void RSlot20WithOutWord(const RGuest70 *g, uint32_t p, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t scratch,
                        RVcall75 vc)
{
    g->wr32(scratch, 0);
    vc(p, 0x20, a, b, c, d, scratch);
}
void RBaseThenVbaseOwner(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h)
{
    uint32_t i = g->rd32(g->rd32(p) - 0xc);
    C1(f, p);
    h(g->rd32(p + 0xf0), p + i + 100, g->rd32(p + 0xf4), 0, 0, 0, 0, 0);
}
void RForwardThenOnCode(uint32_t a, uint32_t b, uint32_t c, uint32_t code, uint32_t match, RCall8 f, RCall8 h)
{
    f(a, b, c, code, 0, 0, 0, 0);
    if (code == match) C0(h);
}
uint32_t RSetPointNotify(const RGuest70 *g, uint32_t p, uint32_t q, RVcall75 vc)
{
    if (g->rd16(q + 2) != g->rd16(p + 10) || g->rd16(q) != g->rd16(p + 8)) {
        g->wr32(p + 8, g->rd32(q));
        if (((g->rd32(p + 0x60) & 0xff) & 1) != 0) vc(p, 0x38, 0, 0, 0, 0, 0);
    }
    return 1;
}
void RFeedShortThen(const RGuest70 *g, uint32_t obj, uint32_t b, RCall8 f, RCall8 h, RCall8 k)
{
    uint32_t u = C2(f, (uint32_t)(uint16_t)g->rd16(obj + 10), 2);
    C2(h, b, u);
    C0(k);
}
uint32_t RNewRegistered(uint32_t a, int16_t s, uint32_t c, uint32_t d, RCall8 alloc, RCall8 ctor, RCall8 reg)
{
    uint32_t u = C1(alloc, 0x20);
    ctor(u, a, (uint32_t)(uint16_t)s, c, d, 0, 0, 0);
    C2(reg, a, u);
    return u;
}
uint32_t RPassIfConfigured(const RGuest70 *g, uint32_t p, RCall8 f)
{
    if (g->rd16(p) == 0x180 && g->rd32(C0(f) + 0xe4) != 0) return p;
    return 0;
}
uint64_t RPackRectShorts(const RGuest70 *g, uint32_t obj)
{
    uint32_t i = g->rd32(g->rd32(obj + 0x18));
    return (uint64_t)(uint16_t)g->rd16(i + 10) | (uint64_t)(uint16_t)g->rd16(i + 8) << 16 |
           (uint64_t)(uint16_t)g->rd16(i + 0xe) << 32 | (uint64_t)(uint16_t)g->rd16(i + 0xc) << 48;
}
void RCtorCopyOwner(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f)
{
    g->wr32(p, 0x363420);
    g->wr32(p + 4, 0);
    g->wr32(p + 8, 0);
    g->wr32(p + 0xc, g->rd32(q + 0xc));
    C0(f);
}
void RChainThree(uint32_t a, RCall8 f1, RCall8 f2, RCall8 f3)
{
    C2(f3, a, C1(f2, C0(f1)));
}
void RForwardThenIfOwner(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 h)
{
    C2(f, p, b);
    if (g->rd32(p + 0x28) != 0) C0(h);
}
void RStoreFromDoubles(const RGuest70 *g, uint32_t p, uint32_t out, uint32_t c, RCall8 f)
{
    uint64_t v0 = (uint64_t)g->rd32(p) | (uint64_t)g->rd32(p + 4) << 32;
    uint64_t v1 = (uint64_t)g->rd32(p + 8) | (uint64_t)g->rd32(p + 12) << 32;
    double d0, d1;
    memcpy(&d0, &v0, 8);
    memcpy(&d1, &v1, 8);
    g->wr32(out, f(c, (uint32_t)(int32_t)d0, (uint32_t)(int32_t)d1, 0, 0, 0, 0, 0));
}
void RRecordKindThen(const RGuest70 *g, uint32_t obj, uint32_t kind, uint32_t scratch, uint32_t argaddr, RCall8 f,
                     RCall8 h)
{
    uint32_t r = g->rd32(obj + 0x38) * 0x18 + g->rd32(obj + 0x2c);
    g->wr32(scratch, kind);
    C2(f, r, scratch);
    C2(h, r + 0xc, argaddr);
}
void RBaseThenSendByte(const RGuest70 *g, uint32_t obj, uint32_t scratch, RCall8 f, RCall8 h)
{
    C1(f, obj);
    g->wr8(scratch, 0);
    h(g->rd32(obj + 0x108), 0xfa04, 0, 0, scratch, 1, 0, 0);
}
void RStoreLongFlagNotify(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t dstOff, uint8_t flag, uint32_t slot,
                          RVcall75 vc)
{
    g->wr32(p + dstOff, g->rd32(q));
    g->wr8(p + 0x12c, flag);
    if (g->rd32(p + 0x128) != 0) vc(p, slot, 0, 0, 0, 0, 0);
}
void RCtorFromResult(const RGuest70 *g, uint32_t p, uint32_t vt, RCall8 f, RCall8 base)
{
    uint32_t u = C0(f);
    C2(base, p, u);
    g->wr32(p, vt + 8);
}
void RCtorGuarded(const RGuest70 *g, uint32_t p, uint32_t vt, uint32_t name, RCall8 f)
{
    g->wr32(p, vt);
    g->wr32(p + 4, 0);
    g->wr32(p + 8, 0);
    g->wr32(p + 12, 0);
    C2(f, p + 0x10, name);
}
void RDtorLists(const RGuest70 *g, uint32_t p, uint32_t vt, RCall8 a, RCall8 b, RCall8 c, RCall8 d)
{
    g->wr32(p, vt);
    C1(a, p + 0x94);
    C2(b, p + 0x7c, g->rd32(p + 0x84));
    C2(c, p + 0x64, g->rd32(p + 0x6c));
    C0(d);
}
void RSelectUnlessSpecial(const RGuest70 *g, uint32_t obj, int16_t s, RVcall75 vc)
{
    if (s == 0xd3 || s == 0xdc) return;
    uint32_t inner = vc(g->rd32(obj + 0x48), 0x30, 0, 0, 0, 0, 0);
    vc(inner, 0x10, (uint32_t)(uint16_t)s << 16 | 1, 0, 1, 0, 0);
}
int16_t RSlot20Member1f4(const RGuest70 *g, uint32_t obj, int16_t s, uint32_t c, int16_t d, uint32_t e, RVcall75 vc)
{
    return (int16_t)vc(g->rd32(obj + 500), 0x20, (uint32_t)(uint16_t)s, c, (uint32_t)(uint16_t)d, e, 0);
}
uint32_t RToggleMenuCommand(const RGuest70 *g, uint32_t obj, uint32_t q, RCall8 enable, RCall8 disable)
{
    if (g->rd32(obj + 0xc4) == 0)
        C2(enable, 0, g->rd32(q + 4));
    else
        C2(disable, 0, g->rd32(q + 4));
    return 1;
}
void RReleaseIfSet87(uint32_t p, RVcall75 vc)
{
    if (p != 0) vc(p, 8, 0, 0, 0, 0, 0);
}
void RCtorThenMaybeInit(const RGuest70 *g, uint32_t p, uint32_t a, uint32_t b, uint32_t c, int16_t s, uint16_t d,
                        uint32_t vt, RCall8 base, RCall8 h)
{
    base(p, a, b, c, d, 0, 0, 0);
    g->wr32(p, vt + 8);
    if (s != 0) C1(h, p);
}
uint32_t RRecordSlot0Then(const RGuest70 *g, uint32_t obj, uint32_t q, RCall8 f, RVcall75 vc)
{
    int16_t s = g->rd16(q + 0x10);
    uint32_t i = vc(g->rd32(q + 8), 0, 0, 0, 0, 0, 0);
    f(g->rd32(obj + 0x268), i + 4, q + 0x14, (uint32_t)(int32_t)s, 0, 0, 0, 0);
    return 0;
}
void RCountEnumerated(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t out, uint32_t callback, RCall8 f, RCall8 h)
{
    C1(f, p);
    g->wr16(out, 0);
    uint32_t w = g->rd32(p + 0x28);
    if (w != 0) {
        h(w, b, callback, out, 0, 0, 0, 0);
        g->wr16(out, (int16_t)(g->rd16(out) + 1));
    }
}
void RBaseSlot9cThenCheck(const RGuest70 *g, uint32_t p, RCall8 base, RVcall75 vc, RCall8 f)
{
    C1(base, p);
    vc(p, 0x9c, 0, 0, 0, 0, 0);
    if (g->rd16(p + 0xb94) == 0x47b7) C2(f, p, 1);
}
void RSlot30ThenSlot10(uint32_t b, uint32_t global, RCall8 get, RVcall75 vc)
{
    uint32_t a = C1(get, global);
    uint32_t v = vc(a, 0x30, 0, 0, 0, 0, 0);
    vc(v, 0x10, 0xd70001, b, 1, 0, 0);
}
void RVbaseSlot80Then(const RGuest70 *g, uint32_t p, RCall8 f, RVcall75 vc, RCall8 h, RCall8 k)
{
    C1(f, vbase(g, p));
    vc(p, 0x80, 0, 0, 0, 0, 0);
    C2(h, p, g->rd32(p + 0x128));
    C0(k);
}
void RCtorWindowA(const RGuest70 *g, uint32_t p, RCall8 a, RCall8 b)
{
    g->wr32(p, 0x35f46c);
    g->wr32(p + 0x16c, 0x35f5d0);
    C2(a, p, 0x35f6e4);
    C0(b);
}
void RDtorWindowA(const RGuest70 *g, uint32_t p, RCall8 a, RCall8 b)
{
    C2(a, p + 0x16c, 0);
    C2(b, p, 0x35f6e4);
    g->wr32(p, 0x35f46c);
    g->wr32(p + 0x16c, 0x35f5d0);
}
void RCtorSizedName(const RGuest70 *g, uint32_t p, uint32_t name, RCall8 f)
{
    C2(f, p, 0x200);
    g->wr32(p, 0x363b68);
    g->wr32(p + 0x18, 0x16);
    g->wr32(p + 0x14, name);
    g->wr16(p + 0x1c, 1);
}
void RDtorStreamB(const RGuest70 *g, uint32_t p, RCall8 a, RCall8 b, RCall8 c)
{
    g->wr32(p, 0x35d62c);
    g->wr32(p + 0x140, 0x35d7c8);
    C1(a, p + 0x11c);
    C2(b, p, 0x35d5fc);
    C0(c);
}
void RCtorMultiVptr(const RGuest70 *g, uint32_t p, uint32_t vt, uint32_t pt, RCall8 f, RCall8 h)
{
    g->wr32(p, vt + 0xc);
    g->wr32(p + 0x120, vt + 0x210);
    g->wr32(p + 0x108, vt + 0xb8);
    C2(f, p, pt + 4);
    C0(h);
}
