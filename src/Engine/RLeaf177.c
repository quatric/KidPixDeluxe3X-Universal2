#include "RLeaf177.h"

uint32_t RDrawStyledText(const RGuest70 *g, uint32_t self, uint32_t layout, uint32_t p3, uint32_t p4, uint32_t p5,
                         uint32_t arg6, uint32_t userRgn, uint32_t scratch, RVcall75 vcall, RCall8 op,
                         RDoubleCall111 toX, RFixed118 fromX)
{
    vcall(self, 0x34, 0, 0, 0, 0, 0);
    uint32_t r1 = op(1, 0, 0, 0, 0, 0, 0, 0);
    uint32_t r2 = op(1, 0, 0, 0, 0, 0, 0, 0);
    op(2, r1, 0, 0, 0, 0, 0, 0);
    if (userRgn == 0)
        op(3, r1, r2, 0, 0, 0, 0, 0);
    else
        op(4, r1, userRgn, r2, 0, 0, 0, 0);
    g->wr32(scratch, 0);
    uint32_t code = vcall(self, 0x68, scratch, 0, 0, 0, 0);
    if (code == 0) {
        op(5, g->rd32(self + 4), scratch + 8, 0, 0, 0, 0, 0);
        int32_t top = (int16_t)g->rd16(scratch + 8), bottom = (int16_t)g->rd16(scratch + 12);
        uint32_t fix = fromX((double)(top + bottom) - toX(arg6));
        op(6, g->rd32(scratch), scratch + 8, r2, 0, 0, 0, 0);
        g->wr32(scratch + 16, 0x7fff);
        g->wr32(scratch + 20, 4);
        g->wr32(scratch + 24, scratch);
        if (op(7, layout, 1, scratch + 16, scratch + 20, scratch + 24, 0, 0) != 0 ||
            op(8, layout, p3, p4, p5, fix, 0, 0) != 0)
            code = 0x2a37;
        vcall(self, 0x6c, g->rd32(scratch), 0, 0, 0, 0);
    }
    op(9, r1, 0, 0, 0, 0, 0, 0);
    op(10, r1, 0, 0, 0, 0, 0, 0);
    op(10, r2, 0, 0, 0, 0, 0, 0);
    vcall(self, 0x38, 0, 0, 0, 0, 0);
    return code;
}
