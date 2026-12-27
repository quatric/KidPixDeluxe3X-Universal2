#include "RLeaf73.h"
#include <string.h>

uint32_t RMaskIfNonZero(int16_t s)
{
    return s == 0 ? 0 : 0x700;
}
uint32_t RZeroToMinusOne16(int v)
{
    return v == 0 ? 0xffffu : 1u;
}

void RSendFlagMsg(const RGuest70 *g, uint32_t obj, int16_t v, int16_t (*get)(uint32_t),
                  void (*send)(uint32_t, const RMsg73 *))
{
    RMsg73 m;
    g->wr16(obj + 0x12, v);
    m.value = get(obj);
    m.pad = 0;
    m.code = v == 0 ? 4 : 3;
    m.extra = 0;
    send(obj, &m);
}

int RInnerExtent(const RGuest70 *g, uint32_t obj)
{
    uint32_t in = g->rd32(g->rd32(obj + 0x18));
    return g->rd16(in + 0x22) - g->rd16(in + 0x20);
}

int RInnerShortPlus1(const RGuest70 *g, uint32_t obj)
{
    return g->rd16(g->rd32(g->rd32(obj + 0x24)) + 0x14) + 1;
}

int16_t RInnerShortAt(const RGuest70 *g, uint32_t obj, uint16_t idx)
{
    return g->rd16(g->rd32(g->rd32(obj + 0x18)) + 0x60 + (uint32_t)idx * 2);
}

void RInitSlots(const RGuest70 *g, uint32_t rec, uint32_t a, void (*call)(void))
{
    g->wr32(rec, a);
    g->wr32(rec + 8, 0);
    g->wr32(rec + 0xc, 0xffffffffu);
    g->wr32(rec + 0x14, 0xffffffffu);
    g->wr32(rec + 0x18, 0xffffffffu);
    g->wr32(rec + 0x10, 0xffffffffu);
    g->wr32(rec + 0x20, 0);
    g->wr32(rec + 0x24, 0);
    call();
}

void RBumpStates(const RGuest70 *g, uint32_t recA, uint32_t recB, void (*call)(void))
{
    g->wr32(recA + 0x20, 1);
    g->wr32(recA + 0x10, 0);
    g->wr32(recB + 0x1c, g->rd32(recB + 0x1c) + 1);
    call();
}

static uint16_t sw(uint16_t v)
{
    return (uint16_t)((v << 8) | (v >> 8));
}

void RCallSwapped4(const uint16_t *p, uint32_t x, uint32_t y, uint32_t z,
                   void (*call)(uint32_t, uint32_t, int32_t, uint32_t, const uint16_t *, uint32_t, uint32_t, uint32_t))
{
    call(sw(p[0]), sw(p[1]), (int16_t)sw(p[2]), sw(p[3]), p + 4, x, y, z);
}

void RRebaseBuffer(const RGuest70 *g, uint32_t obj, int32_t n)
{
    uint32_t base = g->rd32(obj + 0x20);
    g->wr32(obj + 0x14, base);
    g->wr32(obj + 0x10, base);
    g->wr32(obj + 0x18, base + (uint32_t)n);
    g->wr32(obj + 0x14, g->rd32(obj + 0x14) + (g->rd32(obj + 8) - g->rd32(obj + 4)));
    g->wr32(obj + 4, base);
    g->wr32(obj + 0xc, base + (uint32_t)n);
}

void RStoreRectAndClear(const RGuest70 *g, uint32_t obj, const uint32_t src[4], int16_t srcShort, uint32_t extra,
                        uint32_t a, uint32_t b, void (*call)(void))
{
    g->wr32(obj + 8, src[0]);
    g->wr32(obj + 0xc, src[1]);
    g->wr32(obj + 0x10, src[2]);
    g->wr32(obj + 0x14, src[3]);
    g->wr16(obj + 0x18, srcShort);
    g->wr32(obj + 0x1c, extra);
    g->wr16(a, 0);
    g->wr16(b, 0);
    call();
}

void RSetResultAndKind(const RGuest70 *g, uint32_t obj, uint32_t result)
{
    g->wr32(obj + 0x20, result);
    g->wr32(obj + 0x30, (g->rd32(obj + 0x54) == 0x20) + 0x8057u);
}

void RSendShortVia(int16_t v, void (*call)(int, const void *))
{
    uint8_t buf[12];
    memset(buf, 0, sizeof buf);
    memcpy(buf, &v, 2);
    call(2, buf);
}

void RSendByteVia(uint8_t v, void (*call)(int, const void *))
{
    uint8_t buf[12];
    memset(buf, 0, sizeof buf);
    buf[0] = v;
    call(1, buf);
}
