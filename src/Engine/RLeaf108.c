#include "RLeaf108.h"
#include <stdlib.h>
#include <string.h>

static uint32_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}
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

void RAccumulateNudge(const RGuest70 *g, uint32_t p, int32_t n, uint32_t buf, RCall8 node, RCall8 set, RCall8 refresh)
{
    uint32_t u = g->rd32(p + 0x148) + (uint32_t)n;
    g->wr32(p + 0x148, u);
    if (u <= 0x400) return;
    g->wr32(p + 0x148, 0);
    uint32_t i = node(p, 0, 0, 0, 0, 0, 0, 0);
    uint32_t pair = g->rd32(i + 0xc);
    wf(g, buf, rf(g, pair) + rf(g, p + 0x140));
    wf(g, buf + 4, rf(g, pair + 4) + rf(g, p + 0x144));
    set(node(p, 0, 0, 0, 0, 0, 0, 0), buf, 0, 0, 0, 0, 0, 0);
    refresh(p, 0, 0, 0, 0, 0, 0, 0);
}

void RInitGlobalRect(const RGuest70 *g, uint32_t a, uint32_t b, uint32_t gb, uint32_t gptr, RCall8 alloc)
{
    if (a != 1 || b != 0xffff) return;
    static const uint32_t v[8] = {0, 0, 0x44480000, 0x44160000, 0xbf800000, 0xbf800000, 0x40000000, 0x40000000};
    for (int i = 0; i < 8; i++)
        g->wr32(gb + 4 * i, v[i]);
    uint32_t n = alloc(0x10, 0, 0, 0, 0, 0, 0, 0);
    g->wr32(gptr, n);
    for (int i = 0; i < 4; i++)
        g->wr32(n + 4 * i, g->rd32(gb + 4 * i));
}

void RApplyPaletteColor(const RGuest70 *g, uint32_t p, uint32_t table, uint32_t buf, uint32_t out, RCall8 mk,
                        RCall8 apply)
{
    uint32_t o = g->rd32(p + 200);
    if (o == 0) return;
    uint16_t idx = (uint16_t)g->rd16(o + 0x6e2);
    if (idx >= 0x15) return;
    uint32_t i = (uint32_t)(int16_t)idx * 0x17;
    g->wr32(buf, rb(g, table + i) | rb(g, table + i + 1) << 8 | rb(g, table + i + 2) << 16);
    mk(out, buf, 0, 0, 0, 0, 0, 0);
    apply(p + 0xa0, g->rd32(out), 0, 0, 0, 0, 0, 0);
}

void RCopyCenter(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f1, RCall8 rel, RCall8 del, RCall8 f3)
{
    g->wr32(p + 0xc, g->rd32(q + 8));
    g->wr16(p + 0x10, g->rd16(q + 0xc));
    uint32_t u = f1(g->rd32(p + 8), q, 0, 0, 0, 0, 0, 0);
    uint32_t old = g->rd32(p + 0x14);
    if (old != 0) {
        rel(old, 0, 0, 0, 0, 0, 0, 0);
        del(old, 0, 0, 0, 0, 0, 0, 0);
    }
    g->wr32(p + 0x14, f3(u, 0, 0, 0, 0, 0, 0, 0));
    int32_t w20 = (int32_t)g->rd32(q + 0x20), w24 = (int32_t)g->rd32(q + 0x24);
    int16_t hi = (int16_t)(((w20 >> 16) + (w24 >> 16)) / 2);
    int16_t lo = (int16_t)(((int)(int16_t)w20 + (int)(int16_t)w24) / 2);
    g->wr32(p + 0x18, (uint32_t)(uint16_t)hi << 16 | (uint16_t)lo);
}

void RSetArraySlot(const RGuest70 *g, uint32_t p, uint32_t v, int16_t index, RCall8 del, RCall8 refresh)
{
    if (index < 0) return;
    uint32_t u = (uint32_t)index;
    uint32_t base = g->rd32(p + 0x260);
    if (u >= (uint32_t)(((int32_t)(g->rd32(p + 0x264) - base)) >> 2)) return;
    uint32_t old = g->rd32(base + u * 4);
    if (old != 0) {
        del(old, 0, 0, 0, 0, 0, 0, 0);
        base = g->rd32(p + 0x260);
    }
    g->wr32(base + u * 4, g->rd32(g->rd32(v)));
    if (g->rd32(p + 0xb50) != 0) refresh(g->rd32(p + 0xb50), 0, 0, 0, 0, 0, 0, 0);
}

uint32_t RGuardedHookOut(const RGuest70 *g, uint32_t flagAddr, uint32_t hookAddr, uint32_t a, uint32_t b, uint32_t c,
                         uint32_t d, uint32_t e, uint32_t scratch, uint32_t out, RCall8 init, RCall8 hook)
{
    if (rb(g, flagAddr) == 0) {
        g->wr8(flagAddr, 1);
        g->wr8(flagAddr, (uint8_t)init(0, 0, 0, 0, 0, 0, 0, 0));
    }
    g->wr32(scratch, 0);
    uint32_t r = 0;
    if (g->rd32(hookAddr) != 0 && a != 0) r = hook(a, b, c, d, e, scratch, 0, 0);
    if (out != 0) g->wr32(out, g->rd32(scratch));
    return r;
}

void RSetThreadDeadline(const RGuest70 *g, uint32_t p, uint32_t v, uint8_t flag, RThread108 thr, RPolicy108 policy)
{
    g->wr8(p + 0x25, 0);
    g->wr32(p + 0x14, v);
    g->wr8(p + 0x26, flag);
    if (g->rd32(p + 4) == 0) return;
    if (flag != 0) {
        int32_t zero = 0;
        policy(thr(g->rd32(p + 4)), 1, &zero, 1);
    }
    int32_t d = (int32_t)(g->rd32(p + 0x14) - g->rd32(p + 8));
    policy(thr(g->rd32(p + 4)), 3, &d, 1);
}

void RSetThreadTimeConstraint(const RGuest70 *g, uint32_t p, int32_t a, uint32_t b, uint32_t c, uint8_t d,
                              RThread108 thr, RPolicy108 policy)
{
    g->wr32(p + 0x18, (uint32_t)a);
    g->wr32(p + 0x1c, b);
    g->wr32(p + 0x20, c);
    g->wr8(p + 0x24, d);
    g->wr8(p + 0x25, 1);
    if (g->rd32(p + 4) == 0) return;
    int32_t vals[4] = {a, (int32_t)b, (int32_t)c, d};
    policy(thr(g->rd32(p + 4)), 2, vals, 4);
}

char *RJoinPath(const char *base, const char *tail)
{
    if (base == NULL || tail == NULL) return NULL;
    size_t a = strlen(base), b = strlen(tail);
    char *r = malloc(a + b + 2);
    if (r == NULL) return NULL;
    memmove(r, base, a);
    r[a] = '/';
    memmove(r + a + 1, tail, b + 1);
    return r;
}

void RCenterEach(const RGuest70 *g, uint32_t p, uint32_t buf, RCall8 f)
{
    int m1 = ((int)g->rd16(p + 0x108) + (int)g->rd16(p + 0x10c)) / 2;
    int m2 = ((int)g->rd16(p + 0x10a) + (int)g->rd16(p + 0x10e)) / 2;
    f(buf, g->rd32(p + 0x130), 0, 0, 0, 0, 0, 0);
    for (uint32_t i = 1; i != 3; i++)
        f(buf, g->rd32(p + 0x130 + i * 4), (uint32_t)(uint16_t)m2 << 16 | (uint16_t)m1, 0, 0, 0, 0, 0);
}

uint32_t RMakePictHandle(const RGuest70 *g, uint32_t b, int16_t c, int16_t d, RCall8 clear)
{
    uint32_t h = clear(0x56, 0, 0, 0, 0, 0, 0, 0);
    if (h == 0) return 0;
    uint32_t m = g->rd32(h);
    g->wr32(m, 0x56);
    g->wr32(m + 4, b);
    g->wr32(m + 0x14, 0x6170706c);
    g->wr32(m + 0x18, 0x200);
    g->wr32(m + 0x1c, 0x200);
    g->wr16(m + 0x20, c);
    g->wr16(m + 0x22, d);
    g->wr32(m + 0x24, 0x480000);
    g->wr32(m + 0x28, 0x480000);
    g->wr16(m + 0x30, 1);
    g->wr16(m + 0x52, 0);
    g->wr16(m + 0x54, (int16_t)0xffff);
    return h;
}
