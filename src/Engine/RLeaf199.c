#include "RLeaf199.h"

void RFrameCollectionRelayout(const RGuest70 *g, uint32_t self, uint32_t frameRect, uint32_t wh, RMsg113 msg,
                              void (*superSetFrame)(uint32_t self, uint32_t x, uint32_t y, uint32_t w, uint32_t h))
{
    msg(self, "layout", 0, 0);
    uint32_t sup = msg(self, "superview", 0, 0);
    uint32_t w = g->rd32(wh), h = g->rd32(wh + 4);
    msg(self, "convertSize:fromView:", w, sup);
    msg(self, "adjustSizeToFit:", w, h);
    sup = msg(self, "superview", 0, 0);
    msg(self, "convertSize:toView:", w, sup);
    superSetFrame(self, g->rd32(frameRect), g->rd32(frameRect + 4), g->rd32(wh), g->rd32(wh + 4));
    msg(self, "setNeedsDisplay:", 1, 0);
}

uint64_t RClippedBounds(const RGuest70 *g, uint32_t self, uint32_t gAddr, uint32_t scratchA, uint32_t scratchB,
                        RCall8 clip)
{
    uint32_t w0 = g->rd32(gAddr), w1 = g->rd32(gAddr + 4);
    g->wr32(scratchA, w0);
    g->wr32(scratchA + 4, w1);
    g->wr32(scratchB, w0);
    g->wr32(scratchB + 4, w1);
    clip(scratchA, g->rd32(self + 0x84) + 0xa0, 0, 0, 0, 0, 0, 0);
    clip(scratchB, g->rd32(self + 0x80) + 0xa0, 0, 0, 0, 0, 0, 0);
    uint32_t b1 = g->rd32(scratchB + 4);
    uint16_t lo = (uint16_t)b1, hi = (uint16_t)(b1 >> 16);
    if (lo == 0) lo = (uint16_t)w1;
    if (hi == 0) hi = (uint16_t)(w1 >> 16);
    return (uint64_t)g->rd32(scratchA) | ((uint64_t)lo << 32) | ((uint64_t)hi << 48);
}
