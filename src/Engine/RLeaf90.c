#include "RLeaf90.h"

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
static uint32_t sx(int16_t s)
{
    return (uint32_t)(int32_t)s;
}

uint32_t RSetColourForCommand(int16_t s, uint32_t color1, uint32_t color2, RCall8 back, RCall8 fore)
{
    if (s == 0x17)
        C1(back, color1);
    else if (s == 0x1e)
        C1(fore, color2);
    return 0;
}
void RSlot34OnQuit(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t global, RVcall75 vc)
{
    if (g->rd32(q + 8) == 0x544f7574 && g->rd32(global) != 0) V0(vc, p, 0x34);
}
void RChainWithZero(uint32_t p, RCall8 f, RCall8 h, RCall8 k, RCall8 m)
{
    uint32_t u = C2(f, p, 0);
    C1(h, u);
    C1(k, p);
    C0(m);
}
void RInitWithAppWord(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t global, RCall8 get)
{
    g->wr32(p, b);
    g->wr32(p + 4, c);
    g->wr32(p + 8, C1(get, global));
}
uint32_t RDequeBack(const RGuest70 *g, uint32_t p)
{
    uint32_t i = g->rd32(p + 0x18);
    if (i == g->rd32(p + 0x1c)) i = g->rd32(g->rd32(p + 0x24) - 4) + 0x200;
    return i - 0x10;
}
void RSlotOfTopWhenEnabled(const RGuest70 *g, uint32_t p, uint32_t g0, uint32_t g4, uint32_t slot, RVcall75 vc)
{
    if (g->rd16(p) != 0 && g->rd32(g0) != g->rd32(g4)) V0(vc, g->rd32(g->rd32(g4) - 4), slot);
}
void RRunAndFreeRecord(const RGuest70 *g, uint32_t q, uint32_t cbOff, RCall8 cb, RCall8 release)
{
    if (g->rd32(q + cbOff) != 0) C3(cb, g->rd32(q + cbOff + 4), g->rd32(q + cbOff - 8), g->rd32(q + cbOff - 4));
    C1(release, q);
}
void RSlot18OfResult(uint32_t a, uint32_t b, uint32_t c, RCall8 f, RVcall75 vc)
{
    uint32_t q = C3(f, a, b, c);
    V0(vc, q, 0x18);
}
void RVbaseOrOwner(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h)
{
    uint32_t o = g->rd32(p + 0xc);
    if (o == 0)
        C1(f, vbase(g, p));
    else
        C2(h, o, p);
}
void RDtorClearOwnerWord(const RGuest70 *g, uint32_t p, uint32_t vt, RCall8 a, RCall8 k)
{
    g->wr32(p, vt + 8);
    uint32_t w = g->rd32(p + 8);
    if (g->rd32(w + 0x164) != 0) {
        C1(a, w);
        g->wr32(w + 0x164, 0);
    }
    C0(k);
}
void RCopyVbaseCtor(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t c, RCall8 f)
{
    C3(f, p, q + 4, c);
    uint32_t i = g->rd32(q);
    g->wr32(p, i);
    g->wr32(p + g->rd32(i - 0xc), g->rd32(q + 0x14));
}
void RSetFlagOrClose(const RGuest70 *g, uint32_t p, uint8_t b, RVcall75 vc)
{
    if ((g->rd32(p + 0x110) & 0xff) == b) return;
    g->wr8(p + 0x110, b);
    if (b == 0) V0(vc, p, 0x9c);
}
void RLazySlot9cThen(const RGuest70 *g, uint32_t p, RVcall75 vc, RCall8 f)
{
    if (g->rd32(p + 0x11c) == 0) g->wr32(p + 0x11c, V0(vc, p, 0x9c));
    C0(f);
}
void RSlot18OnEight(uint32_t p, uint32_t c, uint32_t d, RVcall75 vc)
{
    if (c == 8 && p != 0) vc(p, 0x18, d, 0, 0, 0, 0);
}
void RCallIfVbaseTrue(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h)
{
    if ((C1(f, vbase(g, p)) & 0xff) != 0) C0(h);
}
void RAllocIfEmpty(uint32_t p, RCall8 f, RCall8 alloc)
{
    if (C1(f, p + 8) == 0) C1(alloc, 0x10);
}
void RCtorFlagIfNull(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t vt, RCall8 base)
{
    C1(base, p);
    g->wr32(p + 0x14, b);
    g->wr32(p, vt + 8);
    g->wr8(p + 0x18, b == 0);
}
void RBroadcastToList(const RGuest70 *g, uint32_t global, uint32_t s1, uint32_t s2, uint32_t s3, RVcall75 vc)
{
    uint32_t head = g->rd32(global);
    for (uint32_t n = g->rd32(head); n != head; n = g->rd32(n))
        vc(g->rd32(n + 8), 0xc0, s1, s2, s3, 0, 0);
}
void RSlot78OnMatch(const RGuest70 *g, uint32_t p, uint32_t c, uint32_t d, uint32_t e, RVcall75 vc)
{
    if (g->rd32(g->rd32(g->rd32(p + 0x3c) + 0x20) + 0x14) == c && d == 8 && e - 1u < 2) V0(vc, p, 0x78);
}
uint32_t RCallOrReportError(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h)
{
    uint32_t w = g->rd32(p);
    if (w != 0 && g->rd32(w + 4) != 0) return C0(f);
    C1(h, 0x2843);
    return 0;
}
void RSlot18ThenCall(uint32_t p, uint32_t b, RVcall75 vc, RCall8 f, RCall8 h)
{
    if ((V0(vc, p, 0x18) & 0xff) != 0) C2(f, p + 4, b);
    C0(h);
}
void RClearFlagSlot8(const RGuest70 *g, uint32_t p, RVcall75 vc)
{
    g->wr8(p + 0x169, 0);
    if ((g->rd32(p + 0x16a) & 0xff) != 0) V0(vc, p, 8);
}
uint32_t RStopAndClear(const RGuest70 *g, uint32_t global, RCall8 f, RVcall75 vc)
{
    uint32_t q = C0(f);
    if ((g->rd32(q + 0xd9) & 0xff) != 0) V0(vc, q, 0x24);
    g->wr32(global, 0);
    return 0;
}
uint32_t RSwapIfActive(uint32_t p, uint32_t q, RCall8 f, RVcall75 vc)
{
    if ((int16_t)V0(vc, p, 0x58) != 0) {
        C2(f, p, q);
        q = p;
    }
    return q;
}
void RSeekFromStart(const RGuest70 *g, uint32_t p, uint32_t b, RVcall75 vc)
{
    if (b < g->rd32(p + 0x18)) {
        g->wr32(p + 8, 0);
        g->wr32(p + 0x10, 0);
        g->wr32(p + 0x18, 0);
        g->wr32(p + 0x24, 0);
    }
    vc(p, 8, 0, b - g->rd32(p + 0x18), 0, 0, 0);
}
uint32_t RLazyHandle(const RGuest70 *g, uint32_t p, RVcall75 vc)
{
    uint32_t i = g->rd32(p + 0x28);
    if (g->rd32(i + 0x1c) == 0) {
        V0(vc, p, 0x28);
        i = g->rd32(p + 0x28);
    }
    return g->rd32(i + 0x1c);
}
void RUnmapOrReport(uint32_t a, uint32_t b, RCall8 f, RCall8 h, RCall8 k)
{
    if (C2(f, a, b) != 0) C0(h);
    C0(k);
}
void RFinishWithCallback90(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 cb)
{
    if ((g->rd32(p + 0x118) & 0xff) != 0) {
        g->wr8(p + 0x118, 0);
        C1(f, p);
    }
    if (g->rd32(p + 0x110) != 0) C4(cb, 2, 0, 0x3ff00000, g->rd32(p + 0x114));
}
void RCopyVbaseCtor2(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f)
{
    uint32_t i = g->rd32(q);
    g->wr32(p, i);
    g->wr32(p + g->rd32(i - 0xc), g->rd32(q + 0x20));
    g->wr32(p + 0x108, g->rd32(q + 0x24));
    C2(f, p, q + 4);
}
uint32_t RSystemVersionWords(const RGuest70 *g, uint32_t p, uint32_t g1, uint32_t g2, uint32_t g3, RCall8 gestalt)
{
    if (g->rd32(g1) == 0) {
        C2(gestalt, 0x73797331, g1);
        C2(gestalt, 0x73797332, g2);
        C2(gestalt, 0x73797333, g3);
    }
    g->wr32(p, g->rd32(g1));
    g->wr32(p + 4, g->rd32(g2));
    g->wr32(p + 8, g->rd32(g3));
    return p;
}
uint32_t RLazyRegisterExit(const RGuest70 *g, uint32_t global, uint32_t cb, RCall8 f, RCall8 reg)
{
    if (g->rd32(global) == 0) {
        uint32_t i = C1(f, global);
        if (i == 0 && g->rd32(global) != 0) C1(reg, cb);
    }
    return 0;
}
int RShowModal(const RGuest70 *g, uint32_t p, RCall8 show, RCall8 update, RCall8 f, RCall8 begin)
{
    uint32_t w = g->rd32(p + 0x10);
    if (w != 0) {
        C1(show, w);
        C2(update, w, 0);
        if (g->rd32(p + 0x4c) != 0) C2(f, p, g->rd32(p + 0x4c));
        C1(begin, w);
    }
    return g->rd16(p + 0x38);
}
void RResetOnMinusTwo(const RGuest70 *g, uint32_t p, int16_t s, RVcall75 vc)
{
    if (s != -2) return;
    uint32_t q = g->rd32(p + 0xcc);
    V0(vc, q, 0x114);
    V0(vc, q, 0xa4);
    g->wr16(q + 0x6f0, 0);
}
int RSetupListThenSlots(const RGuest70 *g, uint32_t p, int16_t x, int16_t y, int16_t z, uint32_t e, RCall8 f,
                        RVcall75 vc)
{
    int16_t s = (int16_t)vc(p, 0xa4, sx(x), sx(y), sx(z), 0, 0);
    C2(f, p, e);
    g->wr16(p + 0x68, (int16_t)((int32_t)(g->rd32(p + 0x230) - g->rd32(p + 0x22c)) >> 2));
    vc(p, 0x6c, 7, 0, 0, 0, 0);
    vc(p, 0x7c, sx(g->rd16(p + 0x6e)), 0, 0, 0, 0);
    vc(p + 0x48, 0x30, 0x24, 0, 0, 0, 0);
    return s;
}
void RInsertWhenValid(const RGuest70 *g, uint32_t p, int16_t s1, int16_t s2, RCall8 f, RVcall75 vc, RCall8 h)
{
    if (s1 == -1 || s2 == -1) return;
    if (s2 >= 0 && (uint32_t)s2 <= (uint32_t)((int32_t)(g->rd32(p + 0x24c) - g->rd32(p + 0x248)) >> 2))
        C4(f, p, sx(s1), sx(s2), 1);
    V0(vc, p, 0xb8);
    C0(h);
}
uint32_t RSetupDialogItem(const RGuest70 *g, uint32_t p, uint32_t b, int16_t s, int16_t d, RCall8 f1, RCall8 f2,
                          RVcall75 vc)
{
    g->wr32(p + 0xa18, b);
    g->wr16(p + 0xa1c, d);
    C2(f1, sx(s), p + 0x56c);
    uint32_t i = C3(f2, p, 0x47b6, sx(g->rd16(p + 0xa1c)));
    g->wr32(p + 0x9f8, i);
    vc(p, 0x48, 0xa8, 0xa8, i, 1, 0);
    return 0;
}
void RRefillThenNotify(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t listOff, RCall8 a, RCall8 f, RCall8 h,
                       RVcall75 vc)
{
    C1(a, p + listOff);
    C2(f, p + listOff, q);
    if (g->rd32(p + 0xb50) != 0) C4(h, g->rd32(p + 0xb50), 0, 0, 0);
    V0(vc, p, 0x6c);
}
void RRefillPlain(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 a, RCall8 f, RVcall75 vc)
{
    g->wr16(p + 0xb96, 1);
    C1(a, p + 0x248);
    C2(f, p + 0x248, q);
    g->wr16(p + 0x68, (int16_t)((int32_t)(g->rd32(p + 0x24c) - g->rd32(p + 0x248)) >> 2));
    V0(vc, p, 0x78);
    V0(vc, p, 0x6c);
}
void RSetThenBothSlots(const RGuest70 *g, uint32_t p, int16_t s, RVcall75 vc)
{
    g->wr16(p + 0x92, s);
    if (s != 0 && g->rd16(p + 0x90) != 0) {
        vc(p, 0xb4, 1, 2, 0, 0, 0);
        V0(vc, p, 0xd0);
    }
}
int16_t RForwardIfCurrent(const RGuest70 *g, uint32_t p, int16_t s, uint32_t c, uint16_t d, uint32_t global,
                          RVcall75 vc)
{
    if (g->rd16(p + 0x72) == 0 || s != g->rd16(global)) return 0;
    return (int16_t)vc(p, 0x38, (uint32_t)(uint16_t)g->rd16(global), c, d, 0, 0);
}
void RReleaseTwoMembers(const RGuest70 *g, uint32_t p, RCall8 a, RCall8 b)
{
    if (g->rd32(p + 0x20) != 0) {
        C1(a, p + 0x20);
        g->wr32(p + 0x20, 0);
    }
    if (g->rd32(p + 0x1c) != 0) {
        C2(b, g->rd32(g->rd32(p + 8) + 0x68), g->rd32(p + 0x1c));
        g->wr32(p + 0x1c, 0);
    }
}
void RMarkItemOnMinusTwo(const RGuest70 *g, uint32_t p, int16_t s, RVcall75 vc, RCall8 f, RCall8 h)
{
    uint32_t q = g->rd32(p + 200);
    if (s != -2 || q == 0) return;
    int16_t v = (int16_t)vc(q, 0x14, 0x138d, 0, 0, 0, 0);
    C2(f, (uint32_t)((int32_t)v * 0xb8) + g->rd32(q + 0x5c), 2);
    C3(h, p, 1, 0);
}
void RRestoreSelection(const RGuest70 *g, uint32_t p, RCall8 f, RVcall75 vc)
{
    C3(f, g->rd32(p + 100), 1, 0);
    if (g->rd32(p + 0x70) != 0) C3(f, g->rd32(p + 0x70), 1, 0);
    g->wr16(p + 0x214, g->rd16(p + 0x212));
    V0(vc, p, 0x20);
}
uint32_t RSlot24IfInRange(const RGuest70 *g, uint32_t p, uint32_t q, uint16_t n, RVcall75 vc)
{
    if (q != 0 && n != 0 && n <= (g->rd32(q & ~3u) >> ((q & 3u) * 8) & 0xff)) return V0(vc, p, 0x24);
    return 0;
}
void RSlot28ThenForward(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, RVcall75 vc, RCall8 f, RCall8 h)
{
    uint32_t u = vc(p, 0x28, b, 0, 0, 0, 0);
    uint32_t i = g->rd32(p + 4);
    uint32_t v = C1(f, p);
    C4(h, v, i, u, c);
}
void RReleaseUnlessSentinel(const RGuest70 *g, uint32_t p, RVcall75 vc, RCall8 f)
{
    uint32_t q = g->rd32(p + 4);
    if (q != 0 && g->rd16(q + 0x10) != -1) {
        V0(vc, q, 0xc);
        g->wr32(p + 4, 0);
    }
    C0(f);
}
void RSlot18OrReset(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, RVcall75 vc)
{
    if (b != 0) {
        V0(vc, p, 0x18);
        return;
    }
    g->wr32(p + 0x2c, c);
    g->wr32(p + 0x28, 0);
}
void RCtorToolbarPalette(const RGuest70 *g, uint32_t p, uint32_t b, int16_t s, uint32_t g1, uint32_t g2, RCall8 base)
{
    C2(base, p, b);
    g->wr32(p, 0x34c7c8);
    g->wr32(p + 0x34, 0x34c864);
    g->wr32(p + 0x48, 0x34c87c);
    g->wr32(p + 0x50, 0x34c8bc);
    g->wr16(p + 0xb4, s);
    g->wr16(g1, -1);
    g->wr16(g2, 0x88);
}
void RSlot3cOnOne(const RGuest70 *g, uint32_t q, uint32_t p3, RVcall75 vc)
{
    if (g->rd16(q) != 1) return;
    g->wr16(p3 + 0x10, 1);
    V0(vc, p3, 0x3c);
}
void RGuardedInitOnMinusTwo(const RGuest70 *g, uint32_t p, int16_t s, uint32_t global, RCall8 f, RCall8 h)
{
    if (s != -2) return;
    uint32_t u = C1(f, g->rd32(g->rd32(global) + 0xc));
    C1(h, p);
    C1(f, u);
    g->wr8(p + 0xd4, 1);
}
uint32_t RSlot0IfActive(const RGuest70 *g, uint32_t p, int16_t s, RVcall75 vc)
{
    if (s != 0 || g->rd16(p + 0x12) != 0) return V0(vc, p, 0);
    return 0;
}
void RCtorZeroedBuffer(const RGuest70 *g, uint32_t p, uint32_t n, RCall8 f)
{
    uint32_t v = C1(f, n);
    g->wr32(p + 4, v);
    g->wr32(p, 0x355aa8);
    if (v != 0)
        for (uint32_t i = 0; i < n; i++)
            g->wr8(v + i, 0);
}
uint32_t RForwardAndRegister(uint32_t p, uint32_t b, uint32_t c, uint32_t d, uint32_t argaddr, RCall8 f, RCall8 h,
                             RCall8 k)
{
    uint32_t u = C4(f, p, b, c, d);
    uint32_t w = C1(h, argaddr);
    C3(k, p + 0xf8, w, d);
    return u;
}
void RCtorTripleBase(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t global,
                     RCall8 f, RCall8 h, RCall8 k)
{
    C4(f, p, b, c, d);
    C2(h, p + 0x180, e);
    g->wr32(p + 8, 0x359c9c);
    g->wr32(p, 0x359ba8);
    g->wr32(p + 0x180, 0x359cb0);
    k(p, 0, 0, 0, g->rd32(global), 0, 0, 0);
}
