#include "RLeaf80.h"

static uint8_t rd8(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3) * 8));
}

void RVptrsDtor(const RGuest70 *g, uint32_t obj, const uint32_t *offs, const uint32_t *vals, int n, RCall8 base,
                RCall8 post, RCall8 del)
{
    for (int i = 0; i < n; i++)
        g->wr32(obj + offs[i], vals[i]);
    base(obj, 0, 0, 0, 0, 0, 0, 0);
    if (post) post(0, 0, 0, 0, 0, 0, 0, 0);
    if (del) del(obj, 0, 0, 0, 0, 0, 0, 0);
}

void RDisposeThree(const RGuest70 *g, uint32_t obj, RCall8 call)
{
    static const uint32_t offs[3] = {0x4c, 0x50, 0x54};
    for (int i = 0; i < 3; i++) {
        uint32_t p = g->rd32(obj + offs[i]);
        if (p != 0) call(p, 1, 1, 0, 0, 0, 0, 0);
    }
}

uint32_t RCallIfShort8480(const RGuest70 *g, uint32_t obj, RCall8 call)
{
    if (g->rd16(obj + 0x84) != 0) call(obj, 0, 0, 0, 0, 0, 0, 0);
    return 0;
}

void RFreeContextRec(const RGuest70 *g, uint32_t p, RCall8 release, RCall8 freep)
{
    if (p == 0) return;
    uint32_t c = g->rd32(p + 4);
    if (c != 0) release(c, 0, 0, 0, 0, 0, 0, 0);
    freep(p, 0, 0, 0, 0, 0, 0, 0);
}

uint32_t RSingletonNotify(RCall8 getsingleton, RVcall75 vc)
{
    uint32_t p = getsingleton(0, 0, 0, 0, 0, 0, 0, 0);
    if ((int16_t)vc(p, 0xc, 0, 0, 0, 0, 0) != 0) {
        p = getsingleton(0, 0, 0, 0, 0, 0, 0, 0);
        vc(p, 0x10, 0, 0, 0, 0, 0);
    }
    return 0;
}

uint32_t RWindowRegion(const RGuest70 *g, uint32_t obj, uint16_t part, uint32_t rgn, RCall8 copy, RCall8 empty,
                       RCall8 fallback)
{
    if (part < 0x22) {
        if (part > 0x1f || part == 5) {
            copy(g->rd32(obj + 0x20), rgn, 0, 0, 0, 0, 0, 0);
            return 0;
        }
    } else if (part == 0x23) {
        empty(rgn, 0, 0, 0, 0, 0, 0, 0);
        return 0;
    }
    fallback(obj, part, 0, 0, 0, 0, 0, 0);
    return 0;
}

uint32_t RDialogResult(const RGuest70 *g, uint32_t obj, uint32_t code, RCall8 quit)
{
    int16_t r;
    if (code == 0x6e6f7421)
        r = 2;
    else if (code == 0x6f6b2020)
        r = 1;
    else
        return 0xffffd96e;
    g->wr16(obj + 0x38, r);
    quit(g->rd32(obj + 0x10), 0, 0, 0, 0, 0, 0, 0);
    return 0;
}

uint32_t RDialogClose(const RGuest70 *g, uint32_t obj, uint32_t code, RCall8 quit)
{
    if (code != 0x636c6f73) return RDialogResult(g, obj, code, quit);
    g->wr16(obj + 0x38, 3);
    quit(g->rd32(obj + 0x10), 0, 0, 0, 0, 0, 0, 0);
    return 0;
}

uint32_t RDialogNot(const RGuest70 *g, uint32_t obj, uint32_t code, RCall8 quit)
{
    if (code != 0x6e6f7421) return RDialogResult(g, obj, code, quit);
    g->wr8(obj + 0x54, 1);
    return 0;
}

uint32_t RBackColorOn23(int16_t what, RCall8 call)
{
    if (what == 0x17) call(0x2921a2, 0, 0, 0, 0, 0, 0, 0);
    return 0;
}

void RSetFontStyle(const RGuest70 *g, uint32_t obj, uint32_t value, RCall8 set, RCall8 draw)
{
    uint32_t ctl = g->rd32(obj + 0x3c);
    if (ctl == 0 || value == 0) return;
    if ((int16_t)set(ctl, 0, 0x63667374, 4, value, 0, 0, 0) == 0) draw(ctl, 0, 0, 0, 0, 0, 0, 0);
}

uint32_t RCallThenPane54(const RGuest70 *g, uint32_t obj, uint32_t b, uint32_t c, RCall8 call, RVcall75 vc)
{
    uint32_t r = call(obj, b, c, 0, 0, 0, 0, 0);
    uint32_t p = g->rd32(obj + 0x44);
    if (p != 0) vc(p, 0x54, 0, 0xfffffffb, 0, 0, 0);
    return r;
}

uint32_t RNewThenSlot68(uint32_t a, uint32_t b, uint32_t c, uint32_t d, RCall8 alloc, RCall8 ctor, RVcall75 vc)
{
    uint32_t p = alloc(0x88, 0, 0, 0, 0, 0, 0, 0);
    ctor(p, a, b, c, d, 0, 0, 0);
    if (p != 0) vc(p, 0x68, 0, 0, 0, 0, 0);
    return p;
}

uint32_t RNewDialog(const RGuest70 *g, uint32_t a, uint32_t b, uint32_t c, int16_t d, RCall8 alloc, RCall8 ctor,
                    RCall8 post)
{
    uint32_t p = alloc(0x88, 0, 0, 0, 0, 0, 0, 0);
    ctor(p, a, b, c, (uint32_t)(int32_t)d, 0, 0, 0);
    g->wr32(p, 0x347d28);
    g->wr32(p + 4, 0x347da0);
    post(p, 0, 0, 0, 0, 0, 0, 0);
    return p;
}

int RRunModal(const RGuest70 *g, uint32_t obj, RCall8 show, RCall8 focus, RCall8 run, RCall8 hide)
{
    uint32_t w = g->rd32(obj + 0x10);
    if (w != 0) {
        show(w, 0, 0, 0, 0, 0, 0, 0);
        uint32_t f = g->rd32(obj + 0x28);
        if (f != 0) focus(f, 1, 0, 0, 0, 0, 0, 0);
        run(w, 0, 0, 0, 0, 0, 0, 0);
        hide(w, 0, 0, 0, 0, 0, 0, 0);
    }
    return g->rd16(obj + 0x38);
}

uint32_t RForwardIfEnabled(const RGuest70 *g, uint32_t global, uint32_t obj, uint32_t c, RVcall75 vc)
{
    uint32_t w = g->rd32(obj + 0x238);
    if (g->rd16(g->rd32(global) + 0x84) != 0 && w != 0) vc(obj, 0x124, w, c, 0, 0, 0);
    return 0;
}

void RSetThenMaybe(const RGuest70 *g, uint32_t obj, int16_t s, RCall8 call, RCall8 call2, RCall8 call3)
{
    call(obj + 0x48, (uint32_t)(int32_t)s, 0, 0, 0, 0, 0, 0);
    int n = (int)call2(0, 0, 0, 0, 0, 0, 0, 0);
    if (n > 2 && s != 0 && g->rd32(obj + 0xa4) != 0) call3(0, 0, 0, 0, 0, 0, 0, 0);
}

void RDisposeThenIdle(const RGuest70 *g, uint32_t obj, uint32_t global, RCall8 dispose, RCall8 getrec, RCall8 idle)
{
    uint32_t p = g->rd32(obj + 0xa4);
    if (p != 0) dispose(p, 0, 0, 0, 0, 0, 0, 0);
    uint32_t r = getrec(global, 0, 0, 0, 0, 0, 0, 0);
    if (g->rd16(r + 0x236) == 0) {
        getrec(global, 0, 0, 0, 0, 0, 0, 0);
        idle(0, 0, 0, 0, 0, 0, 0, 0);
    }
}

void RAlertSlot50(const RGuest70 *g, uint32_t obj, uint32_t global, uint32_t s1, uint32_t s2, RVcall75 vc)
{
    uint32_t k = 2 - (rd8(g, g->rd32(global) + 4) == 0);
    vc(obj, 0x50, k, 0x2200000, 1, s1, s2);
}
