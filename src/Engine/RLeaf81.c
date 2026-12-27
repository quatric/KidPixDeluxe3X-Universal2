#include "RLeaf81.h"

static uint8_t rd8(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3) * 8));
}

void RLazyWindowId(const RGuest70 *g, uint32_t obj, RCall8 make, RCall8 get, RCall8 init)
{
    if (g->rd16(obj + 0x3da) != 0) return;
    int16_t s = (int16_t)make(0x400000, 0x47c8, 0, 0, 0, 0, 0, 0);
    g->wr16(obj + 0x3da, s);
    uint32_t r = get((uint32_t)(int32_t)s, 0, 0, 0, 0, 0, 0, 0);
    init(r, 0, 0, 0, 0, 0, 0, 0);
    g->wr32(r + 200, obj);
}

uint32_t RPickByMode(const RGuest70 *g, uint32_t obj, uint32_t s, uint32_t p, RCall8 test, RCall8 special, RCall8 plain)
{
    if (g->rd16(obj + 0x3dc) == 0x59 && test(p, 0x2000, 0xff, 10, 0, 0, 0, 0) != 0)
        return special(obj, p, 0, 0, 0, 0, 0, 0) & 0xffff;
    return plain(obj, s, p, 0, 0, 0, 0, 0) & 0xffff;
}

void RResetTwice(const RGuest70 *g, uint32_t p2, RCall8 lookup, RCall8 reset, RCall8 release)
{
    uint32_t r = lookup(g->rd32(p2), 0, 0, 0, 0, 0, 0, 0);
    if (r != 0) {
        reset(r, 0, 0, 0, 0, 0, 0, 0);
        release(r, 0, 0, 0, 0, 0, 0, 0);
    }
    r = lookup(p2, 0, 0, 0, 0, 0, 0, 0);
    if (r != 0) {
        reset(r, 0, 0, 0, 0, 0, 0, 0);
        release(r, 0, 0, 0, 0, 0, 0, 0);
    }
}

uint32_t RUnprepare(const RGuest70 *g, uint32_t obj, uint32_t rec, uint32_t msg, uint32_t tag, RCall8 pre,
                    RCall8 unprepare, RCall8 log)
{
    pre(0, 0, 0, 0, 0, 0, 0, 0);
    if ((rd8(g, rec + 0x10) & 2) != 0 && (int16_t)unprepare(g->rd32(obj + 4), rec, 0x20, 0, 0, 0, 0, 0) != 0) {
        log(msg, tag, 4, 0, 0, 0, 0, 0);
        return 1;
    }
    return 0;
}

uint32_t ROpenRecord(const RGuest70 *g, uint32_t obj, uint32_t cb, uint32_t msg, uint32_t tag, RCall8 open, RCall8 log)
{
    if (g->rd32(obj + 4) == 0) {
        if ((int16_t)open(obj + 4, 0xffff, obj + 8, cb, obj, 0x30000, 0, 0) != 0) {
            log(msg, tag, 4, 0, 0, 0, 0, 0);
            return 1;
        }
    }
    return 0;
}

void RRecordStart(uint32_t obj, RCall8 open, RCall8 prepare, RCall8 start)
{
    if (open(obj, 0, 0, 0, 0, 0, 0, 0) == 0 && prepare(obj, 0, 0, 0, 0, 0, 0, 0) == 0) start(0, 0, 0, 0, 0, 0, 0, 0);
}

void RRecordCallback(const RGuest70 *g, int16_t msg, uint32_t f0, uint32_t f4, uint32_t doneflag, RCall8 pre,
                     RCall8 post)
{
    pre(0, 0, 0, 0, 0, 0, 0, 0);
    if (g->rd32(f0) == 0) return;
    if (msg == 0x3c0) {
        uint32_t n = g->rd32(f4) - 1;
        g->wr32(f4, n);
        if (n == 0) {
            g->wr32(f0, 0);
            g->wr16(doneflag, 1);
        }
    }
    post(0, 0, 0, 0, 0, 0, 0, 0);
}

void RRecordInit(const RGuest70 *g, uint32_t obj, uint32_t f4)
{
    static const int zeros[] = {10, 11, 12, 1, 14, 15, 13, 16};
    g->wr32(obj, 0x34c0c8);
    for (unsigned i = 0; i < sizeof zeros / sizeof *zeros; i++)
        g->wr32(obj + zeros[i] * 4, 0);
    g->wr32(obj + 0x11 * 4, 0xd67a2);
    g->wr32(f4, 0);
}

int RShortSlotAc(uint32_t obj, RVcall75 vc)
{
    return (int16_t)vc(obj, 0xac, 0, 0, 0, 0, 0);
}

void RRefreshAfterBase(const RGuest70 *g, uint32_t obj, RCall8 base, RVcall75 vc)
{
    base(obj, 0, 0, 0, 0, 0, 0, 0);
    uint32_t p = g->rd32(obj + 0xcc);
    if (p != 0) vc(p, 0x84, g->rd32(p + 0xe3 * 4), g->rd32(p + 0xe4 * 4), 0, 0, 0);
}

void RApplySlotTwice(const RGuest70 *g, uint32_t obj, RCall8 f1, RCall8 f2, RVcall75 vc)
{
    uint32_t w = g->rd32(obj + 0xe2 * 4);
    if (w == 0) return;
    f1(w, (uint32_t)(int32_t)(int16_t)vc(obj, 0xcc, 0, 0, 0, 0, 0), 0, 0, 0, 0, 0, 0);
    f2(w, (uint32_t)(int32_t)(int16_t)vc(obj, 0xcc, 0, 0, 0, 0, 0), 0, 0, 0, 0, 0, 0);
}

void RDisposeTwoGlobals(const RGuest70 *g, uint32_t f0, uint32_t f4, uint32_t f8, RCall8 dispose)
{
    if (g->rd32(f0) != 0) dispose(g->rd32(f0), 0, 0, 0, 0, 0, 0, 0);
    if (g->rd32(f4) != 0) dispose(g->rd32(f4), 0, 0, 0, 0, 0, 0, 0);
    g->wr32(f0, 0);
    g->wr32(f4, 0);
    g->wr32(f8, 0);
}

uint32_t RCastRecordLink(const RGuest70 *g, uint32_t global, uint32_t t1, uint32_t t2, RCall8 get, RCall8 cast)
{
    uint32_t a = get(global, 0, 0, 0, 0, 0, 0, 0);
    if (a == 0) return 0;
    uint32_t i = g->rd32(g->rd32(a + 8) + 0x80);
    if (i == 0) return 0;
    return cast(i, t1, t2, 0, 0, 0, 0, 0);
}

void RModeThenSlot40(const RGuest70 *g, uint32_t obj, RCall8 a, RCall8 b, RCall8 c, RVcall75 vc)
{
    if ((int16_t)g->rd32(obj + 0xf7 * 4) == 0x58) {
        a(obj, 0, 0, 0, 0, 0, 0, 0);
    } else {
        b(obj, 0, 0, 0, 0, 0, 0, 0);
        c(obj, 0, 0, 0, 0, 0, 0, 0);
    }
    vc(obj, 0x40, 0, 0, 0, 0, 0);
}

void RMaybeFlush(const RGuest70 *g, uint32_t obj, uint32_t e8, uint32_t ec, RCall8 a, RCall8 b)
{
    uint32_t p = g->rd32(obj + 0x3ec);
    if (p != 0 && g->rd32(e8) != 0 && g->rd16(p + 0xc) == 0) a(obj, 0, 0, 0, 0, 0, 0, 0);
    if (g->rd32(ec) != 0) {
        g->wr32(ec, 0);
        b(0, 0, 0, 0, 0, 0, 0, 0);
    }
}
