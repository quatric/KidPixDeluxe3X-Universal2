#include "RLeaf172.h"

void RParseMilestone(const RGuest70 *g, uint32_t self, uint32_t builderOff, uint32_t name, RMsg113 msg, RVcall75 vcall,
                     RCallPair151 pointFromString, RDoubleCall111 floatValue)
{
    uint32_t builder = g->rd32(self + builderOff);
    if ((uint8_t)msg(name, "isEqualToString:", 0, 0) != 0) {
        uint32_t sc = msg(0, "alloc", 0, 0);
        uint32_t cur = msg(self, "currentStringValue", 0, 0);
        sc = msg(sc, "initWithString:", cur, 0);
        msg(sc, "scanDouble:", 0, 0);
        vcall(builder, 0x38, 0, 0, 0, 0, 0);
        msg(sc, "release", 0, 0);
        return;
    }
    if ((uint8_t)msg(name, "isEqualToString:", 1, 0) != 0) {
        uint32_t cur = msg(self, "currentStringValue", 0, 0);
        uint64_t p = pointFromString(cur, 0, 0, 0);
        vcall(builder, 0x3c, (uint32_t)p, (uint32_t)(p >> 32), 0, 0, 0);
        return;
    }
    uint32_t slot;
    if ((uint8_t)msg(name, "isEqualToString:", 2, 0) != 0)
        slot = 0x40;
    else if ((uint8_t)msg(name, "isEqualToString:", 3, 0) != 0)
        slot = 0x44;
    else
        return;
    uint32_t cur = msg(self, "currentStringValue", 0, 0);
    float v = (float)floatValue(cur);
    union
    {
        float f;
        uint32_t u;
    } c;
    c.f = v;
    vcall(builder, slot, c.u, 0, 0, 0, 0);
}

void RFontControlHit(const RGuest70 *g, uint32_t ctl, uint32_t index, int32_t part, uint32_t scratch, RCall8 op,
                     RDoubleCall111 timeF, RCreateEvent172 create)
{
    uint32_t ref = op(1, ctl, 0, 0, 0, 0, 0, 0);
    uint32_t count = 0;
    if (g->rd32(ref + 0x28) != 0) count = op(2, g->rd32(ref + 0x28), 0, 0, 0, 0, 0, 0);
    if (part == 5) {
        if (index != 0 && index <= count) {
            uint32_t item = op(3, g->rd32(ref + 0x28), index - 1, 0, 0, 0, 0, 0);
            g->wr32(scratch, item);
            if (item != 0) {
                op(4, g->rd32(ref + 0x14), 0, 0x63667374, 4, scratch, 0, 0);
                op(5, g->rd32(ref), 0, 0, 0, 0, 0, 0);
            }
        }
    } else if (part == 7) {
        g->wr32(scratch, 0);
        if (create(timeF(0), scratch) != 0) return;
        uint32_t ev = g->rd32(scratch);
        g->wr32(scratch + 8, 2);
        g->wr32(scratch + 12, 0x43686e67);
        g->wr32(scratch + 16, 0);
        g->wr16(scratch + 20, 0);
        g->wr32(scratch + 0x20, op(8, 0, 0, 0, 0, 0, 0, 0));
        op(9, ev, 0x2d2d2d2d, 0x68636d64, 0xe, scratch + 8, 0, 0);
        op(9, ev, 0x6b6d6f64, 0x6d61676e, 4, scratch + 0x20, 0, 0);
        uint32_t win = op(10, ctl, 0, 0, 0, 0, 0, 0);
        uint32_t tgt = op(11, win, 0, 0, 0, 0, 0, 0);
        op(12, ev, tgt, 0, 0, 0, 0, 0);
        op(13, ev, 0, 0, 0, 0, 0, 0);
    }
}
