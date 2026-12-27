#include "RLeaf202.h"

void RPathAnimEndElement(uint32_t self, uint32_t element, uint32_t sTop, uint32_t sA, uint32_t sB, uint32_t sC,
                         RMsg113 msg, void (*call)(uint32_t slot, uint32_t self, uint32_t arg))
{
    uint32_t top = msg(self, "topElementName", 0, 0);
    uint32_t slot;
    if ((uint8_t)msg(top, "isEqualToString:", sTop, 0) != 0) {
        if ((uint8_t)msg(element, "isEqualToString:", sC, 0) != 0) {
            slot = 0xd;
        } else if ((uint8_t)msg(element, "isEqualToString:", sTop, 0) != 0) {
            slot = 0x13;
        } else {
            msg(self, "parseMilestoneWithElementName:", element, 0);
            return;
        }
        call(slot, self, 0);
        return;
    }
    if ((uint8_t)msg(element, "isEqualToString:", sA, 0) != 0)
        slot = 0x14;
    else if ((uint8_t)msg(element, "isEqualToString:", sB, 0) != 0)
        slot = 0x15;
    else
        return;
    uint32_t cur = msg(self, "currentStringValue", 0, 0);
    uint32_t b = msg(cur, "boolValue", 0, 0);
    call(slot, self, b);
}

void RDrawStrokePolyline(const RGuest70 *g, uint32_t self, uint32_t ctx, uint32_t flagOff, uint32_t cntOff,
                         uint32_t rectOff, uint32_t (*getPt)(uint32_t base, int32_t idx),
                         void (*moveTo)(uint32_t ctx, float x, float y), void (*lineTo)(uint32_t ctx, float x, float y),
                         void (*fix)(void))
{
    int16_t ox = (int16_t)g->rd32(self + 0x6c);
    int16_t oy = (int16_t)(g->rd32(self + 0x70) >> 16);
    int16_t n = (int16_t)g->rd16(self + cntOff);
    uint32_t base = self + 0x120;
    if ((int16_t)g->rd16(self + flagOff) != 0) {
        uint32_t p2 = getPt(base, (int16_t)(n - 2));
        uint32_t p3 = getPt(base, (int16_t)(n - 1));
        int16_t x2 = (int16_t)p2, y2 = (int16_t)(p2 >> 16);
        moveTo(ctx, (float)(x2 - ox), (float)(oy - y2));
        lineTo(ctx, (float)((int16_t)p3 - ox), (float)(oy - (int16_t)(p3 >> 16)));
        g->wr16(self + 0x10e, y2);
        g->wr16(self + 0x10c, x2);
        g->wr16(self + 0x10a, y2);
        g->wr16(self + 0x108, x2);
        fix();
        return;
    }
    uint32_t p0 = getPt(base, 0);
    getPt(base, 0);
    moveTo(ctx, (float)((int16_t)p0 - ox), (float)(oy - (int16_t)(p0 >> 16)));
    for (int16_t i = 1; i < n; i++) {
        uint32_t p = getPt(base, i);
        lineTo(ctx, (float)((int16_t)p - ox), (float)(oy - (int16_t)(p >> 16)));
    }
    g->wr32(self + 0x108, g->rd32(self + rectOff));
    g->wr32(self + 0x10c, g->rd32(self + rectOff + 4));
}
