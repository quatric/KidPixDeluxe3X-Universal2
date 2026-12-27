#include "RLeaf52.h"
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

void RSetWordAt(uint8_t *obj, size_t off, uint32_t v)
{
    wr32(obj, off, v);
}
uint32_t RGetWordC4(const uint8_t *obj)
{
    return rd32(obj, 0xc4);
}
int RByteToTen(const uint8_t *obj)
{
    return obj[0x1b] != 0 ? 10 : 0;
}
int RSpanShort16(const uint8_t *obj)
{
    return (int)(int16_t)(((int32_t)rd32(obj, 0x5c) - (int32_t)rd32(obj, 0x58)) >> 4);
}

void RSetShortThenCall(uint8_t *obj, uint16_t v, void (*call)(void))
{
    wr16(obj, 0x20e, (int16_t)v);
    call();
}

int RShortPositive2c(const uint8_t *obj)
{
    return 0 < rd16(obj, 0x2c);
}
int RMessageIs(const uint8_t *msg, uint32_t code)
{
    return rd32(msg, 8) == code;
}

void RZeroThree(uint32_t *a, uint32_t *b, uint32_t *c)
{
    *a = 0;
    *b = 0;
    *c = 0;
}
void RFFThree(uint32_t *a, uint32_t *b, uint32_t *c)
{
    *a = 0xff;
    *b = 0xff;
    *c = 0xff;
}

void RTwoShortsOut(const uint8_t *obj, size_t offA, size_t offB, uint16_t *a, uint16_t *b)
{
    *a = (uint16_t)rd16(obj, offA);
    *b = (uint16_t)rd16(obj, offB);
}

int RShortPlusConst(const uint8_t *obj, size_t off, int k)
{
    return (int)(int16_t)(rd16(obj, off) + k);
}
int RChooseId1e(const uint8_t *obj)
{
    return (rd32(obj, 8) != 0x1e) + 0xdca;
}

void RClearFiveShorts(uint8_t *obj)
{
    static const size_t offs[5] = {0xfa4, 0xfac, 0xfaa, 0xfa8, 0xfa6};
    for (int i = 0; i < 5; i++)
        wr16(obj, offs[i], 0);
}

void RCallThenClearWord4(uint8_t *obj, void (*call)(void))
{
    call();
    wr32(obj, 4, 0);
}

void RReleaseWord4(uint8_t *obj, void (*release)(uint32_t h))
{
    release(rd32(obj, 4));
    wr32(obj, 4, 0);
}

int RShortResultK(int16_t (*fn)(int a, uint32_t b, int k), int a, uint32_t b, int k)
{
    return (int)fn(a, b, k);
}

uint32_t RCallAlertArgs(uint32_t (*fn)(uint32_t a, int c, int z1, int z2, int o1, int o2), uint32_t a, int c)
{
    return fn(a, c, 0, 0, 1, 1);
}

void RDoubleThreeShorts(uint8_t *obj, void (*call)(void))
{
    call();
    wr16(obj, 0x3c, (int16_t)(rd16(obj, 0x3c) << 1));
    wr16(obj, 0x3e, (int16_t)(rd16(obj, 0x3e) << 1));
    wr16(obj, 0x40, (int16_t)(rd16(obj, 0x40) << 1));
}

void RSetModeAfter(uint8_t *obj, void (*call)(void), int setShort30, uint32_t word0xf0)
{
    call();
    if (setShort30) wr16(obj, 0x30, 2);
    wr32(obj, 0xf0, word0xf0);
}

void RFloatFromShort3a(uint8_t *obj, void (*call)(void))
{
    if (call) call();
    float f = (float)(int)rd16(obj, 0x3a);
    memcpy(obj + 0xf8, &f, 4);
}

void RSelectWord(uint8_t *obj, int idx)
{
    wr32(obj, 0x10, rd32(obj, 4 + (size_t)idx * 4));
}

void RUpdateScales(uint8_t *obj)
{
    float f = (float)((double)(float)(int)rd16(obj, 0x18c) * 0.01);
    float v;
    memcpy(obj + 0x164, &f, 4);
    v = (float)(1.0 - (double)f);
    memcpy(obj + 0x168, &v, 4);
    v = (float)(1.0 / (double)(float)(int)rd16(obj, 0x18a));
    memcpy(obj + 0x16c, &v, 4);
    v = (float)(1.0 / ((double)(float)(int)rd16(obj, 0x196) * 254.0));
    memcpy(obj + 0x170, &v, 4);
    v = (float)(1.0 / ((double)(float)(int)rd16(obj, 0x19a) * 254.0));
    memcpy(obj + 0x174, &v, 4);
}
