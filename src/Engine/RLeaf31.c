#include "RLeaf31.h"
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
static void s32(uint8_t *o, int off, uint32_t v)
{
    memcpy(o + off, &v, 4);
}

void RSwapSlotWordsAt(uint8_t *o, unsigned a, unsigned b, int base, unsigned limit, void (*refresh)(uint32_t, int),
                      void (*finish)(void))
{
    if (a < limit && b < limit) {
        uint32_t x = w32(o, base + (int)a * 4), y = w32(o, base + (int)b * 4);
        if (x != 0 && y != 0) {
            s32(o, base + (int)a * 4, y);
            s32(o, base + (int)b * 4, x);
            refresh(w32(o, base + (int)a * 4), 0);
            finish();
        }
    }
}

void RStoreThreeThenAct(uint8_t *o, uint32_t a, uint32_t b, uint32_t c, void *(*get)(int), void (*act)(void))
{
    s32(o, 0x188, a);
    s32(o, 0x18c, b);
    s32(o, 0x190, c);
    if (g16(o, 0x180) != 0 && get(g16(o, 0x180)) != NULL) act();
}

void RPushBackCopy(RVecCopy *v, size_t stride, const uint8_t *item, void (*grow)(RVecCopy *, const uint8_t *))
{
    if (v->end == v->cap) {
        grow(v, item);
        return;
    }
    if (v->end != NULL) memcpy(v->end, item, stride);
    v->end += stride;
}

void RCopyVector8(RVecCopy *dst, const RVecCopy *src, void (*initN)(RVecCopy *, size_t, const RVecCopy *))
{
    initN(dst, (size_t)(src->end - src->begin) >> 3, src);
    uint8_t *d = dst->begin;
    for (const uint8_t *p = src->begin; p != src->end; p += 8, d += 8)
        if (d != NULL) memcpy(d, p, 8);
    dst->end = d;
}

void *RCopyReturnDst(void *dst, const void *src, void (*copy)(void *, const void *))
{
    copy(dst, src);
    return dst;
}

int RReleaseRef(uint32_t *o, void (*destroy)(uint32_t *))
{
    if (o[1] == 1) {
        destroy(o);
        return 0;
    }
    return (int)--o[1];
}

int RTaggedDispatch(const char *p, void *q, short (*f)(const char *, void *), short (*r)(const char *, void *))
{
    if (*p == 'F') return f(p, q);
    if (*p == 'R') return r(p, q);
    return 1;
}

void RCopyPairTable(const uint8_t *o, int16_t *dst)
{
    if (g16(o, 0xde) != 0) {
        const uint8_t *t = o + 0xde;
        do {
            dst[0] = g16(t, 2);
            dst[1] = g16(t, 4);
            dst += 2;
            t += 6;
        } while (g16(t, 0) != 0);
    }
}

const uint8_t *RUpperBound24(const uint8_t *first, const uint8_t *last, const uint32_t *key,
                             char (*less)(uint32_t, uint32_t))
{
    ptrdiff_t n = (last - first) / 0x18;
    while (n > 0) {
        ptrdiff_t half = n >> 1;
        const uint8_t *mid = first + half * 0x18;
        if (less(*key, w32(mid, 4)) == 0) {
            first = mid + 0x18;
            n = n - half - 1;
        } else
            n = half;
    }
    return first;
}

uint32_t RWordIfByte(const uint8_t *o, uint32_t (*call)(uint32_t))
{
    return o[0xfa] != 0 ? call(w32(o, 0x1c)) : 0;
}

void RStoreTwoDigits(uint8_t *b, uint32_t v, void (*refresh)(uint8_t *, int, int, int))
{
    s32(b, 200, v);
    while (w32(b, 200) >= 100)
        s32(b, 200, w32(b, 200) / 10);
    refresh(b, 0, 0, 0);
}

void RResetAfterBase(uint8_t *o, void (*base)(uint8_t *), void (*virt)(uint8_t *))
{
    base(o);
    virt(o);
    o[0x10c] = 0;
    s32(o, 0x108, 0);
}
