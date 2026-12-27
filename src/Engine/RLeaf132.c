#include "RLeaf132.h"

static uint32_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}

void RRestoreWindowState(const RGuest70 *g, uint32_t p, uint32_t dat, uint32_t gAddr, uint32_t scratch, RCall8 view,
                         RCall8 clip, RCall8 draw, RCall8 focus, RCall8 show, RCall8 finish)
{
    g->wr32(scratch, g->rd32(p + 0xa0));
    g->wr32(scratch + 4, g->rd32(p + 0xa4));
    clip(scratch, view(dat, 0, 0, 0, 0, 0, 0, 0), 0, 0, 0, 0, 0, 0);
    uint32_t a, b;
    if (g->rd16(scratch) < g->rd16(scratch + 4) && g->rd16(scratch + 2) < g->rd16(scratch + 6)) {
        a = g->rd32(scratch);
        b = g->rd32(scratch + 4);
    } else {
        a = g->rd32(p + 0xa0);
        b = g->rd32(p + 0xa4);
    }
    draw(a, b, 0, 0, 0, 0, 0, 0);
    g->wr32(p + 0x5c, g->rd32(p + 0x90));
    g->wr32(p + 0x4c, g->rd32(p + 0x50));
    uint32_t flags = g->rd32(p + 0x88);
    g->wr32(p + 0x1c, g->rd32(p + 0x24));
    g->wr32(p + 0x88, flags & 0xff7fffffu);
    if ((flags & 0x800) != 0) focus(p, p + 0x72, 0, 0, 0, 0, 0, 0);
    if ((rb(g, p + 0x89) & 2) != 0) show(p, 1, 0, 0, 0, 0, 0, 0);
    g->wr16(p + 0x38, g->rd16(p + 0x86));
    uint32_t t = g->rd32(gAddr);
    g->wr16(t + 0x82, 0);
    g->wr16(t + 0x84, (int16_t)(g->rd16(t + 0x84) - 1));
    if (g->rd16(t + 0x7e) != 0) finish(0, 0, 0, 0, 0, 0, 0, 0);
}

uint32_t RAlertKindStrings(const RGuest70 *g, uint32_t kind, uint32_t out, uint32_t scratch, RMakeStr132 makeDisk,
                           RMakeStr132 make, RCall8 getStr, RLogStr132 logf, RCall8 destroy, RCall8 destroyDisk)
{
    uint32_t k = g->rd32(kind);
    const char *table = "ContentStrings", *key = 0;
    uint32_t s = scratch;
    switch (k) {
    case 0:
        makeDisk(scratch + 0x40, "appDiskName", "Kid Pix 3D");
        make(s, "ContentStrings", "fatal");
        logf(getStr(s, 0, 0, 0, 0, 0, 0, 0), "Rembrandt", 4);
        g->wr16(out, 1);
        destroy(s, 0, 0, 0, 0, 0, 0, 0);
        destroyDisk(scratch + 0x40, 0, 0, 0, 0, 0, 0, 0);
        return 0;
    case 1:
        table = "GeneralStrings";
        key = "AppName";
        break;
    case 2:
        key = "volLocked";
        break;
    case 4:
        key = "volWriteProtect";
        break;
    default:
        break;
    }
    if (key != 0) {
        make(s, table, key);
        logf(getStr(s, 0, 0, 0, 0, 0, 0, 0), "Rembrandt", 4);
        destroy(s, 0, 0, 0, 0, 0, 0, 0);
    }
    if (k >= 1 && k <= 4) g->wr16(out, 0);
    return 0;
}
