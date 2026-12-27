#include "RLeaf140.h"

static uint8_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}
static float bitsf(uint32_t u)
{
    union
    {
        uint32_t u;
        float f;
    } c;
    c.u = u;
    return c.f;
}

int64_t RStreamSeek140(const RGuest70 *g, uint32_t p1, int64_t off, int32_t whence, RVcall75 vcall, RCall8 setErr,
                       RCall8 errCode, RSeek64_140 lseekf)
{
    if ((uint8_t)vcall(p1, 0x18, 0, 0, 0, 0, 0) == 0) {
        setErr(0x286f, 0, 0, 0, 0, 0, 0, 0);
        return -1;
    }
    uint32_t w = 1;
    if (whence != 1) {
        w = 2;
        if (whence != 2) w = whence == 0 ? 0 : 4;
    }
    setErr(0, 0, 0, 0, 0, 0, 0, 0);
    uint32_t fd = g->rd32(p1 + 4);
    if (whence == 0) {
        int64_t cur = lseekf(fd, 0, 1);
        if (cur == off) return off;
    }
    int64_t r = lseekf(fd, off, w);
    if (r == -1) setErr(errCode(0, 0, 0, 0, 0, 0, 0, 0), 0, 0, 0, 0, 0, 0, 0);
    return r;
}

void RToggleHitFlag(const RGuest70 *g, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t scratch, RCall8 front,
                    RCall8 port, RCall8 toLocal, RCall8 swap, RCall8 ptIn, RVcall75 vcall)
{
    if (g->rd32(p1 + 8) == 0) return;
    uint32_t flags = g->rd32(p2 + 0x14);
    if (flags == 0) return;
    int16_t x = (int16_t)(int32_t)bitsf(g->rd32(p3)), y = (int16_t)(int32_t)bitsf(g->rd32(p3 + 4));
    g->wr32(scratch + 8, ((uint32_t)(uint16_t)x << 16) | (uint16_t)y);
    uint32_t wnd = front(0, 0, 0, 0, 0, 0, 0, 0);
    port(scratch, wnd, 0, 0, 0, 0, 0, 0);
    toLocal(scratch + 8, 0, 0, 0, 0, 0, 0, 0);
    if ((uint8_t)g->rd32(scratch + 4) != 0) swap(g->rd32(scratch), 0, 0, 0, 0, 0, 0, 0);
    uint8_t hit = 0;
    int32_t i = 0;
    while (i < (int32_t)g->rd32(p1 + 0xa8)) {
        if (hit != 0) break;
        hit = (uint8_t)ptIn(g->rd32(scratch + 8), p1 + (uint32_t)i * 8 + 0x5c, 0, 0, 0, 0, 0, 0);
        i++;
    }
    if (hit != 0) {
        i = (int16_t)(i - 1);
        uint32_t a = flags + 0x58 + (uint32_t)i;
        g->wr8(a, rb(g, a) == 0);
        vcall(p1, 0x28, p2, 0, 0, 0, 0);
    }
}

void RRefreshTwoEntries(const RGuest70 *g, uint32_t p1, RCall8 obj, RCall8 dee, RCall8 idA, RCall8 idB, RCall8 set)
{
    uint32_t o = obj(0, 0, 0, 0, 0, 0, 0, 0);
    uint32_t cur = g->rd32(o + 0x10);
    if (cur == 0) return;
    int16_t sel = (int16_t)g->rd16(cur + 0x10);
    int16_t id[3] = {0, (int16_t)idA(obj(0, 0, 0, 0, 0, 0, 0, 0), 0, 0, 0, 0, 0, 0, 0),
                     (int16_t)idB(obj(0, 0, 0, 0, 0, 0, 0, 0), 0, 0, 0, 0, 0, 0, 0)};
    static const int16_t entry[3] = {0, 1, 3};
    for (int i = 1; i != 3; i++) {
        uint32_t en = 1;
        if (id[i] == sel) {
            uint32_t d = dee(0, 0, 0, 0, 0, 0, 0, 0);
            en = 0;
            if ((int16_t)g->rd16(d + 0xe) != 0) en = 1;
        }
        set(g->rd32(p1 + 0xbc), (uint32_t)(int32_t)entry[i], en, 0, 0, 0, 0, 0);
    }
}

int32_t ROpenCallbackStream(const RGuest70 *g, uint32_t p1, RCall8 make, RCall8 release, uint32_t p4, uint32_t p5,
                            uint32_t scratch, RCall8 funopen, RCall8 attach)
{
    if (g->rd32(p1) != g->rd32(p1 + 4) && g->rd32(p1 + 16) != 0 && make != 0 && release != 0 && p5 != 0) {
        g->wr32(scratch, 0);
        g->wr32(scratch + 4, 0);
        g->wr32(scratch + 8, 0);
        uint32_t l18 = make(p4, g->rd32(p1 + 16), 0, 0, 0, 0, 0, 0);
        g->wr32(scratch, l18);
        g->wr32(scratch + 8, g->rd32(p1 + 16));
        if (l18 != 0) {
            g->wr32(scratch + 4, l18);
            uint32_t fp = funopen(scratch, 0, 0, 0, 0, 0, 0, 0);
            int32_t r = 0;
            if (fp == 0 || (r = (int32_t)attach(p1, fp, 0, 0, 0, 0, 0, 0)) == 0) {
                release(p4, g->rd32(scratch), g->rd32(scratch + 8), 0, 0, 0, 0, 0);
                g->wr32(scratch, 0);
                r = 0;
            }
            g->wr32(p5, g->rd32(scratch));
            return r;
        }
    }
    return 0;
}
