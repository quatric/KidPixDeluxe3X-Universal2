#include "RLeaf76.h"

int RSetGlobalThenCall(uint32_t *g, uint32_t value, uint32_t a, uint32_t b, uint32_t (*call)(uint32_t, uint32_t))
{
    *g = value;
    return (int16_t)call(a, b);
}

int RStorePairGlobals(uint32_t *g0, uint32_t *g1, const uint32_t p[2])
{
    *g1 = p[1];
    *g0 = p[0];
    return 0;
}

uint32_t RLazyInit(uint32_t *g, void (*init)(void))
{
    if (*g == 0) init();
    return *g;
}

uint32_t RLazyInitWithAddr(uint32_t *g, void (*init)(uint32_t *))
{
    if (*g == 0) init(g);
    return *g;
}

uint32_t RLazyMake(uint32_t *g, uint32_t (*make)(void))
{
    if (*g == 0) *g = make();
    return *g;
}

void ROnceFlag(uint32_t *g, void (*call)(void))
{
    if (*g == 0) {
        call();
        *g = 1;
    }
}

int RLazyByteFlag(uint8_t *flag, uint8_t (*make)(void))
{
    if (*flag == 0) {
        *flag = 1;
        *flag = make();
    }
    return *flag != 0;
}

int RTestAndSet(uint8_t *flag)
{
    int was = *flag != 0;
    if (!was) *flag = 1;
    return was;
}

int RTestAndClear(uint8_t *flag)
{
    int was = *flag != 0;
    if (was) *flag = 0;
    return was;
}

void RReleaseGlobal(uint32_t *g, void (*release)(uint32_t))
{
    if (*g != 0) {
        release(*g);
        *g = 0;
    }
}

uint32_t RCallIfGlobal(const uint32_t *g, uint32_t (*call)(uint32_t))
{
    return *g != 0 ? call(*g) : 0;
}

void RSlotOfGlobal(const uint32_t *g, uint32_t slot, RVcall75 vc)
{
    if (*g != 0) vc(*g, slot, 0, 0, 0, 0, 0);
}

uint32_t RFindAndTag(const RGuest70 *g, uint32_t obj, uint32_t item, uint32_t tag, uint32_t (*find)(uint32_t, uint32_t))
{
    uint32_t r = find(obj + 4, item);
    if (r != 0) g->wr32(r + 0x28, tag);
    return r;
}

void RStoreShortAndLinked(const RGuest70 *g, uint32_t obj, int16_t v, uint32_t link)
{
    g->wr16(obj + 0xfa, v);
    if (link != 0) g->wr16(link + 0x6c, v);
}

void RDefaultFromLink(const RGuest70 *g, uint32_t obj, uint32_t link)
{
    if (g->rd32(obj + 0x58) == 0) g->wr32(obj + 0x58, g->rd32(link + 4));
}

void RDropGlobalAndClear(const RGuest70 *g, uint32_t *h, uint32_t obj, void (*first)(uint32_t),
                         void (*second)(uint32_t))
{
    first(*h);
    second(*h);
    *h = 0;
    g->wr16(obj + 0x18, 0);
}

void RCallIfByte854(const RGuest70 *g, uint32_t obj, void (*call)(uint32_t, int))
{
    uint32_t w = obj + 0x854;
    if ((g->rd32(w & ~3u) >> (8 * (w & 3)) & 0xff) != 0) call(obj + 0x852, 0);
}

void RCallWithWord4(const RGuest70 *g, uint32_t obj, int value, void (*call)(uint32_t, int))
{
    uint32_t w = g->rd32(obj + 4);
    if (w != 0) call(w, value);
}

void RCallIfGlobalZeros(const uint32_t *g, void (*call)(uint32_t, int, int))
{
    if (*g != 0) call(*g, 0, 0);
}

void RSlotIfShortZero(const RGuest70 *g, uint32_t obj, RVcall75 vc)
{
    if (obj != 0 && g->rd16(obj + 0x34) == 0) vc(obj, 0x2c, 0, 1, 0, 0, 0);
}

void RSlotOfLinkWith(const RGuest70 *g, uint32_t obj, uint32_t item, RVcall75 vc)
{
    uint32_t l = g->rd32(obj + 0xcc);
    if (l != 0) vc(l, 0x9c, obj, item, 0, 0, 0);
}

uint32_t RSlotOrZero(uint32_t target, uint32_t a, RVcall75 vc)
{
    return target != 0 ? vc(target, 0xc, a, 0, 0, 0, 0) : 0;
}

uint32_t RSlotOrOne(uint32_t target, uint32_t a, uint32_t b, uint32_t c, RVcall75 vc)
{
    return target != 0 ? vc(target, 0x10, a, b, c, 0, 0) : 1;
}

void RSlotOfGot(RVcall75 vc, uint32_t (*get)(int))
{
    uint32_t p = get(0);
    if (p != 0) vc(p, 4, 0, 0, 0, 0, 0);
}
