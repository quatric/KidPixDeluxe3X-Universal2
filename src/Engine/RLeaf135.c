#include "RLeaf135.h"

static uint32_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}
static uint16_t ld(const RGuest70 *g, uint32_t a)
{
    return (uint16_t)g->rd16(a);
}
static uint16_t sw16(uint16_t u)
{
    return (uint16_t)((u << 8) | (u >> 8));
}
static uint32_t sw32(uint32_t u)
{
    return (u >> 24) | ((u & 0xff0000) >> 8) | ((u & 0xff00) << 8) | (u << 24);
}

uint32_t RBuildAiffHeader(const RGuest70 *g, uint32_t srcp, uint32_t lenp, uint32_t out, uint32_t cap, uint16_t bits,
                          uint16_t channels, int32_t rate)
{
    uint32_t len = g->rd32(lenp);
    g->wr32(out, 0x4d524f46);
    g->wr32(out + 8, 0x46464941);
    g->wr32(out + 12, 0x4d4d4f43);
    g->wr32(out + 16, 0x12000000);
    g->wr16(out + 20, (int16_t)sw16(channels));
    uint16_t b = (int16_t)bits < 0 ? (uint16_t)(bits + 7) : bits;
    uint32_t d1 = (uint32_t)(int32_t)(int16_t)channels, d2 = (uint32_t)(int32_t)((int16_t)b >> 3);
    uint32_t frames = d1 != 0 && d2 != 0 ? (uint32_t)(((uint64_t)len / d1) / d2) : 0;
    g->wr32(out + 0x16, sw32(frames));
    g->wr16(out + 0x1a, (int16_t)sw16(bits));
    uint32_t at = out + 0x1c;
    if ((uint32_t)(rate - 0x2711) < 1999) {
        g->wr32(out + 0x1c, 0x44ac0c40);
        g->wr32(out + 0x20, 0);
        g->wr16(out + 0x24, 0);
        at = out + 0x26;
    }
    if ((uint32_t)(rate - 0x5209) < 1999) {
        g->wr32(at, 0x44ac0d40);
        g->wr32(at + 4, 0);
        g->wr16(at + 8, 0);
        at += 10;
    }
    if ((uint32_t)(rate - 0xa7f9) < 1999) {
        g->wr32(at, 0x44ac0e40);
        g->wr32(at + 4, 0);
        g->wr16(at + 8, 0);
        at += 10;
    }
    g->wr32(at, 0x444e5353);
    g->wr32(at + 4, sw32(len + 8));
    g->wr32(at + 8, 0);
    g->wr32(at + 12, 0);
    uint32_t total = len + 0x2e;
    if (total <= cap) {
        uint32_t src = g->rd32(srcp);
        for (uint32_t i = 0; i < len; i++)
            g->wr8(at + 16 + i, (uint8_t)rb(g, src + i));
        g->wr32(out + 4, sw32(total));
        return 0;
    }
    return 8;
}

uint32_t RSearchTable(const RGuest70 *g, uint32_t p1, uint32_t key, RCbPair135 cb, uint32_t arg, uint32_t scratch,
                      RCall8 open, RCall8 close, RCall8 errnoPtr)
{
    if (p1 == 0 || cb == 0) {
        g->wr32(errnoPtr(0, 0, 0, 0, 0, 0, 0, 0), 9);
        return 9;
    }
    uint32_t l20 = scratch, l24 = scratch + 4;
    g->wr32(l20, 0);
    g->wr32(l24, 0);
    open(p1, l20, l24, 0, 0, 0, 0, 0);
    uint32_t table = g->rd32(l24);
    uint32_t lo = 0, hi = (uint16_t)(g->rd16(table + 2) + 1);
    for (;;) {
        uint32_t mid = (uint32_t)((int32_t)(hi + lo) >> 1);
        if ((int16_t)mid == (int16_t)lo) break;
        uint32_t k = g->rd32(table + 4 + (mid - 1) * 8);
        if (k < key) {
            lo = mid;
            continue;
        }
        if (key < k) {
            hi = mid;
            continue;
        }
        uint32_t list = ld(g, table + 8 + (mid - 1) * 8) + table;
        uint16_t u = 0;
        int16_t s;
        do {
            if (ld(g, list) <= u) break;
            s = (int16_t)cb(list + (uint32_t)u * 4 + 2, arg);
            u++;
        } while (s == 0);
        break;
    }
    close(p1, g->rd32(l20), 0, 0, 0, 0, 0, 0);
    g->wr32(errnoPtr(0, 0, 0, 0, 0, 0, 0, 0), 0);
    return 0;
}

void RControlStateSwitch(const RGuest70 *g, uint32_t p, uint32_t w, RCall8 refresh, RCall8 measure, RCall8 limit,
                         RCall8 enable, RCall8 disable, RVcall75 vcall)
{
    uint32_t kind = g->rd32(w + 0x54);
    refresh(p, kind, 0, 0, 0, 0, 0, 0);
    int16_t s = (int16_t)g->rd32(p + 0x64);
    if (s == 0) s = (int16_t)((int16_t)measure(p, 0, 0, 0, 0, 0, 0, 0) + 1);
    uint16_t top = (uint16_t)limit(0, 0, 0, 0, 0, 0, 0, 0);
    uint16_t b = 0;
    uint16_t bound = 0;
    int16_t first = 0;
    switch (kind) {
    case 4:
        vcall(p, 0x24, w, 2, 0, 0, 0);
        disable(g->rd32(w + 0x40), 0, 0, 0, 0, 0, 0, 0);
        first = s;
        break;
    case 7:
        b = top;
        if ((uint16_t)(s + 0x17) <= top) b = (uint16_t)(s + 0x17);
        vcall(p, 0x24, w, 1, 0, 0, 0);
        disable(g->rd32(w + 0x40), 0, 0, 0, 0, 0, 0, 0);
        first = s;
        break;
    case 5:
        bound = (uint16_t)(s + 5);
        goto enable;
    case 6:
        bound = (uint16_t)(s + 3);
        goto enable;
    case 8:
        bound = (uint16_t)(s + 1);
    enable:
        b = top;
        if (bound <= top) b = bound;
        vcall(p, 0x24, w, 2 - (g->rd32(p + 0x2c) == 0), 0, 0, 0);
        enable(g->rd32(w + 0x40), 0, 0, 0, 0, 0, 0, 0);
        first = s;
        break;
    default:
        break;
    }
    vcall(p, 0x1c, w, (uint32_t)(int32_t)first, 1, 0, 0);
    vcall(p, 0x20, w, b, 1, 0, 0);
}
