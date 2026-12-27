#include "RLeaf190.h"

static int16_t s16(const RGuest70 *g, uint32_t a)
{
    return (int16_t)g->rd16(a);
}
static uint16_t sw(uint16_t v)
{
    return (uint16_t)(v << 8 | v >> 8);
}

uint32_t RArchiveChunkLookup(const RGuest70 *g, uint32_t self, uint32_t typeId, uint32_t identifier, uint32_t scratch,
                             RMsg113 msg, RMsg3_127 msg3, RCall8 fmt, RCall8 find)
{
    uint32_t archive = g->rd32(self + 4);
    if (archive == 0 || ((g->rd32((self + 8) & ~3u) >> (((self + 8) & 3u) * 8)) & 0xff) == 0) return 0;
    uint32_t name = fmt(identifier, (uint32_t)((int32_t)typeId >> 24), (uint32_t)(int32_t)(int8_t)(typeId >> 16),
                        (uint32_t)(int32_t)(int8_t)(typeId >> 8), (uint32_t)(int32_t)(int8_t)typeId, 0, 0, 0);
    uint32_t key = msg(name, "UTF8String", 0, 0);
    find(scratch, archive, key, 0, 0, 0, 0, 0);
    if (g->rd32(scratch) != 0 && g->rd32(scratch + 12) != 0)
        return msg3(0, "chunkWithBytesNoCopy:length:bytesOwner:", g->rd32(scratch), g->rd32(scratch + 8),
                    g->rd32(scratch + 4));
    return 0;
}

void RPlaceSixSlots(const RGuest70 *g, uint32_t self, uint32_t scratch, RVcall75 vcall, RCall8 apply)
{
    int16_t a = (int16_t)vcall(self, 0xb8, 0, 0, 0, 0, 0);
    uint32_t pt = vcall(self, 0xb8, 0, 0, 0, 0, 0);
    uint32_t pt2 = pt;
    int16_t step = (int16_t)vcall(self, 0xd4, 0, 0, 0, 0, 0);
    if ((int16_t)g->rd16(self + 0x124) != 0) {
        int16_t low = (int16_t)pt, high = (int16_t)(pt >> 16);
        int16_t off = (int16_t)vcall(self, 0xd8, 0, 0, 0, 0, 0);
        int16_t q = step == 0 ? 0 : (int16_t)((int16_t)(high - a) / (int16_t)(step * 2));
        pt = (pt & 0xffff0000u) | (uint16_t)(int16_t)(q + low + off);
        int16_t off2 = (int16_t)vcall(self, 0xd8, 0, 0, 0, 0, 0);
        pt2 = (pt2 & 0xffff0000u) | (uint16_t)(int16_t)((q + low) - off2);
    }
    g->wr32(scratch, pt2);
    g->wr32(scratch + 4, pt);
    for (uint32_t k = 0; k < 6; k++) {
        uint32_t s = g->rd32(self + 0x98 + k * 4);
        if (s != 0) apply(s, (k == 3 || k == 4) ? scratch : scratch + 4, 0, 0, 0, 0, 0, 0);
    }
}

uint64_t RMeasureSlotBox(const RGuest70 *g, uint32_t self, RVcall75 vcall, RVcallPair190 vpair)
{
    int16_t n = (int16_t)vcall(self, 0xd4, 0, 0, 0, 0, 0);
    int16_t w = 0, h = 0;
    for (int32_t i = 0; n != i && -1 < n - i; i++) {
        uint32_t s = g->rd32(self + (0x26 + n - 1 - i) * 4);
        if (s != 0) {
            w = (int16_t)(w + (s16(g, s + 0xac) - s16(g, s + 0xa8)));
            int16_t hh = (int16_t)(s16(g, s + 0xae) - s16(g, s + 0xaa));
            if (h < hh) h = hh;
        }
    }
    uint64_t r = vpair(self, 0x30);
    int16_t left = (int16_t)r;
    int16_t top = (int16_t)(r >> 48);
    int16_t right = (int16_t)(r >> 32);
    int16_t off = 0;
    if ((int16_t)g->rd16(self + 0x124) != 0) off = (int16_t)vcall(self, 0xd8, 0, 0, 0, 0, 0);
    int32_t span = (int32_t)right - (int32_t)left;
    if (span <= w + 5 + (int32_t)off) top = (int16_t)(top + 1 + h);
    int16_t x = (int16_t)(left + (int16_t)(span / 2));
    uint32_t lo = ((uint32_t)(uint16_t)top << 16) | (uint16_t)x;
    uint32_t hi = ((uint32_t)(uint16_t)(int16_t)(top + h) << 16) | (uint16_t)(int16_t)(w + x);
    return ((uint64_t)hi << 32) | lo;
}

void RAdjustGlyphTriples(const RGuest70 *g, uint32_t p, uint32_t table, uint32_t offA, uint32_t offB)
{
    if (s16(g, p + 0x3e) == -1 && s16(g, p + 0x40) == -1) return;
    int32_t i = s16(g, p + 0x40);
    uint32_t a = g->rd32(table + offA + i * 4), b = g->rd32(table + offB + i * 4);
    int16_t count = s16(g, g->rd32(table + 0x104 + i * 4));
    int16_t idx = s16(g, p + 0xde);
    uint32_t t = p + 0xe4;
    while (idx != 0) {
        if (idx <= count && idx != -1) {
            g->wr16(t - 4, (int16_t)(s16(g, t - 4) - sw(g->rd16(a + idx * 2))));
            g->wr16(t - 2, (int16_t)(s16(g, t - 2) - sw(g->rd16(b + s16(g, t - 6) * 2))));
        }
        idx = s16(g, t);
        t += 6;
    }
}
