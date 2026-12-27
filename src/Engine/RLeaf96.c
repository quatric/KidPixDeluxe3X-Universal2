#include "RLeaf96.h"

#define C0(f)                (f)(0, 0, 0, 0, 0, 0, 0, 0)
#define C1(f, a)             (f)((a), 0, 0, 0, 0, 0, 0, 0)
#define C2(f, a, b)          (f)((a), (b), 0, 0, 0, 0, 0, 0)
#define C3(f, a, b, c)       (f)((a), (b), (c), 0, 0, 0, 0, 0)
#define C4(f, a, b, c, d)    (f)((a), (b), (c), (d), 0, 0, 0, 0)
#define C5(f, a, b, c, d, e) (f)((a), (b), (c), (d), (e), 0, 0, 0)
#define V0(vc, s, sl)        (vc)((s), (sl), 0, 0, 0, 0, 0)
#define V1(vc, s, sl, a)     (vc)((s), (sl), (a), 0, 0, 0, 0)
#define V2(vc, s, sl, a, b)  (vc)((s), (sl), (a), (b), 0, 0, 0)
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
static uint32_t tabEntry(const RGuest70 *g, uint32_t i, int16_t s)
{
    uint32_t tbl = g->rd32(i + 0x1c);
    if (g->rd16(tbl) < s || s < 1) return 0;
    return g->rd32(g->rd32(tbl + 4) - 4 + (uint32_t)((int32_t)s * 8));
}

void RSetSixStates(const RGuest70 *g, uint32_t p, int16_t s, RCall8 f, RCall8 f1, RCall8 f2)
{
    static const uint32_t ids[3] = {0x471b, 0x4718, 0x4719};
    uint32_t w = g->rd32(p + 0x58);
    if (s == 0x4845) {
        for (int k = 0; k < 3; k++)
            C4(f, w, ids[k], 0, 0);
        for (int k = 0; k < 3; k++)
            C4(f, w, ids[k], 0, 2);
        C0(f1);
        return;
    }
    for (int k = 0; k < 3; k++)
        C4(f, w, ids[k], 0, 3);
    for (int k = 0; k < 3; k++)
        C4(f, w, ids[k], 0, 1);
    C0(f2);
}
void RShutdownHelper(const RGuest70 *g, uint32_t global, RCall8 f, RCall8 get, RCall8 gg, RVcall75 vc)
{
    if ((C0(f) & 0xff) != 0) {
        uint32_t q = C0(get);
        if ((V0(vc, q, 0xc) & 0xffff) != 0) V0(vc, C0(get), 0x10);
    }
    if (g->rd32(global) != 0) {
        C1(gg, g->rd32(global));
        g->wr32(global, 0);
    }
}
uint32_t RApplyEntryIfChanged(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t global, RCall8 f)
{
    if (g->rd16(global) != g->rd16(p + 0x18)) {
        uint32_t u = (g->rd32(p + 0x10) & 4) != 0 ? p + 0x34 : 0;
        uint32_t i = (g->rd32(p + 0x10) & 2) != 0 ? p + 0x1c : 0;
        C5(f, b, sx(g->rd16(p + 0x18)), g->rd32(p + 0x14), i, u);
        return 0;
    }
    return 2;
}
void RHandleWithGuard(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f1, RCall8 f2, RVcall75 vc)
{
    if (g->rd32(p + 0x44) != 0 && (C0(f1) & 0xffff) != 0) {
        C0(f2);
        return;
    }
    if ((rb(g, p + 0x6c) & 1) == 0) return;
    V1(vc, p, 0x140, 1);
    C2(f2, p, b);
    V0(vc, p, 0x140);
}
int RFileTell(const RGuest70 *g, uint32_t p, RCall8 lseekf, RCall8 f, RCall8 h, RVcall75 vc)
{
    if ((V0(vc, p, 0x18) & 0xff) == 0) {
        C1(f, 0x286f);
        return -1;
    }
    int o = (int)C3(lseekf, g->rd32(p + 4), 0, 1);
    if (o == -1) {
        uint32_t u = C0(h);
        C1(f, u);
    }
    C1(f, 0);
    return o;
}
uint32_t RTableCall2(const RGuest70 *g, uint32_t a, uint32_t b, RCall8 get, RCall8 f)
{
    int16_t s = g->rd16(C0(get) + 0x18);
    uint32_t q = tabEntry(g, C0(get), s);
    if (q == 0) {
        g->wr32(C0(get), 0x2a73);
        return 0x2a73;
    }
    return C3(f, q, a, b);
}
uint32_t RTableCall4(const RGuest70 *g, uint32_t a, uint16_t b, uint32_t c, int16_t d, RCall8 get, RCall8 f)
{
    int16_t s = g->rd16(C0(get) + 0x18);
    uint32_t q = tabEntry(g, C0(get), s);
    if (q == 0) return 0x2a73;
    uint32_t u = C5(f, q, a, b, c, sx(d));
    g->wr32(C0(get), u);
    return u;
}
uint32_t RTableSlot28(const RGuest70 *g, int16_t s, RCall8 get, RVcall75 vc)
{
    uint32_t q = tabEntry(g, C0(get), s);
    if (q == 0) {
        g->wr32(C0(get), 0x2a73);
        return 0x2a73;
    }
    uint32_t u = V0(vc, q, 0x28);
    g->wr32(C0(get), u);
    return u;
}
void RDeleteOrRelease(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h1, RCall8 h2, RVcall75 vc)
{
    if (p == 0) return;
    if ((C1(f, vbase(g, p)) & 0xff) != 0) {
        if (g->rd32(p + 0x128) != 0 && rb(g, p + 0x124) == 0)
            C0(h1);
        else
            C0(h2);
        return;
    }
    V0(vc, p, 4);
}
uint32_t RCopyHandleData(const RGuest70 *g, uint32_t a, uint32_t b, RCall8 f, RCall8 f2, RCall8 gg, RCall8 h,
                         RCall8 get)
{
    uint32_t i;
    if (b != 0 && (i = C1(f, b)) != 0) {
        if (b == a) {
            g->wr32(C0(get), 0);
            return 0;
        }
        C1(f2, b);
        C3(gg, a, ux(g, i + 0xe), i + 0x10);
        C1(h, b);
        return g->rd32(C0(get));
    }
    g->wr32(C0(get), 0x2937);
    return 0x2937;
}
uint32_t RCommitDrag(const RGuest70 *g, uint32_t p, uint32_t c, uint32_t global, uint32_t g2, RCall8 f, RCall8 gg,
                     RCall8 h, RVcall75 vc)
{
    if (g->rd16(p + 0xb4e) == 0 || g->rd16(g->rd32(global) + 0x84) == 0 || g->rd32(p + 0xb58) == 0) return 0;
    if (g->rd32(p + 0xb60) != 0) C2(f, g->rd32(p + 0xb60), 9);
    g->wr16(g2, 0);
    C3(gg, p, g->rd32(p + 0xb58), c);
    C4(h, p, sx(g->rd16(p + 0xb54)), sx(g->rd16(p + 0xb56)), c);
    g->wr16(p + 0xb56, -1);
    g->wr16(p + 0xb54, -1);
    V1(vc, p, 0xc4, 0);
    return 1;
}
void RClampScroll(const RGuest70 *g, uint32_t p, int16_t s, RVcall75 vc)
{
    int ok = 0;
    if (0 < s) {
        if ((int)g->rd16(p + 0x68) - (int)g->rd16(p + 0x6a) < (int)s)
            g->wr16(p + 0x6c, (int16_t)(g->rd16(p + 0x68) - g->rd16(p + 0x6a)));
        else
            g->wr16(p + 0x6c, s);
        ok = g->rd16(p + 0x6c) < g->rd16(p + 0x68) && -1 < g->rd16(p + 0x6c);
    }
    if (!ok) g->wr16(p + 0x6c, 0);
    if (g->rd16(p + 0x22e) != 0) V0(vc, p, 0xa4);
    V0(vc, p, 0x24);
}
uint32_t RMoveToPoint(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 gg, RCall8 h)
{
    uint32_t i = 0;
    if (g->rd32(p + 0x4c) != 0) i = C1(f, g->rd32(p + 0x4c));
    uint32_t u = g->rd32(i + 4);
    int16_t dx = (int16_t)((int16_t)b - g->rd16(i + 4));
    int16_t dy = (int16_t)((int16_t)(b >> 16) - g->rd16(i + 6));
    if (dy != 0 || dx != 0) {
        C3(gg, g->rd32(p + 0x4c), sx(dx), sx(dy));
        if (g->rd32(p + 0x50) != 0) C4(h, g->rd32(p + 0x50), g->rd32(p + 0x4c), 0, 0);
    }
    return u;
}
void RComputeGridPosition(const RGuest70 *g, uint32_t p, int16_t s, uint32_t global, RVcall75 vc)
{
    vc(p, 0x78, g->rd32(p + 0x198), p + 0x1ac, sx(s), 0, 0);
    uint32_t i = g->rd32(g->rd32(p + 0x198) + 0xa4);
    g->wr32(p + 0x1b4, g->rd32(g->rd32(p + 0x198) + 0xa0));
    g->wr32(p + 0x1b8, i);
    g->wr16(p + 0x1c4, 0);
    while (g->rd16(p + 0x1b6) < g->rd16(p + 0x196)) {
        g->wr16(p + 0x1c4, (int16_t)(g->rd16(p + 0x1c4) + 1));
        g->wr16(p + 0x1b6, (int16_t)(g->rd16(p + 0x1b6) + g->rd16(p + 0x196)));
    }
    while (g->rd16(g->rd32(global) + 0x54) < g->rd16(p + 0x1ba))
        g->wr16(p + 0x1ba, (int16_t)(g->rd16(p + 0x1ba) - g->rd16(p + 0x196)));
}
uint32_t RScrollIfAtEdge(const RGuest70 *g, uint32_t p, uint32_t global, RVcall75 vc)
{
    uint32_t i = g->rd32(p + 0x198), r = 0;
    if (g->rd16(i + 0xa2) < g->rd16(p + 0x196) && g->rd16(p + 0x1be) == g->rd16(p + 0x1b6)) {
        V1(vc, p, 0x88, 0);
        r = 1;
        i = g->rd32(p + 0x198);
    }
    if (g->rd16(g->rd32(global) + 0x54) < g->rd16(i + 0xa6) && g->rd16(p + 0x1c2) == g->rd16(p + 0x1ba)) {
        V1(vc, p, 0x88, 1);
        r = 1;
    }
    return r;
}
void RResetTransferState(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg)
{
    C2(f, g->rd32(p + 4), g->rd32(p + 8));
    g->wr32(p + 4, 0);
    g->wr32(p + 8, 0);
    g->wr16(p + 0x14, 0);
    C2(f, g->rd32(p + 0x70), g->rd32(p + 0x74));
    g->wr32(p + 0x70, 0);
    g->wr32(p + 0x74, 0);
    g->wr32(p + 0x78, 0);
    uint32_t end = g->rd32(p + 0x80);
    for (uint32_t it = g->rd32(p + 0x7c); end != it; it += 8)
        C1(gg, it);
    g->wr32(p + 0x80, g->rd32(p + 0x7c));
}
int RSetPendingState(const RGuest70 *g, uint32_t p, uint16_t b, int16_t c, RVcall75 vc)
{
    if (g->rd16(p + 0x14) == 0) {
        int16_t s = g->rd16(p + 0x12);
        if (s != 0 && g->rd16(p + 0x3a) == 0) g->wr16(p + 0x38, 0);
        if (c != 0) g->wr16(p + 0x38, 1);
        g->wr16(p + 0x12, (int16_t)b);
        return s;
    }
    if (c != 0) g->wr16(p + 0x38, 1);
    return (int16_t)V0(vc, p, 0x30);
}
void RSwapRetained96(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 gg, RCall8 h, RCall8 k)
{
    uint32_t i = g->rd32(p + 0x58);
    if (i == b) return;
    if (i != 0) {
        C1(f, i);
        if ((C1(gg, g->rd32(p + 0x58)) & 0xffff) == 0) C1(h, g->rd32(p + 0x58));
    }
    g->wr32(p + 0x58, b);
    if (b != 0) C0(k);
}
uint32_t RCopyRecordWithHandle(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f, RCall8 gg)
{
    g->wr32(p + 4, g->rd32(q + 4));
    g->wr32(p + 8, g->rd32(q + 8));
    g->wr16(p + 0xc, g->rd16(q + 0xc));
    g->wr16(p + 0x16, g->rd16(q + 0x16));
    g->wr16(p + 0x10, g->rd16(q + 0x10));
    g->wr16(p + 0x12, g->rd16(q + 0x12));
    g->wr16(p + 0x34, g->rd16(q + 0x34));
    g->wr16(p + 0x36, g->rd16(q + 0x36));
    g->wr16(p + 0x10, (int16_t)(g->rd16(p + 0x10) + 1));
    if (g->rd32(q + 0x40) != 0) {
        g->wr32(p + 0x2c, C1(f, g->rd32(q + 0x40)));
        C2(gg, p + 0x40, g->rd32(q + 0x40));
    }
    g->wr32(p + 0x3c, 0);
    g->wr32(p + 0x44, g->rd32(q + 0x44));
    return p;
}
static const uint32_t kGlobalObjs[19] = {0x37a0a0, 0x37a0e0, 0x37a160, 0x37a1a0, 0x37a120, 0x37a1e0, 0x37a220,
                                         0x37a2e0, 0x37a260, 0x37a2a0, 0x37a320, 0x37a360, 0x37a3e0, 0x37a420,
                                         0x37a460, 0x37a4a0, 0x37a4e0, 0x37a520, 0x37a3a0};
void RInitGlobalObjects(RCall8 f)
{
    for (int k = 0; k < 18; k++)
        C1(f, kGlobalObjs[k]);
}
void RReleaseGlobalObjects(RVcall75 vc)
{
    for (int k = 0; k < 19; k++)
        V0(vc, kGlobalObjs[k], 0xc);
}
uint32_t RInstallRowHandlers(const RGuest70 *g, uint32_t p, int16_t s, uint32_t cb, RCall8 f, RCall8 gg, RCall8 h,
                             RVcall75 vc)
{
    uint32_t u = C2(f, p, sx(s));
    int16_t a = (int16_t)V0(vc, p, 0x6c), b = (int16_t)V0(vc, p, 0x70);
    if (a != -1) {
        uint32_t off = (uint32_t)((int32_t)a * 0xb8);
        for (; a <= b; a++) {
            uint32_t row = off + g->rd32(p + 0x54);
            C5(gg, row, 0, 0, cb, 1);
            C3(h, row, p, 1);
            g->wr32(g->rd32(row + 0x98) + 0x184, g->rd32(row + 0x78));
            off += 0xb8;
        }
    }
    return u;
}
void RBeginTrack(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t d, RCall8 f)
{
    g->wr16(p + 0x5d2, (int16_t)(b >> 16));
    g->wr16(p + 0x5d0, (int16_t)b);
    C4(f, p, b, c, d);
    g->wr16(p + 0x58, 1);
    for (uint32_t k = 0; k < 5; k++)
        g->wr32(p + 0x44 + k * 4, g->rd32(d + k * 4));
    g->wr16(p + 0x22, (int16_t)(b >> 16));
    g->wr16(p + 0x20, (int16_t)b);
    g->wr32(p + 0xdc, 0);
    g->wr32(p + 0xe0, 0);
    g->wr32(p + 0xe4, 0);
    g->wr32(p + 0xe8, 0);
}
uint32_t RRefreshTree(const RGuest70 *g, uint32_t p, int16_t b, RCall8 f, RCall8 gg, RCall8 h)
{
    int16_t s = (int16_t)C2(f, p + 4, ux(g, p + 0x18));
    if (b != 0 || g->rd16(p + 0x1a) != 0) C1(gg, p);
    for (uint32_t it = g->rd32(p + 0x14); it != 0; it = g->rd32(it + 0xc))
        if (b != 0 || g->rd16(it + 0x18) != 0) C1(h, it);
    C2(f, p + 4, 1);
    if (s == 0) C2(f, p + 4, 0);
    return 0;
}
uint32_t RLoadResource(const RGuest70 *g, uint32_t p, uint16_t b, uint16_t c, RCall8 f, RCall8 gg, RCall8 h, RCall8 k,
                       RCall8 m)
{
    C5(f, p, 0x74424d50, b, c, 0);
    if ((C2(gg, g->rd32(p), g->rd32(p + 4)) & 0xffff) == 0) return 0;
    uint32_t i = C2(h, g->rd32(p), g->rd32(p + 4));
    if (i != 0 && C2(k, i, 0) == 0) return C2(h, g->rd32(p), g->rd32(p + 4));
    C1(m, p);
    return 0;
}
int RFindPlaybackRate(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 f, RCall8 gg)
{
    if (g->rd32(p) != 0 && g->rd32(p + 0x1c) != 0) {
        uint32_t u = C1(f, g->rd32(g->rd32(p) + 8));
        uint32_t q = g->rd32(p + 0x1c), it = g->rd32(q);
        while (g->rd32(q + 4) != it) {
            uint32_t i = C2(gg, u, g->rd32(it));
            it += 4;
            if (i != 0) return (int)(1000u / g->rd32(global));
            q = g->rd32(p + 0x1c);
        }
    }
    return 10;
}
uint32_t RLazyFactory(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 ic, RVcall75 vc)
{
    uint32_t i = g->rd32(p + 4);
    if (i == 0) {
        uint32_t cb = g->rd32(g->rd32(p) + 4);
        if (cb == 0)
            g->wr32(p + 4, 0);
        else {
            i = C2(ic, cb, g->rd32(g->rd32(p)));
            g->wr32(p + 4, i);
            if (i != 0) vc(q, 0, i, g->rd32(p + 8), g->rd32(p + 0xc), 0, 0);
        }
        i = g->rd32(p + 4);
    }
    return i;
}
void RSyncTwoChildren(const RGuest70 *g, uint32_t p, RVcall75 vc)
{
    uint32_t q = g->rd32(p + 0xd4), i = g->rd32(p + 0xc4);
    if (i != g->rd32(q + 0xc4)) {
        g->wr32(q + 0xc4, i);
        V0(vc, q, 0x28);
        i = g->rd32(p + 0xc4);
    }
    q = g->rd32(p + 0xd8);
    if (i != g->rd32(q + 0xc4)) {
        g->wr32(q + 0xc4, i);
        V0(vc, q, 0x28);
    }
}
void RBumpAndLock(const RGuest70 *g, uint32_t p, RVcall75 vc)
{
    uint32_t o = p + 0x7c;
    uint32_t c = V0(vc, o, 8);
    g->wr32(p + 0x24, g->rd32(p + 0x24) + 1);
    uint32_t b = vbase(g, p);
    if ((V0(vc, b, 0x88) & 0xff) == 0) V0(vc, vbase(g, p), 0x80);
    if ((c & 0xff) != 0) V0(vc, o, 0xc);
}
void RRefreshLocked(const RGuest70 *g, uint32_t p, uint32_t c, RCall8 f, RCall8 gg, RCall8 h, RVcall75 vc)
{
    uint32_t o = p + 0x28;
    C2(f, p, c);
    uint32_t l = V0(vc, o, 8);
    if (rb(g, p + 0x11d) == 0 && rb(g, p + 0x11c) != 0) {
        C2(gg, p + 0x84, c);
        if (g->rd32(p + 0x80) < g->rd32(p + 0xb0)) C2(h, o, 1);
    }
    if ((l & 0xff) != 0) V0(vc, o, 0xc);
}
void RDispatchToFront(const RGuest70 *g, uint32_t a, uint32_t global, RCall8 f, RCall8 gg, RCall8 h, RVcall75 vc)
{
    uint32_t i = C0(f), u = 0;
    if (i != 0) u = C1(gg, i);
    uint32_t q = C1(h, u);
    g->wr32(global, q);
    if (q != 0 && (V1(vc, q, 0xd4, a) & 0xffff) == 0) V1(vc, q, 0xdc, a);
}
uint32_t RCheckedObjectCall(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t slot, RCall8 get, RVcall75 vc)
{
    if (p == 0 || g->rd32(p + 4) != 0x414f424a) {
        g->wr32(C0(get), 0x29ff);
        return 0x29ff;
    }
    if (V1(vc, p, 0x50, 0xffffffff) == 0) {
        V1(vc, p, slot, b);
        V0(vc, p, 0x3c);
    }
    return g->rd32(C0(get));
}
int RFilterHitResult(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t global, RCall8 f, RCall8 gg)
{
    int16_t s = (int16_t)C2(f, p, b);
    if (s == 0) return 0;
    int16_t y = (int16_t)(b >> 16);
    if (g->rd32(p + 0x44) == 0 || (C0(gg) & 0xffff) == 0 || g->rd16(global) <= y) {
        if ((rb(g, p + 0x6c) & 2) == 0) return s;
        if (y != 0) return s;
    }
    return 0;
}
uint32_t RNewRgnHandle(const RGuest70 *g, RCall8 f, RCall8 gg, RCall8 h, RCall8 get)
{
    uint32_t i = C1(f, 0x90);
    if (i == 0) {
        uint32_t u = C0(gg);
        g->wr32(C0(get), u);
    } else {
        uint32_t q = C1(h, i);
        g->wr32(q, 0x52474e20);
        g->wr16(q + 12, 0x10);
        g->wr16(q + 0xe, 0);
        g->wr32(C0(get), 0);
    }
    return i;
}
uint32_t RCombineRects(const RGuest70 *g, uint32_t a, uint32_t b, RCall8 f, RCall8 gg, RCall8 get)
{
    uint32_t i, j;
    if (a != 0 && (i = C1(f, a)) != 0 && b != 0 && (j = C1(f, b)) != 0) {
        uint32_t r = C2(gg, i + 4, j + 4);
        uint32_t u = g->rd32(r + 4);
        g->wr32(i + 0x10, g->rd32(r));
        g->wr32(i + 0x14, u);
        g->wr16(i + 0xe, 1);
        g->wr32(C0(get), 0);
        return 0;
    }
    g->wr32(C0(get), 0x2937);
    return 0x2937;
}
uint32_t RResetSelection(const RGuest70 *g, uint32_t g0, uint32_t g1, uint32_t g2, uint32_t g3, RCall8 f, RVcall75 vc)
{
    if (g->rd16(g1) != 0) {
        uint32_t q = C0(f);
        if (rb(g, q + 0xd9) != 0) {
            g->wr32(g0, 0x21);
            return 0x21;
        }
        V0(vc, q, 0xc);
        for (uint32_t k = 0; k < 4; k++)
            g->wr32(q + 0x108 + k * 4, 0);
        g->wr16(g1, 0);
        g->wr32(g2, 0xffffffffu);
        g->wr32(g3, 0);
    }
    g->wr32(g0, 0);
    return 0;
}
void RTrackStateChange(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 gg, RVcall75 vc)
{
    (void)g;
    if (b != 0x6f696e6b) return;
    uint32_t c1 = V0(vc, p, 0x18);
    C2(f, p, p + 4);
    uint32_t c2 = V0(vc, p, 0x18);
    if ((c1 & 0xff) != (c2 & 0xff)) {
        if ((c2 & 0xff) == 0)
            V0(vc, p, 0x24);
        else
            V0(vc, p, 0x20);
        C0(gg);
    }
}
uint32_t RPopFromEither(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RVcall75 vc)
{
    uint32_t c = V0(vc, p + 0x94, 8), u;
    if (g->rd32(p + 0x78) == 0) {
        u = 0;
        if (g->rd32(p + 0x90) != 0) {
            u = g->rd32(g->rd32(p + 0x88) + 0x14);
            C2(f, p + 0x7c, g->rd32(p + 0x88));
        }
    } else {
        u = g->rd32(g->rd32(p + 0x70) + 0x10);
        C2(gg, p + 100, g->rd32(p + 0x70));
    }
    if ((c & 0xff) != 0) V0(vc, p + 0x94, 0xc);
    return u;
}
uint32_t RDisposeObject(const RGuest70 *g, uint32_t p, uint32_t q, RVcall75 vc)
{
    if (q == 0) {
        g->wr32(p + 0x1c, 0x27a7);
        return 0x27a7;
    }
    if ((V0(vc, q, 0x20) & 0xffff) == 0) {
        V0(vc, q, 4);
        g->wr32(p + 0x1c, 0);
        return 0;
    }
    g->wr32(p + 0x1c, 0x27a8);
    return 0x27a8;
}
void RFirstHandler20(const RGuest70 *g, uint32_t global, int16_t a, int16_t b, uint32_t c, RVcall75 vc)
{
    for (uint32_t u = 0;; u++) {
        uint32_t begin = g->rd32(global);
        if ((uint32_t)((int32_t)(g->rd32(global + 4) - begin) >> 2) <= u) return;
        uint32_t q = g->rd32(begin + u * 4);
        if ((rb(g, q + 4) & 0x20) != 0 && (V2(vc, q, 0x2c, sx(a), sx(b)) & 0xffff) != 0) return;
    }
}
void RSyncFromList(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 get, RCall8 f, RCall8 gg, RCall8 h, RCall8 n,
                   RCall8 m)
{
    uint32_t i = g->rd32(g->rd32(p + 0x74) + (uint32_t)((int32_t)g->rd16(p + 0x54) * 4));
    if (i == 0 || (i = g->rd32(i + 4)) == 0) return;
    uint32_t o = C1(get, global);
    if (o == 0) return;
    uint32_t j = C1(f, g->rd32(o + 8));
    if (j == 0) return;
    uint32_t k = C2(gg, j, i);
    if (k == 0) return;
    C2(h, g->rd32(p + 0x58), 1);
    uint32_t u = C1(n, k);
    C2(m, g->rd32(p + 0x58), u & 0xffff);
}
uint32_t RBuildRows(const RGuest70 *g, uint32_t p, int16_t a, int16_t b, RCall8 f, RCall8 gg, RCall8 h)
{
    uint32_t i = C5(f, p, g->rd32(p + 0x58), p + 0x60, sx(a), 0xc08000);
    g->wr32(p + 0x5c, i);
    if (i != 0) {
        uint32_t off = 0;
        for (int16_t s = 0; s < g->rd16(p + 0x60); s++) {
            C1(gg, off + g->rd32(p + 0x5c));
            off += 0xb8;
        }
    }
    if (b != 0) C1(h, 1);
    return 0;
}
int RCommitDocument(uint32_t q, RCall8 f, RCall8 gg, RCall8 h, RCall8 k, RCall8 m, RCall8 n)
{
    if (q != 0) {
        uint32_t i = q + 4;
        if ((C1(f, i) & 0xff) != 0 && C1(gg, i) == 0) {
            uint32_t j = C1(h, i);
            if (j != 0) return (int)j;
            uint32_t u = C0(m);
            C2(k, u, i);
            C1(n, q);
            return 0;
        }
    }
    return 1;
}
void RRebuildCurrentPage(const RGuest70 *g, uint32_t p, int16_t s, RCall8 f, RVcall75 vc)
{
    uint32_t q = g->rd32(p + 0xd0);
    if (q != 0) {
        V0(vc, q, 4);
        g->wr32(p + 0xd0, 0);
    }
    int32_t i = s;
    int16_t t = (int16_t)V0(vc, g->rd32(p + 0xac), 0x18);
    if (i != t - 1) i = (int16_t)(s + 1);
    q = C3(f, p, (uint32_t)i, 1);
    g->wr32(p + 0xd0, q);
    V0(vc, q, 0x38);
}
void RPickLayoutByDepth(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t d, RCall8 f, RVcall75 vc)
{
    C4(f, p, b, c, d);
    uint16_t u = (uint16_t)g->rd16(p + 0x15c);
    if (u < 3) {
        g->wr16(p + 0x1e2, 0xc80);
        g->wr16(p + 0x1e4, 8);
    } else {
        g->wr16(p + 0x1e2, u < 5 ? 0xc88 : 0xc98);
        g->wr16(p + 0x1e4, 0x10);
    }
    g->wr16(p + 0x1e6, 0);
    g->wr32(p + 0x1e8, 0);
    V0(vc, p, 0x98);
}
void RTrackPointer(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t c, RCall8 fp, RCall8 f, RCall8 gg, RVcall75 vc)
{
    if ((V0(vc, p, 0x78) & 0xffff) != 0) return;
    if ((C1(fp, q) & 0xffff) != 0) {
        g->wr8(q + 0x70, 1);
        C1(f, q);
        C2(gg, c, q + 0xa0);
    }
    if (rb(g, q + 0x70) != 0) {
        V2(vc, p, 0xc4, sx(g->rd16(q + 0xa0)), sx(g->rd16(q + 0xa2)));
        uint32_t i = g->rd32(q + 0xa4);
        g->wr32(p + 0x108, g->rd32(q + 0xa0));
        g->wr32(p + 0x10c, i);
    }
}
int RIsSignatureAt(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h)
{
    uint32_t i, u, n;
    if (p != 0 && (i = C1(f, p)) != 0 && (rb(g, i + 6) & 0x80) != 0 && (u = C1(gg, i)) != 0 && (n = C1(h, p)) != 0 &&
        u < n) {
        uint32_t v = g->rd32(i + u);
        v = (v >> 24) | ((v & 0xff0000) >> 8) | ((v & 0xff00) << 8) | (v << 24);
        return v == 0x74424d50;
    }
    return 0;
}
int RMaxIdPlusOne(const RGuest70 *g, uint32_t global)
{
    uint32_t base = g->rd32(global), i;
    if (base != 0 && (i = g->rd32(base + 0x3c)) != 0) {
        int m = 0;
        do {
            int16_t s = g->rd16(i + 0x38);
            i = g->rd32(i + 0x14);
            int a = s < 0 ? -(int)s : s;
            if ((int16_t)m < a) m = a;
        } while (i != 0);
        return (int16_t)((int16_t)m + 1);
    }
    return 1;
}
void RLinkAfterHead(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 f, RCall8 gg, RCall8 h)
{
    uint32_t i2 = C0(f);
    if (g->rd32(p + 0x10) != 0 || g->rd32(p + 0x14) != 0) C3(gg, sx(g->rd16(p + 0x38)), 0, 0);
    uint32_t i1 = g->rd32(i2 + 0x10);
    g->wr32(p + 0x14, i2);
    g->wr32(p + 0x10, i1);
    if (i1 != 0) g->wr32(i1 + 0x14, p);
    g->wr32(i2 + 0x10, p);
    if (C0(h) == 0) g->wr32(g->rd32(global) + 0x44, p);
}
void RResetTwoVectors(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RVcall75 vc)
{
    uint32_t end = g->rd32(p + 0x14), beg = g->rd32(p + 0x10);
    for (uint32_t it = beg; it != end; it += 0xc)
        C1(f, it);
    g->wr32(p + 0x14, beg);
    end = g->rd32(p + 0x20);
    beg = g->rd32(p + 0x1c);
    for (uint32_t it = beg; it != end; it += 0xc)
        C1(gg, it);
    g->wr32(p + 0x20, beg);
    V0(vc, g->rd32(p + 4), 0x18);
}
void RReplaceBuffer(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 gg, RCall8 h, RCall8 k)
{
    uint32_t i = g->rd32(p + 8);
    if (i == b) return;
    if (i != 0) {
        C1(f, i);
        C1(gg, g->rd32(p + 8));
        g->wr32(p + 8, 0);
    }
    if (b != 0) {
        uint32_t r = p + 0xc, i2 = C4(h, r, 0x20, 0, 0);
        g->wr32(p + 8, i2);
        if (i2 != 0) C5(k, i2, b, r, r, 0);
    }
}
void RFindBusyObject(const RGuest70 *g, uint32_t p, uint32_t g1, uint32_t g2, RVcall75 vc)
{
    uint32_t beg = g->rd32(g1), it = g->rd32(g2);
    if (g->rd16(p) == 0) return;
    while (it != beg) {
        uint32_t q = g->rd32(it - 4);
        uint32_t c = V0(vc, q, 0x14);
        it -= 4;
        if ((c & 0xff) != 0) {
            V0(vc, q, 0xc);
            return;
        }
    }
}
int RGuardedLocked(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t e, uint32_t f6, RCall8 f, RCall8 gg, RCall8 h,
                   RCall8 k, RVcall75 vc)
{
    (void)g;
    if (b != 0 && b != 0xfa01) return (int)C0(f);
    uint32_t o = p + 0x128;
    uint32_t c = V0(vc, o, 8);
    C1(gg, p);
    int i = (int)C3(h, p, e, f6);
    if (i == 0) i = (int)C1(k, p);
    if ((c & 0xff) != 0) V0(vc, o, 0xc);
    return i;
}
int RLockedTransfer(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t d, uint32_t e, RCall8 f, RCall8 gg, RCall8 h,
                    RCall8 m, RCall8 n, RVcall75 vc)
{
    (void)g;
    uint32_t o = p + 0x128;
    uint32_t c = V0(vc, o, 8);
    uint32_t i3 = C2(f, p, 0), i4 = C2(gg, p, 0);
    int r = (int)C5(h, i4, b, d, 0, e);
    uint32_t u = C1(m, i4 + 0x5c);
    if (r == 0) C2(n, i3 + 0x5c, u);
    if ((c & 0xff) != 0) V0(vc, o, 0xc);
    return r;
}
