#include "RLeaf100.h"

#define C0(f)               (f)(0, 0, 0, 0, 0, 0, 0, 0)
#define C1(f, a)            (f)((a), 0, 0, 0, 0, 0, 0, 0)
#define C2(f, a, b)         (f)((a), (b), 0, 0, 0, 0, 0, 0)
#define C3(f, a, b, c)      (f)((a), (b), (c), 0, 0, 0, 0, 0)
#define C4(f, a, b, c, d)   (f)((a), (b), (c), (d), 0, 0, 0, 0)
#define V0(vc, s, sl)       (vc)((s), (sl), 0, 0, 0, 0, 0)
#define V1(vc, s, sl, a)    (vc)((s), (sl), (a), 0, 0, 0, 0)
#define V2(vc, s, sl, a, b) (vc)((s), (sl), (a), (b), 0, 0, 0)
static uint32_t sx(int16_t s)
{
    return (uint32_t)(int32_t)s;
}
static uint8_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}

uint32_t RCopyRecordChain(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f, RCall8 gg)
{
    C2(f, p + 4, q + 4);
    C2(gg, p + 0x24, q + 0x24);
    for (uint32_t k = 0; k < 7; k++) {
        uint32_t w = 0x38 + 0x18 * k;
        g->wr32(p + w, g->rd32(q + w));
        C2(gg, p + w + 4, q + w + 4);
    }
    g->wr32(p + 0xe0, g->rd32(q + 0xe0));
    C2(f, p + 0xe4, q + 0xe4);
    for (uint32_t w = 0x104; w <= 0x114; w += 4)
        g->wr32(p + w, g->rd32(q + w));
    g->wr16(p + 0x118, g->rd16(q + 0x118));
    g->wr16(p + 0x11a, g->rd16(q + 0x11a));
    return p;
}

uint32_t RAssignIfDifferent(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t r, RVcall75 vc)
{
    if (q == 0 || r == 0) {
        g->wr32(p + 0x1c, 0x27a7);
        return 0x27a7;
    }
    if ((int16_t)V0(vc, q, 0x20) == 0 && (int16_t)V0(vc, q, 0x20) == 0) {
        uint32_t a = V0(vc, q, 0xc), b = V0(vc, r, 0xc);
        if (a != b) V1(vc, q, 8, r);
        g->wr32(p + 0x1c, 0);
        return 0;
    }
    g->wr32(p + 0x1c, 0x27a8);
    return 0x27a8;
}

void RSyncButtons(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 f, RCall8 get, RCall8 h, RVcall75 vc)
{
    uint32_t info = C1(f, global);
    int on = (int16_t)C1(get, global) == 1 && info != 0 && (g->rd16(info) == 1 || g->rd16(info) == 3);
    uint32_t i = g->rd32(p + 0x54);
    int16_t s = (int16_t)V1(vc, p, 0x58, 0x4741);
    C2(h, i + (uint32_t)((int32_t)s * 0xb8), on);
    V2(vc, p, 0x90, on ? sx(g->rd16(p + 0x1a6)) : (uint32_t)-0x80, 2);
    i = g->rd32(p + 0x54);
    s = (int16_t)V1(vc, p, 0x58, 0x473e);
    C2(h, i + (uint32_t)((int32_t)s * 0xb8), on);
}

int RApplyOptionalValues(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h, RCall8 k)
{
    int16_t s = 0x29ff;
    if (g->rd32(p + 0x34) == 0) return s;
    uint32_t i = C1(f, g->rd32(p + 0x34));
    if (i == 0) return s;
    uint32_t m = g->rd32(p + 0x40);
    s = (int16_t)C2(gg, i, g->rd32(m));
    if (s == 0) {
        s = (int16_t)C2(h, i, rb(g, m + 0xc) != 0 ? m + 4 : 0);
        if (s == 0) s = (int16_t)C2(k, i, rb(g, m + 0xd) != 0 ? m + 8 : 0);
    }
    return s;
}

uint32_t RReadChunk(const RGuest70 *g, uint32_t a, uint32_t file, uint32_t base, uint32_t buf, uint32_t n, uint32_t off,
                    RCall8 get, RCall8 fseekf, RCall8 freadf, RCall8 movef)
{
    if (n != 0) {
        if (a == 0) {
            if (file == 0) {
                g->wr32(C0(get), 0xffffffff);
                return 0xffffffff;
            }
            if (C3(fseekf, file, off + base, 0) != 0 || C4(freadf, buf, 1, n, file) == 0) {
                g->wr32(C0(get), 0xffffffd9);
                return 0xffffffd9;
            }
        } else {
            C3(movef, buf, a + off, n);
        }
    }
    g->wr32(C0(get), 0);
    return 0;
}
