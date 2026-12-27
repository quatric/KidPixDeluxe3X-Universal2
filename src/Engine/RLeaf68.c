#include "RLeaf68.h"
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
static void wr16(uint8_t *o, size_t off, int16_t v)
{
    memcpy(o + off, &v, 2);
}

int32_t RDequeDistance(const uint32_t a[4], const uint32_t b[4])
{
    int32_t nodes = ((int32_t)(a[3] - b[3])) >> 2;
    return (int32_t)((uint32_t)nodes * 0x20u) - 0x20 + (((int32_t)(b[2] - b[0])) >> 4) +
           (((int32_t)(a[0] - a[1])) >> 4);
}

int RStepCounter(uint8_t *obj, uint32_t (*rd)(uint32_t))
{
    uint32_t v;
    if (rd(rd32(obj, 8) + 0x20) == 0) {
        v = rd32(obj, 0xc) + 1;
        wr32(obj, 0xc, v);
    } else {
        v = 0;
        wr32(obj, 0xc, 0);
    }
    return rd32(obj, 0x10) <= v;
}

void RCallStoreShort(uint8_t *obj, uint32_t item, int16_t v, void (*call)(uint8_t *, uint32_t))
{
    call(obj, item);
    wr16(obj, 0xc, v);
}

int RCallThenNotifyOnDiff(uint8_t *obj, const int32_t *a, const int32_t *b, int (*call)(void),
                          void (*notify)(uint8_t *, int, int, int))
{
    int r = call();
    if (r == 0 && obj[0xf9] != 0 && *a != *b) notify(obj, 3, 0, 0);
    return r;
}

uint32_t RWordOrAlt(const uint8_t *obj, uint32_t (*rd)(uint32_t), uint32_t (*alt)(void))
{
    uint32_t w = rd32(obj, 0x58);
    return w == 0 ? alt() : rd(w + 0xc4);
}

void RResetAndApply(uint8_t *obj, void (*reset)(uint8_t *, int), void (*apply)(uint8_t *, uint8_t *, int))
{
    reset(obj + 0xb8, 0);
    if (obj[0xb5] != 0) obj[0xb6] = 1;
    apply(obj + 0x1c, obj, obj[0xb5] ^ 1);
}

int RDoubleGate(const uint8_t *obj, double t, char (*a)(void), char (*b)(void))
{
    double lim;
    memcpy(&lim, obj + 0x164, 8);
    if (a() == 0 && (b() == 0 || t < lim)) return 0;
    return 1;
}

void RInitPairThenCopy(uint8_t *obj, const uint8_t *item, void (*first)(uint8_t *, const uint8_t *, int),
                       void (*second)(uint8_t *, const uint8_t *, int))
{
    first(obj + 4, item, 0);
    second(obj + 4, item, 0);
    wr32(obj, 0x24, rd32(item, 0x18));
}
