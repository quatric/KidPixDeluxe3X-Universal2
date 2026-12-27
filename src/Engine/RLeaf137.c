#include "RLeaf137.h"

static uint8_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}

void RForEachRecord8(const RGuest70 *g, uint32_t first, uint32_t last, uint32_t ctx, uint32_t scratch, RCall8 more,
                     RCall10_137 visit)
{
    g->wr32(scratch, first);
    g->wr32(scratch + 4, last);
    while ((uint8_t)more(scratch, scratch + 4, 0, 0, 0, 0, 0, 0)) {
        uint32_t c = g->rd32(scratch);
        visit(c, g->rd32(c), g->rd32(c + 4), g->rd32(c + 8), g->rd32(c + 12), g->rd32(c + 16), g->rd32(c + 20),
              g->rd32(c + 24), g->rd32(c + 28), ctx);
        g->wr32(scratch, c + 32);
    }
}

void RForEachRecordTested(const RGuest70 *g, uint32_t p1, uint32_t first, uint32_t last, uint32_t cbTok,
                          uint32_t scratch, RCall8 pre, RCall8 more, RCall8 test, RCall12_137 visit, RCall8 post)
{
    pre(p1, first, cbTok, 0, 0, 0, 0, 0);
    g->wr32(scratch, first);
    g->wr32(scratch + 4, last);
    while ((uint8_t)more(scratch, scratch + 4, 0, 0, 0, 0, 0, 0)) {
        uint32_t c = g->rd32(scratch);
        if ((uint8_t)test(c, p1, 0, 0, 0, 0, 0, 0))
            visit(p1, first, c, g->rd32(c), g->rd32(c + 4), g->rd32(c + 8), g->rd32(c + 12), g->rd32(c + 16),
                  g->rd32(c + 20), g->rd32(c + 24), g->rd32(c + 28), cbTok);
        g->wr32(scratch, c + 32);
    }
    post(p1, first, cbTok, 0, 0, 0, 0, 0);
}

uint32_t RReadStringsLoop(const RGuest70 *g, uint32_t p1, uint32_t p2, uint32_t scratch, RCall8 read, RCall8 consume)
{
    uint32_t u = 0;
    for (;;) {
        do {
            if (read(p1, 1, scratch + 1 + u, 0, 0, 0, 0, 0) != 0) return g->rd32(p1 + 4);
        } while (rb(g, scratch + 1 + u) != 0 && (u = u + 1, u < 0xff));
        g->wr8(scratch + 1 + u, 0);
        consume(p2, scratch + 1, 0, 0, 0, 0, 0, 0);
        if (rb(g, scratch + u) == 0) break;
        u = 0;
    }
    g->wr32(p1 + 4, 0);
    return 0;
}

void RCopyTenWords(const RGuest70 *g, uint32_t p1, uint32_t out, uint32_t p3, uint32_t p4, uint32_t scratch,
                   RCall8 init, RCall8 fill, RCall8 release)
{
    for (int i = 0; i < 10; i++)
        g->wr32(scratch + 4 * i, 0);
    init(scratch + 0x40, scratch, 0x28, 8, 0, 0, 0, 0);
    fill(p1, scratch + 0x40, p3, p4, 0, 0, 0, 0);
    uint32_t b = g->rd32(scratch + 0x40);
    for (int i = 0; i < 10; i++)
        g->wr32(out + 4 * i, g->rd32(b + 4 * i));
    release(b, 0, 0, 0, 0, 0, 0, 0);
}

uint32_t RStringFromResource(const RGuest70 *g, uint32_t p1, int16_t id, uint32_t scratch, RCall8 getString, RCall8 set)
{
    uint32_t h = getString((uint32_t)(int32_t)id, 0, 0, 0, 0, 0, 0, 0);
    uint32_t str = 0;
    if (h != 0) {
        uint32_t src = g->rd32(h);
        uint32_t n = rb(g, src);
        for (uint32_t i = 0; i < n; i++)
            g->wr8(scratch + i, rb(g, src + 1 + i));
        g->wr8(scratch + n, 0);
        str = scratch;
    }
    set(p1, str, 0, 0x8000100, 1, 0, 0, 0);
    return p1;
}
