#include "RLeaf183.h"

void RAnimStartElement(const RGuest70 *g, uint32_t self, uint32_t builderOff, uint32_t element, RMsg113 msg,
                       RVcall75 vcall)
{
    uint32_t builder = g->rd32(self + builderOff);
    uint32_t top = msg(self, "topElementName", 0, 0);
    if ((uint8_t)msg(top, "isEqualToString:", 0, 0) != 0 && (uint8_t)msg(element, "isEqualToString:", 1, 0) != 0) {
        vcall(builder, 0x2c, 0, 0, 0, 0, 0);
        return;
    }
    if ((uint8_t)msg(element, "isEqualToString:", 0, 0) == 0) return;
    vcall(builder, 0x30, 0, 0, 0, 0, 0);
}

uint64_t RGuardedRecordRead(uint32_t p1, uint32_t p2, uint32_t p3, RVcall75 vcall, RCall8 read, RCall8 report)
{
    if ((uint8_t)vcall(p1, 0x18, 0, 0, 0, 0, 0) == 0) {
        report(0x286f, 0, 0, 0, 0, 0, 0, 0);
        return 0xffffffffffffffffull;
    }
    read(p2, p3, p1 + 4, 0, 0, 0, 0, 0);
    report(0, 0, 0, 0, 0, 0, 0, 0);
    return ((uint64_t)p3 << 32) | p2;
}

void RUpdateSixSlots(const RGuest70 *g, uint32_t self, uint32_t scratch, RVcall75 vcall, RCall8 apply)
{
    int16_t a = (int16_t)vcall(self, 0xb8, 0, 0, 0, 0, 0);
    uint32_t pt = vcall(self, 0xb8, 0, 0, 0, 0, 0);
    int16_t step = (int16_t)vcall(self, 0xd4, 0, 0, 0, 0, 0);
    if ((int16_t)g->rd16(self + 0x124) != 0) {
        int16_t low = (int16_t)pt, high = (int16_t)(pt >> 16);
        int16_t off = (int16_t)vcall(self, 0xd8, 0, 0, 0, 0, 0);
        int16_t q = step == 0 ? 0 : (int16_t)((int16_t)(high - a) / (int16_t)(step * 2));
        pt = (pt & 0xffff0000u) | (uint16_t)(int16_t)(low - (int16_t)(q - off));
    }
    g->wr32(scratch, pt);
    for (uint32_t i = 0; i < 6; i++) {
        uint32_t s = g->rd32(self + 0x98 + i * 4);
        if (s != 0) apply(s, scratch, 0, 0, 0, 0, 0, 0);
    }
}
