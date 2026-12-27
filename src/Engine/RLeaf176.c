#include "RLeaf176.h"
#include <math.h>
#include <string.h>

static float bitsf(uint32_t u)
{
    float f;
    memcpy(&f, &u, 4);
    return f;
}

void RReportMainDisplay(const RGuest70 *g, uint32_t gAddr, uint32_t scratch, RCall8 osVersion, RCall8 getMainDevice,
                        RCall8 bounds, RCall8 bitsPerPixel, RCall8 report)
{
    uint32_t depth, width, height;
    if (osVersion(0, 0, 0, 0, 0, 0, 0, 0) < 4) {
        uint32_t rec = g->rd32(getMainDevice(0, 0, 0, 0, 0, 0, 0, 0));
        depth = g->rd16(g->rd32(g->rd32(rec + 0x16)) + 0x20) & 0xffff;
        width = (uint16_t)((int16_t)g->rd16(rec + 0x28) - (int16_t)g->rd16(rec + 0x24));
        height = (uint16_t)((int16_t)g->rd16(rec + 0x26) - (int16_t)g->rd16(rec + 0x22));
    } else {
        bounds(scratch, 0, 0, 0, 0, 0, 0, 0);
        depth = bitsPerPixel(0, 0, 0, 0, 0, 0, 0, 0);
        width = (uint32_t)lrintf(bitsf(g->rd32(scratch + 8)));
        height = (uint32_t)lrintf(bitsf(g->rd32(scratch + 12)));
    }
    report(gAddr, depth & 0xffff, width & 0xffff, height & 0xffff, 0, 0, 0, 0);
}
