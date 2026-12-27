#include "RLeaf77.h"

static uint8_t rd8(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> (8 * (a & 3)));
}

void RCallIfHandleAt(const RGuest70 *g, uint32_t obj, uint32_t off, void (*call)(uint32_t))
{
    uint32_t h = g->rd32(obj + off);
    if (h != 0) call(h);
}

uint32_t RCallIfHandleRet(const RGuest70 *g, uint32_t obj, uint32_t (*call)(uint32_t))
{
    uint32_t h = g->rd32(obj + 4);
    return h != 0 ? call(h) : 0;
}

uint32_t RTrackIfHandle(const RGuest70 *g, uint32_t obj, const uint32_t *p, uint32_t q,
                        uint32_t (*call)(uint32_t, uint32_t, uint32_t))
{
    uint32_t h = g->rd32(obj + 4);
    return h != 0 ? call(h, *p, q) : 0;
}

uint32_t RLazyObject(uint32_t *gl, uint32_t size, uint32_t (*alloc)(uint32_t), void (*init)(uint32_t))
{
    if (*gl == 0) {
        uint32_t p = alloc(size);
        init(p);
        *gl = p;
    }
    return *gl;
}

uint32_t RLazyZeroed77(const RGuest70 *g, uint32_t *gl, uint32_t size, uint32_t (*alloc)(uint32_t))
{
    if (*gl == 0) {
        uint32_t p = alloc(size);
        *gl = p;
        for (uint32_t i = 0; i < size; i += 4)
            g->wr32(p + i, 0);
    }
    return *gl;
}

uint32_t RLazyMember(const RGuest70 *g, uint32_t obj, uint32_t off, uint32_t base, uint32_t link,
                     uint32_t (*alloc)(uint32_t), void (*init)(uint32_t, uint32_t, uint32_t))
{
    if (g->rd32(obj + off) == 0) {
        uint32_t p = alloc(0x58);
        init(p, base, g->rd32(link + 4));
        g->wr32(obj + off, p);
    }
    return g->rd32(obj + off);
}

int RReleaseMember5c(const RGuest70 *g, uint32_t obj, RVcall75 vc)
{
    uint32_t p = g->rd32(obj + 0x5c);
    if (p != 0) {
        vc(p, 4, 0, 0, 0, 0, 0);
        g->wr32(obj + 0x5c, 0);
    }
    return p != 0;
}

void RCloseThenFree(const RGuest70 *g, uint32_t obj, RVcall75 vc, void (*free1)(uint32_t))
{
    if (g->rd32(obj + 4) != 0) {
        vc(obj, 0xc, 0, 0, 0, 0, 0);
        free1(g->rd32(obj + 4));
    }
    g->wr32(obj + 4, 0);
}

void RSlotThenFreeWord(const RGuest70 *g, uint32_t obj, RVcall75 vc, void (*free2)(uint32_t))
{
    vc(obj, 0xc, 0, 0, 0, 0, 0);
    if (g->rd32(obj + 4) != 0) free2(g->rd32(obj + 4));
    g->wr32(obj + 4, 0);
}

void RSlotAndClearGlobal(uint32_t *gl, RVcall75 vc)
{
    if (*gl != 0) vc(*gl, 4, 0, 0, 0, 0, 0);
    *gl = 0;
}

void RSetGlobalIf(uint32_t *gl, uint32_t a, uint32_t flag)
{
    *gl = 0;
    if (flag != 0) *gl = a;
}

uint32_t RSlot50OrZero(uint32_t a, uint32_t target, RVcall75 vc)
{
    return target != 0 ? vc(target, 0x50, a, 0, 0, 0, 0) : 0;
}

int RResetRec(const RGuest70 *g, uint32_t rec, uint32_t *gl)
{
    g->wr32(rec + 0x18, 0);
    g->wr32(rec + 0x1c, 0);
    g->wr32(rec + 0x10, 2);
    *gl = 0;
    return 0;
}

void RSlotIfByteThenClear(const RGuest70 *g, uint32_t obj, RVcall75 vc)
{
    if (rd8(g, obj + 0xd) != 0) vc(obj, 0x18, 0, 0, 0, 0, 0);
    g->wr8(obj + 0xd, 0);
}

void RFillFromSlot(const RGuest70 *g, uint32_t obj, RVcall75 vc)
{
    if (rd8(g, obj + 0x18) != 0 && g->rd32(obj + 0x14) == 0) g->wr32(obj + 0x14, vc(obj, 0x18, 0, 0, 0, 0, 0));
}

void RDropCountAndFree(uint32_t *count, uint32_t *buf, void (*release)(uint32_t))
{
    *count = *count - 1;
    if (*count == 0 && *buf != 0) release(*buf);
}

void RBaseThenSlotOfGlobal(uint32_t obj, const uint32_t *gl, RVcall75 vc, void (*base)(uint32_t))
{
    base(obj);
    if (*gl != 0) vc(*gl, 0x114, obj, 0, 0, 0, 0);
}

uint32_t RTopWord(const RGuest70 *g, uint32_t first, uint32_t second)
{
    return first != second ? g->rd32(second - 4) : 0;
}

uint32_t RSlot44OrError(uint32_t obj, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, RVcall75 vc)
{
    return obj != 0 ? vc(obj, 0x44, a, b, c, d, e) : 0xffffffceu;
}

int RSlotShortNonZero(const RGuest70 *g, uint32_t obj, uint32_t a, RVcall75 vc)
{
    int r = 0;
    if (g->rd16(obj + 0x146) == 1) r = (int16_t)vc(obj, 0x2c, a, 0, 0, 0, 0) != 0;
    return r;
}

void RShowHideAndClear(const RGuest70 *g, uint32_t obj, void (*show)(uint32_t, uint32_t))
{
    if (g->rd16(obj + 0x24) != 0) {
        show(g->rd32(obj + 0x2c), rd8(g, obj + 0x1a));
        g->wr16(obj + 0x24, 0);
    }
}

uint32_t RBaseThenSlotOnChange(const RGuest70 *g, uint32_t obj, uint32_t a, uint32_t b, RVcall75 vc,
                               uint32_t (*base)(uint32_t, uint32_t, uint32_t))
{
    int16_t before = (int16_t)g->rd32(obj + 0xec);
    uint32_t r = base(obj, a, b);
    if (before != 0 && (int16_t)g->rd32(obj + 0xec) == 0) vc(obj, 0x98, 0, 0, 0, 0, 0);
    return r;
}
