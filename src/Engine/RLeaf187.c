#include "RLeaf187.h"

void RFlipWindowRecord(const RGuest70 *g, uint32_t p, uint32_t scratch, RVcall75 vcall, RCall8 op)
{
    g->wr32(scratch, 0);
    uint32_t inst = op(1, 0, 0, 0, 0, 0, 0, 0);
    op(2, g->rd32(inst + 8), g->rd32(p + 8), (uint32_t)(int32_t)(int16_t)g->rd16(p + 0xc), scratch, 0, 0, 0);
    uint32_t w = g->rd32(scratch);
    if (w == 0) return;
    uint16_t s = (uint16_t)vcall(w, 0x30, 0, 0, 0, 0, 0);
    g->wr16(w + 0x3a, 1);
    uint32_t inst2 = op(1, 0, 0, 0, 0, 0, 0, 0);
    uint32_t r = op(7, g->rd32(inst2 + 8), w, (uint32_t)(int32_t)(int16_t)g->rd16(p + 0xe), g->rd32(p + 0x10), 0, 0, 0);
    g->wr16(p + 0xe, (int16_t)r);
    uint32_t obj = op(3, 0, 0, 0, 0, 0, 0, 0);
    if (obj != 0) {
        uint32_t o = op(4, obj, 0, 0, 0, 0, 0, 0);
        if (o != 0 && g->rd32(o + 0x88) != 0) {
            uint32_t a = g->rd32(g->rd32(o + 0x88) + 0x5c);
            if (a != 0) {
                uint32_t n = g->rd32(a + 0x58);
                if (n != 0 && g->rd32(n + 0xfc) == w) op(9, n, 0, 0, 0, 0, 0, 0);
            }
        }
    }
    uint32_t v = g->rd32(p + 0x10);
    if (v == 3)
        g->wr32(p + 0x10, 2);
    else if (v == 2)
        g->wr32(p + 0x10, 3);
    vcall(w, 0x2c, (uint32_t)(int32_t)(int16_t)g->rd16(p + 0x14), 0, 0, 0, 0);
    g->wr16(p + 0x14, (int16_t)s);
    g->wr16(w + 0x3a, 0);
    op(10, g->rd32(w + 0x20), g->rd32(w + 0x24), 0, 0, 0, 0, 0);
}

void RFlipWindowState(const RGuest70 *g, uint32_t p, uint32_t scratch, RVcall75 vcall, RCall8 op)
{
    uint32_t obj = op(3, 0, 0, 0, 0, 0, 0, 0);
    uint32_t owner = obj != 0 ? op(4, obj, 0, 0, 0, 0, 0, 0) : 0;
    g->wr32(scratch, 0);
    uint32_t table = g->rd32(p + 8);
    op(2, table, g->rd32(p + 0x48), (uint32_t)(int32_t)(int16_t)g->rd16(p + 0x46), scratch, 0, 0, 0);
    uint32_t w = g->rd32(scratch);
    if (w != 0) {
        int16_t f = (int16_t)g->rd32(w + 0x34);
        op(5, owner, 0, 0, 0, 0, 0, 0);
        int16_t cur = (int16_t)g->rd16(w + 0x34);
        if (f == 0) {
            if (cur == 0) {
                if ((int16_t)op(11, table, 0, 0, 0, 0, 0, 0) != 0) op(12, table, 1, 0, 0, 0, 0, 0);
                vcall(w, 0x40, 0, 0, 0, 0, 0);
                op(13, table, w, 0, 0, 0, 0, 0);
            }
        } else if (cur != 0) {
            vcall(w, 0x44, 0, 0, 0, 0, 0);
            op(14, table, w, 0, 0, 0, 0, 0);
            vcall(w, 0x2c, (int16_t)g->rd16(table + 0x2a6) == 0, 0, 0, 0, 0);
            op(15, table, w, 0, 0, 0, 0, 0);
        }
        op(6, owner, 0, 0, 0, 0, 0, 0);
    }
    op(16, p, 0, 0, 0, 0, 0, 0);
}
