#include "RLeaf45.h"
#include <string.h>

static uint32_t rd32(const uint8_t *o, size_t off)
{
    uint32_t v;
    memcpy(&v, o + off, 4);
    return v;
}

int RLockedNotEqual(uint32_t a, uint32_t b, uint8_t (*lock)(void), void (*unlock)(void))
{
    if (lock() != 0) unlock();
    return a != b;
}

void RFindByPairIndex(uint32_t count, void (*get)(uint32_t i, uint32_t *a, uint32_t *b, uint32_t *c, uint32_t *d),
                      uint32_t c0, uint32_t d0, uint32_t *outA, uint32_t *outB)
{
    for (uint32_t i = 0; i < count; i++) {
        uint32_t a = 0, b = 0, c = 0, d = 0;
        get(i, &a, &b, &c, &d);
        if (c == c0 && d == d0) {
            *outA = a;
            *outB = b;
            return;
        }
    }
}

uint32_t RCallOrZero(const void *obj, uint32_t (*call)(uint32_t a, uint32_t b, uint32_t c, uint32_t d), uint32_t a,
                     uint32_t b, uint32_t c, uint32_t d)
{
    return obj != NULL ? call(a, b, c, d) : 0;
}

char RStepUntilWord(const uint8_t *obj, uint32_t target, char (*probe)(void), void (*step)(void))
{
    char ok = probe();
    if (ok != 0) {
        while (rd32(obj, 0x54) != target)
            step();
    }
    return ok;
}

void RPopWordPtr(uint32_t *dst, uint32_t *src)
{
    *dst = *src;
    *src = *src - 4;
}

uint32_t RWordOrFallback(const uint8_t *obj)
{
    uint32_t v = rd32(obj, 0x1c);
    return v == 0 ? rd32(obj, 0x18) : v;
}

int RNotBothThree(uint32_t a, uint32_t b)
{
    return (a != 3 || b != 3) ? 1 : 0;
}

void RCallPairSwapped(const uint32_t *pair, uint32_t b, uint32_t c, uint32_t d,
                      void (*fn)(uint32_t second, uint32_t b, uint32_t c, uint32_t first, uint32_t d))
{
    fn(pair[1], b, c, pair[0], d);
}

void RMarkFlag2(uint8_t *obj, char (*probe)(void), void (*act)(void))
{
    int32_t w = (int32_t)rd32(obj, 0x5c);
    if (w >= 0) {
        if (probe() == 0) return;
        act();
    }
    uint32_t f = rd32(obj, 0x60) | 2;
    memcpy(obj + 0x60, &f, 4);
}

uint32_t RFoundCallOrZero(const void *found, uint32_t (*call)(const void *obj))
{
    return found != NULL ? call(found) : 0;
}

void RComposeOffset12(uint32_t (*second)(void), void (*first)(uint32_t h))
{
    first(second() + 0xc);
}

void RCallWithPairObj(void *obj, uint32_t a, uint32_t b, void (*fn)(void *obj, uint32_t *pair))
{
    uint32_t p[2] = {a, b};
    fn(obj, p);
}
