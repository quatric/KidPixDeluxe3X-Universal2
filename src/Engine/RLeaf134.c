#include "RLeaf134.h"

static uint32_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}
static uint16_t ld(const RGuest70 *g, uint32_t a)
{
    return (uint16_t)g->rd16(a);
}

uint32_t RRowLookupMax(const RGuest70 *g, uint32_t p1, uint32_t out, uint32_t gAddr)
{
    uint32_t t = g->rd32(gAddr);
    int16_t acc = 0;
    int32_t row = 0;
    int16_t start, count, at;
    for (;; row++) {
        if (g->rd16(t + 0x1ac) <= (int16_t)row) return 0;
        start = g->rd16(t + 0x158 + (uint32_t)row * 2);
        count = g->rd16(t + 400 + (uint32_t)row * 2);
        at = g->rd16(p1 + 6);
        if (start <= at && at <= (int16_t)(start - 1 + count)) break;
        acc = (int16_t)(acc + count);
    }
    acc = (int16_t)((at - start) + acc);
    if (acc < 0) return 0;
    uint32_t tbl = g->rd32(t + 0x104 + (uint32_t)((int32_t)g->rd16(t + 0x174 + (uint32_t)row * 2) * 4));
    if (tbl == 0) return 0;
    uint16_t max = 0;
    uint32_t rec = tbl;
    for (int16_t i = 1; i <= g->rd16(tbl); i++) {
        uint32_t e = tbl + g->rd32(rec + 8);
        uint16_t a = ld(g, e), b = ld(g, e + 2);
        a = (uint16_t)((a << 8) | (a >> 8));
        b = (uint16_t)((b << 8) | (b >> 8));
        if ((int16_t)a < (int16_t)b) a = b;
        if ((int16_t)max < (int16_t)a) max = a;
        rec += 4;
    }
    g->wr16(out, (int16_t)max);
    return g->rd32(g->rd32(gAddr) + 0x1790 + (uint32_t)((int32_t)acc * 4));
}

uint32_t RParseResourceList(const RGuest70 *g, uint32_t p1, uint32_t gAddr, uint32_t scratch, RCall64_134 make64,
                            RCall8 fix, RCall8 onList, RCall8 onItem, RCall8 done)
{
    int16_t id = (int16_t)(g->rd16(p1 + 4) - 20000);
    if (id < 0) return 0;
    for (uint32_t idx = 0; idx != 700; idx++) {
        uint32_t entry = g->rd32(g->rd32(gAddr) + 0x1790 + idx * 4);
        if (entry == 0) return 0;
        if (g->rd16(entry + 2) != 0x204e) continue;
        uint32_t rec = g->rd32(g->rd32(gAddr) + 0x1790 + (idx + (uint32_t)(int32_t)id) * 4);
        if (rec == 0) return 0;
        uint64_t origin = make64(g->rd32(p1 + 0xc));
        g->wr32(scratch, (uint32_t)origin);
        g->wr32(scratch + 4, (uint32_t)(origin >> 32));
        fix(scratch, rec + 0x10, 0, 0, 0, 0, 0, 0);
        uint32_t pc = rec + 0x1a;
        for (;;) {
            uint32_t c;
            while ((c = rb(g, pc)) == 0x10) {
                uint32_t n = rb(g, pc + 1);
                pc += 2;
                onList(p1, pc, 0, 0, 0, 0, 0, 0);
                pc += 6 * n;
            }
            if (c == 0) break;
            if (c == 3) onItem(p1, pc, 0, 0, 0, 0, 0, 0);
            pc += rb(g, pc + 1);
        }
        return done(p1, 0, 0, 0, 0, 0, 0, 0);
    }
    return 0;
}
