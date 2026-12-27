#include "RLeaf170.h"
#include <string.h>

static uint32_t fbits(float f)
{
    uint32_t u;
    memcpy(&u, &f, 4);
    return u;
}
static float bitsf(uint32_t u)
{
    float f;
    memcpy(&f, &u, 4);
    return f;
}

void RPopUpCellDrawImage(const RGuest70 *g, uint32_t self, const uint32_t f[4], uint32_t inView, uint32_t scratch,
                         RMsg113 msg, RCall8 stret, RCall8 clip, RCall8 superDraw)
{
    uint32_t item = msg(self, "menuItem", 0, 0);
    uint32_t image = msg(item, "image", 0, 0);
    uint32_t title = msg(msg(self, "menuItem", 0, 0), "title", 0, 0);
    if (image != 0 && msg(title, "length", 0, 0) == 0) {
        msg(0, "saveGraphicsState", 0, 0);
        stret(scratch, inView, 0, 0, 0, 0, 0, 0);
        clip(g->rd32(scratch), fbits(bitsf(g->rd32(scratch + 4)) + 3.0f), g->rd32(scratch + 8),
             fbits(bitsf(g->rd32(scratch + 12)) - 7.0f), 0, 0, 0, 0);
        superDraw(self, f[0], f[1], f[2], f[3], inView, 0, 0);
        msg(0, "restoreGraphicsState", 0, 0);
        return;
    }
    superDraw(self, f[0], f[1], f[2], f[3], inView, 0, 0);
}

uint32_t RLoadStampCategories(const RGuest70 *g, uint32_t self, uint32_t fieldOff, RCall8 load, RCall8 copyDict,
                              RCall8 emptyDict)
{
    if (g->rd32(self + fieldOff) == 0) {
        uint32_t dict = load(0, 0, 0, 0, 0, 0, 0, 0);
        if (dict != 0) g->wr32(self + fieldOff, copyDict(dict, 0, 0, 0, 0, 0, 0, 0));
        if (g->rd32(self + fieldOff) == 0) g->wr32(self + fieldOff, emptyDict(0, 0, 0, 0, 0, 0, 0, 0));
    }
    return g->rd32(self + fieldOff);
}
