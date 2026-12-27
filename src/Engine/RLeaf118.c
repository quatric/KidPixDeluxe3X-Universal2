#include "RLeaf118.h"

static uint32_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}

void RPlaybackStep(const RGuest70 *g, uint32_t obj, RCall8 count, RDouble2_118 scale, RFixed118 fix, RCall8 seek,
                   RCall8 clear, RCall8 prepare, RCall8 start, RCall8 arm)
{
    if (obj == 0) return;
    uint32_t flags = g->rd32(obj + 0xc0), h = g->rd32(obj + 0x88);
    if ((flags & 2) != 0) {
        g->wr32(obj + 0xc0, flags & 0xfffffffd);
        return;
    }
    int32_t n = (int32_t)count(h, 0, 0, 0, 0, 0, 0, 0);
    if (n < (int32_t)g->rd32(obj + 0xb0)) seek(h, fix(scale(obj + 0x90, (uint32_t)n)), 0, 0, 0, 0, 0, 0);
    clear(g->rd32(obj + 0x88), 0, 0, 0, 0, 0, 0, 0);
    prepare(g->rd32(obj + 0x88), 0, 0, 0, 0, 0, 0, 0);
    if ((g->rd32(obj + 0xc0) & 1) != 0) {
        start(g->rd32(obj + 0x88), 0, 0, 0, 0, 0, 0, 0);
        arm(g->rd32(obj + 0x88), 0, 0, 0, 0, 0, 0, 0);
        g->wr32(obj + 0xc0, g->rd32(obj + 0xc0) | 2);
    }
}

void RStartRepeatTimer(const RGuest70 *g, uint32_t p, uint32_t alloc, double interval, uint32_t mode, uint32_t callback,
                       double (*now)(void), RTimerCreate118 create, uint32_t (*current)(void), RCall8 add,
                       RCall8 release)
{
    for (uint32_t o = 0x38; o <= 0x48; o += 4)
        g->wr32(p + o, 0);
    g->wr32(p + 0x3c, p);
    double t = now();
    uint32_t timer = create(alloc, interval + t, interval, 0, 0, callback, p + 0x38);
    uint32_t loop = current();
    if (timer != 0) add(loop, timer, mode, 0, 0, 0, 0, 0);
    if (rb(g, p + 0x34) != 0 && g->rd32(p + 0x30) != 0) {
        release(g->rd32(p + 0x30), 0, 0, 0, 0, 0, 0, 0);
        g->wr32(p + 0x30, 0);
    }
    g->wr32(p + 0x30, timer);
    g->wr8(p + 0x34, 1);
}

int RReserveStrings(const RGuest70 *g, uint32_t p, uint32_t n, RCall8 grow, RCall8 dispose, RCall8 release)
{
    if (n > 0x7ffffff) return 1;
    uint32_t begin = g->rd32(p);
    if (((g->rd32(p + 8) - begin) >> 5) < n) {
        uint32_t end = g->rd32(p + 4);
        uint32_t neu = grow(p, n, begin, end, 0, 0, 0, 0);
        uint32_t stop = g->rd32(p + 4);
        for (uint32_t q = g->rd32(p); q != stop; q += 0x20)
            dispose(g->rd32(q) - 0xc, 0, 0, 0, 0, 0, 0, 0);
        if (g->rd32(p) != 0) release(g->rd32(p), 0, 0, 0, 0, 0, 0, 0);
        g->wr32(p, neu);
        g->wr32(p + 4, neu + ((end - begin) & 0xffffffe0u));
        g->wr32(p + 8, n * 0x20 + g->rd32(p));
    }
    return 0;
}

uint32_t RCollectMovieChunks(const RGuest70 *g, uint32_t p, uint32_t out, uint32_t scratch, RCall8 fetch,
                             RVcall75 vcall, RCall8 mark)
{
    g->wr32(scratch, 0x003489c0);
    g->wr16(scratch + 4, 0);
    for (;;) {
        int16_t s = (int16_t)fetch(p, scratch, scratch + 8, 0x744d4f56, 0, 0, 0, 0);
        uint32_t c = g->rd32(scratch + 8);
        if (s == 0 || c == 0) break;
        if (out != 0) {
            g->wr16(out, g->rd32(c + 0x44) != 0);
            g->wr16(out + 2, vcall(c, 0x1c, 0, 0, 0, 0, 0) != 0);
        }
        vcall(c, 0x54, 0, 0, 0, 0, 0);
    }
    if (out != 0) g->wr16(out + 4, g->rd16(p + 0x7a));
    if (g->rd16(p + 0x7a) != 0) mark(p + 0x2c, 1, 0, 0, 0, 0, 0, 0);
    return 0;
}
