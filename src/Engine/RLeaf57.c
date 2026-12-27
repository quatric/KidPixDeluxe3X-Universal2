#include "RLeaf57.h"
#include <string.h>

static uint32_t rd32(const uint8_t *o, size_t off)
{
    uint32_t v;
    memcpy(&v, o + off, 4);
    return v;
}
static void wr32(uint8_t *o, size_t off, uint32_t v)
{
    memcpy(o + off, &v, 4);
}
static int16_t rd16(const uint8_t *o, size_t off)
{
    int16_t v;
    memcpy(&v, o + off, 2);
    return v;
}
static void wr16(uint8_t *o, size_t off, int16_t v)
{
    memcpy(o + off, &v, 2);
}

void RToggleFlags(uint8_t *blk, uint32_t mask, void (*mark)(uint32_t h), void (*apply)(uint32_t h))
{
    if ((mask & 1) != 0) wr16(blk, 0x32, (int16_t)-(uint16_t)(rd16(blk, 0x32) == 0));
    if ((mask & 2) != 0) wr16(blk, 0x34, (int16_t)-(uint16_t)(rd16(blk, 0x34) == 0));
    mark(rd32(blk, 0x4c));
    apply(rd32(blk, 0x3e));
}

int RLogIfFail(int16_t status, const char *message, void (*log)(const char *msg, const char *tag, int level))
{
    if (status != 0) log(message, "Rembrandt", 4);
    return status != 0;
}

void RCallThenClear160(uint8_t *obj, void (*call)(void))
{
    call();
    wr16(obj, 0x160, 0);
}

uint32_t RSetFlag1e6Call(uint8_t *obj, uint32_t (*call)(void))
{
    wr16(obj, 0x1e6, 1);
    return call();
}

int RCallMakeStore(uint8_t *obj, void (*call)(void), uint32_t (*make)(void))
{
    call();
    wr32(obj, 0x19c, make());
    return 0x378;
}

int RLookupIsZero(const uint8_t *obj, size_t off, int shortField, int (*lookup)(int a, int b))
{
    int b = shortField ? (int)rd16(obj, off) : (int)rd32(obj, off);
    return lookup(0, b) == 0;
}

void RCallWithShortFa4c(uint8_t *obj, uint32_t v, void (*call)(uint8_t *obj, int s, uint32_t v))
{
    call(obj, rd16(obj, 0xfa4c), v);
}

void RCallWithShortFa48(uint8_t *obj, void (*call)(uint8_t *obj, int z, int s))
{
    call(obj, 0, rd16(obj, 0xfa48));
}

void RStorePackedFloats(uint8_t *obj, uint32_t v, void (*call)(void))
{
    if (rd16(obj, 0x13c) == 0) {
        call();
        float lo = (float)(int)(int16_t)v;
        float hi = (float)(int)(int16_t)(v >> 16);
        memcpy(obj + 0x120, &lo, 4);
        memcpy(obj + 0x124, &hi, 4);
    }
}

void RSetShort5aApply(uint8_t *obj, int16_t v, uint32_t (*get)(void), void (*apply)(uint32_t g, uint32_t h, int s))
{
    if (rd16(obj, 0x5a) != v) {
        wr16(obj, 0x5a, v);
        if (rd32(obj, 0x40) != 0) {
            uint32_t g = get();
            if (g != 0) apply(g, rd32(obj, 0x40), rd16(obj, 0x5a));
        }
    }
}

int RPairNonZeroEqual(const uint8_t *blk, const uint32_t *ab, int (*nonzero)(uint32_t a, uint32_t b),
                      int (*equal)(uint32_t a, uint32_t b, uint32_t c, uint32_t d))
{
    if (nonzero(ab[0], ab[1]) != 0) return equal(ab[0], ab[1], rd32(blk, 4), rd32(blk, 8)) != 0;
    return 0;
}
