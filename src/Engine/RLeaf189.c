#include "RLeaf189.h"

static int16_t s16(const RGuest70 *g, uint32_t a)
{
    return (int16_t)g->rd16(a);
}
static uint16_t sw(uint16_t v)
{
    return (uint16_t)(v << 8 | v >> 8);
}

void RGlyphRect(const RGuest70 *g, uint32_t table, uint32_t offA, uint32_t offB, uint16_t index, int16_t idx, int16_t x,
                int16_t y, uint32_t out, RCall8 check1, RCall8 check2, RCall8 adjust)
{
    for (uint32_t i = 0; i < 8; i += 2)
        g->wr16(out + i, 0);
    if (index >= 0xe) return;
    int32_t i = (int16_t)index;
    if ((int16_t)check1(g->rd32(table + 0x94 + i * 8), g->rd32(table + 0x98 + i * 8), 0, 0, 0, 0, 0, 0) == 0) return;
    uint32_t list = g->rd32(table + 0x104 + i * 4);
    if (idx == 0 || idx > s16(g, list)) return;
    if ((int16_t)check2(g->rd32(table + 0x2280 + i * 8), g->rd32(table + 0x2284 + i * 8), 0, 0, 0, 0, 0, 0) != 0) {
        uint16_t a = g->rd16(g->rd32(table + offA + i * 4) + idx * 2);
        uint16_t b = g->rd16(g->rd32(table + offB + i * 4) + idx * 2);
        x = (int16_t)(x - sw(a));
        y = (int16_t)(y - sw(b));
    }
    uint32_t rec = list + g->rd32(list + 4 + idx * 4);
    adjust(rec, (uint32_t)(int32_t)x, (uint32_t)(int32_t)y, 8, 0, 0, 0, 0);
    g->wr16(out, x);
    g->wr16(out + 4, (int16_t)(sw(g->rd16(rec)) + x));
    g->wr16(out + 2, y);
    g->wr16(out + 6, (int16_t)(sw(g->rd16(rec + 2)) + y));
}

void RGlyphPlaceSmall(const RGuest70 *g, uint32_t p, uint32_t table, uint32_t offA, uint32_t offB, uint32_t scratch,
                      RCall8 pre, RCall8 sel, RCall8 rect)
{
    pre(p, 0, 0, 0, 0, 0, 0, 0);
    uint32_t base = g->rd32(p + 200);
    uint32_t a = g->rd32(base), b = g->rd32(base + 4);
    if (b == 0 || s16(g, b + 0xb4e) == 0) return;
    uint32_t i = sel(5000, 0, 0, 0, 0, 0, 0, 0);
    for (uint32_t k = 0; k < 8; k += 2)
        g->wr16(scratch + k, 0);
    uint32_t u = g->rd16(a + 0x15c);
    if ((int32_t)u <= (int32_t)s16(g, b + 0x68) - (int32_t)s16(g, b + 0x6c) && g->rd32(b + 0xb58) == 0 &&
        u == (uint32_t)((int32_t)s16(g, b + 0x232) - (int32_t)s16(g, b + 0x6c))) {
        int32_t ii = (int16_t)i;
        uint16_t sx = g->rd16(g->rd32(table + offA + ii * 4) + 6), sy = g->rd16(g->rd32(table + offB + ii * 4) + 6);
        int16_t x = (int16_t)(sw(sx) + s16(g, b + 0x74 + u * 8));
        int16_t y = (int16_t)(sw(sy) + s16(g, b + 0x76 + u * 8));
        rect((uint32_t)ii, 3, (uint32_t)(int32_t)x, (uint32_t)(int32_t)y, scratch, 0, 0, 0);
    }
}

void RGlyphPlaceLarge(const RGuest70 *g, uint32_t p, uint32_t table, uint32_t offA, uint32_t offB, uint32_t scratch,
                      RCall8 pre, RCall8 sel, RCall8 rect)
{
    uint32_t base = g->rd32(p + 200);
    uint32_t a = g->rd32(base), b = g->rd32(base + 4);
    if (b == 0 || s16(g, b + 0xb4e) == 0) return;
    if (a != 0 && g->rd32(b + 0xb58) == 0 &&
        (uint32_t)g->rd16(a + 0x15c) == (uint32_t)((int32_t)s16(g, b + 0x232) - (int32_t)s16(g, b + 0x6c)) &&
        s16(g, b + 0xb94) == 0x47b7) {
        uint32_t i = sel(5000, 0, 0, 0, 0, 0, 0, 0);
        for (uint32_t k = 0; k < 8; k += 2)
            g->wr16(scratch + k, 0);
        int32_t ii = (int16_t)i;
        uint32_t u = g->rd16(a + 0x15c);
        uint16_t sx = g->rd16(g->rd32(table + offA + ii * 4) + 0x10e),
                 sy = g->rd16(g->rd32(table + offB + ii * 4) + 0x10e);
        int16_t x = (int16_t)(sw(sx) + s16(g, b + 0x6ec + u * 8));
        int16_t y = (int16_t)(sw(sy) + s16(g, b + 0x6ee + u * 8));
        rect((uint32_t)ii, 0x87, (uint32_t)(int32_t)x, (uint32_t)(int32_t)y, scratch, 0, 0, 0);
    }
    pre(p, 0, 0, 0, 0, 0, 0, 0);
}

uint32_t RAppendResourceChunkTo(const RGuest70 *g, uint32_t self, uint32_t chunk, uint32_t typeId, uint32_t category,
                                RMsg113 msg, RMsg3_127 msg3, RAssertFail127 assertFail, RCall8 dictGet, RCall8 dictSet,
                                RCall8 fmt)
{
    if (chunk == 0) return 0;
    if ((uint8_t)msg(chunk, "isComposite", 0, 0) != 0 || typeId == 0) return 0;
    uint32_t lock = g->rd32(self + 24), dict = g->rd32(self + 20);
    msg(lock, "lock", 0, 0);
    if (dict == 0) assertFail(self, 0x11c);
    uint32_t grp = dictGet(dict, typeId, 0, 0, 0, 0, 0, 0);
    if (grp == 0) {
        uint32_t n = msg3(msg(0, "alloc", 0, 0), "initWithType:startIdentifier:", typeId, category, 1);
        if (n != 0) {
            dictSet(dict, typeId, n, 0, 0, 0, 0, 0);
            msg(n, "release", 0, 0);
            grp = n;
        }
    }
    uint32_t r = msg(grp, "appendChunk:", chunk, 0);
    msg(lock, "unlock", 0, 0);
    if ((int16_t)r != 0) return fmt(0, 0, 0, 0, 0, 0, 0, 0);
    return 0;
}
