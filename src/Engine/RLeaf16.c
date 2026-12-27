#include "RLeaf16.h"
#include <string.h>

int RLoadCarbonKit(int (*load)(uint32_t, const char *, intptr_t), intptr_t arg, int trimmed)
{
    static const char full[] = "@executable_path/../Frameworks/SMKCarbonKit.framework/Versions/A/SMKCarbonKit";
    return (int16_t)load(0x802020, trimmed ? full + 2 : full, arg);
}

int RCallThenZero(void (*base)(void))
{
    base();
    return 0;
}

void RResetPair(uint8_t *o, void (*release)(uint8_t *, uint32_t))
{
    uint32_t w;
    memcpy(&w, o + 0x268, 4);
    release(o + 0x30, w);
    release(o + 0x14c, w);
    memset(o + 0x26c, 0, 4);
}

void RInitPairOffsets(uint8_t *o, void (*release)(uint8_t *, uint32_t), uint32_t *s268, uint32_t *s26c)
{
    RResetPair(o, release);
    *s268 = 0x30;
    *s26c = 0x14c;
}

int RLandscapeCheck(char flag, void (*alert)(const char *, int, int, int, int, int))
{
    if (flag == 0) alert("Please choose the Landscape orientation to print this project.", 4, 0x4000, 0, 1, 1);
    return flag == 0;
}

void RStoreHalves(uint8_t *o, uint32_t v, void (*base)(void))
{
    base();
    int16_t hi = (int16_t)(v >> 16), lo = (int16_t)v;
    memcpy(o + 0x122, &hi, 2);
    memcpy(o + 0x120, &lo, 2);
}

void RGrowIfNeeded(const uint32_t *a, uint32_t n, void (*grow)(void))
{
    if ((uint32_t)(a[1] - (uint32_t)((int32_t)(a[9] - a[0]) >> 2)) < n + 1u) grow();
}

void RActOnCode2(uint8_t *o, int code, int flag, void (*act)(uint8_t *, uint8_t *, int, int))
{
    if (flag == 0 && code == 2) act(o, o + 0x30, 2, 0);
}

int RReleaseIfSet(void *object, void *arg, void (*release)(void *, void *))
{
    if (object) release(object, arg);
    return 0;
}

void RCopyPairRecord(uint8_t *d, const uint8_t *s, void (*copyBase)(uint8_t *, const uint8_t *),
                     void (*copySub)(uint8_t *, const uint8_t *))
{
    copyBase(d, s);
    memcpy(d + 8, s + 8, 4);
    copySub(d + 0xc, s + 0xc);
}

void RInitCircularHead(uint32_t *w, void (*base)(void))
{
    base();
    w[0] = (uint32_t)(uintptr_t)w;
    w[1] = (uint32_t)(uintptr_t)w;
}

void RClearShortThen2(uint8_t *o, void (*a)(void), void (*b)(void))
{
    memset(o + 0x56, 0, 2);
    a();
    b();
}

void RLookupEither(uint8_t *o, int key, int (*lookup)(uint8_t *, int, int))
{
    if (lookup(o + 0x54, key, 0) == 0) lookup(o + 0x170, key, 0);
}

void RActIfTested(uint8_t *o, char (*test)(uint8_t *), void (*act)(uint8_t *, uint8_t *))
{
    if (test(o + 4) != 0) act(o + 4, o + 0x20);
}

int RInitSelfList(uint8_t *o, void (*init)(uint8_t *), uint32_t *w8, uint32_t *wc)
{
    init(o + 8);
    *w8 = 8;
    *wc = 8;
    return 0;
}

void RClearTwoUnaligned(uint8_t *o, void (*base)(void))
{
    memset(o + 0x11a, 0, 4);
    memset(o + 0x11e, 0, 4);
    base();
}

int RStoreLookupResult(uint8_t *r, int result)
{
    memcpy(r + 0x50, &result, 4);
    return result == 0;
}
