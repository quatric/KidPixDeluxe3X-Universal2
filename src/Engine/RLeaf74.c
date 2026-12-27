#include "RLeaf74.h"

void RCopyShortsFromLink(const RGuest70 *g, uint32_t obj, void (*call)(void))
{
    uint32_t l = g->rd32(obj + 0xcc);
    g->wr16(obj + 0xea, g->rd16(l + 0x78));
    g->wr16(obj + 0xde, g->rd16(g->rd32(obj + 0xcc) + 0x7a));
    call();
}

void RCopyPairFrom(const RGuest70 *g, uint32_t obj, uint32_t src, void (*call)(void))
{
    uint32_t a = g->rd32(src + 0x20), b = g->rd32(src + 0x24);
    g->wr32(obj + 0x108, a);
    g->wr32(obj + 0x10c, b);
    g->wr32(obj + 0x144, a);
    g->wr32(obj + 0x148, b);
    g->wr32(obj + 0x140, g->rd32(src + 0x60));
    call();
}

void RResetListView(const RGuest70 *g, uint32_t obj, void (*reset)(uint32_t), void (*redraw)(uint32_t),
                    void (*notify)(uint32_t, int))
{
    g->wr16(obj + 0xb96, 0);
    reset(obj + 0x248);
    g->wr16(obj + 0x68, (int16_t)((int32_t)(g->rd32(obj + 0x24c) - g->rd32(obj + 0x248)) >> 2));
    redraw(obj);
    notify(obj, 7);
}

int RSetFlagAndPost(const RGuest70 *g, uint32_t obj, void (*call)(int, int, int, int))
{
    g->wr16(obj + 0x228, 1);
    call(0, 0, 0, 0x21);
    return 0;
}

void RMarkFound(const RGuest70 *g, uint32_t obj, uint32_t item, uint32_t (*find)(uint32_t, uint32_t))
{
    g->wr16(find(obj, item) + 0x14a, 1);
}

uint32_t RCallWithFlagShort(const RGuest70 *g, uint32_t obj, uint32_t item,
                            uint32_t (*call)(uint32_t, uint32_t, int16_t))
{
    return call(obj, item, g->rd16(obj + 0x14a));
}

void RCallPair2(uint32_t obj, uint32_t item, void (*first)(uint32_t, uint32_t), void (*second)(void))
{
    first(obj, item);
    second();
}

void RStoreWide(const RGuest70 *g, uint32_t obj, uint64_t (*getter)(uint32_t), void (*call)(void))
{
    uint64_t v = getter(obj);
    g->wr32(obj + 0x144, (uint32_t)v);
    g->wr32(obj + 0x148, (uint32_t)(v >> 32));
    call();
}

void RCallWithFieldAddrs(uint32_t obj, int16_t item, void (*call)(uint32_t, int, uint32_t, uint32_t))
{
    call(obj, item, obj + 0x54, obj + 0x72);
}

void RPostNamed(const RGuest70 *g, uint32_t obj, uint32_t item, uint32_t p, uint32_t (*name)(uint32_t, uint32_t),
                void (*post)(uint32_t, uint32_t, uint32_t, uint32_t, int, int))
{
    uint32_t u = name(obj, item);
    post(g->rd32(obj + 8), g->rd32(obj + 4), u, p, 0x802, 0);
}

uint32_t RPrepThenNext(const RGuest70 *g, uint32_t obj, uint32_t item, uint32_t p,
                       void (*prep)(uint32_t, uint32_t, uint32_t, uint32_t),
                       uint32_t (*next)(uint32_t, uint32_t, uint32_t))
{
    prep(obj, g->rd32(obj + 0x20), p, obj + 0x1a0);
    return next(obj, item, p);
}

void RInitSubAndLink(const RGuest70 *g, uint32_t obj, uint32_t item, void (*init)(uint32_t, uint32_t))
{
    init(obj + 0x30, item);
    g->wr32(obj + 0x268, obj + 0x30);
}

void RAlignedWordLookup(const RGuest70 *g, uint32_t obj, uint32_t addr)
{
    uint32_t block = 2u << (((uint8_t)g->rd16(obj + 0x15c) - 1u) & 0x1f);
    uint32_t u = (block * (uint32_t)-2 & addr) + block;
    uint32_t w = g->rd32(obj + 0x100);
    uint32_t q = (uint32_t)(((uint64_t)u / w) % block);
    uint32_t a = (u - q * w) & 0xfffffffcu;
    g->wr32(addr, g->rd32(a));
}

void RCallWithOwnerFields(const RGuest70 *g, uint32_t obj, void (*call)(int, int, uint32_t, uint32_t, int, int))
{
    call(g->rd16(obj + 0xe0), g->rd16(obj + 0xe2), g->rd32(obj + 200), g->rd32(g->rd32(obj + 0xcc) + 0xb0), 9, 0);
}
