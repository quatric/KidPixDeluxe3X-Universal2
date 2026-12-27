#include "RLeaf89.h"

#define C0(f)             (f)(0, 0, 0, 0, 0, 0, 0, 0)
#define C1(f, a)          (f)((a), 0, 0, 0, 0, 0, 0, 0)
#define C2(f, a, b)       (f)((a), (b), 0, 0, 0, 0, 0, 0)
#define C3(f, a, b, c)    (f)((a), (b), (c), 0, 0, 0, 0, 0)
#define C4(f, a, b, c, d) (f)((a), (b), (c), (d), 0, 0, 0, 0)
#define V0(vc, s, sl)     (vc)((s), (sl), 0, 0, 0, 0, 0)
static uint32_t vbase(const RGuest70 *g, uint32_t obj)
{
    return obj + g->rd32(g->rd32(obj) - 0xc);
}

void RRunSlot78Then(const RGuest70 *g, uint32_t p, RVcall75 vc, RCall8 f, RCall8 h, RCall8 k)
{
    V0(vc, p, 0x78);
    uint32_t u = C3(f, 0, 0x40000000, vbase(g, p) + 100);
    C2(h, p, u);
    C1(k, p);
}
void RCtorAutoPool(const RGuest70 *g, uint32_t p, uint32_t name, RCall8 a, RCall8 c, RCall8 d)
{
    C1(a, p);
    C1(a, p + 0x18);
    g->wr32(p + 0x30, 0);
    g->wr8(p + 0x34, 1);
    C2(c, p + 0x4c, name);
    C1(d, p);
}
void RCtorRegisterSelf(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h)
{
    g->wr32(p, 0x35d968);
    uint32_t u = C0(f);
    g->wr32(p + 4, u);
    C2(h, u, p);
}
void RCtorWithGlobalWord(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t global, uint32_t vt1, uint32_t vt2,
                         RCall8 a, RCall8 c)
{
    g->wr32(p, vt1 + 8);
    g->wr32(p + 4, g->rd32(global));
    g->wr32(p, vt2 + 8);
    g->wr32(p + 8, b);
    C1(a, p + 0xc);
    C3(c, p + 0xc, g->rd32(p + 8) + 0x6c, g->rd32(p + 4));
}
void RInitUnlessLocked(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t g1, uint32_t g2, RCall8 f)
{
    if ((g->rd32(p + 0x24) & 0xff) != 0) return;
    C3(f, p, b, 0);
    g->wr32(p + 0x58, c);
    g->wr32(p + 0x5c, g->rd32(g1));
    g->wr32(p + 0x60, g->rd32(g2));
}
void RSlotOfHeldIfEnabled(const RGuest70 *g, uint32_t p, uint32_t slot, RVcall75 vc)
{
    if (g->rd32(p) != 0 && (g->rd32(p + 4) & 0xff) != 0) V0(vc, g->rd32(p), slot);
}
void RDtorWindowB(const RGuest70 *g, uint32_t p, RCall8 a, RCall8 b, RCall8 c)
{
    g->wr32(p, 0x35cfac);
    g->wr32(p + 0x24, 0x35d008);
    g->wr32(p + 0x20, 0x35cfd0);
    C2(a, p + 0x20, 0x35cf7c);
    C2(b, p, 0x35cf74);
    C0(c);
}
void RSlot10IfNotHandled(uint32_t p, uint32_t b, RCall8 f, RVcall75 vc)
{
    if (C2(f, p, b) == 0) vc(p + 100, 0x10, 0, 0x3fd00000, 0, 0, 0);
}
int16_t RSlot1cThenShort(uint32_t p, uint32_t scratch, RVcall75 vc, RCall8 f, RCall8 h)
{
    vc(p, 0x1c, scratch, p, 0, 0, 0);
    int16_t u = (int16_t)C1(f, scratch);
    C1(h, scratch);
    return u;
}
void RSetThenResetFlags(const RGuest70 *g, uint32_t p, int16_t s, RCall8 base, RVcall75 vc)
{
    C2(base, p, (uint32_t)(uint16_t)s);
    g->wr16(p + 0x58, g->rd16(p + 0x54) != 0);
    g->wr16(p + 0x56, 0);
    V0(vc, p, 0x140);
}
void RSlot1cThenChain(const RGuest70 *g, uint32_t p, RVcall75 vc, RCall8 f, RCall8 h, RCall8 k)
{
    uint32_t u = V0(vc, p, 0x1c);
    u = C2(f, vbase(g, p), u);
    C1(h, u);
    C0(k);
}
void RDtorWithCallback(const RGuest70 *g, uint32_t p, RCall8 a, RCall8 b, RCall8 cb)
{
    C1(a, p);
    C1(b, g->rd32(p + 100));
    g->wr32(p + 100, 0);
    if (g->rd32(p + 0x90) != 0) cb(p + 0x90, 0x3bf, g->rd32(p + 0x94), 0, 0, 0, 0, 0);
}
uint32_t RCallIfNonZero(uint32_t p, RCall8 f)
{
    return p != 0 ? C0(f) : 0;
}
uint32_t RDefaultTenThousand(const RGuest70 *g, RCall8 get)
{
    uint32_t a = C0(get);
    if (g->rd16(a + 0x16) != 0) {
        uint32_t b = C0(get);
        if (g->rd16(b + 0x12) == 0) return 0;
    }
    return 10000;
}
uint32_t RWordOrDefault(const RGuest70 *g, uint32_t p, uint32_t def)
{
    uint32_t v = g->rd32(p + 8);
    return v != 0 ? v : def;
}
uint32_t RStoreThenRelease(const RGuest70 *g, uint32_t a, RCall8 f, RVcall75 vc)
{
    g->wr32(C0(f), a);
    V0(vc, g->rd32(C0(f)), 8);
    return 0;
}
void RSelectEach(const RGuest70 *g, uint32_t p, int16_t n, uint32_t arr, RCall8 lset)
{
    for (int16_t i = 0; i != n; i++)
        C3(lset, 1, (uint32_t)(int32_t)(g->rd16(arr + (uint32_t)(uint16_t)i * 2) - 1), g->rd32(p + 0x24));
}
uint32_t RSignExtendField(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t q, RCall8 f)
{
    int i = (int)C3(f, p, b, q);
    if (i == 0 && (((int32_t)g->rd32(q) >> ((b - 1) & 0x1f)) & 1u) != 0)
        g->wr32(q, (0xffffffffu << (b & 0x1f)) | g->rd32(q));
    return g->rd32(p + 4);
}
void RForEachNode89(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h)
{
    for (uint32_t n = g->rd32(p + 0x7c); n != 0; n = g->rd32(n + 8))
        C1(f, n);
    C0(h);
}
int RInitLinkOwner(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, RCall8 f)
{
    int i = (int)C3(f, p, b, c);
    if (i == 0) g->wr32(g->rd32(p + 8) + 0x48, p);
    return i;
}
void RDtorWindowC(const RGuest70 *g, uint32_t p, RCall8 a, RCall8 b, RCall8 c)
{
    g->wr32(p, 0x3644cc);
    g->wr32(p + 0x11c, 0x364684);
    g->wr32(p + 0x10c, 0x364578);
    C1(a, p + 0x10c);
    C2(b, p, 0x36449c);
    C0(c);
}
void RDtorWindowD(const RGuest70 *g, uint32_t p, RCall8 a, RCall8 b, RCall8 c)
{
    g->wr32(p, 0x364d0c);
    g->wr32(p + 0x150, 0x364ec4);
    g->wr32(p + 0x10c, 0x364db8);
    C1(a, p + 0x12c);
    C2(b, p, 0x364ce4);
    C0(c);
}
void RCtorWindowE(const RGuest70 *g, uint32_t p, RCall8 a, RCall8 b)
{
    g->wr32(p, 0x360a4c);
    g->wr32(p + 0x150, 0x360c8c);
    g->wr32(p + 0x108, 0x360b20);
    g->wr32(p + 0x120, 0x360b84);
    C2(a, p, 0x360da4);
    C0(b);
}
void RDtorWindowE(const RGuest70 *g, uint32_t p, uint32_t d, RCall8 a, RCall8 b)
{
    C2(a, p + 0x150, 0);
    C3(b, p, 0x360da4, d);
    g->wr32(p, 0x360a4c);
    g->wr32(p + 0x150, 0x360c8c);
    g->wr32(p + 0x108, 0x360b20);
    g->wr32(p + 0x120, 0x360b84);
}
void RDtorTripleVptr(const RGuest70 *g, uint32_t p, uint32_t vt, uint32_t k0, uint32_t k1, uint32_t k2, RCall8 a,
                     RCall8 b)
{
    g->wr32(p, vt + 8);
    C1(a, p + 4);
    C1(b, p + 0xc);
    g->wr32(p, k0);
    g->wr32(p + 4, k1);
    g->wr32(p + 0xc, k2);
}
int RNewNodeWord(const RGuest70 *g, uint32_t a, uint32_t q, RCall8 f)
{
    int i = (int)C3(f, a, 1, 0);
    if (i != -0x10) g->wr32((uint32_t)i + 0x10, g->rd32(q));
    return i;
}
int RNewNodeShortPair(const RGuest70 *g, uint32_t a, uint32_t q, RCall8 f, RCall8 h)
{
    int i = (int)C3(f, a, 1, 0);
    if (i != -0x10) {
        g->wr16((uint32_t)i + 0x10, g->rd16(q));
        C2(h, (uint32_t)i + 0x14, q + 4);
    }
    return i;
}
void RCtorFlagsBlock(const RGuest70 *g, uint32_t p, uint32_t b, int16_t s, RCall8 base)
{
    C3(base, p, b, (uint32_t)(int32_t)s);
    g->wr32(p, 0x346388);
    g->wr32(p + 0xf0, 0x346468);
    g->wr8(p + 0x1f4, 0);
    g->wr8(p + 0x1f5, 0);
    g->wr8(p + 0x1f6, 0);
    g->wr32(p + 0x1f8, 0);
}
void RCallIfSlotSet(const RGuest70 *g, uint32_t p, int16_t s, RCall8 f)
{
    if (g->rd32(g->rd32(p + 0x22c) + (uint32_t)(int32_t)s * 4) != 0) C4(f, 0, 0, 0, 8);
}
void RRefillList(const RGuest70 *g, uint32_t p, uint32_t q, int onList, RCall8 a, RCall8 f, RVcall75 vc)
{
    g->wr16(p + 0x238, 1);
    C1(a, p + 0x22c);
    C2(f, onList ? p + 0x22c : p, q);
    g->wr16(p + 0x68, (int16_t)((int32_t)(g->rd32(p + 0x230) - g->rd32(p + 0x22c)) >> 2));
    V0(vc, p, 0x78);
    vc(p, 0x6c, 7, 0, 0, 0, 0);
    g->wr16(p + 0x238, 0);
}
void RResetPair89(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h, RCall8 k)
{
    uint32_t r = g->rd32(p + 0x1f8);
    C3(f, r + 0xb8, 0, (uint32_t)(int32_t)g->rd16(p + 0x226));
    C3(f, r, 0, (uint32_t)(int32_t)g->rd16(p + 0x224));
    C2(h, r + 0xb8, 0);
    C2(h, r, 0);
    C1(k, r + 0xb8);
    C1(k, r);
    g->wr16(p + 0x22e, 0);
}
void RForwardThenSlot20(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RVcall75 vc)
{
    C2(f, p + 0x34, b);
    uint32_t w = g->rd32(p + 0x98);
    if (w != 0) V0(vc, w + 0x100, 0x20);
}
void RSendThreeValues(const RGuest70 *g, uint32_t p, uint8_t b1, uint8_t b2, uint8_t b3, uint32_t app, RCall8 f,
                      RVcall75 vc)
{
    C1(f, app);
    uint32_t s = g->rd32(p + 0x230);
    vc(s, 0x10, 0xca0001, b1, 0, 0, 0);
    vc(s, 0x10, 0xcb0001, b2, 0, 0, 0);
    vc(s, 0x10, 0xcc0001, b3, 0, 0, 0);
    V0(vc, s, 0x10);
}
void RNotifyOnOne(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t scratch, RVcall75 vc)
{
    if (g->rd32(q + 8) != 1) return;
    g->wr32(scratch, g->rd32(p + 0x224));
    vc(p + 0x14, 8, g->rd32(p + 0x21c), scratch, p, 0, 0);
}
void RSlotOfInnerOrCall(const RGuest70 *g, uint32_t p, RVcall75 vc, RCall8 f)
{
    uint32_t w = g->rd32(p + 0x88);
    if (w != 0)
        V0(vc, w + 0x34, 0xc);
    else
        C0(f);
}
void RForwardIfApp(uint32_t b, int16_t s, uint32_t global, RCall8 get, RCall8 a, RCall8 c)
{
    uint32_t i = C1(get, global);
    if (i != 0) {
        C1(a, b);
        C4(c, b, i, 1, (uint32_t)(uint16_t)s);
    }
}
void RReleaseThird(uint32_t p, RVcall75 vc)
{
    if (p != 0) V0(vc, p, 8);
}
void RSetupPageA(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h)
{
    f(0x467a, 0, 1, 0, 0, 0, 0, 0);
    uint32_t w = g->rd32(p + 0x58);
    C4(h, w, 2, 0, 1);
    C4(h, w, 1, 0, 0);
    C4(h, w, 3, 0, 1);
    uint32_t r = g->rd32(g->rd32(p + 0x94) + 0x98);
    g->wr16(r + 0xca, 0x29);
    g->wr16(r + 0xdc, 0x29);
    g->wr16(p + 0x3dc, 0x58);
}
void RSetupPageB(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h, RCall8 k)
{
    f(0x47b4, 0, 1, 0, 0, 0, 0, 0);
    uint32_t w = g->rd32(p + 0x58);
    C4(h, w, 2, 0, 1);
    C4(h, w, 1, 0, 1);
    C4(h, w, 3, 0, 0);
    C2(k, g->rd32(p + 0x54) + 0x7e8, 0);
    uint32_t r = g->rd32(g->rd32(p + 0x94) + 0x98);
    g->wr16(r + 0xca, 0xd8);
    g->wr16(r + 0xdc, 0xd8);
}
void RFillFromApp(uint32_t p, uint32_t global, uint32_t scratch, RCall8 get, RCall8 f, RCall8 h, RCall8 k)
{
    uint32_t u = C1(get, global);
    f(scratch, u, 2, 1, 1, 1, 0, 0);
    C3(h, scratch, p + 0x97e, 0);
    C1(k, scratch);
}
void RSelectIndexedItem(const RGuest70 *g, uint32_t p, int16_t s, RVcall75 vc)
{
    g->wr16(p + 0xc8, s);
    V0(vc, p, 0x88);
    uint32_t w = g->rd32(p + 0xac);
    uint32_t v = (uint32_t)(int32_t)g->rd16(p + (uint32_t)(int32_t)(int16_t)g->rd16(p + 0xc0) * 2 + 0xc4);
    vc(w, 0x10, v, 0, 0, 0, 0);
    vc(w, 0x3c, v, 1, 0, 0, 0);
}
int16_t RMatchPairThenForward(const RGuest70 *g, uint32_t p, uint32_t a, uint32_t c, uint32_t lowOff, uint32_t highOff,
                              RVcall75 vc, RCall8 f)
{
    if ((int16_t)a == g->rd16(p + lowOff) && g->rd16(p + highOff) == (int16_t)(a >> 16)) vc(p, 0x4c, 0, 0, c, 0, 0);
    return (int16_t)C3(f, p, a, c);
}
void RPushTwoLookups(const RGuest70 *g, uint32_t p, uint32_t s1, uint32_t s2, RCall8 f, RCall8 h)
{
    g->wr32(s1, C1(f, 0xe10));
    C2(h, p + 0x118, s1);
    g->wr32(s2, C1(f, 0xe11));
    C2(h, p + 0x118, s2);
}
int RReallocBuffer(const RGuest70 *g, uint32_t p, uint32_t argaddr, RCall8 a, RCall8 f)
{
    if (g->rd32(p + 4) != 0) C1(a, p);
    uint32_t i = C4(f, argaddr, 0x20, 0, 0);
    g->wr32(p + 4, i);
    return (i == 0 ? 2 : 0) + 0x378;
}
int16_t RSlotCcThenForward(const RGuest70 *g, uint32_t p, uint32_t a, uint32_t c, RVcall75 vc, RCall8 f, RCall8 h,
                           RCall8 k)
{
    V0(vc, p, 0xcc);
    uint32_t q = C1(f, p);
    C2(h, g->rd32(q), g->rd32(q + 4));
    return (int16_t)C3(k, p, a, c);
}
void RDtorFreeMemberThen(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h)
{
    g->wr32(p, 0x355b28);
    if (g->rd32(p + 4) != 0) C1(f, g->rd32(p + 4));
    g->wr32(p + 4, 0);
    g->wr32(p, 0x355b68);
    C0(h);
}
uint32_t RGuardedForward(uint32_t a, uint32_t b, uint32_t scratch, uint32_t name, RCall8 f, RCall8 h, RCall8 k,
                         RCall8 m)
{
    C1(f, scratch);
    C1(h, name);
    uint32_t u = C2(k, a, b);
    C1(m, scratch);
    return u;
}
void RBuildAndApply(const RGuest70 *g, uint32_t p, uint32_t scratch, RCall8 f, RCall8 h, RCall8 k)
{
    uint32_t w = g->rd32(p + 4);
    if (w == 0) return;
    C3(f, scratch, w, (uint32_t)(uint16_t)g->rd16(p + 8));
    C2(h, g->rd32(p), scratch);
    C1(k, scratch);
}
void RShutdownGlobalObject(const RGuest70 *g, uint32_t global, RVcall75 vc)
{
    uint32_t o = g->rd32(global);
    if (o == 0) return;
    V0(vc, o, 0x14);
    if (g->rd32(global) != 0) V0(vc, g->rd32(global), 4);
    g->wr32(global, 0);
}
uint32_t RRegisterAndShow(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 get, RCall8 f, RVcall75 vc)
{
    vc(p + 0x14, 0x30, 0x37, 0, 0, 0, 0);
    uint32_t i = C1(get, global);
    C2(f, i + 0x7c, p);
    g->wr16(p + 0x20, 0);
    vc(p, 0x18, 1, 0, 0, 0, 0);
    return 1;
}
void RRecordSelection(const RGuest70 *g, uint32_t p, int16_t s, uint32_t e, uint32_t v, RCall8 f, RVcall75 vc)
{
    C4(f, p, e, v, (uint32_t)(int32_t)s);
    g->wr16(p + 0x3d4, g->rd16(e));
    g->wr16(p + 0x3d6 + (uint32_t)(int32_t)g->rd16(e) * 2, g->rd16(v));
    vc(g->rd32(p + 0x168), 0x30, (uint32_t)(int32_t)g->rd16(v), 0, 0, 0, 0);
}
void RBuildThenSlot10(uint32_t p, uint32_t a, uint32_t b, uint32_t c, uint32_t scratch, RCall8 f, RVcall75 vc, RCall8 h)
{
    C4(f, scratch, a, b, c);
    vc(p, 0x10, scratch, 0, 0, 0, 0);
    C1(h, scratch);
}
int RAdoptAndStart(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RVcall75 vc)
{
    uint32_t q = C2(f, p, b);
    if (q != 0) {
        g->wr32(p + 0x10, q);
        V0(vc, q, 0x24);
    }
    return q != 0;
}
void RShutdownSharedBuffer(const RGuest70 *g, uint32_t b, RCall8 a, RCall8 f, RCall8 h)
{
    g->wr32(0x3710bc, 0);
    C1(a, b);
    if (g->rd32(0x3710b8) != 0) {
        C1(f, 0x3710b8);
        g->wr32(0x3710b8, 0);
        C4(h, 0, 0, 0, 0x21);
    }
}
uint32_t RClearAppFlagThen(const RGuest70 *g, uint32_t app, RCall8 f, RCall8 h)
{
    g->wr16(app + 0x124, 0);
    uint32_t u = C1(f, app);
    C1(h, u);
    return 1;
}
void RRefreshIfStale(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 h, RCall8 k)
{
    uint32_t u = C0(f);
    if (g->rd32(p + 0xf4) < u) C2(h, p, b);
    C0(k);
}
int RInitThenSlots(uint32_t p, uint32_t b, RCall8 f, RVcall75 vc)
{
    int i = (int)C2(f, p, b);
    if (i == 0) {
        V0(vc, p, 0x28);
        vc(p, 0x48, 0x49d6, 0, 0, 0, 0);
    }
    return i;
}
void RCallIfTrue(uint32_t q, RCall8 f, RCall8 h)
{
    if ((C1(f, q + 4) & 0xff) != 0) C0(h);
}
void RCtorSelectedItem(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, int16_t s, RCall8 f)
{
    C2(f, p, 0x73);
    g->wr32(p + 0x114, 0);
    g->wr32(p + 0x118, b);
    g->wr32(p + 0x11c, 2);
    g->wr32(p, 0x357f88);
    g->wr32(p + 0xf0, 0x358058);
    g->wr32(p + 0x120, g->rd32(g->rd32(c) + (uint32_t)(int32_t)s * 4));
}
