#include "RLeaf54.h"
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

void RClearTwoAt1f8(uint8_t *obj, void (*fn)(uint32_t h, int v))
{
    uint32_t h = rd32(obj, 0x1f8);
    fn(h + 0xb8, 0);
    fn(h, 0);
    memset(obj + 0x22e, 0, 2);
}

int RWithTemp54(void *tmp, void (*init)(void *tmp), int (*use)(void *tmp), void (*fini)(void *tmp))
{
    init(tmp);
    int r = use(tmp);
    fini(tmp);
    return r;
}

int RTwoCallsReturnOne(void (*first)(void), void (*second)(void))
{
    first();
    second();
    return 1;
}

void *RTwoCallsReturnObj(void *obj, void (*first)(void *obj), void (*second)(void *obj))
{
    first(obj);
    second(obj);
    return obj;
}

void RFirstThenSecond(uint32_t a, uint32_t b, void (*first)(uint32_t a), void (*second)(uint32_t b))
{
    first(a);
    second(b);
}

void RReleaseClearAt128(uint8_t *obj, void (*first)(uint8_t *obj), void (*release)(uint32_t h))
{
    first(obj);
    release(rd32(obj, 0x128));
    wr32(obj, 0x128, 0);
}

void RCopyTenAfter(const uint32_t *src, uint32_t *dst, void (*call)(void), void (*call2)(void))
{
    call();
    memcpy(dst, src, 10 * sizeof *src);
    call2();
}

void RComposeKeepFirst(uint32_t p, uint32_t q, uint32_t (*first)(uint32_t p, uint32_t q),
                       void (*second)(uint32_t p, uint32_t v))
{
    second(p, first(p, q));
}

uint32_t RErrIfSecond(void (*first)(int v), int (*second)(void))
{
    first(0);
    return second() != 0 ? 0x2a37u : 0;
}

uint32_t RComposeTwoArgs(uint32_t a, uint32_t b, uint32_t (*first)(void),
                         uint32_t (*second)(uint32_t v, uint32_t a, uint32_t b))
{
    return second(first(), a, b);
}

void RColorBytesToFloats(uint32_t v, float *out)
{
    for (int i = 0; i < 4; i++)
        out[i] = (float)((double)((v >> (8 * i)) & 0xff) / 255.0);
}

void RCallOnGot(uint32_t a, uint32_t b, uint32_t (*first)(void),
                void (*second)(uint32_t g, uint32_t a, uint32_t b, int z))
{
    second(first(), a, b, 0);
}

void RStoreMadeAt110(uint8_t *obj, void (*sync)(void), uint32_t (*make)(int v))
{
    sync();
    wr32(obj, 0x110, make(rd16(obj, 0xee)));
}
