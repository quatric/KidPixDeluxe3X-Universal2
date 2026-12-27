#include "RLeaf91.h"

#define C0(f)                (f)(0, 0, 0, 0, 0, 0, 0, 0)
#define C1(f, a)             (f)((a), 0, 0, 0, 0, 0, 0, 0)
#define C2(f, a, b)          (f)((a), (b), 0, 0, 0, 0, 0, 0)
#define C3(f, a, b, c)       (f)((a), (b), (c), 0, 0, 0, 0, 0)
#define C4(f, a, b, c, d)    (f)((a), (b), (c), (d), 0, 0, 0, 0)
#define C5(f, a, b, c, d, e) (f)((a), (b), (c), (d), (e), 0, 0, 0)
#define V0(vc, s, sl)        (vc)((s), (sl), 0, 0, 0, 0, 0)
static uint32_t vbase(const RGuest70 *g, uint32_t obj)
{
    return obj + g->rd32(g->rd32(obj) - 0xc);
}
static uint32_t sx(int16_t s)
{
    return (uint32_t)(int32_t)s;
}
static uint8_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}

uint32_t RPopRecordAt(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f, RCall8 h)
{
    if (g->rd32(p + 4) != q + 0x18) C3(f, q + 0x18, g->rd32(p + 4), q);
    uint32_t w = g->rd32(p + 4) - 0x18;
    g->wr32(p + 4, w);
    C1(h, w);
    return q;
}
int16_t RAdoptAppItem(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 a, RCall8 get, RCall8 f)
{
    C2(a, p + 0x14, 1);
    uint32_t u = C1(get, global);
    int16_t s = (int16_t)C2(f, p, u);
    g->wr16(p + 0xaa, s);
    g->wr16(p + 0x2e, s);
    return s;
}
int16_t RShortSlotOfMember1c(const RGuest70 *g, uint32_t p, uint32_t slot, RVcall75 vc)
{
    uint32_t q = g->rd32(p + 0x1c);
    return q != 0 ? (int16_t)V0(vc, q, slot) : 0;
}
void RStoreItemFromApp(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 get, RCall8 f)
{
    uint32_t i = C1(get, global);
    if (i != 0) g->wr32(p + 0x7c, C3(f, p, 0x5aa, i));
}
void RCallIfDifferentItems(const RGuest70 *g, uint32_t a, uint32_t b, uint32_t c, RCall8 f, RCall8 h)
{
    if (b != 0 && c != 0 && b != c && g->rd16(b + 0xc) != g->rd16(c + 0xc) && C2(f, a, b) != 0) C0(h);
}
uint32_t RNonEmptyListOrNull(const RGuest70 *g, uint32_t global, RCall8 get, RCall8 f)
{
    uint32_t i = C1(f, C1(get, global));
    if (i != 0 && (int16_t)((int32_t)(g->rd32(i + 0x24) - g->rd32(i + 0x20)) >> 2) < 1) i = 0;
    return i;
}
uint32_t RFindValueInMap(const RGuest70 *g, uint32_t p, int16_t s, uint32_t c, RCall8 f)
{
    uint32_t i = C4(f, g->rd32(p + 0x1c), p + 0x14, (uint32_t)(uint16_t)s, c);
    return i != p + 0x14 ? g->rd32(i + 0x14) : 0;
}
void RAddIfMissing(uint32_t p, uint32_t q, RCall8 f, RVcall75 vc, RCall8 h)
{
    if ((C2(f, q, p + 0x28) & 0xff) != 0) return;
    vc(p, 0x10, q, 0, 0, 0, 0);
    C0(h);
}
void RUnregisterAllComponents(RCall8 find, RCall8 unreg)
{
    uint32_t i = 0;
    for (;;) {
        i = C1(find, i);
        if (i == 0) break;
        C1(unreg, i);
    }
}
void RReleaseMember11c(const RGuest70 *g, uint32_t p, RCall8 a, RVcall75 vc)
{
    C1(a, p + 0x108);
    uint32_t q = g->rd32(p + 0x11c);
    if (q != 0) V0(vc, q, 4);
    g->wr32(p + 0x11c, 0);
}
void RRememberThreadThenForward(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t d, uint32_t e,
                                uint32_t h, RCall8 self, RCall8 f)
{
    if (g->rd32(p + 0xe4) == 0) g->wr32(p + 0xe4, C0(self));
    f(vbase(g, p), b, c, d, e, h, 0, 0);
}
void RApplyIfAccepted(uint32_t a, RCall8 f, RCall8 g, RCall8 k)
{
    if ((C1(f, a) & 0xff) != 0) {
        uint32_t u = C0(g);
        C2(k, u, a);
    }
}
uint8_t RReadByteLocked(const RGuest70 *g, uint32_t p, RVcall75 vc)
{
    uint32_t ch = V0(vc, p + 0x134, 8);
    uint8_t u = rb(g, p + 0x130);
    if ((ch & 0xff) != 0) V0(vc, p + 0x134, 0xc);
    return u;
}
uint32_t RSlotOfHeldResult(const RGuest70 *g, uint32_t p, uint32_t slot, RVcall75 vc)
{
    if (g->rd32(p) != 0 && rb(g, p + 4) != 0) return V0(vc, g->rd32(p), slot);
    return 0;
}
void RStopTimerIfVisible(const RGuest70 *g, uint32_t p, RCall8 f, RVcall75 vc, RCall8 h)
{
    if ((C1(f, g->rd32(p + 0xc)) & 0xff) == 0) return;
    V0(vc, p, 0x70);
    C1(h, g->rd32(p + 0x4c));
    g->wr32(p + 0x4c, 0);
}
uint32_t RSlotOfFetched(RCall8 f, RVcall75 vc, uint32_t slot, uint32_t a, uint32_t b)
{
    uint32_t q = C0(f);
    return q != 0 ? vc(q, slot, a, b, 0, 0, 0) : 0;
}
void RSetCursorState(const RGuest70 *g, int16_t s, uint32_t g1, uint32_t g2, RCall8 a, RCall8 h, RVcall75 vc)
{
    C1(a, sx(s));
    if (s == 0) C0(h);
    if (g->rd16(g1) != s) {
        g->wr16(g1, s);
        vc(g->rd32(g2), 0x14, sx(s), 0, 0, 0, 0);
    }
}
void RClearBlockIfEmpty(const RGuest70 *g, RCall8 f)
{
    uint32_t p = C0(f);
    if (g->rd16(p) == 0) {
        uint32_t b = C0(f);
        for (uint32_t i = 0; i < 300; i++)
            g->wr8(b + i, 0);
    }
}
uint32_t RTakeAndRelease(uint32_t a, uint32_t b, RCall8 f, RCall8 h, RCall8 release)
{
    if (a != 0) {
        uint32_t q = C2(f, a, b);
        if (q != 0) {
            uint32_t u = C1(h, q);
            C1(release, q);
            return u;
        }
    }
    return 0;
}
void RFillInfoRecord(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f, RCall8 h, RCall8 k)
{
    if (q == 0)
        C1(f, 0xffffffceu);
    else if (g->rd32(p) != 0 && g->rd32(g->rd32(p) + 4) != 0) {
        for (uint32_t i = 0; i < 0x50; i++)
            g->wr8(q + i, 0);
        C2(h, g->rd32(g->rd32(p) + 4), q);
    }
    C0(k);
}
uint32_t RCreateContextStatus(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f)
{
    if (b == 0) return 9;
    return C2(f, g->rd32(p + 4), b) == 0 ? 0 : 0x2a37;
}
uint32_t RForwardIfIdle(const RGuest70 *g, uint32_t global, uint32_t a, uint32_t b, RCall8 f, RCall8 h)
{
    if (g->rd32(global) != 0 && (int16_t)C0(f) == 0) C2(h, a, b);
    return 0;
}
uint32_t RLazySingleton174(const RGuest70 *g, uint32_t global, RCall8 alloc, RCall8 ctor, RCall8 f)
{
    if (g->rd32(global) == 0) {
        uint32_t i = C1(alloc, 0x174);
        C1(ctor, i);
        g->wr32(global, i);
    }
    C1(f, g->rd32(global));
    return g->rd32(global);
}
int16_t RShortResult(RCall8 f)
{
    return (int16_t)C0(f);
}
int RTestControlHit(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f)
{
    if (g->rd32(p + 4) == 0) return 0;
    return (int16_t)C2(f, g->rd32(p + 4), g->rd32(q));
}
void RLazyInitWindow(const RGuest70 *g, uint32_t p, RVcall75 vc)
{
    if (g->rd16(p + 0x24) != 0) return;
    g->wr16(p + 0x1a, (int16_t)V0(vc, p, 0x58));
    V0(vc, p, 0xc4);
    g->wr16(p + 0x24, 1);
}
void RBroadcastCursorReset(const RGuest70 *g, uint32_t global, RVcall75 vc, RCall8 f)
{
    uint32_t head = g->rd32(global);
    for (uint32_t n = g->rd32(head); n != head; n = g->rd32(n))
        V0(vc, g->rd32(n + 8), 0x120);
    C0(f);
}
void RDispatchByMode(const RGuest70 *g, uint32_t p, uint32_t a, uint32_t b, RVcall75 vc)
{
    if (rb(g, p + 0x12c) == 0 || g->rd32(p + 0x128) == 0) {
        if (g->rd32(p + 0x128) == 1) vc(p, 0xbc, a, b, 0, 0, 0);
    } else
        vc(p, 0xb8, a, b, 0, 0, 0);
}
void RForwardSlotPair(uint32_t p, uint32_t b, RVcall75 vc, RCall8 f, RCall8 h)
{
    uint32_t u1 = V0(vc, p, 4);
    uint32_t u2 = V0(vc, p, 0);
    uint32_t u3 = C0(f);
    C4(h, u3, b, u2, u1);
}
void RForwardVbaseWord(const RGuest70 *g, uint32_t p, RCall8 f, RVcall75 vc)
{
    if (rb(g, p + 0xfc) == 0) return;
    uint32_t q = C1(f, p);
    vc(p, 0x14, g->rd32(q + g->rd32(g->rd32(q) - 0xc) + 0x5c), 0, 0, 0, 0);
}
void RCopyShortToApp(const RGuest70 *g, uint32_t p, uint32_t global)
{
    uint32_t w = g->rd32(p + 300);
    if (w == 0) return;
    int16_t s = g->rd16(w + 4);
    g->wr16(p + 0xfa, s);
    uint32_t a = g->rd32(global);
    if (a != 0) g->wr16(a + 0x6c, s);
}
void RConvertColourFields(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 f, RCall8 h)
{
    uint32_t u = g->rd32(global);
    f(u & 0xff, u >> 8 & 0xff, u >> 16 & 0xff, p + 0x202, p + 0x204, p + 0x200, 0, 0);
    f(rb(g, p + 500), rb(g, p + 0x1f5), rb(g, p + 0x1f6), p + 0x1fc, p + 0x1fe, p + 0x200, 0, 0);
    h(sx(g->rd16(p + 0x202)), sx(g->rd16(p + 0x204)), sx(g->rd16(p + 0x200)), p + 500, p + 0x1f5, p + 0x1f6, 0, 0);
}
uint32_t RBroadcastToTwoViews(const RGuest70 *g, uint32_t p, int16_t s, uint32_t c, uint32_t argaddr, RCall8 f,
                              RVcall75 vc)
{
    g->wr32(argaddr, c);
    if (g->rd32(p + 0xa4) != 0) C2(f, g->rd32(p + 0xa4), argaddr);
    c = g->rd32(argaddr);
    uint32_t q = g->rd32(g->rd32(g->rd32(p + 0xb0) + 0x98) + 0x1b0);
    vc(q, 0x24, (uint32_t)(uint16_t)s, c, 0, 0, 0);
    q = g->rd32(g->rd32(g->rd32(p + 0xb0) + 0x150) + 0x1b0);
    vc(q, 0x24, (uint32_t)(uint16_t)s, c, 0, 0, 0);
    return 1;
}
uint32_t RLazyMakeItem(const RGuest70 *g, uint32_t p, int16_t s, RCall8 alloc, RCall8 ctor, RVcall75 vc, RCall8 h)
{
    if (g->rd32(p + 0x230) == 0 && s == 0x80) {
        uint32_t i = C1(alloc, 8);
        C2(ctor, i, 0x80);
        g->wr32(p + 0x230, i);
        vc(p, 0xac, i, 0, 0, 0, 0);
    }
    C2(h, p, sx(s));
    return 1;
}
int16_t RTwoSlotsOfMember88(const RGuest70 *g, uint32_t p, RVcall75 vc)
{
    uint32_t q = g->rd32(p + 0x88);
    if (q == 0) return 0;
    V0(vc, q, 0x30);
    return (int16_t)V0(vc, g->rd32(p + 0x88), 0x2c);
}
void RCloseIfIdle(const RGuest70 *g, uint32_t p, RVcall75 vc)
{
    if (g->rd16(p + 0x126) != 0) return;
    V0(vc, p, 200);
    if (rb(g, p + 0x128) != 0) V0(vc, p, 0xd0);
}
void RCtorSmallPicker(const RGuest70 *g, uint32_t p, uint32_t name, RCall8 a, RCall8 f, RCall8 h, RCall8 k, RCall8 m)
{
    C2(a, p + 0x94, name);
    int16_t s = (int16_t)C3(f, 0x8000, 0x5dc, 0);
    uint32_t u = C1(h, sx(s));
    g->wr32(p + 0xa4, u);
    C3(k, u, 1, 10);
    C0(m);
}
void RMarkTwoItems(const RGuest70 *g, uint32_t p, int16_t x, int16_t y, RCall8 f, RCall8 h)
{
    if (g->rd32(p + 0xd0) == g->rd32(p + 0xd4) || g->rd32(p + 0xe0) == 0) return;
    C3(f, p, sx(x), sx(y));
    g->wr8(C1(h, sx(g->rd16(p + 0xc6))) + 0x70, 1);
    g->wr8(C1(h, sx(g->rd16(p + 200))) + 0x70, 1);
}
void RCallIfSlot38(const RGuest70 *g, uint32_t p, int16_t s, RVcall75 vc, RCall8 f)
{
    if (s == -2 && (int16_t)V0(vc, g->rd32(p + 200), 0x38) != 0) C0(f);
}
void RSelectOrClear(const RGuest70 *g, uint32_t p, int16_t s, RCall8 f, RCall8 h, RVcall75 vc)
{
    if (s == 7) {
        C2(f, p, g->rd32(p + 0x200));
        V0(vc, p, 0xa4);
        return;
    }
    V0(vc, p, 0xa8);
    C0(h);
}
void RCallIfNotNull4cc(const RGuest70 *g, uint32_t q, uint32_t b, RCall8 f, RCall8 h)
{
    if (b == 2 && (int32_t)C0(f) > 4 && g->rd32(q + 8) != 0x6e756c6c) C0(h);
}
uint32_t RInitPaneFromRecord(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f, RCall8 h, RVcall75 vc)
{
    int16_t s = g->rd16(q + 0x10);
    uint32_t i = V0(vc, g->rd32(q + 8), 0);
    C1(f, p);
    g->wr32(p + 0x268, p + 0x30);
    g->wr32(p + 0x26c, p + 0x14c);
    C4(h, p + 0x30, i + 4, q + 0x14, sx(s));
    return 0;
}
void RSlot28OfOwnerOrFallback(const RGuest70 *g, uint32_t p, RVcall75 vc)
{
    uint32_t i = g->rd32(p + 0x30);
    if (i == 0) i = V0(vc, g->rd32(p + 4), 0);
    V0(vc, i, 0x28);
}
uint32_t RRouteTextEvent(const RGuest70 *g, uint32_t p, uint32_t s, uint32_t c, uint32_t d, uint32_t global, RCall8 f,
                         RCall8 h, RCall8 k)
{
    if (g->rd16(p + 0x3dc) == 0x59 && f(c, 0x2000, 0xff, 10, 0, 0, 0, 0) != 0) return C2(h, p, c);
    return C5(k, p, s, c, d, g->rd32(global)) & 0xffff;
}
void RSyncActiveItem(const RGuest70 *g, uint32_t g1, uint32_t g2, int16_t s1, int16_t s2, uint32_t app, RCall8 a,
                     RCall8 b, RCall8 m, RCall8 n)
{
    uint32_t w = g->rd32(g1);
    if (w != 0) {
        if (w != g->rd32(g2)) {
            g->wr32(g2, w);
            C0(a);
        }
        C3(b, g->rd32(g->rd32(g1) + 0x48), sx(s1), sx(s1) + sx(s2));
    }
    C1(m, app);
    C0(n);
}
int RInitThenResetPair(const RGuest70 *g, uint32_t p, int16_t s, RCall8 f, RCall8 h)
{
    int i = (int)C2(f, p, sx(s));
    if (i == 0) {
        uint32_t t = g->rd32(p + 0x54);
        C3(h, t, 1, 1);
        C3(h, t, 0, 1);
        C3(h, t + 0xb8, 1, 1);
        C3(h, t + 0xb8, 0, 1);
    }
    return i;
}
void RSlot50IfNotReady(uint32_t p, RCall8 f, RVcall75 vc)
{
    if (C1(f, p) == 0) V0(vc, p, 0x50);
}
void RForwardWithOptionalPair5(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t d, RCall8 f)
{
    uint32_t w = g->rd32(p + 0x40);
    uint32_t r = rb(g, w + 0xc) != 0 ? w + 4 : 0;
    C5(f, b, c, d, g->rd32(w), r);
}
void RForwardWithOptionalPair3(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f)
{
    uint32_t w = g->rd32(p + 0x40);
    uint32_t r = rb(g, w + 0xc) != 0 ? w + 4 : 0;
    C3(f, b, g->rd32(w), r);
}
int RToggleDocument(const RGuest70 *g, uint32_t p, uint8_t b, RCall8 act, RCall8 deact)
{
    g->wr8(p + 0x24, b);
    return (int16_t)(b == 0 ? C1(deact, g->rd32(p + 0x20)) : C1(act, g->rd32(p + 0x20)));
}
void RRefreshForApp(const RGuest70 *g, uint32_t p, uint8_t b, uint32_t global, RCall8 get, RCall8 f, RCall8 h)
{
    g->wr8(p + 0x45, b);
    uint32_t i = C1(get, global);
    if (i != 0) {
        uint32_t u = C2(f, i, 0) & 0xff;
        C3(h, p, u, 0);
    }
}
void RSlot18IfHolderEnabled(const RGuest70 *g, uint32_t p, RVcall75 vc)
{
    uint32_t q = g->rd32(p + 0xb0);
    if (q != 0 && g->rd16(q + 0xc) != 0) V0(vc, q, 0x18);
}
void RResetPanel(const RGuest70 *g, uint32_t p, uint32_t global, RVcall75 vc, RCall8 f)
{
    g->wr16(p + 0x48, 0);
    g->wr16(g->rd32(g->rd32(global)) + 0x56, 0);
    uint32_t q = g->rd32(p + 0x70);
    if (q != 0) vc(q, 0x24, 1, 0, 0, 0, 0);
    C0(f);
}
int16_t RClearThenForwardShort(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, RCall8 f, RCall8 h)
{
    uint32_t i = g->rd32(p + 0x19c);
    if (i != 0 && g->rd16(i + 0x18) != 0) C1(f, i);
    g->wr16(p + 0x5b4, 0);
    return (int16_t)C3(h, p, b, c);
}
int RCopyThenNotify(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, int16_t s, RCall8 f, RVcall75 vc)
{
    int i = 0x27a7;
    if (g->rd32(p + 4) != 0) {
        i = (int)C3(f, b, g->rd32(p + 4), c);
        if (i == 0 && s != 0) V0(vc, p, 0x14);
    }
    return i;
}
int RValidateElseCopy(const RGuest70 *g, uint32_t a, uint32_t b, uint32_t g1, uint32_t g2, RCall8 f, RCall8 h, RCall8 k)
{
    int i = (int)C1(f, b);
    if (i != 0) {
        i = (int)C4(h, b, 0, g->rd32(g1), g->rd32(g2));
        if (i != 0) return i;
    }
    C2(k, a, b);
    return 0;
}
int RLookupShort(const RGuest70 *g, uint32_t a, int16_t s, uint32_t global, RCall8 f, RCall8 h)
{
    C2(f, a, 1);
    uint32_t q = C2(h, g->rd32(global), sx(s));
    return q != 0 ? g->rd16(q) : 0;
}
void RResetPaletteState(const RGuest70 *g, uint32_t global, RCall8 a, RCall8 b, RCall8 c, RCall8 d)
{
    uint32_t w = g->rd32(global);
    if (w == 0) return;
    C0(a);
    C2(b, 0, 0);
    C1(c, g->rd32(w + 0x60));
    C1(c, g->rd32(w + 0x5c));
    g->wr16(g->rd32(global) + 0x80, 0);
    C0(d);
}
uint32_t RFlagIfOutsideBounds(const RGuest70 *g, uint32_t p, uint32_t c, uint32_t global, RCall8 get, RVcall75 vc)
{
    uint32_t r = C1(get, global);
    int16_t lo = (int16_t)c, hi = (int16_t)(c >> 16);
    if (lo < g->rd16(r) || g->rd16(r + 4) <= lo || hi < g->rd16(r + 2) || g->rd16(r + 6) <= hi) g->wr16(p + 0xa2, 1);
    vc(p, 0x18, 0, 0, 0, 0, 0);
    return 0;
}
void RHandleEventCode(const RGuest70 *g, uint32_t p, uint32_t q, RVcall75 vc)
{
    uint32_t code = g->rd32(q + 8);
    if (code != 0x15d9) {
        if (code == 0x15dc) g->wr16(p + 0x32, g->rd16(q + 0x20) != 0);
        return;
    }
    V0(vc, p, 0x44);
}
void RReleaseMember10(const RGuest70 *g, uint32_t p, RVcall75 vc)
{
    g->wr16(p + 0x34, 0);
    uint32_t q = g->rd32(p + 0x10);
    if (q != 0) {
        V0(vc, q, 0x20);
        g->wr32(p + 0x10, 0);
    }
    g->wr16(p + 0x1c, 0);
}
void RSlotCOfLookup(uint32_t a, RCall8 f, RVcall75 vc)
{
    uint32_t q = C2(f, a, 0);
    if (q != 0) V0(vc, q, 0xc);
}
void RSetShortNotify91(const RGuest70 *g, uint32_t p, int16_t s, RVcall75 vc)
{
    if (g->rd16(p + 0x30) == s) return;
    uint32_t q = g->rd32(p);
    if (q != 0) vc(q, 0x2c, 1, 0, 0, 0, 0);
    g->wr16(p + 0x30, s);
}
uint32_t RPopBackOrRecycle(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h)
{
    uint32_t u = C3(f, p, 0, 0x3ff00000);
    if (g->rd32(p + 0x24) == g->rd32(p + 0x28))
        C1(h, p + 0xc);
    else
        g->wr32(p + 0x24, g->rd32(p + 0x24) - 0x10);
    return u;
}
void RSlot18OfTop(const RGuest70 *g, uint32_t g0, uint32_t g4, RVcall75 vc)
{
    if (g->rd32(g0) != g->rd32(g4)) V0(vc, g->rd32(g->rd32(g4) - 4), 0x18);
}
uint32_t RTranslateCodeForward(const RGuest70 *g, uint32_t a)
{
    for (uint32_t i = 0; i != 5; i++)
        if (g->rd32(0x3582e0 + i * 8) == a) return g->rd32(g->rd32(0x3582e4 + i * 8));
    return a;
}
uint32_t RTranslateCodeBackward(const RGuest70 *g, uint32_t a)
{
    for (uint32_t i = 0; i != 5; i++)
        if (g->rd32(g->rd32(0x3582e4 + i * 8)) == a) return g->rd32(0x3582e0 + i * 8);
    return a;
}
void RSlotCChain(const RGuest70 *g, uint32_t p, RVcall75 vc)
{
    if (V0(vc, g->rd32(p + 0xd4), 0xc) == 0) V0(vc, g->rd32(p + 0xd8), 0xc);
}
void RDispatchFrameEvent(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t d, uint32_t e, RCall8 f,
                         RCall8 k, RCall8 h)
{
    if (g->rd32(g->rd32(p + 0x18) + 0x14) == b) {
        if (c == 8 && d == 2) C3(f, g->rd32(p + 0xf0), vbase(g, p) + 100, g->rd32(p + 0xf4));
    } else if (b == g->rd32(g->rd32(p + 0x20) + 0x14) && c == 8 && d == 1)
        C1(k, vbase(g, p));
    h(p + 0xc, p, b, c, d, e, 0, 0);
}
void RSlotCIfAccepted(uint32_t p, uint32_t b, RCall8 f, RVcall75 vc)
{
    if ((C2(f, p, b) & 0xff) != 0) V0(vc, p, 0xc);
}
