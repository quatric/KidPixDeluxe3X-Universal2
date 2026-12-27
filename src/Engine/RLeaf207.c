#include "RLeaf207.h"

static int16_t mapY(const RGuest70 *g, uint32_t self, int16_t y, int16_t (*scale)(int32_t v, uint32_t ratio))
{
    if ((int16_t)g->rd32(self + 0x58) == 0)
        return (int16_t)((int16_t)g->rd16(self + 0x26) - (int16_t)g->rd16(self + 0x2a) + y);
    return (int16_t)(scale((int32_t)y - (int16_t)g->rd16(self + 0x2a), g->rd32(self + 0x60)) +
                     (int16_t)g->rd16(self + 0x26));
}

static int16_t mapX(const RGuest70 *g, uint32_t self, int16_t x, int16_t (*scale)(int32_t v, uint32_t ratio))
{
    if ((int16_t)g->rd16(self + 0x56) == 0)
        return (int16_t)((int16_t)g->rd32(self + 0x24) - (int16_t)g->rd32(self + 0x28) + x);
    return (int16_t)(scale((int32_t)x - (int16_t)g->rd32(self + 0x28), g->rd32(self + 0x5c)) +
                     (int16_t)g->rd32(self + 0x24));
}

uint32_t RScaledLineTo(const RGuest70 *g, uint32_t self, int16_t x, int16_t y, RVcall75 vc, RCall8 begin, RCall8 end,
                       int16_t (*scale)(int32_t v, uint32_t ratio), uint32_t (*getPen)(void),
                       void (*moveTo)(int16_t h, int16_t v), void (*lineTo)(int16_t h, int16_t v))
{
    vc(self, 0x34, 0, 0, 0, 0, 0);
    begin(self, 0, 0, 0, 0, 0, 0, 0);
    uint16_t pen = g->rd16(self + 0x3e);
    if (pen < 2) {
        y = mapY(g, self, y, scale);
        x = mapX(g, self, x, scale);
    } else {
        uint16_t half = pen >> 1;
        uint32_t pt = getPen();
        int16_t pv = (int16_t)pt, ph = (int16_t)(pt >> 16);
        if (ph == x - half || pv == y - half || ph == x || pv == y) half = (uint16_t)(half * 2);
        moveTo((int16_t)(ph - half), (int16_t)(pv - half));
        y = mapY(g, self, y, scale);
        x = mapX(g, self, x, scale);
        y = (int16_t)(y - half);
        x = (int16_t)(x - half);
    }
    lineTo(x, y);
    end(self, 0, 0, 0, 0, 0, 0, 0);
    vc(self, 0x38, 0, 0, 0, 0, 0);
    return 0;
}
