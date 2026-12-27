#include "RLeaf93.h"

#define C0(f)                (f)(0, 0, 0, 0, 0, 0, 0, 0)
#define C1(f, a)             (f)((a), 0, 0, 0, 0, 0, 0, 0)
#define C2(f, a, b)          (f)((a), (b), 0, 0, 0, 0, 0, 0)
#define C3(f, a, b, c)       (f)((a), (b), (c), 0, 0, 0, 0, 0)
#define C4(f, a, b, c, d)    (f)((a), (b), (c), (d), 0, 0, 0, 0)
#define C5(f, a, b, c, d, e) (f)((a), (b), (c), (d), (e), 0, 0, 0)
#define V0(vc, s, sl)        (vc)((s), (sl), 0, 0, 0, 0, 0)
#define V1(vc, s, sl, a)     (vc)((s), (sl), (a), 0, 0, 0, 0)
static uint32_t vbase(const RGuest70 *g, uint32_t obj)
{
    return obj + g->rd32(g->rd32(obj) - 0xc);
}
static uint32_t sx(int16_t s)
{
    return (uint32_t)(int32_t)s;
}
static uint32_t ux(const RGuest70 *g, uint32_t a)
{
    return (uint16_t)g->rd16(a);
}
static uint8_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}

void RVbaseNotifySlot24(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f, RCall8 h, RVcall75 vc)
{
    V1(vc, p, 0x10, q);
    uint32_t b = vbase(g, q);
    if ((C1(f, b) & 0xff) != 0) C1(h, b);
    V0(vc, q, 0x24);
}
void RLockAroundCall(uint32_t p, uint32_t off, uint32_t b, RCall8 f, RVcall75 vc)
{
    uint32_t c = V0(vc, p + off, 8);
    C2(f, p + 0x104, b);
    if ((c & 0xff) != 0) V0(vc, p + off, 0xc);
}
uint32_t RTopWithLock(const RGuest70 *g, uint32_t p, RVcall75 vc)
{
    uint32_t c = V0(vc, p + 0x10, 8), r = 0;
    if (g->rd32(p + 4) != g->rd32(p + 8)) r = g->rd32(g->rd32(p + 8) - 4);
    if ((c & 0xff) != 0) V0(vc, p + 0x10, 0xc);
    return r;
}
void RWalkListCallback(const RGuest70 *g, uint32_t p, uint32_t cbAddr, uint32_t c, RCall8 cb, RCall8 w)
{
    if (cbAddr == 0) return;
    for (uint32_t q = g->rd32(p); q != 0; q = g->rd32(q)) {
        C4(cb, 4, 0, 0, c);
        C4(w, p, cbAddr, q, c);
        C4(cb, 5, 0, 0, c);
    }
}
void RAppCheckThen(uint32_t p, uint32_t b, uint32_t global, RCall8 get, RCall8 h, RCall8 k)
{
    if (C1(get, global) != 0) {
        uint32_t u = C1(get, global);
        C3(h, u, b, 0);
    }
    C3(k, p, b, 1);
}
void RToggleFlag93(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 f, RCall8 a, RCall8 b, RCall8 h)
{
    if (g->rd16(p + 0x298) == 0) {
        C2(f, global, 0x7d1);
        C1(a, g->rd32(p + 0x70));
        g->wr16(p + 0x298, 1);
    } else {
        C2(f, global, 0x7d2);
        C1(b, g->rd32(p + 0x70));
        g->wr16(p + 0x298, 0);
    }
    C0(h);
}
void RDrainHandleA(uint32_t b, RCall8 f1, RCall8 f2, RCall8 f3, RCall8 f4, RCall8 f5)
{
    if ((C1(f1, b) & 0xffff) == 0) return;
    uint32_t i = C1(f2, b);
    if (i == 0) return;
    while ((C1(f3, i) & 0xffff) != 0)
        C1(f4, i);
    C0(f5);
}
void RDrainHandleB(uint32_t b, RCall8 f1, RCall8 f2, RCall8 f3, RCall8 f4, RCall8 f5, RCall8 f6)
{
    if ((C1(f1, b) & 0xffff) == 0) {
        uint32_t i = C1(f2, b);
        if (i != 0) {
            while ((C1(f3, i) & 0xffff) != 0)
                C1(f4, i);
            C0(f5);
            return;
        }
    }
    C0(f6);
}
void RResetBuffer(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h)
{
    if (g->rd32(p + 0x370) != 0) {
        C1(f, g->rd32(p + 0x370));
        g->wr32(p + 0x370, 0);
    }
    C1(gg, p + 600);
    g->wr16(p + 0x374, 0x10);
    g->wr16(p + 0x36e, 0);
    g->wr32(p + 0x370, C3(h, p + 0x26e, 0x10, 0));
}
void RReplaceGlobalObject(const RGuest70 *g, uint32_t holder, uint32_t p, RVcall75 vc)
{
    uint32_t o = g->rd32(holder);
    if (o != p) {
        if (o != 0) V0(vc, o, 4);
        g->wr32(holder, p);
    }
}
uint32_t RSubmitWhenSet(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h)
{
    uint32_t r = 1;
    if (g->rd32(p + 4) != 0) {
        if (g->rd32(p + 0x30) == 6 && (g->rd16(p + 0x28) == 1 || g->rd16(p + 0x28) == 4)) C1(f, p);
        r = C5(h, g->rd32(p + 4), g->rd32(p + 0x58), p + 0x5c, p + 0x14, 0);
    }
    return r;
}
uint32_t RRemoveByKey(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f)
{
    uint32_t q = g->rd32(p + 8);
    for (;;) {
        if (p + 8 == q) return 0;
        if (g->rd32(q + 16) == b) break;
        q = g->rd32(q);
    }
    C2(f, p + 8, q);
    return 0;
}
void RFreeChain93(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RVcall75 vc)
{
    uint32_t q = g->rd32(p + 0x14);
    while (q != 0) {
        uint32_t n = g->rd32(q + 12);
        C3(f, q, 0, b);
        V0(vc, q, 4);
        q = n;
    }
    g->wr32(p + 0x14, 0);
}
uint32_t RFindOrCreate(uint32_t a, uint32_t b, RCall8 f, RCall8 h, RCall8 k)
{
    uint32_t i = 0;
    if ((C2(f, a, b) & 0xffff) != 0) {
        i = C2(h, a, b);
        if (i == 0) i = C3(k, a, b, 0);
    }
    return i;
}
void RLookupAndStore(const RGuest70 *g, uint32_t p, int16_t s, uint32_t id, uint32_t global, RCall8 get, RCall8 h,
                     RCall8 k)
{
    uint32_t i = C1(get, global);
    if (i == 0) return;
    i = C2(h, i, sx((int16_t)(s + 1)));
    if (i != 0 && 0 < g->rd16(i + 0x10)) g->wr32(p + 0x7c, C3(k, p, id, i));
}
void RSetPairAndRefresh(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, RCall8 f1, RCall8 f2, RCall8 f3,
                        RVcall75 vc)
{
    if (b == 0 || c == 0) return;
    g->wr32(p + 0x58, c);
    g->wr32(p + 0x54, b);
    C1(f1, p);
    C1(f2, p);
    C1(f3, p);
    V1(vc, p + 0x48, 0x30, 0xffffffff);
}
uint32_t RDrawUnlessFull(const RGuest70 *g, uint32_t b, uint32_t c, uint32_t d, RCall8 f1, RCall8 f2, RCall8 f3,
                         RCall8 f4)
{
    uint32_t ok = ((ux(g, b + 6) & 0xf) != 0xf);
    if (ok) {
        C1(f1, c);
        uint32_t u = C1(f2, c);
        C4(f3, b, d, 0, 0);
        C1(f2, u);
        C1(f4, c);
    }
    return ok;
}
void RInstallTarget(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t c, uint32_t d, uint32_t e, uint32_t f6,
                    RCall8 f, RVcall8 vc, RCall8 h)
{
    uint32_t i = C2(f, p, q);
    if (i == 0) return;
    vc(q, 8, i, c, d, e, f6, 0);
    g->wr32(p + 0x14, f6);
    g->wr32(p + 0x10, e);
    C0(h);
}
uint32_t RRebuildOnZero(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t d, uint32_t e, RCall8 f,
                        RCall8 gg, RCall8 h)
{
    uint32_t i = C5(f, p, b, c, d, e);
    if (i == 0) {
        C1(gg, g->rd32(p + 0x128));
        g->wr32(p + 0x128, 0);
        g->wr32(p + 0x128, C1(h, e));
    }
    return i;
}
uint32_t RDispatchOrForward(uint32_t p, uint32_t b, uint32_t c, uint32_t d, uint32_t e, RCall8 f, RCall8 gg,
                            RVcall75 vc)
{
    if (c == 3) return V0(vc, p, 0x48);
    uint32_t u = C3(f, p, c, d);
    C3(gg, u, b, e);
    return 0;
}
uint32_t RLazyZeroBlock(const RGuest70 *g, uint32_t holder, RCall8 alloc)
{
    if (g->rd32(holder) == 0) {
        uint32_t m = C1(alloc, 0x24);
        g->wr32(holder, m);
        for (uint32_t i = 0; i < 9; i++)
            g->wr32(m + i * 4, 0);
    }
    return g->rd32(holder);
}
uint32_t RSetFieldChecked18(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 get, RVcall75 vc)
{
    if (g->rd16(p + 0x20) != 0 && g->rd16(p + 0x2a) != 0 && V1(vc, p, 0x18, b) != 0) return g->rd32(C0(get));
    g->wr32(p + 0x18, b);
    g->wr32(C0(get), 0);
    return 0;
}
uint32_t RSetFieldChecked14(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 get, RVcall75 vc)
{
    if (g->rd16(p + 0x2a) != 0 && V1(vc, p, 0x14, b) != 0) return g->rd32(C0(get));
    g->wr32(p + 0x14, b);
    g->wr32(C0(get), 0);
    return 0;
}
uint32_t RSetPenMode(const RGuest70 *g, uint32_t p, uint16_t b, uint32_t table, RCall8 pen, RVcall75 vc)
{
    uint32_t u = V0(vc, p, 0x34), r = u & 0xffff;
    if (u == 0) {
        r = ux(g, p + 0x3c);
        g->wr16(p + 0x3c, (int16_t)b);
        C1(pen, sx(g->rd16(table + (uint32_t)b * 2)));
        V0(vc, p, 0x38);
    }
    return r;
}
void RCaptureFlag(const RGuest70 *g, uint32_t p, RCall8 f, RVcall75 vc)
{
    g->wr8(p + 0x16a, (uint8_t)C1(f, vbase(g, p)));
    g->wr8(p + 0x169, 1);
    if (rb(g, p + 0x16a) != 0) V0(vc, p, 0xc);
}
uint32_t RFindAndAdjust(const RGuest70 *g, uint32_t p, RCall8 f, RVcall75 vc)
{
    uint32_t u = V0(vc, p + 0x108, 0);
    uint32_t q = C2(f, g->rd32(p + 0x10c), u);
    g->wr32(p + 0x138, q);
    return q != 0 ? vbase(g, q) : 0;
}
uint32_t RSetOrError(const RGuest70 *g, uint32_t a, int16_t b, int16_t c, RCall8 f, RCall8 h, RCall8 get)
{
    if (a != 0) {
        uint32_t i = C1(f, a);
        if (i != 0) {
            C3(h, i, sx(b), sx(c));
            g->wr32(C0(get), 0);
            return 0;
        }
    }
    g->wr32(C0(get), 0x2937);
    return 0x2937;
}
uint32_t RFindRingByShort(const RGuest70 *g, uint32_t p, int16_t b)
{
    uint32_t q = g->rd32(p + 0xc);
    if (q != 0)
        for (uint32_t r = g->rd32(q); r != q; r = g->rd32(r))
            if (g->rd16(g->rd32(r + 8) + 0x10) == b) return g->rd32(r + 8);
    return 0;
}
void RRingSlot50(const RGuest70 *g, uint32_t p, RVcall75 vc)
{
    V0(vc, p, 0x70);
    uint32_t q = g->rd32(p + 0xc);
    if (q != 0)
        for (uint32_t r = g->rd32(q); r != q; r = g->rd32(r)) {
            V0(vc, g->rd32(r + 8), 0x50);
            q = g->rd32(p + 0xc);
        }
}
void RSetModeHandler(const RGuest70 *g, uint32_t p, int16_t b, uint32_t global, uint32_t cb, RCall8 f, RCall8 h)
{
    uint32_t u;
    if (b == 0)
        u = 1;
    else {
        if (rb(g, p + 0x18) == 0 && g->rd32(global) != 0) C3(f, g->rd32(global), cb, 0);
        u = 0;
    }
    C3(h, p, u, 1);
}
void RInsertAtIndex(const RGuest70 *g, uint32_t p, uint32_t q, int16_t s, RCall8 f, RCall8 h, RVcall75 vc)
{
    int32_t cnt = (int32_t)(g->rd32(p + 0x24c) - g->rd32(p + 0x248)) >> 2;
    if (-1 < s && (uint32_t)(int32_t)s < (uint32_t)cnt)
        C3(f, p + 0x248, g->rd32(p + 0x248) + (uint32_t)(int32_t)s * 4, g->rd32(q));
    else
        C2(h, p + 0x248, g->rd32(q));
    g->wr16(p + 0x68, (int16_t)(g->rd16(p + 0x68) + 1));
    V0(vc, p, 0x24);
}
void RHandleCommand(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f, RCall8 h, RVcall75 vc)
{
    uint32_t k = g->rd32(q + 8);
    if (k == 7000) {
        C1(f, 1);
        V0(vc, p, 0x70);
        return;
    }
    if (k == 0x1b59) {
        V0(vc, p, 0x70);
        C0(h);
    }
}
void RReleaseOwned(const RGuest70 *g, uint32_t p, RCall8 f, RVcall75 vc)
{
    uint32_t q = g->rd32(p + 100);
    if (q == 0) return;
    if (g->rd32(q + 0x1b0) == 0)
        V0(vc, q, 4);
    else
        C2(f, g->rd32(q + 0x1b0), q);
    g->wr32(p + 100, 0);
}
uint32_t RTestFlags5(const RGuest70 *g, uint32_t p, int16_t b, RCall8 f)
{
    if (b == 0xfc && g->rd32(p + 0x5c) != 0) {
        uint32_t i = g->rd32(g->rd32(p + 0x5c) + 0x58);
        if (i != 0) return ((C3(f, p + 0x50, g->rd32(i + 0xfc), 0) & 0xffff) & 5) == 5;
    }
    return 0;
}
uint32_t RForwardBySelector(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, RVcall75 vc)
{
    uint32_t q;
    if (g->rd16(p + 0x92) == 0x3a9) {
        q = g->rd32(p + 0x6c);
        if (q != 0) vc(q, 0xdc, b, c, 0, 0, 0);
    } else if (g->rd16(p + 0x92) == 0x3aa && (q = g->rd32(p + 0x70)) != 0) {
        vc(q, 0xd4, b, c, 0, 0, 0);
    }
    return 0;
}
void RFlushOwner(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h)
{
    uint32_t i = g->rd32(p + 200);
    if (i == 0) return;
    C4(f, i, 1, 0, 0);
    if (g->rd16(i + 0x14) != 0) C2(h, i + 0xfa4c, 1);
}
uint32_t RGuardedQuery(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 a, RCall8 b, RCall8 k)
{
    uint32_t i;
    if (g->rd16(p + 0x7a) == 0 && (i = C2(f, p, 0)) != 0) return i;
    uint32_t c = C0(a);
    int16_t s = (int16_t)C1(b, p);
    if ((c & 0xff) != 0) C1(k, 1);
    return sx(s);
}
uint32_t RTryAdvance(const RGuest70 *g, uint32_t p, RCall8 f, RVcall75 vc)
{
    uint32_t i = g->rd32(p + 0x48);
    if (i == 0 || g->rd16(i + 0x46) == 0) return 0;
    uint32_t r = C2(f, p, i);
    vc(p, 0x2c, 1, 0, 0, 0, 0);
    return r == 0;
}
void RClearAndRelease(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 f, RCall8 get, RCall8 h, RVcall75 vc)
{
    C2(f, p, 0xffffffff);
    uint32_t q = g->rd32(p + 0xcc);
    if (q != 0) {
        V0(vc, q, 4);
        g->wr32(p + 0xcc, 0);
    }
    g->wr16(p + 0xd0, 0);
    C2(h, C1(get, global), 1);
}
void RResetStateThenRun(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, RCall8 f, RVcall75 vc)
{
    uint32_t t = g->rd32(p + 0x40);
    g->wr32(t, 1);
    g->wr8(t + 0xc, 0);
    g->wr8(t + 0xd, 0);
    if (C3(f, p, b, c) == 0) V0(vc, p, 0x50);
}
void RSendColourBytes(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 get, RCall8 f)
{
    uint32_t u = C1(get, global);
    C5(f, u, rb(g, p + 0x40), rb(g, p + 0x41), rb(g, p + 0x42), rb(g, p + 0x43));
}
void RChooseRefresh(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h, RVcall75 vc)
{
    uint32_t q = g->rd32(p + 0x4de8);
    if (q != 0 && V0(vc, q, 0x1c) == 0) {
        C0(f);
        return;
    }
    C0(h);
}
void RSelectSlot(uint32_t p, RVcall75 vc)
{
    if ((V0(vc, p, 0x78) & 0xffff) != 0)
        V0(vc, p, 0x80);
    else
        V0(vc, p, 0x98);
}
uint32_t RCountAndCompare(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 f)
{
    int16_t s = 0;
    for (uint32_t q = g->rd32(p + 0x10); p + 0x10 != q; q = g->rd32(q))
        s = (int16_t)(s + 1);
    C2(f, p, 1);
    uint32_t r = g->rd16(global) < s;
    g->wr16(global, s);
    return r;
}
uint32_t RRectStatus(const RGuest70 *g, uint32_t p, uint32_t r, RCall8 f, RCall8 h)
{
    uint32_t i;
    if (g->rd16(r) < g->rd16(r + 4) && g->rd16(r + 2) < g->rd16(r + 6)) return C3(f, p, 1, r);
    if (p == 0 || (i = C1(h, p)) == 0) return 0xffff;
    return g->rd16(i + 0xe) == 0;
}
void RGuardedPair(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 get, RVcall75 vc)
{
    uint32_t q = g->rd32(p + 0x40), i;
    if (q != 0 && (i = C1(get, global)) != 0 && g->rd16(i + 4) != 0) {
        V0(vc, q, 0x18);
        V0(vc, q, 0x14);
    }
}
void RReleaseTwo(const RGuest70 *g, uint32_t p, RVcall75 vc)
{
    uint32_t q = g->rd32(p + 0x14);
    if (q != 0) {
        V0(vc, q, 4);
        g->wr32(p + 0x14, 0);
    }
    q = g->rd32(p + 0x18);
    if (q != 0) {
        V0(vc, q, 4);
        g->wr32(p + 0x18, 0);
    }
}
uint32_t RNewAndInit(uint32_t size, uint32_t a, uint32_t b, int16_t c, RCall8 alloc, RCall8 ctor, RCall8 init,
                     RVcall75 vc)
{
    uint32_t q = C1(alloc, size);
    C3(ctor, q, a, b);
    if (q != 0 && (C3(init, q, sx(c), 0) & 0xffff) != 0) {
        V0(vc, q, 4);
        q = 0;
    }
    return q;
}
uint32_t RLockedCall93(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 gg, RCall8 h, RCall8 k)
{
    uint32_t i = g->rd32(g->rd32(p + 0x10) + 200), a, c;
    if (i != 0 && (i = g->rd32(i + 0x40)) != 0 && (a = C1(f, i)) != 0 && (c = C1(gg, i)) != 0) {
        uint32_t r = C3(h, b, a, c);
        C1(k, i);
        return r;
    }
    return 0;
}
uint32_t RKeyHandler(const RGuest70 *g, uint32_t p, uint32_t c, RCall8 f, RCall8 gg, RCall8 h, RCall8 k)
{
    if ((c & 0xff) == 8 || (c & 0xff) == '.') {
        uint32_t a = g->rd32(p + 0x54), b = g->rd32(p + 0x58);
        if (C2(f, a, b) != 0) {
            C2(gg, a, b);
            C2(h, a, b);
        }
        C1(k, p);
        return 1;
    }
    return 0;
}
uint32_t RAddWhenRoom(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t global, RCall8 f)
{
    if (p == 0 || q == 0) return 1;
    int32_t n = (int32_t)(g->rd32(p + 4) - g->rd32(p)) >> 2;
    if ((uint32_t)n * 0xaaaaaaabu - g->rd32(global) != 0) {
        C2(f, p, q);
        return 0;
    }
    return 6;
}
void RInstallRange(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t c, uint32_t d, RCall8 f, RVcall75 vc)
{
    if (g->rd32(p + 4) != 0) return;
    uint32_t i = C2(f, p, q);
    if (i == 0) return;
    g->wr32(p + 0xc, d);
    g->wr32(p + 8, c);
    g->wr32(p + 0x14, d);
    g->wr32(p + 0x10, c);
    vc(q, 0, i, c, d, 0, 0);
}
uint32_t RApplyIfChanged(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t global, RCall8 f)
{
    if (g->rd16(global) != g->rd16(p + 0xe)) {
        uint32_t i = rb(g, p + 10) != 0 ? p + 0xc : 0;
        C3(f, b, sx(g->rd16(p + 0xe)), i);
        return 0;
    }
    return 2;
}
uint32_t RSystemVersionAtLeast(const RGuest70 *g, uint32_t flag, uint32_t valaddr, RCall8 f)
{
    uint8_t c = rb(g, flag);
    if (c == 0) {
        c = 1;
        if ((C2(f, 0x73797376, valaddr) & 0xffff) != 0) c = rb(g, flag);
    }
    g->wr8(flag, c);
    return 0x1022 < g->rd32(valaddr);
}
uint32_t RSyncSelection(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RVcall75 vc)
{
    uint32_t i = C1(f, p);
    if (i == 0) {
        uint32_t j = C2(gg, p, 0);
        if (j != g->rd32(p + 0xf0)) {
            g->wr32(p + 0xf0, j);
            g->wr32(p + 0xf4, 0);
            V0(vc, p + 0xec, 8);
        }
    }
    return i;
}
void RResetThenSlots(const RGuest70 *g, uint32_t p, RVcall75 vc)
{
    uint32_t c = V0(vc, p + 0xb8, 8);
    g->wr8(p + 0x111, 0);
    V0(vc, p, 0xc4);
    V0(vc, p, 0x6c);
    V0(vc, p, 200);
    if ((c & 0xff) != 0) V0(vc, p + 0xb8, 0xc);
}
void RUpdateWindow(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 a, RCall8 b, RVcall75 vc)
{
    uint32_t w = g->rd32(p + 2);
    uint32_t q = C1(f, w);
    if (q != 0) {
        V0(vc, q, 0xb8);
        return;
    }
    C1(a, w);
    C0(b);
}
void RUpdateSizeFlag(const RGuest70 *g, int16_t b, uint32_t d, uint32_t g1, uint32_t g2, RCall8 f)
{
    C1(f, 0);
    if (b == 0x3c0 && g->rd32(g1) == 0 && d != 0) {
        uint8_t u = 1;
        if (0x2000 < g->rd32(d + 4)) u = rb(g, g2);
        g->wr32(g1, 0);
        g->wr8(g2, u);
    }
    C0(f);
}
uint32_t RAllocCleared(uint32_t n, RCall8 f, RCall8 gg, RCall8 ms, RCall8 h)
{
    uint32_t i = C1(f, n), m;
    if (i != 0 && (m = C1(gg, i)) != 0) {
        C3(ms, m, 0, n);
        C1(h, i);
    }
    return i;
}
uint32_t RRunWhenReady(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 a, RCall8 b, RVcall75 vc)
{
    uint32_t c = C1(f, p);
    if ((c & 0xff) != 0) {
        uint32_t i = g->rd32(p + 0x12c);
        uint32_t u = C1(a, 1);
        C3(b, u, i, p + 0x108);
        V0(vc, p, 0x30);
    }
    return (c & 0xff) != 0;
}
void RLazyBuildThenRun(const RGuest70 *g, uint32_t p, uint32_t b, int16_t c, uint32_t global, RCall8 f, RCall8 h,
                       RCall8 k)
{
    if (g->rd32(p + 0x40) == 0) {
        uint32_t u = C2(f, p, 0x20);
        g->wr32(p + 0x40, u);
        C5(h, u, g->rd32(g->rd32(global) + 0xc), p + 0x44, b, 0);
    }
    if (c != 0) C0(k);
}
void RFindAndRelease(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h, RVcall75 vc)
{
    uint32_t q = C2(f, g->rd32(p), g->rd32(p + 4));
    if (q != g->rd32(p + 4)) {
        uint32_t r = g->rd32(q);
        if (r != 0) V0(vc, r, 4);
        C0(h);
    }
}
uint32_t RMakeFromRect(const RGuest70 *g, uint32_t r, uint32_t b, uint32_t c, uint32_t d, RCall8 f, RCall8 h, RCall8 k,
                       RCall8 w, RCall8 x)
{
    uint32_t i =
        C5(f, sx((int16_t)(g->rd16(r + 4) - g->rd16(r))), sx((int16_t)(g->rd16(r + 6) - g->rd16(r + 2))), b, c, d);
    if (i != 0) {
        C1(h, i);
        uint32_t u = C1(k, i);
        C2(w, sx(g->rd16(r)), sx(g->rd16(r + 2)));
        C1(x, r);
        C1(k, u);
    }
    return i;
}
