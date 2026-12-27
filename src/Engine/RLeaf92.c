#include "RLeaf92.h"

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

uint32_t RSlot24WithRecord(const RGuest70 *g, uint32_t p, uint32_t q, RVcall8 vc)
{
    uint32_t r = g->rd32(q + 0x18);
    if (r != 0)
        vc(p, 0x24, g->rd32(r), g->rd32(r + 4), g->rd32(r + 8), g->rd32(r + 12), g->rd32(r + 16), g->rd32(r + 20));
    return 0;
}
void RSlotCIfTrue(uint32_t p, RCall8 f, RVcall75 vc)
{
    if ((C1(f, p) & 0xff) != 0) V0(vc, p, 0xc);
}
uint32_t RWriteAndAdvance(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t d, RCall8 f, RCall8 h,
                          RCall8 k, RCall8 m)
{
    uint32_t u = C1(f, p);
    uint32_t r = C5(h, g->rd32(p), 0, b, c, d);
    uint32_t i = C2(k, g->rd32(p), 0);
    C2(m, i + 0x5c, u);
    g->wr32(p + 0x20, g->rd32(p + 0x20) + d);
    return r;
}
uint32_t RLazySingletonWithSlot(const RGuest70 *g, uint32_t holder, uint32_t objOff, uint32_t slot, RCall8 f,
                                RVcall75 vc)
{
    if (g->rd32(holder) == 0) {
        uint32_t i = C0(f);
        g->wr32(holder, i);
        V0(vc, i + objOff, slot);
    }
    return g->rd32(holder);
}
int RRetryWithSlot10(uint32_t p, uint32_t b, uint32_t c, RCall8 f, RVcall75 vc)
{
    int i = (int)C3(f, p, b, c);
    if (i == 0 || i == -0x2692) {
        i = (int)vc(p + 100, 0x10, 0, 0xbff00000, 0, 0, 0);
        if (i == 0) i = -0x2692;
    }
    return i;
}
void RSyncFlagThenClear(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RVcall75 vc)
{
    C2(f, p, b);
    g->wr16(p + 0x58, g->rd16(p + 0x54) != 0);
    if (g->rd16(p + 0x56) != 0) {
        g->wr16(p + 0x56, 0);
        V0(vc, p, 0x140);
    }
}
uint32_t RTakeConvertRelease(uint32_t a, RCall8 f, RCall8 h, RCall8 release)
{
    uint32_t v = C2(f, a, 0);
    uint32_t u = 0;
    if (v != 0) {
        u = C2(h, v, 0);
        C1(release, v);
    }
    return u;
}
void RResetAndNotify(const RGuest70 *g, uint32_t p, RCall8 a, RCall8 b, RCall8 c, RCall8 cb)
{
    C2(a, p, p + 0x68);
    C1(b, p);
    g->wr32(p + 0x10c, 0);
    g->wr32(p + 0x110, 0);
    g->wr32(p + 0x114, 0);
    C1(c, p);
    if (g->rd32(p + 0x90) != 0) C5(cb, p + 0x90, 0x3be, g->rd32(p + 0x94), 0, 0);
}
void RFlagOrCall(const RGuest70 *g, uint32_t p, uint32_t flag, RCall8 f)
{
    if (rb(g, flag) == 0) {
        if (g->rd32(p + 0x44) == 0) C0(f);
    } else
        g->wr8(flag, 0);
}
uint32_t RRefreshRead(const RGuest70 *g, uint32_t p, RVcall75 vc)
{
    g->wr32(p + 4, 0);
    if (g->rd16(p + 0x14) != 0) {
        int i = (int)vc(p, 0x10, g->rd32(p + 0x10), 1, p + 0x16, 0, 0);
        if (i == 0) g->wr16(p + 0x14, 0);
    }
    return g->rd32(p + 4);
}
void RWriteRecordIfOk(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 h, RCall8 k)
{
    uint32_t r = g->rd32(p + 0x28);
    if (C4(f, p, b, g->rd32(r + 4) + 2, 0) != 0) return;
    if (C2(h, b, (uint32_t)(uint16_t)g->rd16(p + 0x14)) != 0) return;
    C3(k, b, g->rd32(g->rd32(p + 0x28) + 4), g->rd32(g->rd32(p + 0x28)));
}
void RExitWhenFatal(const RGuest70 *g, uint32_t global, RCall8 f, RCall8 a, RCall8 ex)
{
    if (g->rd16(global) == 0 && (int16_t)C0(f) != 0) {
        C0(a);
        C1(ex, 1);
    }
}
void RRemoveAtIndex(const RGuest70 *g, uint32_t p, int16_t s, RCall8 f, RVcall75 vc)
{
    if (s < 0) return;
    if ((uint32_t)(int32_t)s < (uint32_t)((int32_t)(g->rd32(p + 0x24c) - g->rd32(p + 0x248)) >> 2)) {
        C2(f, p + 0x248, g->rd32(p + 0x248) + (uint32_t)(int32_t)s * 4);
        g->wr16(p + 0x68, (int16_t)(g->rd16(p + 0x68) - 1));
        V0(vc, p, 0x24);
    }
}
void RSlot98WhileDown(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 still, RCall8 get, RVcall75 vc, RCall8 f)
{
    if ((C0(still) & 0xff) != 0) vc(p, 0x98, 0, C1(get, global), 0, 0, 0);
    g->wr16(p + 0x56, 0);
    C0(f);
}
void RGuardedAppCall(const RGuest70 *g, uint32_t global, RCall8 get, RCall8 f)
{
    uint32_t i = C1(get, global);
    if (g->rd16(i + 0x236) == 0) {
        C1(get, global);
        C0(f);
    }
}
void RResetEachChild(const RGuest70 *g, uint32_t p, RCall8 f)
{
    g->wr32(p + 4, 0);
    uint32_t end = g->rd32(p + 0x54);
    for (uint32_t it = g->rd32(p + 0x50); it != end; it += 4) {
        uint32_t x = g->rd32(it);
        if (g->rd16(x + 0x180) != 0) C1(f, x + 0x180);
    }
}
void RSendTwoCommands(uint32_t b, uint32_t global, RCall8 get, RVcall75 vc)
{
    static const uint32_t cmds[2] = {0x690001, 0xf70001};
    for (int i = 0; i < 2; i++) {
        uint32_t a = C1(get, global);
        uint32_t q = V0(vc, a, 0x30);
        vc(q, 0x10, cmds[i], b, 1, 0, 0);
    }
}
void RRestoreAndSlot1c(const RGuest70 *g, uint32_t p, RCall8 f, RVcall75 vc)
{
    C2(f, g->rd32(p + 100), 0);
    if (g->rd32(p + 0x70) != 0) C2(f, g->rd32(p + 0x70), 0);
    if (g->rd16(p + 0x214) != 0) V0(vc, p, 0x1c);
}
void RDestroyMemberAndPlugins(const RGuest70 *g, uint32_t p, RCall8 f, RVcall75 vc)
{
    uint32_t q = g->rd32(p + 0x198);
    if (q != 0) {
        V0(vc, q, 4);
        g->wr32(p + 0x198, 0);
    }
    C2(f, p, p + 0x1a0);
    C2(f, p, p + 0x1a4);
    C2(f, p, p + 0x1a8);
}
void RApplyThreeTargets(const RGuest70 *g, uint32_t p, uint32_t o1, uint32_t o2, uint32_t o3, uint32_t b,
                        uint32_t global, RCall8 a, RCall8 h)
{
    uint32_t offs[3] = {o1, o2, o3};
    for (int i = 0; i < 3; i++) {
        C1(a, g->rd32(p + offs[i]));
        C3(h, g->rd32(g->rd32(global)) + 0x4e, b, 0);
    }
    C0(a);
}
uint32_t RReadOrWriteCount(uint32_t p, int16_t s, uint32_t name1, uint32_t name2, RCall8 f, RCall8 h, RCall8 k)
{
    uint32_t u;
    if (s == 0) {
        u = C1(f, p);
        h(p, name1, name2, p + 0xc, 0x80000000u, 0x7fffffffu, 0, 0);
    } else
        u = k(0x371818, name1, name2, p + 0xc, 0x80000000u, 0x7fffffffu, 0, 0);
    return u;
}
int RReleaseThenQuery(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RVcall75 vc)
{
    if (g->rd32(p + 0x28) != 0) {
        if ((int16_t)C2(f, p, 1) != 0) {
            vc(p, 0x18, b, 0, 0, 0, 0);
            g->wr32(p + 0x28, 0);
        }
    }
    return (int16_t)V0(vc, p, 0x10);
}
int RInitIfNotSet(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h)
{
    if (g->rd16(p + 0x2e) != 0) return 1;
    int i = (int)C1(f, p + 4);
    if (i == 0) C2(h, p + 4, p + 0x20);
    return (int16_t)i;
}
uint32_t RBuildWindowContents(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h, RCall8 k, RVcall75 vc)
{
    uint32_t u = C1(f, p);
    h(0x467c, 0, 1, 0, 0, 0, 0, 0);
    vc(p, 0x48, 0x47e0, 0, 0, 0, 0);
    vc(p, 0x4c, 0x4718, p + 0xac, 0, 0, 0);
    g->wr16(p + 0x7e, (int16_t)C3(k, 0x800000, 0x4672, 0));
    V0(vc, p, 0x50);
    return u;
}
void RHookAfterInit(const RGuest70 *g, uint32_t flag, uint32_t b, uint32_t hook, RCall8 f, RCall8 hookFn)
{
    if (rb(g, flag) == 0) {
        g->wr8(flag, 1);
        g->wr8(flag, (uint8_t)C0(f));
    }
    if (b != 0 && hook != 0) C0(hookFn);
}
uint8_t RHookAfterInitResult(const RGuest70 *g, uint32_t flag, uint32_t hook, RCall8 f, RCall8 hookFn)
{
    if (rb(g, flag) == 0) {
        g->wr8(flag, 1);
        g->wr8(flag, (uint8_t)C0(f));
    }
    return hook != 0 ? (uint8_t)C0(hookFn) : 0;
}
void RFinishIfIdle(const RGuest70 *g, uint32_t p, RVcall75 vc, RCall8 f)
{
    if (g->rd16(p + 0x58) == 0) {
        uint32_t q = g->rd32(p + 0x114);
        if (q != 0) V0(vc, q, 0x80);
        vc(p, 0x98, 0x271d, 0, 0, 0, 0);
    }
    C0(f);
}
void RForwardPointWhenFront(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 f)
{
    uint32_t a = g->rd32(global);
    if (a != 0 && p != 0 && g->rd32(a + 0x14) != 0 && g->rd32(g->rd32(a + 0x48) + 200) == 1)
        C4(f, g->rd32(a + 0x14), sx(g->rd16(p + 0xa0)), sx(g->rd16(p + 0xa2)), 8);
}
uint32_t RFindThenReport(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 a, RCall8 f, RCall8 h)
{
    C1(a, p);
    uint32_t i = C4(f, g->rd32(p + 0x48), g->rd32(p + 0x4c), b, p & 0xff);
    return i != g->rd32(p + 0x4c) ? C0(h) : 0;
}
int RFindIndex24(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 a, RCall8 f)
{
    C1(a, p);
    uint32_t i = C4(f, g->rd32(p + 0x48), g->rd32(p + 0x4c), b, p & 0xff);
    if (g->rd32(p + 0x4c) == i) return -1;
    return (int)((uint32_t)((int32_t)(i - g->rd32(p + 0x48)) >> 3) * 0xaaaaaaabu);
}
void RCloseWhenZero(const RGuest70 *g, uint32_t p, int16_t s, RVcall75 vc)
{
    if (s != 0) return;
    g->wr16(p + 0x34, 0);
    uint32_t q = g->rd32(p + 0x10);
    if (q != 0) {
        V0(vc, q, 0x20);
        g->wr32(p + 0x10, 0);
    }
}
void RAfterThenSlot8(uint32_t b, RCall8 a, RCall8 f, RVcall75 vc)
{
    C0(a);
    uint32_t q = C2(f, b, 0);
    if (q != 0) V0(vc, q, 8);
}
void RForwardThenMarkThree(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, RCall8 f)
{
    C3(f, p, b, c);
    static const uint32_t offs[3] = {0x4c, 0x50, 0x54};
    for (int i = 0; i < 3; i++) {
        uint32_t w = g->rd32(p + offs[i]);
        if (w != 0) g->wr8(w + 0x18, 1);
    }
}
uint32_t RSearchThenReport(const RGuest70 *g, uint32_t p, uint32_t fn, RCall8 f, RCall8 h)
{
    uint32_t i = g->rd32(p + 0x24);
    uint32_t j = C3(f, g->rd32(p + 0x20), i, fn);
    return i != j ? C0(h) : 0;
}
void RSwapSelectionState(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h, RCall8 k, RCall8 m)
{
    uint32_t w = g->rd32(p + 8);
    int16_t u = g->rd16(w + 0x46);
    C2(f, w, (uint32_t)(uint16_t)g->rd16(p + 0xc));
    g->wr16(p + 0xc, u);
    u = g->rd16(w + 0xfe72);
    C4(h, w, sx(g->rd16(p + 0xe)), 1, 0);
    g->wr16(p + 0xe, u);
    C1(k, w);
    C4(m, w, 0, 1, 0);
}
uint8_t RPutFlavor(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t d, RCall8 put)
{
    if (g->rd32(p) == 0 || c == 0 || d == 0) return 9;
    return C5(put, g->rd32(p), b, 0, d, c) != 0;
}
uint8_t RPutKidPixFlavor(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, RCall8 put)
{
    if (g->rd32(p) == 0 || b == 0 || c == 0) return 9;
    return C5(put, g->rd32(p), 0x4b494654, 1, c, b) != 0;
}
void RStartTransferIfFound(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t c, uint32_t d, RCall8 f, RVcall75 vc,
                           RCall8 h)
{
    uint32_t i = C2(f, p, q);
    if (i == 0) return;
    vc(q, 4, i, c, d, 0, 0);
    g->wr32(p + 0x14, d);
    g->wr32(p + 0x10, c);
    C0(h);
}
void RRoundUpSize(const RGuest70 *g, uint32_t p, uint32_t b, RVcall75 vc)
{
    uint32_t i = ((b + 0x1ffu) & 0xfffffe00u) + g->rd32(p + 0x10);
    if (i != g->rd32(p + 0xc)) {
        g->wr32(p + 0xc, i);
        V0(vc, p, 8);
    }
}
void RSetMemberValueNotify(const RGuest70 *g, uint32_t p, uint32_t b, RVcall75 vc)
{
    uint32_t q = g->rd32(p + 0x58);
    if (q != 0 && b != g->rd32(q + 0xc4)) {
        g->wr32(q + 0xc4, b);
        V0(vc, q, 0x28);
    }
}
void RDecrementUnlock(const RGuest70 *g, uint32_t p, RVcall75 vc)
{
    uint32_t ch = V0(vc, p + 0x7c, 8);
    g->wr32(p + 0x24, g->rd32(p + 0x24) - 1);
    if ((ch & 0xff) != 0) V0(vc, p + 0x7c, 0xc);
}
void RDtorVbaseOwner(const RGuest70 *g, uint32_t p, RVcall75 vc, RCall8 f, RCall8 h, RCall8 k)
{
    uint32_t vb = vbase(g, p);
    uint32_t ch = V0(vc, vb, 0x88);
    if ((ch & 0xff) != 0 && g->rd32(p + 0xc) != 0) C2(f, g->rd32(p + 0xc), p);
    C1(h, vbase(g, p));
    C0(k);
}
uint32_t RPopLockFree(const RGuest70 *g, uint32_t p, RCall8 cas)
{
    for (;;) {
        uint32_t q = g->rd32(p);
        if (q == 0) return 0;
        if ((C3(cas, q, g->rd32(q), p) & 0xff) != 0) return q;
    }
}
uint32_t RClearBusyBits(const RGuest70 *g, uint32_t p, RVcall75 vc)
{
    uint32_t u;
    if ((rb(g, p + 0x60) & 0xc) == 0) {
        u = g->rd32(p + 0x60);
        if ((u & 2) != 0) {
            V0(vc, p, 0x68);
            u = g->rd32(p + 0x60);
        }
    } else
        u = g->rd32(p + 0x60);
    g->wr32(p + 0x60, u & 0xfffffff3u);
    return 0xffffd96eu;
}
int RNotSingleThreaded(const RGuest70 *g, uint32_t g1, uint32_t g2, RCall8 f, RCall8 h)
{
    if (rb(g, g1) == 0 && C0(f) > 1) {
        int i = (int)g->rd32(g2);
        if (i == -1) i = (int)C0(h);
        return i != 1;
    }
    return 1;
}
uint32_t RLazyRecord(const RGuest70 *g, uint32_t global, RCall8 alloc)
{
    if (g->rd32(global) == 0) {
        uint32_t p = C1(alloc, 0x10);
        g->wr32(global, p);
        for (uint32_t i = 0; i < 4; i++)
            g->wr32(p + i * 4, 0);
    }
    return g->rd32(global);
}
void RDrainRecord(const RGuest70 *g, RCall8 f, RCall8 h)
{
    for (;;) {
        uint32_t i = C0(f);
        if (g->rd32(i + 0xc) == 0) break;
        i = C0(f);
        C1(h, g->rd32(i + 0xc));
    }
    g->wr16(C0(f) + 4, 0);
}
void RSlotCWhenFlagged(uint32_t p, RVcall75 vc, RCall8 f)
{
    if ((int16_t)vc(p, 0xcc, 0x20, 0, 0, 0, 0) != 0 || (int16_t)vc(p, 0xcc, 0x10, 0, 0, 0, 0) != 0) V0(vc, p, 0xc);
    C0(f);
}
uint32_t RQueryThenRelease(uint32_t a, RCall8 f, RCall8 h, RVcall75 vc)
{
    uint32_t q = C1(f, a);
    if (q == 0) return C0(h);
    uint32_t u = V0(vc, q, 0x2c);
    V0(vc, q, 4);
    return u;
}
int RDecrementDepth(const RGuest70 *g, RCall8 f, RCall8 h)
{
    uint32_t i = C0(f);
    if (g->rd16(i + 0x44) == 0) C0(h);
    i = C0(f);
    int16_t s = (int16_t)(g->rd16(i + 0x44) - 1);
    g->wr16(i + 0x44, s);
    return s;
}
uint32_t RLastErrorOrZero(const RGuest70 *g, RCall8 f, RCall8 err)
{
    uint32_t r = 0;
    if (C0(f) == 0) r = g->rd32(C0(err));
    return r;
}
void RBeepUnlessBackspace(const RGuest70 *g, uint32_t a, uint32_t q, RCall8 f, RCall8 beep, RCall8 h)
{
    if (rb(g, q + 2) != 8 && (int16_t)C2(f, a, 1) != 0) {
        C0(beep);
        return;
    }
    C0(h);
}
uint32_t RFindInRing(const RGuest70 *g, uint32_t global, uint32_t a)
{
    uint32_t head = g->rd32(global);
    for (uint32_t n = g->rd32(head); n != head; n = g->rd32(n))
        if (g->rd32(g->rd32(n + 8) + 0x2c) == a) return g->rd32(n + 8);
    return 0;
}
void RReleaseOnZeroCount(const RGuest70 *g, uint32_t p, RVcall75 vc)
{
    int16_t s = (int16_t)(g->rd16(p + 0x18) - 1);
    g->wr16(p + 0x18, s);
    if (s == 0) V0(vc, p, 4);
}
uint32_t RSetErrnoReturnMinusOne(const RGuest70 *g, uint32_t a, RCall8 f)
{
    g->wr32(C0(f), a == 0 ? 9 : 0x28d5);
    return 0xffff;
}
void RInstallCallbacksA(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h)
{
    int16_t s = (int16_t)C3(f, 0x2f, 0, 0);
    uint32_t i = C1(h, sx(s));
    g->wr32(p + 0x7c, i);
    g->wr32(i + 0x5c, 0x80200d);
    g->wr32(g->rd32(p + 0x7c) + 200, p);
    g->wr32(g->rd32(p + 0x7c) + 0x28, 0x62628);
    g->wr32(g->rd32(p + 0x7c) + 0x1c, 0x637ec);
}
void RShareBackground(const RGuest70 *g, uint32_t p, RCall8 f)
{
    uint32_t w = g->rd32(p + 0x7c);
    static const uint32_t offs[4] = {0x80, 0x88, 0x84, 0x8c};
    for (int i = 0; i < 4; i++)
        g->wr32(g->rd32(p + offs[i]) + 0x68, g->rd32(w + 0x68));
    C3(f, w, 0, sx(g->rd16(g->rd32(p + 0x8c) + 0x38)));
    C3(f, w, 0, sx(g->rd16(g->rd32(p + 0x8c) + 0x38)));
}
void RInstallCallbacksB(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h)
{
    if (g->rd32(p + 0x1c) != 0) C1(f, g->rd32(p + 0x1c));
    g->wr16(p + 0x1a, 1);
    uint32_t q = g->rd32(p + 0x20);
    if (q != 0) {
        g->wr8(q + 0xc0, 1);
        g->wr32(q + 0x28, 0x7628a);
        g->wr32(q + 0x1c, 0x760dc);
        C2(h, q, 0);
    }
}
void RInstallCallbacksC(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t d, uint32_t e, RCall8 f,
                        RCall8 h, RCall8 k, RCall8 m)
{
    int16_t s = (int16_t)f(0x400031, 0, 0, 0x932bd, 0x934b0, 0x93244, 0, 0);
    uint32_t i = C1(h, sx(s));
    g->wr32(i + 200, p);
    g->wr32(p + 0xff88, i);
    C2(k, p, 1);
    m(p, b, c, d, e, 1, 0, 0);
}
