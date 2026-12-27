#include "RLeaf157.h"

static int16_t ld(const RGuest70 *g, uint32_t a)
{
    return (int16_t)g->rd16(a);
}

void RDeleteMenuEntry(const RGuest70 *g, uint32_t p1, uint32_t p2, uint32_t scratch, RCall8 find, RCall8 menuObj,
                      RVcall75 vcall, RCall8 getMenuId, RCall8 deleteMenu, RCall8 deleteItem, RCall8 destroy,
                      RCall8 freeFn, RCall8 drawBar)
{
    g->wr32(scratch, 0);
    g->wr32(scratch + 4, 0);
    if (find(p1, p2, scratch, scratch + 4, 0, 0, 0, 0) == 0) return;
    uint32_t entry = g->rd32(scratch), menu = g->rd32(scratch + 4);
    if ((int16_t)p2 == 0) {
        uint32_t obj = menuObj(p1, p2, 0, 0, 0, 0, 0, 0);
        int16_t id = (int16_t)getMenuId(g->rd32(menu + 8), 0, 0, 0, 0, 0, 0, 0);
        deleteMenu((uint32_t)(int32_t)id, 0, 0, 0, 0, 0, 0, 0);
        if (obj != 0) vcall(obj, 4, 0, 0, 0, 0, 0);
    } else {
        uint32_t item = vcall(menu, 0x7c, p2, 0, 0, 0, 0);
        int16_t s = 0;
        if (entry != 0) s = (int16_t)(ld(g, entry + 0x12) + 1);
        deleteItem(g->rd32(menu + 8), (uint32_t)(int32_t)s, 0, 0, 0, 0, 0, 0);
        if (item != 0) {
            destroy(item, 0, 0, 0, 0, 0, 0, 0);
            freeFn(item, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    drawBar(0, 0, 0, 0, 0, 0, 0, 0);
}

uint32_t RInvokeWithStr(const RGuest70 *g, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t vt1, uint32_t vt2,
                        uint32_t gAddr, uint32_t scratch, RCall8 conv, RCall8 alloc, RCall8 reg, RVcall75 vcall,
                        RCall8 dropStr, RCall8 cleanup)
{
    g->wr32(scratch, 0);
    g->wr32(scratch + 4, 0);
    g->wr32(scratch + 8, 0);
    g->wr32(scratch + 12, g->rd32(gAddr));
    g->wr32(gAddr, scratch);
    uint32_t target = g->rd32(g->rd32(p1 + 0xc) + 4);
    uint32_t str = scratch + 24;
    conv(str, p3, 0, 0, 0, 0, 0, 0);
    uint32_t o = alloc(0xc, 0, 0, 0, 0, 0, 0, 0);
    g->wr32(scratch + 20, o);
    g->wr32(o, vt1);
    g->wr32(o + 4, 1);
    if (g->rd32(gAddr) != 0) {
        g->wr32(scratch + 16, o);
        reg(g->rd32(gAddr), scratch + 16, 0, 0, 0, 0, 0, 0);
    }
    g->wr32(o, vt2);
    g->wr32(o + 8, p2);
    g->wr32(o + 4, g->rd32(o + 4) + 1);
    uint32_t r = vcall(target, 0x14, scratch + 20, str, 0, 0, 0);
    uint32_t c = g->rd32(o + 4);
    g->wr32(o + 4, c - 1);
    if (c - 1 == 0) vcall(o, 4, 0, 0, 0, 0, 0);
    dropStr(str, 0, 0, 0, 0, 0, 0, 0);
    cleanup(scratch, 0, 0, 0, 0, 0, 0, 0);
    return r & 0xff;
}

uint32_t RInvokeWithNew(const RGuest70 *g, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t vt,
                        uint32_t gAddr, uint32_t scratch, RCall8 alloc, RCall8 ctor, RVcall75 vcall, RCall8 cleanup)
{
    g->wr32(scratch, 0);
    g->wr32(scratch + 4, 0);
    g->wr32(scratch + 8, 0);
    g->wr32(scratch + 12, g->rd32(gAddr));
    g->wr32(gAddr, scratch);
    uint32_t target = g->rd32(g->rd32(p2 + 0xc) + 0x10);
    uint32_t o = alloc(0x10, 0, 0, 0, 0, 0, 0, 0);
    g->wr32(scratch + 24, p4);
    ctor(o, scratch + 24, 1, 0, 0, 0, 0, 0);
    g->wr32(o, vt);
    g->wr32(o + 12, p3);
    g->wr32(o + 4, g->rd32(o + 4) + 1);
    g->wr32(scratch + 20, o);
    vcall(target, 0x10, p1, scratch + 20, 0, 0, 0);
    uint32_t c = g->rd32(o + 4);
    g->wr32(o + 4, c - 1);
    if (c - 1 == 0) vcall(o, 4, 0, 0, 0, 0, 0);
    cleanup(scratch, 0, 0, 0, 0, 0, 0, 0);
    return p1;
}

uint32_t RInvokeLocalRecord(const RGuest70 *g, uint32_t p1, uint32_t vt1, uint32_t vt2, uint32_t gAddr,
                            uint32_t shortAddr, uint32_t wordA, uint32_t wordB, uint32_t scratch, RCall8 alloc,
                            RCall8 reg, RVcall75 vcall, RCall8 check, RCall8 send, RCall8 dropRec)
{
    uint32_t slot = scratch + 16, holder = scratch + 20;
    uint32_t o = alloc(0xc, 0, 0, 0, 0, 0, 0, 0);
    g->wr32(holder, o);
    g->wr32(o, vt1);
    g->wr32(o + 4, 1);
    if (g->rd32(gAddr) != 0) {
        g->wr32(slot, o);
        reg(g->rd32(gAddr), slot, 0, 0, 0, 0, 0, 0);
    }
    g->wr32(o, vt2);
    g->wr32(o + 8, 1);
    g->wr32(o + 4, g->rd32(o + 4) + 1);
    vcall(p1, 0x10, scratch, holder, 1, 0, 0);
    uint32_t c = g->rd32(o + 4);
    g->wr32(o + 4, c - 1);
    if (c - 1 == 0) vcall(o, 4, 0, 0, 0, 0, 0);
    uint32_t r = 0;
    if (check(scratch, 0, 0, 0, 0, 0, 0, 0) != 0)
        r = send(scratch, (uint32_t)(int32_t)ld(g, shortAddr), g->rd32(wordA), g->rd32(wordB), 0, 0, 0, 0);
    dropRec(scratch, 0, 0, 0, 0, 0, 0, 0);
    return r;
}
