#include "RLeaf75.h"

int RTwoSlotsRet1(uint32_t obj, RVcall75 vc)
{
    vc(obj, 0x80, 0, 0, 0, 0, 0);
    vc(obj, 0x90, 0, 0, 0, 0, 0);
    return 1;
}

void RFourStepClose(uint32_t obj, RVcall75 vc, void (*base)(uint32_t))
{
    vc(obj, 0xb4, 0, 0, 0, 0, 0);
    vc(obj, 100, 0, 0, 0, 0, 0);
    vc(obj, 0xb8, 0, 0, 0, 0, 0);
    base(obj);
}

void RCloseAndClearByte(const RGuest70 *g, uint32_t obj, RVcall75 vc, void (*base)(uint32_t))
{
    vc(obj, 0x48, 0, 0, 0, 0, 0);
    base(obj);
    g->wr8(obj + 0x24, 0);
}

void RFiveStepSetup(uint32_t obj, RVcall75 vc, void (*base)(uint32_t))
{
    vc(obj, 0xac, 0, 0, 0, 0, 0);
    vc(obj, 0x60, 0, 0, 0, 0, 0);
    vc(obj, 0xb0, 0, 0, 0, 0, 0);
    vc(obj, 0xdc, obj + 0x3c, obj + 0x64, obj + 0x8c, 0, 0);
    base(obj);
}

void RSlotThenVirtualBase(const RGuest70 *g, uint32_t obj, RVcall75 vc, void (*base)(uint32_t))
{
    vc(obj, 0x80, 0, 0, 0, 0, 0);
    base(obj + g->rd32(g->rd32(obj) - 0xc));
}

void RVirtualBaseThenClear(const RGuest70 *g, uint32_t obj, void (*base)(uint32_t))
{
    base(obj + g->rd32(g->rd32(obj) - 0xc));
    g->wr32(obj + 0x15c, 0);
}

void RStoreSlotResult(const RGuest70 *g, uint32_t obj, RVcall75 vc, void (*base)(void))
{
    g->wr32(obj + 0x160, vc(obj, 0x38, 0, 0, 0, 0, 0));
    base();
}

void RStoreThenTwoSlots(const RGuest70 *g, uint32_t obj, uint32_t v, RVcall75 vc)
{
    g->wr32(obj + 0x54, v);
    vc(obj, 0xc, 0, 0, 0, 0, 0);
    vc(obj, 0x20, 0, 0, 0, 0, 0);
}

void RSlotThenBase(uint32_t obj, uint32_t a, uint32_t b, RVcall75 vc, void (*base)(void))
{
    vc(obj, 0x11c, a, b, 0, 0, 0);
    base();
}

void RBaseThenTwoSlots(uint32_t obj, uint32_t a, uint32_t b, uint32_t c, RVcall75 vc,
                       void (*base)(uint32_t, uint32_t, uint32_t, uint32_t))
{
    base(obj, a, b, c);
    vc(obj, 0x80, 0, 0, 0, 0, 0);
    vc(obj, 0x98, 0, 0, 0, 0, 0);
}

void RCloseEmbedded(uint32_t obj, RVcall75 vc)
{
    vc(obj + 0xc, 0x2c, 0, 0, 0, 0, 0);
    vc(obj + 0x28, 0x2c, 0, 0, 0, 0, 0);
}

void RBracketedBase(const RGuest70 *g, uint32_t obj, uint32_t a, uint32_t b, uint32_t c, RVcall75 vc,
                    void (*base)(uint32_t, uint32_t, uint32_t, uint32_t))
{
    uint32_t t = g->rd32(obj + 0x114);
    vc(t, 0xbc, 1, 0, 0, 0, 0);
    base(obj, a, b, c);
    vc(g->rd32(obj + 0x114), 0xbc, 0, 0, 0, 0, 0);
}

uint32_t RSlotThenReturnBase(const RGuest70 *g, uint32_t obj, uint32_t a, uint32_t b, RVcall75 vc,
                             uint32_t (*base)(uint32_t, uint32_t, uint32_t))
{
    vc(g->rd32(obj + 0x108), 0x24, 1, 0, 0, 0, 0);
    return base(obj, a, b);
}

void RFirstThenSlot(const RGuest70 *g, uint32_t obj, RVcall75 vc, void (*first)(uint32_t, uint32_t))
{
    first(g->rd32(obj + 4), g->rd32(obj + 0x28));
    vc(g->rd32(obj + 4), 0xc, 0, 0, 0, 0, 0);
}

void RAlertSlot(uint32_t obj, uint32_t a, uint32_t b, RVcall75 vc)
{
    vc(obj, 0x50, 2, 0x2200000, 1, a, b);
}

int RSlotWithBool(uint32_t target, uint32_t a, char flag, uint32_t b, RVcall75 vc)
{
    vc(target, 0x2c, a, flag != '\0', b, 0, 0);
    return 0;
}

int RSlotFive(uint32_t target, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, RVcall75 vc)
{
    vc(target, 0x28, a, b, c, d, e);
    return 0;
}

int RSlotThenCopyWord(const RGuest70 *g, uint32_t obj, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t pOut,
                      RVcall75 vc)
{
    vc(obj, 0x1c, a, b, c, d, 0);
    g->wr32(pOut, g->rd32(b));
    return 0;
}

int RSlotShort(uint32_t obj, uint32_t a, RVcall75 vc)
{
    return (int16_t)vc(obj, 0x10, a, 0, 0, 0, 0);
}

uint32_t RSlotOfLink(const RGuest70 *g, uint32_t obj, uint32_t a, RVcall75 vc)
{
    return vc(g->rd32(obj + 8), 8, a, 0, 0, 0, 0);
}

void RSlot40(uint32_t obj, uint32_t a, uint32_t b, uint32_t c, uint32_t d, RVcall75 vc)
{
    vc(obj, 0x40, a, b, c, d, 0);
}

void RSlot44(uint32_t obj, uint32_t a, uint32_t b, RVcall75 vc)
{
    vc(obj, 0x44, a, b, 0, 0, 0);
}

void RSlotThenBaseOnVirtual(const RGuest70 *g, uint32_t obj, RVcall75 vc, void (*base)(uint32_t, uint32_t))
{
    uint32_t p = obj + g->rd32(g->rd32(obj) - 0xc);
    uint32_t u = vc(p, 0xe4, 0, 0, 0, 0, 0);
    base(obj + g->rd32(g->rd32(obj) - 0xc), u);
}

uint32_t RSlot0Field28(const RGuest70 *g, uint32_t obj, RVcall75 vc)
{
    return g->rd32(vc(obj, 0, 0, 0, 0, 0, 0) + 0x28);
}

void RSlot0Then28(uint32_t obj, RVcall75 vc)
{
    uint32_t p = vc(obj, 0, 0, 0, 0, 0, 0);
    vc(p, 0x28, 0, 0, 0, 0, 0);
}

void RStoreMade75(const RGuest70 *g, uint32_t obj, RVcall75 vc, uint32_t (*make)(uint32_t, uint32_t, uint32_t))
{
    uint32_t u = vc(obj, 8, 0, 0, 0, 0, 0);
    g->wr32(obj + 0x58, make(g->rd32(obj + 0x5c), u, obj + 4));
}
