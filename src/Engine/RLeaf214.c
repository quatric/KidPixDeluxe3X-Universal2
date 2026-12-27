#include "RLeaf214.h"

static uint8_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}
static uint16_t u16(const RGuest70 *g, uint32_t a)
{
    return (uint16_t)(rb(g, a) | (rb(g, a + 1) << 8));
}

uint32_t RResourceNameLookup(const RGuest70 *g, uint32_t id, uint32_t h, uint32_t outA, uint32_t outB, uint32_t name,
                             uint8_t maskByte, RCall8 deref, void (*setErr)(uint32_t code))
{
    uint32_t rec = h != 0 ? deref(h, 0, 0, 0, 0, 0, 0, 0) : 0;
    if (h == 0 || g->rd32(rec) != 0x524d4150 || (rb(g, rec + (uint32_t)(uint16_t)id * 0x1e + 0x3d) & maskByte) != 0) {
        setErr(0x28d5);
        return 0x28d5;
    }
    uint32_t t = deref(g->rd32(rec + 0x20), 0, 0, 0, 0, 0, 0, 0);
    uint16_t groups = u16(g, t + 2);
    for (uint16_t gi = 0; gi < groups; gi++) {
        uint32_t grp = t + u16(g, t + (gi * 4u + 4) * 2);
        uint16_t cnt = u16(g, grp);
        for (uint16_t k = 0; k < cnt; k++) {
            if ((uint16_t)id != u16(g, grp + (k * 2u + 2) * 2)) continue;
            if (outA != 0) g->wr32(outA, g->rd32(t + (gi * 4u + 2) * 2));
            if (outB != 0) g->wr16(outB, (int16_t)u16(g, grp + (k * 2u + 1) * 2));
            if (name != 0) {
                g->wr8(name, 0);
                uint32_t g2 = t + u16(g, t + (gi * 4u + 5) * 2);
                for (uint16_t k2 = 0; k2 != u16(g, g2); k2++) {
                    if ((uint16_t)id == u16(g, g2 + (k2 * 2u + 2) * 2)) {
                        uint32_t src = t + u16(g, g2 + (k2 * 2u + 1) * 2) + u16(g, t);
                        uint32_t i = 0;
                        for (; i < 0x20 && rb(g, src + i) != 0; i++)
                            g->wr8(name + i, rb(g, src + i));
                        for (; i < 0x20; i++)
                            g->wr8(name + i, 0);
                        g->wr8(name + 0x1f, 0);
                        break;
                    }
                }
            }
            setErr(0);
            return 0;
        }
    }
    setErr(0x28a3);
    return 0x28a3;
}

void RWalkDescriptors(const RGuest70 *g, uint32_t param1, RCall8 cb, uint32_t list, uint32_t ctx, uint32_t buf,
                      RCall8 xlat)
{
    int first = 0;
    for (uint32_t node = g->rd32(list + 8); node != 0; node = g->rd32(node)) {
        int32_t n = (int32_t)g->rd32(node + 12);
        if (n <= 0) continue;
        uint32_t kind = g->rd32(node + 8);
        uint32_t p = kind == 1 ? node + 16 : node + 12 * (uint32_t)n + 4;
        if (!first) {
            if (u16(g, p) == 3) {
                xlat(param1, g->rd32(p + 4), buf, kind, 0, 0, 0, 0);
                cb(1, buf, 1, ctx, 0, 0, 0, 0);
                cb(3, buf, 3, ctx, 0, 0, 0, 0);
            } else {
                cb(1, p + 4, 1, ctx, 0, 0, 0, 0);
            }
            n--;
            kind = g->rd32(node + 8);
            p += kind * 12;
            first = 1;
        }
        for (; n != 0; n--) {
            uint16_t tag = u16(g, p);
            if (tag != 0 && tag < 3) {
                cb(2, p + 4, 1, ctx, 0, 0, 0, 0);
                kind = g->rd32(node + 8);
            } else if (tag == 3) {
                xlat(param1, g->rd32(p + 4), buf, kind, 0, 0, 0, 0);
                cb(3, buf, 3, ctx, 0, 0, 0, 0);
                kind = g->rd32(node + 8);
            }
            p += kind * 12;
        }
    }
}
