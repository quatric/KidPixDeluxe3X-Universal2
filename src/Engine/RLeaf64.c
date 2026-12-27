#include "RLeaf64.h"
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

uint32_t RReadVarCount64(uint16_t *out, int (*read)(void *, int))
{
    uint8_t b = 0;
    if (read(&b, 1) != 0) return 2;
    *out = b;
    if (b == 0xff) {
        uint16_t w = 0;
        if (read(&w, 2) != 0) return 5;
        *out = w;
    }
    return 0;
}

uint32_t RReadIdAndName(uint8_t *rec, uint32_t *counter, int (*read)(void *, int), int (*readName)(uint8_t *))
{
    uint16_t w = 0;
    if (read(&w, 2) != 0) return 2;
    if (readName(rec + 6) != 0) return 2;
    memcpy(rec + 4, &w, 2);
    uint32_t id = *counter + 1;
    *counter = id;
    wr32(rec, 0, id);
    return 0;
}

uint32_t RAccumulateLen(uint8_t *obj, int32_t *len, int (*call)(uint8_t *, int32_t *))
{
    int32_t n = *len;
    int r = call(obj, &n);
    *len = n;
    wr32(obj, 0x108, rd32(obj, 0x108) + (uint32_t)n);
    if (obj[0x10c] == 0) obj[0x10c] = (r == -0x27);
    return 0;
}

void RCachedFloatPair(uint8_t *obj, float a, float b, const uint8_t *(*rdp)(uint32_t),
                      uint32_t (*make)(uint8_t *, float, float))
{
    uint32_t h = rd32(obj, 0x20);
    if (h) {
        const uint8_t *rec = rdp(h);
        float fa, fb;
        memcpy(&fa, rec + 0x10, 4);
        memcpy(&fb, rec + 0x14, 4);
        if (rec[0x18] == 0 && a == fa && b == fb) return;
    }
    wr32(obj, 0x20, make(obj, a, b));
}

int RStepWhenInRange(uint8_t *obj, uint32_t a, uint32_t b, int (*call)(uint8_t *, uint32_t, uint32_t, uint32_t))
{
    int r = 1;
    if (rd32(obj, 0x4c) <= rd32(obj, 8)) {
        r = call(obj, rd32(obj, 0x4c), a, b);
        if (r == 0) wr32(obj, 0x4c, rd32(obj, 0x4c) + rd32(obj, 0x10));
    }
    return r;
}

int RStepEach(const uint8_t *obj, int (*count)(void), void (*step)(const uint8_t *, int))
{
    int n = count();
    for (int i = 0; i != n; i++)
        step(obj, i);
    return rd32(obj, 0x78) != 0;
}

int REndAndNotTest(const uint8_t *obj, const int32_t *p, int (*test)(const int32_t *))
{
    int r = 0;
    if ((uint32_t)*p == rd32(obj, 4)) r = test(p) ^ 1;
    return r;
}

void RClearTwoFields(uint8_t *obj, void (*releaseA)(uint8_t *), void (*releaseB)(uint32_t, uint32_t))
{
    if (rd32(obj, 0x7c)) {
        releaseA(obj + 0x7c);
        wr32(obj, 0x7c, 0);
    }
    if (rd32(obj, 0x80)) {
        releaseB(rd32(obj, 0x84), rd32(obj, 0x80));
        wr32(obj, 0x80, 0);
    }
}
