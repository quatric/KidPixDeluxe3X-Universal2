#include "RLeaf208.h"

uint32_t RRemoveEntryByKey(const RGuest70 *g, uint32_t self, uint32_t key, RCall8 recOf, RCall8 match, RCall8 del,
                           RCall8 eraseEntry, RCall8 invalidate, RVcall75 vc)
{
    uint32_t vec = g->rd32(self + 0x248);
    uint32_t n = (uint32_t)((int32_t)(g->rd32(self + 0x24c) - vec) >> 2);
    uint32_t i = 0, entry, rec;
    int16_t idx;
    for (;;) {
        idx = (int16_t)i;
        if (i == n) return 0;
        entry = g->rd32(g->rd32(self + 0x248) + i * 4);
        rec = recOf(entry, 0, 0, 0, 0, 0, 0, 0);
        uint32_t m = match(key, g->rd32(rec + 0x200), 0, 0, 0, 0, 0, 0);
        i++;
        if ((uint8_t)m != 0) break;
    }
    del(rec, 0, 0, 0, 0, 0, 0, 0);
    if (entry != 0) vc(entry, 4, 0, 0, 0, 0, 0);
    uint32_t result = 0;
    if (n != 1) {
        uint32_t next = (uint32_t)(int32_t)idx + 1;
        if (n <= next) next = (uint32_t)((int32_t)idx - 1);
        uint32_t r2 = recOf(g->rd32(g->rd32(self + 0x248) + next * 4), 0, 0, 0, 0, 0, 0, 0);
        result = g->rd32(r2 + 0x200);
    }
    eraseEntry(self + 0x248, (uint32_t)(int32_t)idx * 4 + g->rd32(self + 0x248), 0, 0, 0, 0, 0, 0);
    g->wr16(self + 0x68, (int16_t)((int32_t)(g->rd32(self + 0x24c) - g->rd32(self + 0x248)) >> 2));
    int32_t last = (int16_t)g->rd16(self + 0x6a) - 1;
    uint32_t lo = (uint16_t)((int16_t)g->rd16(self + 0x258 + last * 8) + 0x14);
    uint32_t hi = (uint32_t)(uint16_t)(g->rd16(self + 0x25a + last * 8) + 0x1e);
    invalidate(g->rd32(self + 0x254), lo | (hi << 16), 0, 0, 0, 0, 0, 0);
    int16_t sel = (int16_t)g->rd16(self + 0x232);
    if (sel == idx) {
        g->wr16(self + 0x232, (int16_t)0xffff);
        g->wr16(self + 0x6f2, (int16_t)0xffff);
    } else if (idx < sel) {
        g->wr16(self + 0x232, (int16_t)(sel - 1));
        g->wr16(self + 0x6f2, (int16_t)(g->rd16(self + 0x6f2) - 1));
    }
    vc(self, 0xa4, 0, 0, 0, 0, 0);
    g->wr16(self + 0x6e8, 0);
    return result;
}
