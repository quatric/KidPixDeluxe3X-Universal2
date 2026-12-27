#include "RLeaf198.h"

uint32_t RBackgroundFileName(const RGuest70 *g, uint32_t arg, uint32_t userTab, uint32_t commonTab, RCall8 cast,
                             RCall8 badCast)
{
    uint32_t o = cast(g->rd32(arg), 0, 0, 0, 0, 0, 0, 0);
    uint32_t idx;
    if (o == 0) {
        idx = badCast(0, 0, 0, 0, 0, 0, 0, 0);
    } else {
        idx = g->rd32(o + 12);
        if (g->rd32(o + 8) != 1) return g->rd32(commonTab + idx * 4);
    }
    return g->rd32(userTab + idx * 4);
}

uint32_t RBackgroundDirName(const RGuest70 *g, uint32_t arg, uint32_t userTab, uint32_t commonTab, uint32_t nonLocalTab,
                            RCall8 cast, RCall8 badCast)
{
    uint32_t o = cast(g->rd32(arg), 0, 0, 0, 0, 0, 0, 0);
    uint32_t idx;
    if (o == 0) {
        idx = badCast(0, 0, 0, 0, 0, 0, 0, 0);
    } else {
        idx = g->rd32(o + 12);
        int32_t k = (int32_t)g->rd32(o + 8);
        if (k != 1) {
            if (k != -1 && k != -3) return g->rd32(commonTab + idx * 4);
            return g->rd32(nonLocalTab + idx * 4);
        }
    }
    return g->rd32(userTab + idx * 4);
}

uint32_t RDispatchCounted(const RGuest70 *g, uint32_t self, uint32_t arg, uint32_t extra, uint32_t objSlot, RCall8 cast,
                          RCall8 badCast, RCall8 send, RVcall75 vc)
{
    uint32_t o = cast(g->rd32(arg), 0, 0, 0, 0, 0, 0, 0);
    if (o == 0)
        o = badCast(0, 0, 0, 0, 0, 0, 0, 0);
    else if ((int32_t)g->rd32(o + 8) < 4)
        return 0;
    g->wr32(objSlot, o);
    g->wr32(o + 4, g->rd32(o + 4) + 1);
    send(self, objSlot, extra, 0, 0, 0, 0, 0);
    uint32_t cur = g->rd32(objSlot);
    uint32_t c = g->rd32(cur + 4) - 1;
    g->wr32(cur + 4, c);
    if (c == 0) vc(cur, 4, 0, 0, 0, 0, 0);
    return 1;
}

uint32_t RQueryRange(const RGuest70 *g, uint32_t self, uint32_t out, uint32_t defaultAddr, uint32_t errSlot,
                     uint64_t (*query)(uint32_t errSlot))
{
    if (out != 0) {
        g->wr32(out, g->rd32(defaultAddr));
        g->wr32(out + 4, g->rd32(defaultAddr + 4));
    }
    uint64_t v = query(errSlot);
    g->wr32(self + 4, (uint32_t)v);
    g->wr32(self + 8, (uint32_t)(v >> 32));
    if (g->rd32(errSlot) == 0 && out != 0) {
        g->wr32(out, (uint32_t)v);
        g->wr32(out + 4, (uint32_t)(v >> 32));
    }
    return g->rd32(errSlot);
}
