#include "RGlyphWalk.h"

static unsigned be16(const uint8_t *p)
{
    return (unsigned)(p[0] << 8 | p[1]);
}
static uint32_t be32(const uint8_t *p)
{
    return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3];
}

int RGlyphWalk(const RGlyphTable *t, RGlyphCallback cb, void *ctx)
{
    const uint8_t *g = t->groups;
    uint32_t tag = be32(g);
    unsigned off = be16(g + 4);
    if (off == 0 || t->size < off + 2) return 2;
    const uint8_t *entries = t->data + off;
    const uint8_t *extra = t->data + be16(g + 6);
    unsigned group = 0, idx = 0;
    for (;;) {
        if (be16(entries) == idx) {
            group++;
            if (t->nGroups == group) return 0;
            g = t->groups + group * 8;
            tag = be32(g);
            off = be16(g + 4);
            if (off == 0 || t->size < off + 2) return 2;
            entries = t->data + off;
            extra = t->data + be16(g + 6);
            idx = 0;
        }
        unsigned id = be16(entries + 2 + 4 * idx);
        unsigned loc = be16(entries + 4 + 4 * idx);
        if (loc == 0) return 2;
        if ((int)t->nLocs <= (int)(loc - 1)) return 2;
        uint32_t extraOff = 0;
        unsigned n = be16(extra);
        for (unsigned j = 0; j != n; j++) {
            const uint8_t *e = extra + 2 + 4 * j;
            unsigned v = be16(e);
            if (loc == be16(e + 2) && v < t->extraLimit) {
                extraOff = v + t->addExtra;
                break;
            }
        }
        const uint8_t *l = t->locs + loc * 10 - 10;
        uint32_t rec[5];
        rec[0] = tag;
        rec[1] = id;
        rec[2] = extraOff;
        rec[3] = be32(l) + t->addLoc;
        rec[4] = (uint32_t)(l[7] & 7) * 0x1000000u + (uint32_t)l[6] * 0x10000u + be16(l + 4);
        if (cb(ctx, rec) != 0) return 0;
        idx++;
    }
}
