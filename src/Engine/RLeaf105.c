#include "RLeaf105.h"
#include <string.h>

static uint32_t rd8(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}

void RSetEventsHandler(const RGuest70 *g, uint32_t self, uint32_t handler, uint32_t context)
{
    g->wr32(self + 44, handler);
    g->wr32(self + 48, context);
}

void RSetFontMenuCallback(const RGuest70 *g, uint32_t self, uint32_t callback, uint32_t context)
{
    g->wr32(self + 120, callback);
    g->wr32(self + 124, context);
}

void RFourCCString(uint32_t code, char out[5])
{
    for (int i = 0; i < 4; i++)
        out[i] = (char)(code >> (24 - 8 * i));
    out[4] = 0;
}

void RFrameItemRect(const RGuest70 *g, uint32_t self, uint32_t out)
{
    for (uint32_t k = 0; k < 16; k += 4)
        g->wr32(out + k, g->rd32(self + 12 + k));
}

void RChunkGroupType(const RGuest70 *g, uint32_t self, uint32_t off, uint32_t *identifier, uint32_t *category)
{
    *identifier = g->rd32(self + off);
    *category = g->rd32(self + off + 4);
}

void RPathAddLine(const RGuest70 *g, uint32_t p, int32_t x, int32_t y, RCall8 add)
{
    uint32_t path = g->rd32(g->rd32(p + 0x2c) + g->rd32(p + 0x38) * 4);
    add(path, 0, (uint32_t)x, (uint32_t)y, 0, 0, 0, 0);
}

void RPathAddCurve(const RGuest70 *g, uint32_t p, int32_t x1, int32_t y1, int32_t x2, int32_t y2, int32_t x3,
                   int32_t y3, RCall8 add)
{
    uint32_t path = g->rd32(g->rd32(p + 0x2c) + g->rd32(p + 0x38) * 4);
    add(path, 0, (uint32_t)x1, (uint32_t)y1, (uint32_t)x2, (uint32_t)y2, (uint32_t)x3, (uint32_t)y3);
}

int RRequestChangeUser(const RGuest70 *g, uint32_t self, uint32_t gAddr, RCall8 perform)
{
    if (g->rd32(gAddr) != 0 || (rd8(g, self + 152) & 1) != 0) return 0;
    perform(self, 0, 0, 0, 0, 0, 0, 0);
    return 1;
}
