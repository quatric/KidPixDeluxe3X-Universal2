#include "RLeaf72.h"

void RLoadTableEntry(const RGuest70 *g, uint32_t obj, void (*table)(uint32_t, int), void (*done)(void))
{
    uint32_t o = g->rd32(obj + 200);
    int16_t s = g->rd16(o + 0xdc);
    table(o + 0x118, s);
    g->wr16(obj + 0xe4, g->rd16(g->rd32(o + 0x118) + (uint32_t)(int32_t)s * 2));
    done();
}

void RToggleItem(const RGuest70 *g, uint32_t obj, int on, void (*mark)(uint32_t, int, int),
                 void (*refresh)(uint32_t, int, int, int))
{
    uint32_t item = g->rd32(obj + 0x48);
    g->wr16(item + 0x18, (int16_t)on);
    mark(g->rd32(item + 0xff88), on, 0);
    if (!on) refresh(g->rd32(obj + 0x48), 1, 1, 0);
    g->wr16(obj + 0x34, (int16_t)on);
}

void RNotifyOwnerPair(const RGuest70 *g, uint32_t obj, void (*first)(uint32_t), void (*second)(uint32_t, uint32_t))
{
    uint32_t w = g->rd32(obj + 0x54);
    first(w);
    second(g->rd32(g->rd32(obj + 0x54) + 0xa0), g->rd32(g->rd32(obj + 0x54) + 0xa4));
}

uint32_t RReleaseThenNext(const RGuest70 *g, uint32_t obj, uint32_t a, uint32_t b, void (*release)(uint32_t),
                          uint32_t (*next)(uint32_t, uint32_t, uint32_t))
{
    release(g->rd32(obj + 0x2f8));
    g->wr32(obj + 0x2f8, 0);
    return next(obj, a, b);
}

void RDropAndClear(const RGuest70 *g, uint32_t obj, uint32_t (*getter)(void), void (*use)(uint32_t, uint32_t),
                   void (*base)(uint32_t))
{
    uint32_t w = g->rd32(obj + 0x60);
    use(getter(), w);
    base(obj);
    g->wr16(obj + 100, 0);
}

void RClearAndSet(const RGuest70 *g, uint32_t obj, void (*set)(uint32_t, int), void (*finish)(uint32_t))
{
    g->wr16(obj + 0x24, 0);
    set(g->rd32(obj + 0x3c), g->rd16(obj + 0x22) != 0);
    finish(g->rd32(obj + 0x3c));
}

void RSendFromContext(const RGuest70 *g, uint32_t a, uint32_t (*ctx)(void), void (*call)(uint32_t, uint32_t, int, int))
{
    call(g->rd32(ctx() + 0x94), a, 0, 0x21);
}

void RTakeContextWord(const RGuest70 *g, uint32_t (*ctx)(void), void (*call)(uint32_t, uint32_t, int, int))
{
    uint32_t w = g->rd32(ctx() + 0x94);
    g->wr32(ctx() + 0x94, 0);
    call(w, 0, 0, 0x21);
}

void RResetBlock(const RGuest70 *g, uint32_t obj, void (*clear)(uint32_t), void (*setA)(uint32_t, uint32_t, int),
                 void (*setB)(uint32_t, uint32_t, int))
{
    clear(obj + 0xc0);
    g->wr32(obj + 0xb0, 0);
    setA(obj + 0x1d0, obj, 0);
    setB(obj + 0x1d0, obj, 0);
    g->wr32(obj + 0x240, 0);
}

void RSetStateFive(const RGuest70 *g, uint32_t obj, uint32_t a, uint32_t item, uint32_t b,
                   void (*base)(uint32_t, uint32_t, uint32_t, uint32_t), void (*init)(uint32_t, int),
                   void (*finish)(void))
{
    base(obj, a, item, b);
    g->wr32(item + 0x20, 5);
    init(obj + 0x28, 0);
    finish();
}

void RThreeStep(uint32_t obj, void (*first)(uint32_t), void (*mid)(uint32_t), void (*last)(uint32_t, int))
{
    first(obj);
    mid(obj);
    last(obj, 1);
}
