#include "RLeaf95.h"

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
/* table entry s of the table whose header word is at word (i + 0x1c); 0 when s is out of range */
static uint32_t tabEntry(const RGuest70 *g, uint32_t i, int16_t s)
{
    uint32_t tbl = g->rd32(i + 0x1c);
    if (s <= g->rd16(tbl) && 0 < s) return g->rd32(g->rd32(tbl + 4) - 4 + (uint32_t)((int32_t)s * 8));
    return 0;
}

void RGuardedModeSwitch(const RGuest70 *g, uint32_t p, int16_t b, RCall8 f1, RCall8 f2, RVcall75 vc)
{
    if (g->rd32(p + 0x44) != 0 && (V0(vc, p, 0x44) & 0xffff) != 0) {
        V1(vc, p, 0x138, sx(b));
        if (b != 0)
            C0(f1);
        else
            C0(f2);
    }
}
uint32_t RClearFlagOrError(const RGuest70 *g, uint32_t q, uint32_t global, RCall8 get)
{
    uint32_t i = C0(get);
    if (rb(g, i + 0xd9) == 0) {
        g->wr32(q + 0x1c, 0);
        g->wr32(q + 0x10, g->rd32(q + 0x10) & 0xfffffffd);
        g->wr32(global, 0);
        return 0;
    }
    g->wr32(global, 0x21);
    return 0x21;
}
void RCopyTenAndNotify(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t c, RCall8 f1, RCall8 f2, RCall8 f3)
{
    for (uint32_t k = 0; k < 10; k++)
        g->wr32(p + 0x44 + k * 4, g->rd32(q + k * 4));
    C3(f1, p + 8, q, 0);
    C3(f2, p + 8, q, 0);
    C3(f1, p + 0x24, q, c);
    C0(f3);
}
void RSyncFlagsThenSlot(const RGuest70 *g, uint32_t p, uint16_t b, uint32_t global, RCall8 f, RCall8 get, RVcall75 vc)
{
    C2(f, p, b);
    g->wr16(p + 0x58, g->rd16(p + 0x54) != 0);
    g->wr16(p + 0x56, 0);
    C1(get, global);
    V0(vc, p, 0x140);
}
void RPickAndApply(const RGuest70 *g, uint32_t p, int16_t s, RCall8 f, RCall8 get, RCall8 gg)
{
    C2(f, p + 0x48, sx(s));
    int32_t n = (int32_t)C0(get);
    if (2 < n && s != 0 && g->rd32(p + 0x52c) != 0 && g->rd32(p + 0x528) != 0) {
        if (g->rd16(p + 0x530) == 0x1975)
            C1(gg, g->rd32(p + 0x52c));
        else
            C1(gg, g->rd32(p + 0x528));
        C0(gg);
    }
}
void RCleanupOrInit(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h, RVcall75 vc)
{
    uint32_t q = g->rd32(p + 0x130);
    if (q == 0) {
        if (g->rd32(p + 300) != 0 && g->rd16(g->rd32(p + 300) + 0xc) == 0) C0(f);
    } else if (g->rd16(q + 0xc) == 0) {
        V0(vc, q, 4);
        g->wr32(p + 0x130, 0);
        C0(h);
    }
}
void RHitTestUpdate(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 get, RVcall75 vc)
{
    uint32_t u = C1(get, global);
    uint32_t i = g->rd32(p + 0x198);
    int16_t x = (int16_t)u, y = (int16_t)(u >> 16);
    int16_t s;
    if (x < g->rd16(i + 0xa0) || g->rd16(i + 0xa4) <= x || y < g->rd16(i + 0xa2) || g->rd16(i + 0xa6) <= y)
        s = (int16_t)V1(vc, p, 0x7c, sx(g->rd16(p + 0x50)));
    else
        s = (int16_t)V1(vc, p, 0x74, u);
    g->wr32(p + 0x54, sx(s));
}
void RConditionalApply(const RGuest70 *g, uint32_t a, int16_t s, RCall8 f, RCall8 get, RCall8 gg, RCall8 h, RCall8 k)
{
    if (s == 0) {
        C0(f);
        return;
    }
    if (2 < (int32_t)C0(get)) {
        uint32_t i = C1(gg, a);
        if (i != 0 && g->rd32(i + 0x48) != 0) {
            C1(h, g->rd32(i + 0x48));
            C0(k);
        }
    }
}
uint32_t RDeleteKeyHandler(const RGuest70 *g, uint32_t p, uint32_t key, int dotToo, uint32_t global, RCall8 get,
                           RCall8 f, RCall8 gg, RCall8 h)
{
    uint32_t i;
    int match = dotToo ? ((key & 0xff) == 8 || (key & 0xff) == '.') : (key == 8 || key == 0x7f);
    if (match && g->rd16(p + 200) == 0x571c && g->rd16(p + 0xd2) != 0 && (i = g->rd32(p + 0xcc)) != 0 &&
        (g->rd16(i + 0x6c) == 0 || g->rd16(i + 0x6e) == 0)) {
        C3(f, C1(get, global), p + 0x88, p + 0x34);
        C2(gg, p, 1);
        C1(h, p);
        return 1;
    }
    return 0;
}
void RSelectRadio(const RGuest70 *g, uint32_t p, uint32_t n, uint32_t strBase, RCall8 f, RVcall75 vc)
{
    for (uint32_t k = 0; k < n; k++)
        C3(f, k * 0xb8 + g->rd32(p + 0x54), strBase + (g->rd16(p + 0x3d4) == (int16_t)k ? 3u : 0u), 1);
    V0(vc, p, 0x40);
}
void RLoadFromRecord(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f)
{
    uint32_t x = g->rd32(q + 8);
    g->wr16(p + 0xc, (int16_t)C1(f, x));
    uint16_t u = 0;
    if (g->rd16(x + 0x2a4) != 0) {
        int16_t s = (int16_t)C1(f, g->rd32(q + 8));
        u = (s == 0) ? 1 : 0;
    }
    g->wr16(p + 0xe, (int16_t)u);
    g->wr16(p + 0x10, g->rd16(g->rd32(q + 8) + 0x2a6));
    g->wr16(p + 0x12, g->rd16(g->rd32(q + 8) + 0x2a8));
}
void RSwapWithRecord(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f, RCall8 gg)
{
    if (q == 0) return;
    int16_t v = (int16_t)C1(f, g->rd32(q + 8));
    C2(gg, q, ux(g, p + 0xc));
    g->wr16(p + 0xc, v);
    static const uint32_t off[3][2] = {{0x2a4, 0xe}, {0x2a6, 0x10}, {0x2a8, 0x12}};
    for (int k = 0; k < 3; k++) {
        uint32_t x = g->rd32(q + 8) + off[k][0];
        int16_t t = g->rd16(x);
        g->wr16(x, g->rd16(p + off[k][1]));
        g->wr16(p + off[k][1], t);
    }
}
void RCloseRetry(const RGuest70 *g, uint32_t p, RCall8 closef, RCall8 errnof, RCall8 f, RCall8 h, RVcall75 vc)
{
    if ((V0(vc, p, 0x18) & 0xff) != 0) {
        for (;;) {
            if (C1(closef, g->rd32(p + 4)) == 0) break;
            if (C0(errnof) != 4) {
                C0(f);
                break;
            }
        }
    }
    C0(h);
}
uint32_t RSlotFromTable(const RGuest70 *g, int16_t s, uint32_t slot, RCall8 f, RCall8 get, RVcall75 vc)
{
    C1(f, 0);
    uint32_t q = tabEntry(g, C0(get), s);
    if (q != 0) return V0(vc, q, slot);
    C1(f, 0x2a73);
    return 0;
}
void RCopyBitsOrTable(const RGuest70 *g, int16_t s, uint32_t b, uint32_t r1, uint32_t r2, uint32_t e, uint16_t f6,
                      RCall8 f, RCall8 get, RCall8 h, RCall8 err)
{
    if ((int)g->rd16(r1 + 4) - g->rd16(r1) == (int)g->rd16(r2 + 4) - g->rd16(r2) &&
        (int)g->rd16(r1 + 6) - g->rd16(r1 + 2) == (int)g->rd16(r2 + 6) - g->rd16(r2 + 2) && (f6 & 0x30) == 0) {
        C0(f);
        return;
    }
    uint32_t q = tabEntry(g, C0(get), s);
    if (q != 0) C5(h, q, b, r1, r2, e);
    C0(err);
}
uint32_t RMapPop(const RGuest70 *g, uint32_t global, uint32_t b, RCall8 f, RCall8 gg)
{
    uint32_t m = g->rd32(global), n = (b >> 16) + 1;
    uint32_t q = C2(f, m, n);
    if (g->rd32(m + 8) == q) q = 0;
    uint32_t r = g->rd32(q);
    if (r != 0) C2(gg, m, n);
    return r;
}
uint32_t RTakeOrError(const RGuest70 *g, RCall8 get)
{
    uint32_t i = C0(get);
    if (g->rd32(i + 0x40) == 0) {
        i = C0(get);
        g->wr32(i + 0x50, 0x2711);
        return 0;
    }
    i = C0(get);
    g->wr32(i + 0x50, 0);
    i = C0(get);
    return g->rd32(i + 0x40);
}
uint32_t RCheckAndSlot20(const RGuest70 *g, uint32_t g1, uint32_t g2, uint32_t g3, RCall8 f, RVcall75 vc)
{
    uint32_t q = C0(f);
    if (g->rd16(g1) == 0 || g->rd32(g2) != g->rd32(q + 4)) {
        g->wr32(g3, 5);
        return 5;
    }
    if (g->rd32(q + 0x108) != 0) V0(vc, q, 0x20);
    g->wr32(g3, 0);
    return 0;
}
void RApplyEntry(const RGuest70 *g, uint32_t p, uint32_t b, int32_t c, RVcall75 vc20, RVcall8 vc24)
{
    if (c == -1) return;
    uint32_t i = 0;
    if (g->rd32(b + 0x24) != 0) i = g->rd32(b + 0x24) + (uint32_t)c * 0x24;
    V2(vc20, p, 0x20, b, g->rd32(i + 8));
    uint32_t r = g->rd32(i + 0x18);
    if (r != 0)
        vc24(p, 0x24, g->rd32(r), g->rd32(r + 4), g->rd32(r + 8), g->rd32(r + 12), g->rd32(r + 16), g->rd32(r + 20));
}
void RGuardedOwnerCalls(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 get, RVcall75 vc)
{
    uint32_t q = g->rd32(p + 0x1d0);
    if (q == 0) return;
    if (g->rd16(q + 0xc) != 0) V0(vc, q, 0x18);
    uint32_t i = C1(get, global);
    if (i != 0 && g->rd16(i + 4) != 0) V0(vc, g->rd32(p + 0x1d0), 0x14);
}
void RShiftRows(const RGuest70 *g, uint32_t p, int16_t s, uint32_t global, RCall8 get, RCall8 f, RCall8 h)
{
    uint32_t u = C1(get, global);
    int32_t k = 0;
    uint32_t count = (uint32_t)((int32_t)(g->rd32(p + 0x24c) - g->rd32(p + 0x248)) >> 2);
    for (uint32_t t = (uint32_t)(int32_t)(int16_t)(s + 1); t < count + 1; t++) {
        uint32_t i = C2(f, u, (uint32_t)(k + (int16_t)(s + 1)));
        if (g->rd16(i + 0x10) != -1) C3(h, i, sx((int16_t)(s + (int16_t)k)), 1);
        k++;
    }
}
void RScrollToRow(const RGuest70 *g, uint32_t p, int16_t s, RVcall75 vc)
{
    int16_t v = g->rd16(p + 0x68);
    if (s <= v) v = s;
    g->wr16(p + 0x6c, 0);
    while ((int)g->rd16(p + 0x6a) + (int)g->rd16(p + 0x6c) <= (int)v)
        g->wr16(p + 0x6c, (int16_t)(g->rd16(p + 0x6c) + g->rd16(p + 0x20c)));
    if (g->rd16(p + 0x22e) != 0) V0(vc, p, 0xa4);
    V0(vc, p, 0x24);
}
void RResetRows(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h, RCall8 m)
{
    C1(f, g->rd32(p + 500));
    int16_t t = (int16_t)C2(gg, g->rd32(p + 500), g->rd32(p + 0x200));
    int32_t n = t;
    for (int16_t k = 0; k < g->rd16(p + 0x6a); k++) {
        uint32_t i = C2(h, g->rd32(p + 500), (uint32_t)n);
        if (i != 0) C1(m, i);
        n++;
    }
    g->wr16(p + 0x230, 0);
    g->wr16(p + 0x22a, 1);
}
void RChoosePanel(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h, RVcall75 vc)
{
    if (g->rd32(p + 0x870) == 0) return;
    int16_t s = (int16_t)V1(vc, p, 0x38, 0x426a);
    if (0 < s && s < (int16_t)g->rd32(p + 0x90)) {
        int16_t t = g->rd16((uint32_t)((int32_t)s * 0xb8) + 0x84 + g->rd32(p + 0x8c));
        if (t == 1 || t == 3)
            C1(f, g->rd32(p + 0x870));
        else
            C1(gg, g->rd32(p + 0x870));
    }
    C0(h);
}
void RUpdateVisibility(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 gg, RCall8 h, RCall8 k)
{
    uint32_t i = g->rd32(p + 0xcc);
    if ((C1(f, p) & 0xffff) != 0) {
        if (g->rd16(i + 0x70) != 0) {
            g->wr8(p + 0x70, 1);
            C1(gg, p);
        }
        C2(h, b, p + 0xa0);
    }
    if (rb(g, p + 0x70) != 0 && g->rd16(i + 0x70) == 0) C0(k);
}
uint32_t RLoadStringResource(const RGuest70 *g, uint32_t p, int16_t s, RCall8 f, RCall8 gg, RVcall75 vc)
{
    V0(vc, p, 0x28);
    uint32_t i = vc(p, 0x1c, p + 0x10c, 0x5354524c, sx(s), 0, 0);
    g->wr32(p + 0x108, i);
    uint32_t ok = 1;
    if (i != 0) {
        uint32_t m = C1(f, i);
        ok = (m == 0);
        if (!ok) g->wr16(p + 0x104, rb(g, m));
        C1(gg, g->rd32(p + 0x108));
    }
    return ok;
}
void RRemoveFromVector(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f, RVcall75 vc)
{
    uint32_t v = g->rd32(p + 0x28);
    int32_t i = 0;
    for (;;) {
        if ((int16_t)((g->rd32(p + 0x2c) - v) >> 2) <= (int16_t)i) return;
        if (q != 0 && g->rd32(v + (uint32_t)i * 4) == q) break;
        i++;
    }
    C2(f, p + 0x28, v + (uint32_t)(int32_t)(int16_t)i * 4);
    V0(vc, q, 4);
}
void RCopyRecordFields(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t global)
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
    g->wr32(p + 0x40, g->rd32(q + 0x40));
    g->wr32(p + 0x4c, g->rd32(q + 0x4c));
    uint32_t u = g->rd32(global + 4);
    g->wr32(p + 0x50, g->rd32(global));
    g->wr32(p + 0x54, u);
}
void RReleaseDocument(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h)
{
    if (C1(f, 1) == 0) return;
    uint32_t u = g->rd32(p + 0x3c);
    uint32_t u3 = C1(f, 1);
    C2(gg, u3, u);
    if (g->rd32(p + 0x40) != 0 && g->rd16(p + 0x4a) != 0) {
        C1(h, g->rd32(p + 0x40));
        g->wr16(p + 0x4a, 0);
    }
    g->wr16(p + 0x16, 0);
    g->wr16(p + 0x48, 1);
}
uint32_t RDrainHandleAt400(const RGuest70 *g, uint32_t p, RCall8 f1, RCall8 f2, RCall8 f3, RCall8 f4)
{
    if (g->rd32(p + 0x400) == 0 || (C1(f1, g->rd32(p + 0x400)) & 0xffff) == 0) return 0;
    while ((C1(f2, g->rd32(p + 0x400)) & 0xffff) != 0)
        C1(f3, g->rd32(p + 0x400));
    C1(f4, g->rd32(p + 0x400));
    g->wr32(p + 0x400, 0);
    g->wr16(p + 0x404, 0);
    return 1;
}
int RTryPlay(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 gg, RCall8 h, RVcall75 vc)
{
    int i;
    if (g->rd16(p + 0x170) < 0) return 1;
    if (g->rd32(p + 0x150) != 0 || (i = (int)C1(f, p)) == 0) {
        uint32_t u = C2(gg, g->rd32(p + 0xac), sx(g->rd16(p + 0x170)));
        i = (int)V2(vc, g->rd32(p + 0x150), 0x44, u, b);
        if (i == 0) return 0;
    }
    C1(h, p);
    return i;
}
uint32_t RTestPanelHandle(const RGuest70 *g, uint32_t a, uint32_t g1, uint32_t g2, RCall8 get, RCall8 f, RCall8 gg,
                          RCall8 h)
{
    if (g->rd16(g->rd32(g1) + 0x84) == 0) {
        uint32_t u = C1(get, g2);
        if ((C1(f, u) & 0xffff) == 0) {
            uint32_t i = C1(gg, a);
            if (i != 0 && g->rd32(i + 0x48) != 0) return (C1(h, g->rd32(i + 0x48)) & 0xffff) != 0;
            return 0;
        }
    }
    return 0;
}
void RReleasePair(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RVcall75 vc)
{
    uint32_t q = g->rd32(p + 0xc4);
    if (q != 0) {
        V0(vc, q, 4);
        g->wr32(p + 0xc4, 0);
    }
    q = g->rd32(p + 0xc0);
    if (q != 0) {
        V0(vc, q, 4);
        g->wr32(p + 0xc0, 0);
    }
    C2(f, g->rd32(p + 0xb0), 0xffffffff);
    C2(gg, g->rd32(p + 0xb0), 0xffffffff);
    V2(vc, g->rd32(p + 0xac), 0x4c, 0xffffffff, 0xffffffff);
    V2(vc, g->rd32(p + 0xac), 0x50, 0xffffffff, 0xffffffff);
}
void RRecenterRect(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t d, RCall8 f)
{
    C4(f, p, b, c, d);
    int16_t y = (int16_t)(b >> 16), x = (int16_t)b;
    int16_t sy = (int16_t)(y - (int16_t)(((int)g->rd16(p + 0x66) + (int)g->rd16(p + 0x6a)) / 2));
    int16_t sxx = (int16_t)(x - (int16_t)(((int)g->rd16(p + 100) + (int)g->rd16(p + 0x68)) / 2));
    g->wr16(p + 100, (int16_t)(sxx + g->rd16(p + 100)));
    g->wr16(p + 0x68, (int16_t)(g->rd16(p + 0x68) + sxx));
    g->wr16(p + 0x66, (int16_t)(g->rd16(p + 0x66) + sy));
    g->wr16(p + 0x6a, (int16_t)(g->rd16(p + 0x6a) + sy));
    g->wr16(p + 0x20, x);
    g->wr16(p + 0x22, y);
    g->wr32(p + 0xf4, 0);
}
void RCopyFiveAndForward(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t q, RCall8 f, RVcall75 vc)
{
    for (uint32_t k = 0; k < 5; k++)
        g->wr32(p + 0x44 + k * 4, g->rd32(q + k * 4));
    C4(f, p, b, c, q);
    uint32_t o = g->rd32(p + 0x114);
    if (o != 0) {
        V2(vc, o, 0x20, b, c);
        V0(vc, p, 0x94);
    }
}
void RDestroyOwned95(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h, RCall8 k, RCall8 m)
{
    uint32_t end = g->rd32(p + 0x18);
    for (uint32_t it = g->rd32(p + 0x14); it != end; it += 4)
        C3(f, g->rd32(it), 0, 1);
    C1(gg, p + 0x20);
    if (g->rd32(p + 0x10) != 0) {
        uint32_t w = g->rd32(p + 0x10) + 0x16;
        g->wr16(w, (int16_t)(g->rd16(w) - 1));
    }
    C1(h, p + 0x20);
    C1(k, p + 0x14);
    C0(m);
}
uint32_t RFindNameInRing(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 get, RCall8 cmp)
{
    uint32_t q = g->rd32(p + 0x18);
    for (;;) {
        if (q == p + 0x18) return 0;
        uint32_t s1 = C1(get, g->rd32(q + 8));
        uint32_t s2 = C1(get, b);
        if (C2(cmp, s2, s1) == 0) break;
        q = g->rd32(q);
    }
    return g->rd32(q + 8);
}
void RCallSixteen(RCall8 f)
{
    for (uint32_t k = 0; k < 16; k++)
        C1(f, k);
}
uint32_t RAddRangeChecked(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t c, uint32_t d, uint32_t e, uint32_t g1,
                          uint32_t g2, RCall8 f)
{
    uint32_t i;
    if (p == 0 || g->rd32(q) == 0 || g->rd32(q + 8) == 0 || (i = g->rd32(q + 0xc)) == 0) return 1;
    uint32_t n = (uint32_t)((int32_t)(g->rd32(p + 4) - g->rd32(p)) >> 2);
    if (n * 0xaaaaaaabu - g->rd32(g1) == 0 || g->rd32(g2) < i + g->rd32(p + 0xc)) return 6;
    f(p, g->rd32(q), c, g->rd32(q + 8), i, d, e, 0);
    return 0;
}
void RRefreshAllItems(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h, RCall8 m, RCall8 k)
{
    C1(f, p);
    int32_t n = (int32_t)C1(gg, p + 0x50);
    for (int32_t i = 0; i < n; i++)
        C2(k, C2(h, p, (uint32_t)i), 0);
    n = (int32_t)C1(gg, p + 0x3c);
    for (int32_t i = 0; i < n; i++)
        C2(k, C2(m, p, (uint32_t)i), 0);
    g->wr8(p + 0xe4, 1);
}
void RDetachFromParent(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RVcall75 vc)
{
    C1(f, vbase(g, p));
    uint32_t b = vbase(g, p);
    if ((V0(vc, b, 0x94) & 0xff) != 0) {
        b = vbase(g, p);
        V0(vc, b, 0x90);
    }
    b = vbase(g, p);
    if ((V0(vc, b, 0x88) & 0xff) != 0 && g->rd32(p + 0xc) != 0) C2(gg, g->rd32(p + 0xc), p);
    g->wr32(p + 0xc, 0);
}
void RResetFlagsThenUnlock(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RVcall75 vc)
{
    uint32_t w = p + g->rd32(g->rd32(p) - 0xc) + 0xb8;
    uint32_t c = V0(vc, w, 8);
    g->wr8(p + 0xf9, 0);
    C1(f, vbase(g, p));
    if (rb(g, p + 0xfa) != 0) C1(gg, g->rd32(p + 0x1c));
    if ((c & 0xff) != 0) V0(vc, w, 0xc);
}
void RReleaseRef95(const RGuest70 *g, uint32_t p, RVcall75 vc)
{
    uint32_t n = g->rd32(p + 0x5c) - 1;
    g->wr32(p + 0x5c, n);
    if (n != 0xffffffffu) return;
    uint32_t fl = g->rd32(p + 0x60);
    if ((fl & 1) != 0 && (fl & 2) != 0)
        V0(vc, p, 0x60);
    else
        V0(vc, p, 0x54);
}
uint32_t RCurrentTableCall(const RGuest70 *g, uint32_t a, RCall8 f, RCall8 get, RCall8 gg)
{
    C1(f, 0);
    int16_t s = g->rd16(C0(get) + 0x18);
    uint32_t i = C0(get);
    uint32_t tbl = g->rd32(i + 0x1c), q = 0;
    if (!(g->rd16(tbl) < s || s < 1 || (q = g->rd32(g->rd32(tbl + 4) - 4 + (uint32_t)((int32_t)s * 8))) == 0))
        return C2(gg, q, a) & 0xffff;
    C1(f, 0x2a73);
    return 0xffff;
}
void RDrainQueue(const RGuest70 *g, RCall8 f, RCall8 get, RCall8 gg, RCall8 h)
{
    if (g->rd16(C0(get) + 0x54) == 0) return;
    C1(f, 0);
    while (g->rd32(C0(get) + 100) != 0)
        C1(gg, g->rd32(C0(get) + 100));
    C1(h, C0(get));
}
uint32_t RCopyRectOrError(const RGuest70 *g, uint32_t a, uint32_t b, RCall8 f, RCall8 gg, RCall8 get)
{
    uint32_t i, j;
    if (a != 0 && (i = C1(f, a)) != 0 && b != 0 && (j = C1(f, b)) != 0) {
        C2(gg, i + 4, j + 4);
        g->wr32(i + 0x10, g->rd32(i + 4));
        g->wr32(i + 0x14, g->rd32(i + 8));
        g->wr16(i + 0xe, 1);
        g->wr32(C0(get), 0);
        return 0;
    }
    g->wr32(C0(get), 0x2937);
    return 0x2937;
}
uint32_t RFillBuffer(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, RVcall75 vc)
{
    if (g->rd16(p + 0x14) != 0) {
        g->wr32(p + 4, 0);
        uint32_t i = vc(p, 0x10, g->rd32(p + 0x10), 1, p + 0x16, 0, 0);
        if (i == 0) g->wr16(p + 0x14, 0);
        if (g->rd32(p + 4) != 0) return g->rd32(p + 4);
    }
    uint32_t i = vc(p, 0x10, g->rd32(p + 8), b, c, 0, 0);
    if (i == 0) g->wr32(p + 8, g->rd32(p + 8) + b);
    return g->rd32(p + 4);
}
uint32_t RFindNamedEntry(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 get, RCall8 cmp, RCall8 f)
{
    uint32_t i = g->rd32(g->rd32(p + 0x14) + 0x44);
    for (;;) {
        if (i == 0) return 7;
        uint32_t s = C1(get, i + 0x1c);
        if (C2(cmp, s, b) == 0) break;
        i = g->rd32(i + 0x14);
    }
    return C0(f);
}
uint32_t RDispatchEntryKind(const RGuest70 *g, uint32_t p, uint32_t q, RVcall75 vc)
{
    uint32_t k = g->rd32(q + 0x20);
    if (k == 4) {
        uint32_t u = g->rd32(g->rd32(q + 0x10) + 0x3c);
        if ((rb(g, p + 8) & 4) == 0)
            vc(p, 0x5c, g->rd32(q + 0x10) + 0x28, u + ux(g, u + 4), u + ux(g, u), ux(g, u + 2) + u, 0);
        else
            V1(vc, p, 0x58, ux(g, u + 4) + u);
    } else if (k == 6) {
        V1(vc, p, 0x60, g->rd32(g->rd32(q + 0x10) + 0x2c));
    }
    return 0;
}
uint32_t RCompareFlagged(const RGuest70 *g, uint32_t a, uint32_t b, uint32_t mask)
{
    uint8_t m = rb(g, mask);
    uint32_t r;
    if ((rb(g, a + 7) & m) == 0) {
        if ((m & rb(g, b + 7)) != 0) return 0xffffffffu;
        r = g->rd32(a) != g->rd32(b);
        if (g->rd32(a) < g->rd32(b)) return 0xffffffffu;
    } else {
        r = (m & rb(g, b + 7)) == 0;
    }
    return r;
}
uint32_t RSetCurrentItem(const RGuest70 *g, uint32_t p, uint32_t q, uint16_t c, RCall8 f, RCall8 gg, RVcall75 vc)
{
    uint32_t u;
    if (q == 0) {
        g->wr32(p + 0xfc, 0);
        u = 0;
    } else {
        if (g->rd32(q + 0x48) == 0) return 1;
        g->wr32(p + 0xfc, q);
        u = g->rd32(q + 0x48);
    }
    C1(f, u);
    g->wr16(p + 0x14a, (int16_t)c);
    V1(vc, p, 0x20, q);
    C1(gg, p + 0x118);
    return 0;
}
uint32_t RSetupBothLists(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h)
{
    uint32_t a = p + 8, r = C4(f, a, g->rd32(p + 0xc), 0, 0);
    if (r == 0) {
        uint32_t b = p + 0xe8;
        r = C4(f, b, g->rd32(p + 0xec), 0, 0);
        if (r == 0) {
            r = C2(gg, p, 1);
            C2(h, a, 1);
            C2(h, a, ux(g, p + 0x1c));
            C2(h, b, 1);
            C2(h, b, ux(g, p + 0xfc));
        }
    }
    return r;
}
uint32_t RBeginTransfer(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, RCall8 f, RCall8 gg)
{
    if (g->rd32(p + 0x70) == 0) {
        uint32_t i = C1(f, p);
        g->wr32(p + 0x70, i);
        if (i != 0) {
            g->wr32(p + 0x74, g->rd32(p + 8));
            g->wr32(p + 0x78, b);
            g->wr32(p + 4, 0);
            g->wr32(p + 8, 0);
            if (c != 0) C2(gg, p + 0x7c, c);
            return C1(f, p) == 0;
        }
    }
    return 1;
}
void RClearVectorWith(const RGuest70 *g, uint32_t p, uint32_t cb, RCall8 f, RCall8 gg, RVcall75 vc)
{
    uint32_t q = g->rd32(p + 0x250);
    if (q != 0) {
        V0(vc, q, 4);
        g->wr32(p + 0x250, 0);
    }
    C4(f, g->rd32(p + 0x254), g->rd32(p + 600), cb, 0);
    uint32_t end = g->rd32(p + 600), begin = g->rd32(p + 0x254);
    for (uint32_t it = begin; it != end; it += 4)
        C1(gg, it);
    g->wr32(p + 600, begin);
}
