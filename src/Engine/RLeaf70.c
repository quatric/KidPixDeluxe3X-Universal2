#include "RLeaf70.h"

void RCallIfOwnerShort(const RGuest70 *g, uint32_t obj, void (*call)(void))
{
    uint32_t a = g->rd32(obj + 0xa0);
    if (a != 0 && g->rd16(a + 0x146) != 0) call();
}

void RCallIfOwnerSmall(const RGuest70 *g, uint32_t obj, void (*call)(void))
{
    uint32_t a = g->rd32(obj + 0xa0);
    if (a != 0 && (int32_t)g->rd32(a + 0x168) < 0x1c) call();
}

void RCallIfBackLink(const RGuest70 *g, uint32_t obj, void (*call)(void))
{
    uint32_t a = g->rd32(obj + 200);
    if (a != 0 && g->rd32(a + 0xd4) == obj) call();
}

void RCallPairIfWord(const RGuest70 *g, uint32_t obj, void (*call1)(uint32_t), void (*call2)(void))
{
    if (g->rd32(obj + 200) != 0) {
        call1(obj);
        call2();
    }
}

void RCallIfInnerShort(const RGuest70 *g, uint32_t obj, void (*call)(void))
{
    if (g->rd16(g->rd32(obj + 200) + 0x1a) != 0) call();
}

int RMarkAndCall(const RGuest70 *g, uint32_t obj, void (*call)(int16_t))
{
    if (g->rd16(obj + 0x11a) != 0) {
        g->wr16(g->rd32(obj + 0x8c) + 0x72, 1);
        int16_t v = g->rd16(obj + 0xbc);
        if (v != 0) call(v);
    }
    return 1;
}

void RBaseThenRelease(const RGuest70 *g, uint32_t obj, void (*base)(uint32_t), void (*release)(uint32_t, uint32_t))
{
    base(obj);
    uint32_t w = g->rd32(obj + 0x144);
    if (w != 0) {
        release(g->rd32(obj + 100), w);
        g->wr32(obj + 0x144, 0);
    }
}

void RBaseThenCopyWord(const RGuest70 *g, uint32_t obj, void (*base)(uint32_t))
{
    base(obj);
    uint32_t a = g->rd32(obj + 0xfc);
    if (a != 0) {
        uint32_t i = g->rd32(a + 0x48);
        if (i != 0) g->wr32(g->rd32(i + 0xff88) + 0x68, g->rd32(g->rd32(obj + 0x7c) + 0x68));
    }
}

void RCallIfChain(const RGuest70 *g, uint32_t obj, int flag, void (*call)(uint32_t, int, int))
{
    uint32_t a = g->rd32(obj + 0xfc), i, t;
    if (a != 0 && (i = g->rd32(a + 0x48)) != 0 && g->rd16(obj + 0x14a) != 0 && (t = g->rd32(i + 0xff88)) != 0)
        call(t, flag, g->rd16(g->rd32(obj + 0x7c) + 0x38));
}

void RSwapIfSet(const RGuest70 *g, uint32_t pv, uint32_t pw, void (*call)(uint32_t, int, int))
{
    if (pv != 0) {
        uint32_t v = g->rd32(pv);
        if (v != 0) {
            call(v, 0, g->rd16(g->rd32(pw) + 0x38));
            g->wr32(pw, v);
        }
    }
}

void RCallIfFresh(const RGuest70 *g, uint32_t item, uint32_t a, uint32_t b, uint32_t c,
                  void (*call)(uint32_t, uint32_t, uint32_t, uint32_t))
{
    if (item != 0 && g->rd16(item + 0x3c) == 0) {
        call(item, a, b, c);
        g->wr16(item + 6, 1);
    }
}

void RResetItem(const RGuest70 *g, uint32_t item, void (*call)(uint32_t))
{
    if (item == 0) return;
    g->wr16(item + 0x22, 0);
    call(g->rd32(item + 0x4c));
    g->wr16(item + 0x1e, 0);
    uint32_t q = g->rd32(item + 0x10);
    if (q != 0) g->wr32(q + 0x48, 99999999);
}

void RFlagAndCall(const RGuest70 *g, uint32_t obj, void (*call)(void))
{
    uint32_t i = g->rd32(g->rd32(obj + 200) + 0x60);
    if (i != 0) {
        g->wr16(i + 0x1a, 1);
        uint32_t j = g->rd32(i + 0x20);
        if (j != 0) g->wr32(j + 0x48, 999999);
    }
    g->wr16(obj + 0x58, 1);
    g->wr8(obj + 0x70, 1);
    call();
}

uint32_t RQueryUnless(const RGuest70 *g, uint32_t obj, uint32_t (*a)(uint32_t), int (*b)(void), int bit3)
{
    uint32_t w = g->rd32(obj + 0x34), r = 0;
    if (w != 0) {
        uint32_t v = a(w);
        if (b() == 0) r = bit3 ? (v >> 3) & 1 : v;
    }
    return r;
}

void RStoreInner96(const RGuest70 *g, uint32_t obj, int16_t v)
{
    uint32_t a = g->rd32(obj + 0x200);
    if (a != 0) g->wr16(a + 0x96, v);
}

void RStoreInner4(const RGuest70 *g, uint32_t obj, int16_t v)
{
    uint32_t a = g->rd32(obj + 0x204);
    if (a != 0) g->wr16(a + 4, v);
}

void RProbeThenCall(const RGuest70 *g, uint32_t obj, uint32_t item, int (*probe)(uint32_t, uint32_t),
                    void (*call2)(uint32_t, int, int, int, int, int))
{
    if (probe(g->rd32(obj + 0xffa0), item) == 0) call2(obj, 0, 0, 0, 0, 1);
}
