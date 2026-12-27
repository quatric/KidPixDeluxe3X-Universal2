#include "RLeaf200.h"
#include <string.h>

void RToggleItemsSelection(const RGuest70 *g, uint32_t self, uint32_t app, uint32_t outSlot, RCall8 find, RCall8 enter,
                           RCall8 leave, RCall8 add, RCall8 addB, RCall8 finish, RVcall75 vc)
{
    uint32_t cur = g->rd32(self + 0x14), end = g->rd32(self + 0x18), doc = g->rd32(self + 8);
    g->wr32(outSlot, 0);
    find(doc, g->rd32(end - 8), (uint32_t)(int32_t)(int16_t)g->rd16(end - 4), outSlot, 0, 0, 0, 0);
    uint32_t it = g->rd32(outSlot);
    if (it != 0) {
        enter(app, 0, 0, 0, 0, 0, 0, 0);
        uint16_t flag = (uint16_t)g->rd32(it + 0x34);
        for (; cur != end; cur += 8) {
            find(doc, g->rd32(cur), (uint32_t)(int32_t)(int16_t)g->rd16(cur + 4), outSlot, 0, 0, 0, 0);
            it = g->rd32(outSlot);
            if (it != 0 && (g->rd32(it + 8) != 0x74424d50 || (uint16_t)g->rd32(it + 12) != 1)) {
                if (flag == 0) {
                    vc(it, 0x40, 0, 0, 0, 0, 0);
                    add(doc, it, 0, 0, 0, 0, 0, 0);
                } else {
                    vc(it, 0x44, 0, 0, 0, 0, 0);
                    addB(doc, it, 0, 0, 0, 0, 0, 0);
                }
            }
        }
        leave(app, 0, 0, 0, 0, 0, 0, 0);
    }
    finish(self, 0, 0, 0, 0, 0, 0, 0);
}

void RFrameCollectionSetSize(const RGuest70 *g, uint32_t self, uint32_t width, uint32_t adjustedHeight,
                             uint32_t rectScratch, RMsg113 msg, void (*stretRect)(uint32_t scroll, uint32_t out),
                             void (*superSetSize)(uint32_t self, uint32_t w, uint32_t h))
{
    msg(self, "adjustSizeToFit:", width, adjustedHeight);
    uint32_t scroll = msg(self, "enclosingScrollView", 0, 0);
    uint32_t h = adjustedHeight;
    if (scroll != 0) {
        stretRect(scroll, rectScratch);
        uint32_t vis = g->rd32(rectScratch + 12);
        float fv, fa;
        memcpy(&fv, &vis, 4);
        memcpy(&fa, &adjustedHeight, 4);
        h = fv <= fa ? adjustedHeight : vis;
    }
    superSetSize(self, width, h);
    msg(self, "layout", 0, 0);
}
