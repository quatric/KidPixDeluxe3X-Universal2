#include "RLeaf46.h"
#include <string.h>

static uint32_t rd32(const uint8_t *o, size_t off)
{
    uint32_t v;
    memcpy(&v, o + off, 4);
    return v;
}

void RVecFill2(RVec46 *v, size_t n, const uint16_t *src, void (*init)(RVec46 *v, size_t n))
{
    init(v, n);
    uint8_t *p = v->begin;
    for (size_t i = 0; i < n; i++, p += 2)
        memcpy(p, src, 2);
    v->end = v->begin + n * 2;
}

int RAdvanceState(uint8_t *obj, void (*call)(void))
{
    uint32_t w = rd32(obj, 0x54);
    memcpy(obj + 0x50, &w, 4);
    call();
    return 1;
}

int RCallIsZero(int16_t v, int (*call)(int a, int b))
{
    return call(0, v) == 0;
}

int RShortResultDup(int16_t (*fn)(int a, int b, int c, int d, int e), int a, int b, int c, int d)
{
    return (int)fn(a, b, c, d, d);
}

uint32_t RGuardKey2d(int16_t flag, uint32_t key, uint32_t (*fallback)(void))
{
    if (flag == 0 && key == 0x2d) return 0;
    return fallback();
}

void RReleaseAndClear(uint32_t *slot, void (*release)(uint32_t h))
{
    if (*slot != 0) {
        release(*slot);
        *slot = 0;
    }
}

void RSetFlagOnce(uint8_t *obj, uint8_t v, void (*first)(void), void (*second)(void))
{
    obj[0x34] = v;
    if (v != 0) {
        if (obj[0x36] == 0) {
            obj[0x36] = 1;
            first();
        }
        second();
    }
}

uint32_t RStatusBit4(const uint8_t *obj, uint32_t (*get)(uint32_t h), int (*err)(void))
{
    uint32_t h = rd32(obj, 0x34);
    if (h == 0) return 0;
    uint32_t s = get(h);
    return err() == 0 ? (s >> 4 & 1) : 0;
}

int RStepUntilNoRetry(int (*step)(uint8_t **out), uint8_t **out)
{
    for (;;) {
        int r = step(out);
        if (r == 0) return 0;
        if (*out == NULL) return r;
        int16_t s;
        memcpy(&s, *out + 0x34, 2);
        if (s == 0) return r;
    }
}
