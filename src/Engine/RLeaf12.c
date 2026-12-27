#include "RLeaf12.h"
#include <string.h>

uint8_t *RUninitCopyStride(const uint8_t *first, const uint8_t *last, uint8_t *dst, size_t stride,
                           void (*copy)(void *, const void *))
{
    for (; first != last; first += stride) {
        copy(dst, first);
        dst += stride;
    }
    return dst;
}

void RForEachWithSelf(uint8_t *self, const uint8_t *first, const uint8_t *last, size_t stride,
                      void (*fn)(void *, void *, const void *))
{
    for (; first != last; first += stride)
        fn(self, self + 4, first);
}

void RWithTemp(void *self, uintptr_t count, uintptr_t value, void (*make)(void *, uintptr_t),
               void (*use)(void *, void *, uintptr_t), void (*destroy)(void *))
{
    uint8_t tmp[16];
    make(tmp, value);
    use(self, tmp, count);
    destroy(tmp);
}

void RFillFromGenerator(uint32_t *first, uint32_t *last, uint32_t (*next)(void *), void *ctx)
{
    for (; first < last; first++)
        *first = next(ctx);
}

int RCharClassOr4(int c, int (*fallback)(void))
{
    if (c != 0x2f && c != 0x3a && c != 9) return fallback();
    return 4;
}

uint32_t RMidPackedPoint(uint32_t a, uint32_t b)
{
    uint16_t v = (uint16_t)(((int)(a >> 16) + (int)(b >> 16)) / 2);
    uint16_t h = (uint16_t)(((int)(int16_t)a + (int)(int16_t)b) / 2);
    return (uint32_t)v << 16 | h;
}

void RLoadBEPair(const uint16_t *t, const uint16_t **tableOut, uint16_t *a, uint16_t *b)
{
    *tableOut = t;
    *a = (uint16_t)(t[0] << 8 | t[0] >> 8);
    *b = (uint16_t)(t[1] << 8 | t[1] >> 8);
}

int RNotifyIfSet(void *obj, void (*fn)(void *, int))
{
    if (obj) fn(obj, 3);
    return obj != NULL;
}

int RHasNonzero78(const uint8_t *found)
{
    if (!found) return 0;
    uint32_t w;
    memcpy(&w, found + 0x78, 4);
    return w != 0;
}

int RByteNotZeroOrFour(uint8_t b)
{
    return b != 0 && b != 4;
}

void RSetDefaults131eb4(uint8_t *o)
{
    uint32_t a = 0x28, b = 0x3f000000u;
    memcpy(o + 0xf0, &a, 4);
    memcpy(o + 0xfc, &b, 4);
}

void RClearTail1e7736(uint8_t *o)
{
    uint32_t z = 0;
    o[0x10c] = 0;
    memcpy(o + 0x108, &z, 4);
}

void RSwapPair(const uint32_t in[2], uint32_t out[2])
{
    out[0] = in[1];
    out[1] = in[0];
}
