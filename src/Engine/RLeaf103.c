#include "RLeaf103.h"

#define C0(f)                   (f)(0, 0, 0, 0, 0, 0, 0, 0)
#define C1(f, a)                (f)((a), 0, 0, 0, 0, 0, 0, 0)
#define C2(f, a, b)             (f)((a), (b), 0, 0, 0, 0, 0, 0)
#define C3(f, a, b, c)          (f)((a), (b), (c), 0, 0, 0, 0, 0)
#define C4(f, a, b, c, d)       (f)((a), (b), (c), (d), 0, 0, 0, 0)
#define C6(f, a, b, c, d, e, h) (f)((a), (b), (c), (d), (e), (h), 0, 0)
#define V0(vc, s, sl)           (vc)((s), (sl), 0, 0, 0, 0, 0)
#define V1(vc, s, sl, a)        (vc)((s), (sl), (a), 0, 0, 0, 0)
#define V2(vc, s, sl, a, b)     (vc)((s), (sl), (a), (b), 0, 0, 0)
static uint32_t sx(int16_t s)
{
    return (uint32_t)(int32_t)s;
}
static uint8_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}
static uint32_t vbase(const RGuest70 *g, uint32_t o)
{
    return o + g->rd32(g->rd32(o) - 0xc);
}
static uint16_t bs16(uint16_t v)
{
    return (uint16_t)(v << 8 | v >> 8);
}
static uint32_t bs32(uint32_t v)
{
    return v >> 24 | (v & 0xff0000) >> 8 | (v & 0xff00) << 8 | v << 24;
}

void RShowRowsFrom(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 gg, RCall8 k)
{
    if (b == 0) b = g->rd32(p + 0x200);
    int32_t n = (int16_t)C2(f, g->rd32(p + 500), b);
    for (int16_t s = 0; s < g->rd16(p + 0x6a); s++) {
        uint32_t u = C2(gg, g->rd32(p + 500), (uint32_t)n);
        if (u != 0) C1(k, u);
        n++;
    }
}

uint8_t RAdvanceUntil(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t d, uint32_t out, RVcall75 vc)
{
    g->wr8(out, (uint8_t)V0(vc, p, 8));
    for (;;) {
        if (g->rd32(p + 0x54) == b) break;
        if ((uint8_t)V2(vc, p, 0x1c, c, d) != 0) break;
    }
    if (rb(g, out) != 0 && b != g->rd32(p + 0x54)) {
        V0(vc, p, 0xc);
        g->wr8(out, 0);
    }
    return rb(g, out);
}

void RDtorQueue(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h, RCall8 k, RCall8 m, RCall8 n, RCall8 q,
                RCall8 tail)
{
    g->wr32(p, 0x34b8a8);
    C2(f, p, 0);
    if (g->rd32(p + 0x3c) != 0) {
        while ((int16_t)C1(h, g->rd32(p + 0x3c)) != 0)
            C1(gg, g->rd32(p + 0x3c));
        C1(k, g->rd32(p + 0x3c));
        g->wr32(p + 0x3c, 0);
    }
    if (g->rd32(p + 0x40) != 0) {
        C1(m, g->rd32(p + 0x40));
        g->wr32(p + 0x40, 0);
    }
    C1(n, p + 0x4c);
    C1(q, p);
    C0(tail);
}

uint32_t RReadSwappedPair(const RGuest70 *g, uint32_t appAddr, int16_t s, uint32_t o1, uint32_t o2, RCall8 f)
{
    uint32_t base = g->rd32(appAddr);
    int16_t t = (int16_t)C1(f, 20000);
    uint32_t i = g->rd32(base + 0x104 + (uint32_t)((int32_t)t * 4));
    if (i != 0) {
        uint32_t q = i + g->rd32(i + 4 + (uint32_t)((int32_t)s * 4));
        g->wr16(o1, (int16_t)bs16((uint16_t)g->rd16(q)));
        g->wr16(o2, (int16_t)bs16((uint16_t)g->rd16(q + 2)));
    }
    return i != 0;
}

static void chunkHeader(const RGuest70 *g, uint32_t p, int16_t b)
{
    g->wr16(p + 4, b);
    g->wr32(p + 8, 0);
    g->wr32(p + 0xc, 0);
    g->wr32(p + 0x10, 0);
    g->wr16(p + 0x14, 0);
    g->wr16(p + 0x16, 0);
    g->wr16(p + 0x18, 0);
    g->wr32(p + 0x1c, 0);
    g->wr32(p + 0x20, 0);
    g->wr32(p + 0x24, 0);
}
void RInitChunkShared(const RGuest70 *g, uint32_t p, uint32_t c)
{
    chunkHeader(g, p, 6);
    g->wr32(p, 0x363fe8);
    uint32_t q = g->rd32(c + 0x28);
    g->wr32(p + 0x28, q);
    g->wr16(q + 0x20, (int16_t)(g->rd16(q + 0x20) + 1));
}
void RInitChunkKind(const RGuest70 *g, uint32_t p, int16_t b)
{
    chunkHeader(g, p, b);
    g->wr32(p, 0x363e68);
    uint32_t u = 3;
    if (b != 0x20) {
        u = 2;
        if (b != 0x16) u = b == 2;
    }
    g->wr32(p + 0x38, u);
    g->wr32(p + 0x3c, 0);
    g->wr32(p + 0x40, 0);
}
void RInitChunkSized(const RGuest70 *g, uint32_t p, int16_t b, RCall8 f)
{
    chunkHeader(g, p, b);
    g->wr32(p, 0x363ea8);
    C1(f, p + 0x30);
    uint32_t u = 2;
    if (b != 0x30) u = b == 10;
    g->wr32(p + 0x28, u);
    g->wr16(p + 0x2c, 0);
    g->wr32(p + 0x40, 0);
    g->wr32(p + 0x44, 0);
    g->wr32(p + 0x48, 0);
}

uint32_t RMatchStatusOr(const RGuest70 *g, uint32_t p, uint32_t o1, uint32_t o2, int32_t b, uint32_t c, uint32_t d,
                        RCall8 f, RCall8 fb, RVcall75 vc)
{
    int32_t i = (int32_t)C2(f, vbase(g, p), 4);
    if (i == b) {
        g->wr32(o1, V0(vc, p, 0x5c));
        g->wr32(o2, 0);
        return 1;
    }
    return C6(fb, p, o1, o2, (uint32_t)b, c, d);
}

uint32_t RMakeHandle(const RGuest70 *g, uint32_t out, uint32_t src, uint32_t n, RCall8 f, RCall8 lock, RCall8 err,
                     RCall8 unlock, RCall8 freef, RCall8 movef)
{
    g->wr32(out, 0);
    uint32_t h = C1(f, n);
    if (h == 0) return C0(err);
    uint32_t m = C1(lock, h);
    if (m == 0) {
        uint32_t e = C0(err);
        C1(freef, h);
        return e;
    }
    C3(movef, m, src, n);
    C1(unlock, h);
    g->wr32(out, h);
    return 0;
}

void RPickDispatch(uint32_t p, int16_t b, RVcall75 vc)
{
    if (b == 7) {
        V0(vc, p, 0xa4);
        V0(vc, p, 0x114);
    } else {
        V0(vc, p, 0xa8);
        V0(vc, p, 0x118);
    }
}

void RMoveItems(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f, RCall8 gg, RCall8 h)
{
    if (g->rd32(p + 0x50) != g->rd32(p + 0x54)) {
        C1(f, q);
        if (g->rd32(p + 0x5c) != 0) g->wr32(p + 0x5c, 0);
        C2(gg, q, (uint32_t)(((int32_t)g->rd32(p + 0x54) - (int32_t)g->rd32(p + 0x50)) >> 2));
        C3(h, q, g->rd32(p + 0x50), g->rd32(p + 0x54));
        g->wr32(q, g->rd32(p + 4));
        g->wr32(p + 0x54, g->rd32(p + 0x50));
    }
}

void RLookupAndStore103(const RGuest70 *g, uint32_t p, int16_t b, uint32_t global, RCall8 f, RCall8 gg, RCall8 h,
                        RVcall75 vc)
{
    uint32_t i = C1(f, global);
    uint32_t q = g->rd32(p + 0x70);
    if (i != 0 && q != 0) {
        if (b == -1) b = (int16_t)V0(vc, q, 0x90);
        uint32_t j = C2(gg, i, sx((int16_t)(b + 1)));
        if (j != 0 && g->rd16(j + 0x10) > 0) g->wr32(p + 0x7c, C3(h, p, 0x58a, j));
    }
}

uint32_t RFindInChildren(const RGuest70 *g, uint32_t p, int16_t b, RVcall75 vc)
{
    if (g->rd16(p + 0xc) == b) return p;
    uint32_t i = g->rd32(p + 0x14);
    if (i != 0) {
        uint32_t it = g->rd32(i + 4);
        while (g->rd32(i + 8) != it) {
            uint32_t r = V1(vc, g->rd32(it), 0x74, sx(b));
            it += 4;
            if (r != 0) return r;
            i = g->rd32(p + 0x14);
        }
    }
    return 0;
}

void RRunHandler(const RGuest70 *g, uint32_t p, uint32_t d, RCall8 now, RCall8 f, RCall8 tail, RVcall75 vc)
{
    uint32_t q = g->rd32(p + 0x58);
    if (q == 0) return;
    uint32_t i = V1(vc, q, 8, p);
    if (i == 0) return;
    if (d == 0) d = C0(now);
    uint32_t r = C3(f, g->rd32(p + 0x4c), i, d);
    V1(vc, g->rd32(p + 0x58), 0xc, r == 0);
    C0(tail);
}

void RInitDirectory(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t s1, uint32_t s2)
{
    g->wr32(p + 8, b);
    g->wr32(p + 0x20, 0);
    g->wr32(p + 0x10, 0);
    g->wr32(p + 0x14, 0);
    g->wr32(p + 0x18, p + 0x10);
    g->wr32(p + 0x1c, p + 0x10);
    g->wr32(p, 0x34b428);
    for (uint32_t k = 0x90c; k <= 0x911; k++)
        g->wr32(p + k * 4, 0);
    g->wr32(p + 0x24, c);
    g->wr32(p + 4, c != 0 ? s2 : s1);
}

uint32_t RFetchHandle(const RGuest70 *g, uint32_t p, uint32_t out, uint32_t c, int16_t s, RCall8 lock, RCall8 err,
                      RCall8 cp, RCall8 unlock, RVcall75 vc)
{
    g->wr32(out, 0);
    uint32_t i = g->rd32(p + 4);
    uint32_t r = 0x27a7;
    if (i != 0) {
        if (s == 0) {
            uint32_t m = C1(lock, i);
            if (m == 0) return C0(err);
            r = C3(cp, p + 4, m, c);
            C1(unlock, g->rd32(p + 4));
        } else {
            g->wr32(out, i);
            V0(vc, p, 0x10);
            r = 0;
        }
    }
    return r;
}

uint32_t RVisitObjects(const RGuest70 *g, uint32_t global, uint32_t a, RCall8 f, RVcall75 vc)
{
    uint32_t head = g->rd32(global);
    for (uint32_t it = g->rd32(head); it != head; it = g->rd32(it)) {
        uint32_t o = g->rd32(it + 8);
        if ((int16_t)V1(vc, o, 0xcc, 0x10) != 0 && (int16_t)V0(vc, o, 0x58) != 0) {
            a = C2(f, o, a);
            V0(vc, o, 0xc);
        }
    }
    return a;
}

void RInitRecordList(const RGuest70 *g, uint32_t p)
{
    g->wr32(p, 0x35e0e8);
    g->wr32(p + 4, 0);
    g->wr32(p + 0xc, 0);
    g->wr32(p + 0x10, 0);
    g->wr16(p + 0x14, 0x21);
    for (uint32_t k = 6; k <= 0x17; k++)
        g->wr32(p + k * 4, 0);
    g->wr16(p + 10, 0);
    g->wr16(p + 8, 0);
    g->wr32(p + 0x60, g->rd32(p + 0x60) & 0xfffffff0u);
}

uint32_t RAdvanceCursors(const RGuest70 *g, uint32_t p, uint32_t q)
{
    uint32_t c = g->rd32(p);
    g->wr32(c, g->rd32(q));
    g->wr16(c + 8, (int16_t)g->rd32(p + 8));
    g->wr16(c + 0x10, (int16_t)g->rd32(p + 0x10));
    g->wr32(c + 4, g->rd32(p + 4));
    g->wr32(c + 0xc, g->rd32(p + 0xc));
    g->wr32(p, g->rd32(p) + 0x14);
    g->wr16(g->rd32(p + 4), 0);
    g->wr32(p + 4, g->rd32(p + 4) + 2 + g->rd32(q + 4) * 4);
    g->wr16(p + 8, (int16_t)(g->rd32(p + 8) + 2 + (uint16_t)(g->rd32(q + 4) * 4)));
    g->wr16(g->rd32(p + 0xc), 0);
    g->wr32(p + 0xc, g->rd32(p + 0xc) + 2 + g->rd32(q + 8) * 4);
    g->wr16(p + 0x10, (int16_t)(g->rd32(p + 0x10) + 2 + (uint16_t)(g->rd32(q + 8) * 4)));
    return 0;
}

void RQueryFour(const RGuest70 *g, uint32_t p, uint32_t o1, uint32_t o2, uint32_t o3, uint32_t o4, RVcall75 vc)
{
    uint32_t v = g->rd32(p + 0x230);
    g->wr8(o1, (uint8_t)V1(vc, v, 0x2c, 0xca0001));
    g->wr8(o2, (uint8_t)V1(vc, v, 0x2c, 0xcb0001));
    g->wr8(o3, (uint8_t)V1(vc, v, 0x2c, 0xcc0001));
    g->wr8(o4, (uint8_t)V1(vc, v, 0x2c, 0x770001));
}

void RDispatchByFlag(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 f, RVcall75 vc)
{
    uint16_t u = (uint16_t)g->rd16(p + 0xe);
    uint32_t q = C1(f, g->rd32(p + 2));
    if (q == 0) return;
    if ((u & 1) == 0) {
        V0(vc, q, 0xc4);
    } else {
        g->wr32(global, q);
        V0(vc, q, 0xc);
    }
}

uint32_t RFreeChainNode(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 freef, RCall8 get)
{
    if (p == 0 || g->rd32(p) != 0x43464748) {
        g->wr32(C0(get), 0x296a);
        return 0x296a;
    }
    uint32_t h = C1(f, g->rd32(p + 4));
    uint32_t i = g->rd32(p + 8);
    if (i != 0) g->wr32(i + 0xc, g->rd32(p + 0xc));
    if (g->rd32(p + 0xc) == 0)
        g->wr32(h + 0x30, i);
    else
        g->wr32(g->rd32(p + 0xc) + 8, i);
    g->wr32(p, 0);
    C1(freef, p);
    g->wr32(C0(get), 0);
    return 0;
}

uint32_t RFreeTimerNode(const RGuest70 *g, uint32_t p, RCall8 freef, RCall8 get)
{
    if (p == 0) {
        g->wr32(C0(get) + 0x50, 0x2714);
        return 0x2714;
    }
    uint32_t i = g->rd32(p + 0xc);
    if (i != 0) g->wr32(i + 8, g->rd32(p + 8));
    if (g->rd32(p + 8) == 0)
        g->wr32(C0(get) + 0x64, g->rd32(p + 0xc));
    else
        g->wr32(g->rd32(p + 8) + 0xc, i);
    g->wr32(p, 0);
    C1(freef, p);
    g->wr32(C0(get) + 0x50, 0);
    return 0;
}

uint32_t RParseSwappedRecord(const RGuest70 *g, uint32_t p, uint32_t s, uint32_t n, uint32_t out, uint32_t minLen,
                             RCall8 f)
{
    if (s == 0 || n < minLen) return 0;
    g->wr32(p + 4, bs32(g->rd32(s)));
    g->wr16(p + 0xc, (int16_t)bs16((uint16_t)g->rd16(s + 4)));
    g->wr16(p + 8, (int16_t)bs16((uint16_t)g->rd16(s + 6)));
    g->wr32(p, C3(f, s + 8, n - 8, out));
    if (out != 0) g->wr32(out, g->rd32(out) + 8);
    return 1;
}

uint32_t RWriteSwappedRecord(const RGuest70 *g, uint32_t p, uint32_t s, uint32_t n, uint32_t out, uint32_t minLen,
                             RCall8 f)
{
    if (s != 0 && minLen <= n) {
        g->wr32(s, bs32(g->rd32(p + 4)));
        g->wr16(s + 4, (int16_t)bs16((uint16_t)g->rd16(p + 0xc)));
        g->wr16(s + 6, (int16_t)bs16((uint16_t)g->rd16(p + 8)));
        if ((int16_t)C4(f, g->rd32(p), s + 8, n - 8, out) != 0) {
            if (out != 0) g->wr32(out, g->rd32(out) + 8);
            return 1;
        }
    }
    return 0;
}
