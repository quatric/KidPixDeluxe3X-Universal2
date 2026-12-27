#include "RLeaf30.h"
#include <string.h>

static uint32_t w32(const uint8_t *o, int off)
{
    uint32_t v;
    memcpy(&v, o + off, 4);
    return v;
}
static int16_t g16(const uint8_t *o, int off)
{
    int16_t v;
    memcpy(&v, o + off, 2);
    return v;
}
static void s16(uint8_t *o, int off, int16_t v)
{
    memcpy(o + off, &v, 2);
}
static void s32(uint8_t *o, int off, uint32_t v)
{
    memcpy(o + off, &v, 4);
}

int RAllChecksPass(const uint8_t *o, char (*a)(const uint8_t *), char (*b)(const uint8_t *))
{
    return a(o + 0x14) != 0 && b(o + 0x15c) == 0 && o[0x218] != 0;
}

void RCallWithRange(void **vec, void (*call)(void **, void *, void *))
{
    call(vec, vec[0], vec[1]);
}

void RPushBackNoCheck(RVecNC *v, size_t stride, const uint8_t *item, void (*grow)(RVecNC *, const uint8_t *),
                      void (*construct)(RVecNC *, uint8_t *, const uint8_t *))
{
    if (v->end == v->cap) {
        grow(v, item);
        return;
    }
    construct(v, v->end, item);
    v->end += stride;
}

void RReleaseOwnedHandle(uint8_t *o, void (*release)(uint8_t *, uint32_t))
{
    if (o[0x18] != 0 && w32(o, 0x14) != 0) {
        release(o, w32(o, 0x14));
        s32(o, 0x14, 0);
    }
}

int RRunCallEntries(const RCallEntry *begin, const RCallEntry *end, uint32_t a, uint32_t b, uint32_t c, uint32_t d,
                    uint32_t e)
{
    for (const RCallEntry *p = begin; p != end; p++)
        p->fn(p->ctx, a, b, c, d, e);
    return 0;
}

void RTeardownClearBit(uint8_t *o, void (*first)(uint8_t *), void (*second)(uint8_t *))
{
    if ((int32_t)w32(o, 0x5c) >= 0) {
        first(o);
        second(o);
    }
    s32(o, 0x60, w32(o, 0x60) & 0xfffffffd);
}

int RSetDefaultHandler(void (**slot)(void), void (*fn)(void))
{
    if (*slot == NULL) *slot = fn;
    return 1;
}

int RNotCall(unsigned char (*call)(void))
{
    return call() ^ 1;
}

int RCallIfZero(int v, void (*call)(void))
{
    if (v == 0) call();
    return 0;
}

void RChooseCall(int v, void (*a)(void), void (*b)(void))
{
    if (v == 1)
        a();
    else
        b();
}

void RBaseThenIf(void *obj, int v, void (*base)(void *, int), void (*after)(void))
{
    base(obj, v);
    if (v != 0) after();
}

void RSetModeWord(uint8_t *o, uint32_t v, void (*set)(uint8_t *, int))
{
    s32(o, 0x128, v);
    set(o, o[0x124] != 0 && v != 0);
    if (v == 1)
        s32(o, 0x14c, 1);
    else if (v == 2)
        s32(o, 0x14c, 2);
}

int RPairWidth(const uint8_t *rec, uint16_t index)
{
    return g16(rec, 0x62 + index * 2) - g16(rec, 0x60 + index * 2);
}

uint32_t RPrepThenWord(uint8_t *o, void (*prep)(uint8_t *))
{
    prep(o);
    return w32(o, 0x18);
}

void RCheckCallbackFlag(uint8_t *o, short (*cb)(int, int, int, uint32_t), uint32_t arg, void (*fallback)(uint8_t *))
{
    if (cb != NULL && cb(0, 0, 0, arg) != 0) {
        o[0x119] = 1;
        return;
    }
    o[0x119] = 0;
    o[0x118] = 1;
    fallback(o);
}

void RCallThenTail(void *obj, void (*call)(void *), void (*tail)(void))
{
    call(obj);
    tail();
}

void RToggleShortState(uint8_t *o, int flag, uint32_t v, uint32_t (*query)(uint8_t *, uint32_t),
                       short (*act)(uint8_t *, int, uint32_t), void (*tail)(void))
{
    uint32_t first = query(o, v << 16 | v >> 16);
    if (flag == 0) {
        if (g16(o, 0x22) == 0) return;
    } else if (g16(o, 0x22) != 0)
        return;
    short r = act(o, flag, first);
    s16(o, 0x22, r);
    if (r == 0) tail();
}
