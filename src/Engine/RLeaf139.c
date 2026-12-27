#include "RLeaf139.h"

static uint16_t lu(const RGuest70 *g, uint32_t a)
{
    return (uint16_t)g->rd16(a);
}

void RLookupDispatch(const RGuest70 *g, uint32_t p1, uint32_t p2, uint32_t scratch, RCall8 find, RCall8 none,
                     RCall8 with, RCall8 release)
{
    find(scratch, p1, p2, 0, 0, 0, 0, 0);
    uint32_t buf = g->rd32(scratch + 8), len = g->rd32(scratch + 4);
    if (buf == 0)
        none(p1, p2, p2 & 0xff, 0, 0, 0, 0, 0);
    else
        with(p1, p2, buf, len, p2 & 0xff, 0, 0, 0);
    release(buf, 0, 0, 0, 0, 0, 0, 0);
}

int RSelectionInRange(const RGuest70 *g, uint32_t ctl, uint32_t cbTok, uint32_t tokA, uint32_t tokB, int32_t lo,
                      int32_t hi, uint32_t scratch, RCall8 getData, RCall8 copy, RCall8 del, RCall8 getInt,
                      RCall8 release)
{
    int ok = 1;
    g->wr32(scratch + 8, 0);
    g->wr32(scratch + 4, 0);
    g->wr32(scratch, 0);
    getData(ctl, 5, 0x73656c65, 4, scratch + 4, scratch + 8, 0, 0);
    getData(ctl, 5, 0x63667374, 4, scratch, scratch + 8, 0, 0);
    uint32_t text = g->rd32(scratch);
    if (cbTok == tokA || cbTok == tokB) {
        int16_t s = (int16_t)g->rd16(scratch + 4), e = (int16_t)g->rd16(scratch + 6);
        uint32_t m = copy(0, 0, text, 0, 0, 0, 0, 0);
        del(m, (uint32_t)(int32_t)s, (uint32_t)((int32_t)e - (int32_t)s), 0, 0, 0, 0, 0);
        int32_t v = (int32_t)getInt(m, 0, 0, 0, 0, 0, 0, 0);
        ok = lo <= v && v <= hi;
        release(m, 0, 0, 0, 0, 0, 0, 0);
    }
    if (text != 0) release(text, 0, 0, 0, 0, 0, 0, 0);
    return ok;
}

int32_t RCreateRegistered(const RGuest70 *g, uint32_t p1, uint16_t id, uint32_t p3, uint32_t out, uint32_t pairAddr,
                          uint32_t vtbl, uint32_t scratch, RCall8 check, RCall8 alloc, RCall8 init, RCall8 reg,
                          RVcall75 vcall)
{
    uint32_t a = g->rd32(pairAddr), b = g->rd32(pairAddr + 4);
    g->wr32(out, a);
    g->wr32(out + 4, b);
    int32_t st = (int16_t)check(p1, 0, 0, 0, 0, 0, 0, 0);
    if (st == 0) {
        uint32_t obj = alloc(0xc, 0, 0, 0, 0, 0, 0, 0);
        g->wr32(scratch, obj);
        g->wr32(obj, vtbl);
        g->wr32(obj + 4, a);
        g->wr32(obj + 8, b);
        st = (int32_t)init(obj, g->rd32(p1 + 0x28), p3, id, out, 0, 0, 0);
        if (st == 0) {
            reg(p1 + 0x34, p1 + 0x34, scratch, 0, 0, 0, 0, 0);
        } else {
            if (g->rd32(scratch) != 0) vcall(g->rd32(scratch), 4, 0, 0, 0, 0, 0);
            g->wr32(out, a);
            g->wr32(out + 4, b);
        }
    }
    return st;
}

uint32_t RFindKeyedEntry(const RGuest70 *g, uint32_t p1, uint16_t id, uint32_t scratch, RCall8 get, RCall8 prep,
                         RCall8 fix, RCall8 finish)
{
    uint32_t t = get(p1, 0, 0, 0, 0, 0, 0, 0);
    uint32_t r = 0x28a3;
    for (uint16_t i = 0; lu(g, t + 2) > i; i++) {
        uint32_t grp = lu(g, t + 8 + (uint32_t)i * 8) + t;
        for (uint16_t k = 0; k != lu(g, grp); k++) {
            if (lu(g, grp + (uint32_t)k * 4 + 4) == id) {
                g->wr16(scratch, (int16_t)prep(p1, 0, 0, 0, 0, 0, 0, 0));
                fix(id, t, scratch, grp, k, i, 0, 0);
                r = finish(p1, (uint32_t)(int32_t)(int16_t)g->rd16(scratch), 0, 0, 0, 0, 0, 0);
                if (k < lu(g, grp)) return r;
                break;
            }
        }
    }
    return r;
}
