#include "RLeaf188.h"
#include <string.h>

static void putD(const RGuest70 *g, uint32_t a, double d)
{
    uint32_t w[2];
    memcpy(w, &d, 8);
    g->wr32(a, w[0]);
    g->wr32(a + 4, w[1]);
}

static void build(const RGuest70 *g, uint32_t out, uint32_t in, uint32_t constMat, uint32_t scratch, RCall8 invert,
                  RCall8 mul)
{
    putD(g, scratch + 0x00, (double)(int32_t)g->rd32(in) * 1.52587890625e-05);
    putD(g, scratch + 0x08, (double)(int32_t)g->rd32(in + 8) * 1.52587890625e-05);
    putD(g, scratch + 0x10, (double)(int32_t)g->rd32(in + 16));
    putD(g, scratch + 0x18, (double)(int32_t)g->rd32(in + 4) * 1.52587890625e-05);
    putD(g, scratch + 0x20, (double)(int32_t)g->rd32(in + 12) * 1.52587890625e-05);
    putD(g, scratch + 0x28, (double)(int32_t)g->rd32(in + 20));
    putD(g, scratch + 0x30, 0.0);
    putD(g, scratch + 0x38, 0.0);
    putD(g, scratch + 0x40, 1.0);
    invert(scratch + 0x80, scratch, 0, 0, 0, 0, 0, 0);
    mul(scratch + 0x100, constMat, scratch + 0x80, 0, 0, 0, 0, 0);
    uint32_t r = scratch + 0x100;
    for (uint32_t i = 0; i < 8; i += 4) {
        g->wr32(out + i, g->rd32(r + i));
        g->wr32(out + 8 + i, g->rd32(r + 8 + i));
    }
    g->wr32(out + 0x10, 0);
    g->wr32(out + 0x14, 0);
    for (uint32_t i = 0; i < 8; i += 4) {
        g->wr32(out + 0x18 + i, g->rd32(r + 0x10 + i));
        g->wr32(out + 0x20 + i, g->rd32(r + 0x18 + i));
        g->wr32(out + 0x28 + i, g->rd32(r + 0x20 + i));
        g->wr32(out + 0x38 + i, g->rd32(r + 0x28 + i));
    }
    g->wr32(out + 0x30, 0);
    g->wr32(out + 0x34, 0);
}

void RBuildFixedMatrix(const RGuest70 *g, uint32_t out, uint32_t in, uint32_t constMat, uint32_t scratch, RCall8 invert,
                       RCall8 mul)
{
    build(g, out, in, constMat, scratch, invert, mul);
}

void RBuildScaledMatrix(const RGuest70 *g, uint32_t out, uint32_t in, uint16_t p3, uint16_t p4, uint32_t constMat,
                        uint32_t scratch, RCall8 invert, RCall8 mul)
{
    putD(g, constMat, 1.0 / (double)p3);
    putD(g, constMat + 0x20, 1.0 / (double)p4);
    build(g, out, in, constMat, scratch, invert, mul);
}
