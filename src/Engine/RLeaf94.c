#include "RLeaf94.h"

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

void RCallThenClear16(const RGuest70 *g, uint32_t a, uint32_t flag, RCall8 f)
{
    C1(f, a);
    g->wr16(flag, 0);
}
void RRefreshAndMark(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 gg, RCall8 h, RVcall75 vc)
{
    if ((C1(f, p) & 0xffff) != 0) {
        V0(vc, g->rd32(p + 0xcc), 0x84);
        C1(gg, p);
    }
    C2(h, b, p + 0xa0);
    g->wr8(p + 0x70, 1);
}
void RInitThenSetSlot58(const RGuest70 *g, uint32_t p, int16_t b, uint32_t c, RCall8 f, RCall8 gg, RCall8 h, RCall8 k,
                        RVcall75 vc)
{
    C3(f, p, sx(b), c);
    V1(vc, p, 0x58, C0(gg));
    uint32_t u = C0(h);
    g->wr32(p + 0x1c8, C2(k, u, 1));
}
uint32_t RSlot14OrError(const RGuest70 *g, uint32_t p, RCall8 get, RVcall75 vc)
{
    uint32_t i = C0(get);
    if (p != 0) {
        g->wr32(i + 0x1c, 0);
        return V0(vc, p, 0x14);
    }
    g->wr32(i + 0x1c, 0x27a7);
    return 0;
}
uint32_t RCheckAndRegister(const RGuest70 *g, uint32_t q, uint32_t global, RCall8 f, RCall8 h)
{
    uint32_t u = C0(f);
    if ((rb(g, q + 0x10) & 2) == 0) {
        g->wr32(global, 0x22);
        return 0x22;
    }
    C2(h, u, q);
    g->wr32(global, 0);
    return 0;
}
void RRingNotifyThenUnlock(const RGuest70 *g, uint32_t g1, uint32_t g2, RVcall75 vc)
{
    uint32_t head = g->rd32(g1);
    for (uint32_t r = g->rd32(head); r != head; r = g->rd32(r))
        V0(vc, g->rd32(r + 8), 0x118);
    uint32_t o = g->rd32(g2);
    if (o != 0) V0(vc, o, 0xc);
}
void RMatchEitherThen(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 h)
{
    if (g->rd16(p + 4) == 5 && C2(f, b, p + 0x14) != 0) {
        C0(h);
        return;
    }
    if (C2(f, b, p + 0x16) != 0) C0(h);
}
uint32_t RFindOrMakeKeyed(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 k1, RCall8 k2, RVcall75 vc)
{
    uint32_t q = C2(f, p, b);
    if (q == 0)
        q = V0(vc, p, 8);
    else {
        C2(k1, q, 1);
        C1(k2, vbase(g, q));
        V1(vc, p, 0x14, q + 0x108);
    }
    g->wr16(q + 0x126, (int16_t)b);
    return q;
}
void RMakeByKeyOrDefault(int16_t s, RCall8 f, RCall8 h, RVcall75 vc)
{
    if (s == 0) {
        uint32_t q = C0(f);
        V0(vc, q, 8);
        return;
    }
    uint32_t u = C0(f);
    C2(h, u, sx(s));
}
uint32_t RFindOrMakeCounted(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h, RCall8 k1, RCall8 k2, RVcall75 vc)
{
    uint32_t q = C1(f, p);
    if (q == 0) {
        q = C1(h, p);
        g->wr32(p + 0xe8, g->rd32(p + 0xe8) + 1);
    } else {
        C2(k1, q, 0);
        C1(k2, vbase(g, q));
        V1(vc, p, 0x14, q + 0x108);
    }
    g->wr16(q + 0x126, 0);
    return q;
}
void RRefreshFromOwner(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 get, RCall8 f, RCall8 h, RVcall75 vc)
{
    V0(vc, p, 0x3c);
    uint32_t i = C1(get, global);
    if (i == 0) return;
    uint32_t j = g->rd32(g->rd32(i + 8) + 0x80);
    if (j != 0) {
        C5(f, g->rd32(i + 8), g->rd32(j + 8), sx(g->rd16(j + 0xc)), j, 0);
        C2(h, p, j);
    }
}
void RFirstHandler(const RGuest70 *g, uint32_t global, uint32_t b, uint32_t c, RVcall75 vc)
{
    for (uint32_t u = 0;; u++) {
        uint32_t begin = g->rd32(global);
        if (!(u < (uint32_t)((int32_t)(g->rd32(global + 4) - begin) >> 2))) break;
        uint32_t q = g->rd32(begin + u * 4);
        if ((rb(g, q + 4) & 2) != 0 && (vc(q, 0x28, b, c, 0, 0, 0) & 0xffff) != 0) break;
    }
}
void RResetSlotsThenCopy(const RGuest70 *g, uint32_t p, uint32_t global, RVcall75 vc)
{
    V0(vc, p, 0x94);
    V0(vc, p, 0x90);
    V0(vc, p, 0x8c);
    uint32_t q = g->rd32(p + 0x7c);
    if (q != 0) {
        g->wr8(q + 0xc0, 1);
        uint32_t u = g->rd32(global + 4);
        g->wr32(q + 0xb8, g->rd32(global));
        g->wr32(q + 0xbc, u);
    }
}
void RBroadcastThree(uint32_t global, uint32_t b, RCall8 get, RVcall75 vc)
{
    static const uint32_t ids[3] = {0xca0001, 0xcb0001, 0xcc0001};
    for (int k = 0; k < 3; k++) {
        uint32_t o = V0(vc, C1(get, global), 0x30);
        vc(o, 0x10, ids[k], b & 0xff, 1, 0, 0);
    }
}
void RForEachInRange(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, RCall8 f, RCall8 gg, RCall8 h)
{
    uint32_t t = sx((int16_t)C2(f, g->rd32(p + 500), g->rd32(p + 0x200)));
    for (int16_t k = 0; k < g->rd16(p + 0x6a); k++) {
        uint32_t i = C2(gg, g->rd32(p + 500), t);
        if (i != 0) C3(h, i, b, c);
        t++;
    }
}
void RRebuildPort(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 g1, RCall8 g2, RCall8 h)
{
    if (g->rd32(p + 0x7c) != 0) C1(f, g->rd32(p + 0x7c));
    C1(g1, b);
    C1(g2, p + 0x80);
    uint32_t u = C3(h, p + 0x96, 0xc, 0);
    g->wr32(p + 0x7c, u);
    C1(g1, u);
    C1(g2, p + 0x80);
    g->wr16(p + 0x196, (int16_t)(g->rd16(p + 0x86) + 3));
    C0(g1);
}
void RDropRef94(const RGuest70 *g, uint32_t a, uint32_t q, RCall8 f, RVcall75 vc)
{
    if (q == 0) return;
    C2(f, a, q);
    uint32_t n = g->rd32(q + 0x60) - 1;
    g->wr32(q + 0x60, n);
    if (n == 0) V0(vc, q, 4);
}
void RBroadcastToVector(const RGuest70 *g, uint32_t p, uint32_t b, RVcall75 vc)
{
    uint32_t end = g->rd32(p + 0xc);
    for (uint32_t it = g->rd32(p + 8); it != end; it += 4)
        V1(vc, g->rd32(it), 8, b);
    if (g->rd32(p + 4) != 0) V0(vc, g->rd32(p + 4), 8);
}
void RReleaseWhenZero(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 f, RVcall75 vc)
{
    int32_t n = (int32_t)g->rd32(p + 0xc) - 1;
    g->wr32(p + 0xc, (uint32_t)n);
    if (n < 1) {
        uint32_t q = g->rd32(p + 8);
        if (q != 0) {
            V0(vc, q, 0xc);
            g->wr32(p + 8, 0);
        }
        C2(f, global, p);
    }
}
void RDeleteWithMember(const RGuest70 *g, uint32_t q, RVcall75 vc)
{
    if (q == 0) return;
    uint32_t r = g->rd32(q + 0xff88);
    if (r != 0) {
        V0(vc, r, 4);
        g->wr32(q + 0xff88, 0);
    }
    V0(vc, q, 4);
}
void RBuildDialogWidgets(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 gg, RCall8 h)
{
    uint32_t i = C5(f, p + 0x34, g->rd32(p + 0x58), b, 0x49d5, 0xc08000);
    g->wr32(p + 0x94, i);
    g->wr16(g->rd32(i + 0x98) + 0xca, 0x29);
    g->wr16(g->rd32(g->rd32(p + 0x94) + 0x98) + 0xdc, 0x29);
    g->wr16(p + 0x3b8, (int16_t)C2(gg, g->rd32(p + 0x94) + 0xb8, 3));
    g->wr16(p + 0x3ba, (int16_t)C2(gg, g->rd32(p + 0x94) + 0x170, 3));
    C3(h, g->rd32(p + 0x94) + 0xb8, 3, 0);
    C3(h, g->rd32(p + 0x94) + 0x170, 3, 0);
}
uint32_t RPointOutsideRect(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t global, RVcall75 vc)
{
    uint32_t i = g->rd32(p + 0xb4);
    if (i != 0 && g->rd16(g->rd32(global) + 0x84) != 0) {
        int16_t s = (int16_t)(c >> 16), cs = (int16_t)c;
        if (cs < g->rd16(i + 0x7e) || g->rd16(i + 0x82) <= cs || s < g->rd16(i + 0x80) || g->rd16(i + 0x84) <= s) {
            vc(p, 0x6c, b, c, 0, 0, 0);
            return 1;
        }
    }
    return 0;
}
void RSetStateAndNotify(const RGuest70 *g, uint32_t p, int16_t s, uint32_t global, RCall8 f, RCall8 get, RCall8 h,
                        RCall8 k)
{
    C4(f, g->rd32(p + 0x58), 0x98, 0, s == 0 ? 3 : 2);
    g->wr16(p + 0xd2, s);
    C1(h, C1(get, global));
    C0(k);
}
void RForEachRowHandle(const RGuest70 *g, uint32_t p, RCall8 f, RVcall75 vc)
{
    int16_t a = (int16_t)V0(vc, p, 0x6c), b = (int16_t)V0(vc, p, 0x70);
    if (a != -1) {
        uint32_t off = (uint32_t)((int32_t)a * 0xb8);
        for (; a <= b; a++) {
            C4(f, g->rd32(g->rd32(p + 0x54) + 0x78 + off), 0, 0, 0);
            off += 0xb8;
        }
    }
}
void RHandleSchtEvent(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t global, RCall8 f, RCall8 get, RCall8 h,
                      RVcall75 vc)
{
    uint32_t k = g->rd32(q + 8);
    if (k != 0x73636874 && k != 0xf3636874) {
        C0(f);
        return;
    }
    if (g->rd16(p + 0xb4) == 0x4655) C3(h, C1(get, global), p + 0x88, 0);
    V0(vc, g->rd32(p + 0x74), 8);
}
uint32_t RCloseAndReleaseTwo(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h, RCall8 k, RVcall75 vc)
{
    V0(vc, p, 0x18);
    g->wr16(p + 0x10, 0);
    if (g->rd32(p + 0x34) != 0) {
        C1(f, g->rd32(p + 0x34));
        C1(gg, g->rd32(p + 0x34));
        g->wr32(p + 0x34, 0);
    }
    if (g->rd32(p + 4) != 0) {
        C1(h, g->rd32(p + 4));
        C1(k, g->rd32(p + 4));
        g->wr32(p + 4, 0);
    }
    g->wr16(p + 0x38, 0);
    return 0;
}
void RSetOptionalValue(const RGuest70 *g, uint32_t p, uint32_t q, RVcall75 vc)
{
    uint32_t t = g->rd32(p + 0x40);
    if (q == 0)
        g->wr8(t + 0xc, 0);
    else {
        g->wr32(t + 4, g->rd32(q));
        g->wr8(t + 0xc, 1);
    }
    V0(vc, p, 0x50);
}
void RTimerDone(const RGuest70 *g, uint32_t p, int16_t s, uint32_t global, RCall8 f, RCall8 a, RCall8 b, RCall8 k)
{
    if (s != -2) return;
    uint32_t w = g->rd32(p + 200) + 2;
    g->wr16(w, (int16_t)(g->rd16(w) - 1));
    C2(f, g->rd32(p + 0xa0), g->rd32(p + 0xa4));
    uint32_t u = C1(a, g->rd32(g->rd32(global) + 0xc));
    C1(b, p);
    C1(a, u);
    C3(k, p, 1, 0);
    g->wr8(p + 0xd4, 1);
}
uint32_t RTryTwoImpls(uint32_t a, RCall8 alloc, RCall8 c1, RCall8 c2, RVcall75 vc)
{
    uint32_t q = C1(alloc, 8);
    C2(c1, q, a);
    if (q != 0 && V0(vc, q, 8) == 0) {
        V0(vc, q, 4);
        q = C1(alloc, 8);
        C2(c2, q, a);
    }
    return q;
}
uint32_t RFindByIdThen(const RGuest70 *g, int16_t a, int16_t b, RCall8 f, RCall8 gg, RCall8 h)
{
    if (a == 0) return 0;
    uint32_t i = C0(f);
    while (i != 0 && a != g->rd16(i + 0x38))
        i = g->rd32(i + 0x10);
    if (b != 0) C1(gg, sx(a));
    return C0(h);
}
void RCopyDescriptor(const RGuest70 *g, uint32_t p, uint32_t q, RVcall75 vc)
{
    if (q == 0) return;
    uint32_t r = g->rd32(q + 0xfc);
    if (r == 0) return;
    uint32_t i = g->rd32(r + 0x24);
    g->wr32(p + 0xe, g->rd32(r + 0x20));
    g->wr32(p + 0x12, i);
    g->wr16(p + 0x16, (int16_t)V0(vc, r, 0x30));
    g->wr32(p + 8, g->rd32(r + 8));
    g->wr16(p + 0xc, (int16_t)g->rd32(r + 0xc));
}
uint32_t RLockedLazyInit(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t d, RCall8 f, RCall8 gg, RCall8 h,
                         RVcall75 vc)
{
    uint32_t c = V0(vc, p + 0xd4, 8);
    if (rb(g, p + 0xd0) == 0) {
        uint32_t u = C1(f, p + 0x58);
        C3(gg, u, b, d);
        g->wr8(p + 0xd0, 1);
    }
    uint32_t r = C4(h, p + 0x58, 0, d, p + 0x78);
    if ((c & 0xff) != 0) V0(vc, p + 0xd4, 0xc);
    return r;
}
void RCloseOnGoAway(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f, RVcall75 vc)
{
    if ((C2(f, g->rd32(p + 0x2c), g->rd32(q + 10)) & 0xff) != 0 && (V0(vc, p, 100) & 0xffff) != 0) V0(vc, p, 4);
}
void RApplyPen(const RGuest70 *g, uint32_t p, uint32_t table, RCall8 pen, RCall8 f, RCall8 size, RVcall75 vc)
{
    V1(vc, p, 0x48, g->rd32(p + 0x38));
    C1(pen, sx(g->rd16(table + ux(g, p + 0x3c) * 2)));
    uint32_t n = 1;
    if (g->rd16(p + 0x3e) != 0) n = sx((int16_t)C2(f, sx(g->rd16(p + 0x3e)), g->rd32(p + 0x5c)));
    C2(size, n, n);
}
void RPruneChain(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h, RVcall75 vc)
{
    uint32_t q = g->rd32(p + 0x7c);
    while (q != 0) {
        uint32_t n = g->rd32(q + 8);
        if (C2(f, q, ux(g, g->rd32(q + 0x10) + 0x28)) != 0) V0(vc, q, 4);
        q = n;
    }
    C0(h);
}
void RReleaseTree(const RGuest70 *g, uint32_t p, RVcall75 vc)
{
    for (uint32_t i = g->rd32(p + 0x40); i != 0; i = g->rd32(i + 0x1c)) {
        uint32_t q = g->rd32(i + 0x24);
        if (q != 0) {
            V0(vc, q, 4);
            g->wr32(i + 0x24, 0);
        }
    }
    for (uint32_t i = g->rd32(p + 0x14); i != 0; i = g->rd32(i + 8))
        RReleaseTree(g, i, vc);
}
void RRebindOwner(const RGuest70 *g, uint32_t a, uint32_t b, uint32_t c, uint32_t d, RVcall75 vc)
{
    uint32_t q = g->rd32(c + 0x10);
    if (q != 0) vc(q, 0x24, b, c, g->rd32(d + 0xc), 0, 0);
    g->wr32(c + 0x20, 2);
    g->wr32(c + 0x10, a);
    uint32_t w = g->rd32(d + 0xc) + 0x1c;
    g->wr32(w, g->rd32(w) + 1);
    V0(vc, a, 0x14);
}
uint32_t RDuplicateToHandle(const RGuest70 *g, uint32_t p, RCall8 f, RVcall75 vc)
{
    if (g->rd32(p + 0xc) == 0) return 0;
    V0(vc, p, 0x2c);
    uint32_t n = g->rd32(p + 0xc);
    uint32_t u = V0(vc, p, 0xc);
    if ((C3(f, u, p + 0x10, n) & 0xffff) == 0) return g->rd32(p + 0x10);
    return 0;
}
void RMarkRowDirty(const RGuest70 *g, uint32_t p, int16_t s, RCall8 f, RCall8 gg, RCall8 h)
{
    int32_t lo = g->rd16(p + 0x6c);
    if (lo <= s && (int32_t)s < (int32_t)g->rd16(p + 0x6a) + lo) {
        int16_t t = (int16_t)C2(f, g->rd32(p + 500), g->rd32(p + 0x200));
        uint32_t i = C2(gg, g->rd32(p + 500), (uint32_t)(((int32_t)s - lo) + (int32_t)t));
        if (i != 0) {
            g->wr16(i + 0x144, 1);
            C0(h);
        }
    }
}
void RRemoveEntryAt(const RGuest70 *g, uint32_t p, int16_t s, RCall8 f, RVcall75 vc)
{
    if (-1 < s && (uint32_t)(int32_t)s < (uint32_t)((int32_t)(g->rd32(p + 0x258) - g->rd32(p + 0x254)) >> 2)) {
        uint32_t i = g->rd32(g->rd32(p + 0x254) + (uint32_t)(int32_t)s * 4);
        if (i != 0) C1(f, i);
        V0(vc, p, 0x24);
    }
}
uint32_t RTryAttach(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t c, uint32_t d, RCall8 f, RCall8 gg, RCall8 h,
                    RVcall75 vc)
{
    uint32_t r = 1;
    if (q == 0) return r;
    int16_t s = (int16_t)C1(f, p);
    if (g->rd32(q + 8) == 0 || (r = C2(gg, g->rd32(q + 8), 0)) != 0x2777) {
        r = C4(h, q, c, 1, d);
        uint32_t o = g->rd32(p + 0x88);
        if (s != 0 && o != 0) V0(vc, o, 0x28);
    }
    return r;
}
void RStartTimerState(const RGuest70 *g, uint32_t q, RCall8 f, RCall8 tick, RCall8 gg)
{
    if (q == 0 || g->rd16(q + 4) == 0 || g->rd32(q + 0x10) == 0) return;
    uint32_t t = g->rd32(q + 0x10);
    g->wr16(t + 0x58, 1);
    C1(f, q);
    g->wr16(q + 0x22, 1);
    g->wr32(q + 0x38, C0(tick));
    g->wr32(g->rd32(q + 0x10) + 0x48, C0(gg));
    g->wr16(q + 0x20, 1);
}
void RBindWhenReady(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 get, RCall8 h)
{
    C2(f, p, b);
    if (C0(get) != 0 && g->rd16(p + 0x16) != 0 && g->rd16(p + 100) == 0) {
        uint32_t u4 = g->rd32(p + 0x2c), u1 = g->rd32(p + 0x50);
        uint32_t u3 = C0(get);
        g->wr32(p + 0x60, C4(h, u3, u1, u4, p));
    }
}
void RReselectView(const RGuest70 *g, uint32_t p, RCall8 f, RVcall75 vc)
{
    uint32_t q = g->rd32(p + 0x168);
    int16_t s = 0;
    if (q != 0) {
        s = (int16_t)V0(vc, q, 0x34);
        C1(f, p);
        if (g->rd32(p + 0x168) == 0) {
            V0(vc, p, 0xb4);
            V1(vc, p, 0xc4, sx(s));
        }
    } else {
        V0(vc, p, 0xb4);
        V1(vc, p, 0xc4, sx(s));
    }
    V1(vc, g->rd32(p + 0x168), 0x30, sx(g->rd16(p + 0xc0)));
}
void RResetSession(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h)
{
    if (g->rd16(p + 0x14) == 0) return;
    if (rb(g, p + 0xfa70) != 0 && g->rd16(p + 0xff78) != 0) C1(f, p);
    if (rb(g, g->rd32(p + 0xffa0) + 4) != 0 && g->rd16(p + 0xff78) != 0) C2(gg, p, 1);
    g->wr16(p + 0xffa4, 0);
    g->wr16(p + 0xff78, 0);
    g->wr16(p + 0x2c, 0);
    C0(h);
}
void RSetEnabledState(const RGuest70 *g, uint32_t p, uint8_t b, uint8_t c, RCall8 f, RCall8 gg, RCall8 h, RCall8 k)
{
    uint32_t i = g->rd32(p + 0xffa0);
    g->wr8(i + 4, b);
    C1(f, i);
    if (b == 0)
        C1(gg, g->rd32(p + 0xffa0));
    else
        C2(h, p, 1);
    if (c != 0) C4(k, p, 0, 1, 0);
}
uint32_t RSetValueOrNotify(const RGuest70 *g, uint32_t p, uint32_t b, int16_t c, RVcall75 vc)
{
    uint32_t i = g->rd32(p + 0x14);
    g->wr32(p + 0x14, b);
    if (c != 0) return V0(vc, p, 0);
    if (i != b) g->wr16(p + 0x12, 1);
    return 0;
}
uint32_t RForwardUnlessBusy(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t global, RCall8 get, RVcall75 vc)
{
    uint32_t i = C1(get, global);
    if (i == 0) return 0;
    uint32_t q = g->rd32(i + 0x88);
    if (q == 0 || (V0(vc, q, 0x24) & 0xffff) != 0) return V1(vc, p, 0x44, b) & 0xffff;
    return 0;
}
void RRetryOrFinish(const RGuest70 *g, uint32_t p, int16_t s, uint32_t global, RCall8 f, RCall8 h, RVcall75 vc)
{
    if (s != -2) return;
    uint32_t q = g->rd32(p + 200);
    if (q == 0) return;
    C1(f, q + 0x1c);
    g->wr32(q + 0x1c, 0);
    g->wr16(global, (int16_t)(g->rd16(global) + 1));
    if (g->rd16(global) < g->rd16(q + 0xa0)) {
        g->wr16(q + 0x20, 0);
        C5(h, q + 0x24, 3, 0x544f7574, 0, 0);
    } else {
        vc(q, 0x18, 0, 0, 10, 0, 0);
    }
}
uint32_t RSelectMatching(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RVcall75 vc)
{
    uint32_t i = g->rd32(p + 0x20);
    int16_t s = -1;
    uint32_t c;
    do {
        if (g->rd32(p + 0x24) == i) break;
        s = (int16_t)(s + 1);
        c = C2(f, i, b);
        i += 0x10;
    } while ((c & 0xff) == 0);
    return V1(vc, p, 0x24, sx(s)) & 0xffff;
}
uint32_t RDispatchRecord(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f, RVcall75 vc)
{
    if (q != 0) {
        if (g->rd16(p + 2) != 0x1001) return C2(f, p, q);
        if (g->rd32(p + 0xc) != 0) return vc(q, 0xe4, g->rd32(p + 0xc), g->rd32(p + 8), g->rd32(p + 4), 0, 0);
    }
    return 0xffffffce;
}
void RTearDownWidget(uint32_t p, uint32_t cb, RCall8 f, RCall8 gg, RVcall75 vc)
{
    if ((V0(vc, p, 0x94) & 0xff) != 0) V0(vc, p, 0x90);
    if ((V0(vc, p, 0x88) & 0xff) != 0) V0(vc, p, 0x84);
    C3(f, p, cb, p);
    V0(vc, p, 0xa8);
    V0(vc, p, 0x5c);
    C1(gg, p);
}
uint32_t RRunPendingRequest(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h, RCall8 ic)
{
    if (rb(g, p + 0x25) == 0)
        C3(f, p, g->rd32(p + 0x14), rb(g, p + 0x26));
    else
        C5(h, p, g->rd32(p + 0x18), g->rd32(p + 0x1c), g->rd32(p + 0x20), rb(g, p + 0x24));
    uint32_t u = 0;
    if (g->rd32(p + 0xc) != 0) u = C2(ic, g->rd32(p + 0xc), g->rd32(p + 0x10));
    g->wr32(p + 4, 0);
    return u;
}
uint32_t RCreateItem(const RGuest70 *g, uint32_t p, RCall8 ic, RVcall75 vc)
{
    uint32_t cb = g->rd32(p + 0x11a), q;
    if (cb == 0)
        q = V0(vc, p, 0xe0);
    else
        q = C3(ic, cb, g->rd32(p + 0x11e), p);
    if (q != 0) {
        V0(vc, q, 0x1c);
        V1(vc, q, 0x10, g->rd32(p + 0x124));
    }
    V1(vc, p, 0xe4, q);
    return q;
}
uint32_t RValidateAndArm(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, RVcall75 vc)
{
    if ((b == 0 || (V1(vc, p, 0x10, b) & 0xff) != 0) && (c == 0 || (V1(vc, p, 0x14, c) & 0xff) != 0) &&
        g->rd32(p + 4) != 0 && g->rd32(p + 0x10) != 0) {
        if ((rb(g, p + 0x60) & 1) != 0) return 1;
        if ((V0(vc, p, 0x4c) & 0xff) != 0) {
            V0(vc, p, 0x38);
            return 1;
        }
    }
    return 0;
}
int RResolveWithFallback(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, RCall8 f, RVcall75 vc)
{
    int i = -0x2692;
    if (rb(g, p + 0x78) == 0) {
        i = (int)C3(f, p, b, c);
        if (i == 0 || i == -0x2692) {
            if ((rb(g, p + 0x60) & 0xc) == 0) i = (int)vc(p + 100, 0x10, 0, 0x3fd00000, 0, 0, 0);
            if (i == 0) i = -0x2692;
        }
    }
    return i;
}
