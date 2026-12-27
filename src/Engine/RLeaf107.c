#include "RLeaf107.h"
#include <math.h>
#include <string.h>

static float rf(const RGuest70 *g, uint32_t a)
{
    uint32_t w = g->rd32(a);
    float f;
    memcpy(&f, &w, 4);
    return f;
}
static void wf(const RGuest70 *g, uint32_t a, float f)
{
    uint32_t w;
    memcpy(&w, &f, 4);
    g->wr32(a, w);
}
static uint32_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}

void RFindKeyedPair(const RGuest70 *g, uint32_t table, uint32_t key, uint32_t *outKey, uint32_t *outValue)
{
    for (int i = 0; i < 8; i++) {
        uint32_t rec = g->rd32(table + 4 * i);
        if (g->rd32(rec) == key) {
            *outKey = key;
            *outValue = g->rd32(rec + 4);
            return;
        }
    }
    *outKey = 0;
    *outValue = 0;
}

void RSyncFlagFromFloats(const RGuest70 *g, uint32_t p, uint32_t o, RVcall75 vc)
{
    float a = rf(g, p + 8), b = rf(g, p + 0x10);
    if (a != b || isnan(a) || isnan(b)) {
        g->wr8(p + 0x18, 0);
        return;
    }
    int eq = rf(g, p + 0xc) == rf(g, p + 0x14);
    g->wr8(p + 0x18, (uint8_t)eq);
    if (eq) vc(o, 0xc, g->rd32(p + 4), 0, 0, 0, 0);
}

void RStorePointIfChanged(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f)
{
    uint32_t pair = g->rd32(p + 0xc);
    float y = rf(g, pair + 4), x = rf(g, pair);
    if (rf(g, q) == x && !isnan(rf(g, q)) && !isnan(x) && y == rf(g, q + 4) && !isnan(y) && !isnan(rf(g, q + 4)))
        return;
    f(p, q, 0, 0, 0, 0, 0, 0);
    pair = g->rd32(p + 0xc);
    uint32_t qx = g->rd32(q);
    g->wr32(pair + 4, g->rd32(q + 4));
    g->wr32(pair, qx);
}

void RScaleFloatRun(const RGuest70 *g, uint32_t p, uint32_t a, uint32_t b, int32_t count, int32_t start)
{
    if (g->rd32(p + 0xc) == 3) return;
    uint32_t i = g->rd32(p + 0xc) * 0xc;
    uint32_t dst = (uint32_t)start * 4 + g->rd32(i + 0xc + b);
    uint32_t src = (uint32_t)start * 4 + g->rd32(i + 0xc + a);
    for (int32_t k = 0; k < count - start; k++, dst += 4, src += 4)
        wf(g, dst, rf(g, src) * rf(g, p + 8));
}

void RScaleFloatPairs(const RGuest70 *g, uint32_t p, uint32_t a, uint32_t b, uint32_t count,
                      uint32_t (*f)(uint32_t, uint32_t, uint32_t, uint32_t))
{
    uint32_t u = f(p, a, b, count);
    if (g->rd32(p + 0xc) == 3 || u >= count) return;
    uint32_t i = (u * 2 + g->rd32(p + 0xc)) * 4;
    uint32_t dst = g->rd32(b + 0xc) + i, src = g->rd32(a + 0xc) + i;
    for (uint32_t k = 0; k < count - u; k++, dst += 8, src += 8)
        wf(g, dst, rf(g, src) * rf(g, p + 8));
}

void RPushSample(const RGuest70 *g, uint32_t p, float t, uint32_t buf, uint32_t arg, RCall8 push)
{
    int32_t n = ((int32_t)(g->rd32(p + 0xc) - g->rd32(p + 8))) >> 3;
    if (n != 0) {
        uint32_t last = g->rd32(p + 8) - 8 + (uint32_t)n * 8;
        float d = fabsf(t - rf(g, last));
        if (rf(g, p + 0x14) <= d && d != rf(g, p + 0x14)) push(arg, last, 0, 0, 0, 0, 0, 0);
    }
    wf(g, buf, t);
    push(arg, buf, 0, 0, 0, 0, 0, 0);
    g->wr32(p + 0xc, g->rd32(p + 8));
}

uint32_t RSubtractBase(uint32_t p, uint32_t lo, uint32_t hi, uint64_t base, RVcall75 vc)
{
    uint64_t v = (uint64_t)hi << 32 | lo;
    if (base >= v) return 0;
    uint64_t d = v - base;
    return vc(p, 0x18, (uint32_t)d, (uint32_t)(d >> 32), 0, 0, 0) & 0xff;
}

void RLazyMember107(const RGuest70 *g, uint32_t p, RVcall75 vc, RCall8 alloc, RCall8 ctor)
{
    if (g->rd32(p + 0x3c) != 0) return;
    uint32_t i = g->rd32(p + 0x30);
    if (i == 0) i = vc(g->rd32(p + 4), 0, 0, 0, 0, 0, 0);
    uint32_t n = alloc(0x40, 0, 0, 0, 0, 0, 0, 0);
    ctor(n, (uint16_t)g->rd16(p + 0xc), 0, g->rd32(i + 0x28), 0, 0, 0, 0);
    g->wr32(p + 0x3c, n);
    g->wr16(p + 0x16, 1);
}

void RRecomputeScrollFlags(const RGuest70 *g, uint32_t p, RCall8 set)
{
    int16_t s6a = g->rd16(p + 0x6a), s68 = g->rd16(p + 0x68), s6c = g->rd16(p + 0x6c), s20e = g->rd16(p + 0x20e);
    uint16_t lo = (s20e != 0) ? (uint16_t)(s6a < s68) : 0;
    set(g->rd32(p + 0x1f8) + 0xb8, (uint16_t)(lo | (uint16_t)s6c), 0, 0, 0, 0, 0, 0);
    set(g->rd32(p + 0x1f8), ((int)s6a < (int)s68 - (int)s6c) || (s20e != 0 && s6a < s68), 0, 0, 0, 0, 0, 0);
    g->wr16(p + 0x22e, 1);
}

int16_t RToggleActive107(const RGuest70 *g, uint32_t p, int16_t on, int16_t touch, RCall8 reset)
{
    int16_t old = g->rd16(p + 0x12);
    uint32_t o = g->rd32(p + 0x48);
    int16_t n = 0;
    if (o != 0) {
        n = g->rd16(o + 0x46);
        if (on == 0) reset(o, 0, 0, 0, 0, 0, 0, 0);
    }
    if (g->rd16(p + 0x12) != 0 && g->rd16(p + 0x3a) == 0) g->wr16(p + 0x38, 0);
    if (touch != 0) g->wr16(p + 0x38, 1);
    g->wr16(p + 0x12, (int16_t)(on != 0 && n != 0));
    return old;
}

void RSetCorners(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t buf, RCall64_107 getr, RVcall75 vc)
{
    uint64_t r = getr(p, 0);
    g->wr16(p + 0x1e, (int16_t)(c >> 16));
    g->wr16(p + 0x1c, (int16_t)c);
    g->wr16(p + 0x1a, (int16_t)(b >> 16));
    g->wr16(p + 0x18, (int16_t)b);
    g->wr32(buf, (uint32_t)r);
    g->wr32(buf + 4, (uint32_t)(r >> 32));
    vc(g->rd32(p + 4), 0x20, buf, 0, 0, 0, 0);
    vc(p, 0x70, (b & 0xffff) << 16 | (b >> 16), (c >> 16 & 0xffff) | c << 16, 0, 0, 0);
}

uint32_t RGuardedHook0(const RGuest70 *g, uint32_t flagAddr, uint32_t hookAddr, uint32_t a, RCall8 init, RCall8 hook)
{
    if (rb(g, flagAddr) == 0) {
        g->wr8(flagAddr, 1);
        g->wr8(flagAddr, (uint8_t)init(0, 0, 0, 0, 0, 0, 0, 0));
    }
    if (a != 0 && g->rd32(hookAddr) != 0) return hook(0, 0, 0, 0, 0, 0, 0, 0);
    return 0;
}

void RGuardedHook1(const RGuest70 *g, uint32_t flagAddr, uint32_t hookAddr, uint32_t a, uint32_t p, RCall8 init,
                   RCall8 chk, RCall8 hook)
{
    if (rb(g, flagAddr) == 0) {
        g->wr8(flagAddr, 1);
        g->wr8(flagAddr, (uint8_t)init(0, 0, 0, 0, 0, 0, 0, 0));
    }
    if (a == 0) return;
    if ((uint8_t)chk(p, 0, 0, 0, 0, 0, 0, 0) != 0 && g->rd32(hookAddr) != 0) hook(0, 0, 0, 0, 0, 0, 0, 0);
}
