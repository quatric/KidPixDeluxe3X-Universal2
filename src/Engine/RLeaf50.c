#include "RLeaf50.h"
#include <string.h>

static uint32_t rd32(const uint8_t *o, size_t off)
{
    uint32_t v;
    memcpy(&v, o + off, 4);
    return v;
}

int32_t RSumOfThree(int32_t (*a)(void), int32_t (*b)(void), int32_t (*c)(void))
{
    int32_t x = a();
    int32_t y = b();
    int32_t z = c();
    return y + x + z;
}

int RReadAndSeekBack(uint32_t n, int (*tell)(uint32_t *pos), int (*read)(void), int (*seek)(uint32_t pos))
{
    uint32_t t0 = 0;
    if (tell(&t0) != 0) return 2;
    if (read() != 0) return 2;
    uint32_t t1 = 0;
    if (tell(&t1) == 0 && t1 - t0 <= n) {
        if (seek(n + t0) == 0) return 0;
        return 2;
    }
    return 2;
}

void RClearFlagDAfter(uint8_t *obj, void (*call)(void))
{
    if (obj[0xd] != 0) call();
    obj[0xd] = 0;
}

int32_t RGuardedDispatch(const uint8_t *a, const void *b, const void *c, const void *d, void (*run)(void))
{
    if (d == NULL || a == NULL || b == NULL || c == NULL || a[0x11c] == 0) return (int32_t)0xffffffd9;
    run();
    return 0;
}

uint32_t RWrapOffset(const uint8_t *obj, int32_t base, double v, int (*valid)(void))
{
    if (valid() == 0) return 0;
    double d = v - (double)base;
    if (d >= 4294967295.0) d = 4294967295.0;
    if (d <= 0.0) d = 0.0;
    uint32_t u = (uint32_t)d + rd32(obj, 0x1c);
    if (rd32(obj, 0xc) <= u) u -= rd32(obj, 0xc);
    return u;
}

int RAllThree(char (*first)(void), char (*second)(void), char (*third)(void))
{
    return first() != 0 && second() != 0 && third() != 0;
}

void RSyncCallMark(uint8_t *obj, void (*sync)(void), void (*call)(void))
{
    sync();
    call();
    uint16_t one = 1;
    memcpy(obj + 0x20, &one, 2);
}

int RFlagNotifyFinish(uint8_t *obj, void (*notify)(uint32_t h), void (*finish)(void))
{
    uint32_t h = rd32(obj, 0xa8);
    obj[0xbc] = 1;
    if (h != 0) notify(h);
    finish();
    return 0;
}

int RAnyItemHasWord30(uint32_t (*count)(void), const uint8_t *(*item)(uint32_t i))
{
    for (uint32_t i = 0; i < count(); i++) {
        const uint8_t *p = item(i);
        if (p != NULL && rd32(p, 0x30) != 0) return 1;
    }
    return 0;
}
