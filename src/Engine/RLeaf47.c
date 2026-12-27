#include "RLeaf47.h"
#include <string.h>

void RVecInitAlloc16(RVec47 *v, size_t n, uint8_t *(*alloc)(size_t n))
{
    v->begin = v->end = v->cap = NULL;
    if (n != 0) {
        uint8_t *b = alloc(n);
        v->begin = b;
        v->end = b;
        v->cap = b + n * 16;
    }
}

int RFillBufferSizes(uint32_t *table, uint32_t total)
{
    uint32_t *p = table + 1;
    uint32_t *e = p + table[0] * 3;
    for (; p != e; p += 3) {
        if (p[0] == 0) {
            if (p[1] == 0 || p[2] == 0) return 0;
            p[0] = total / table[0];
        }
    }
    return 1;
}

uint32_t RSetProp1a(uint8_t *obj, int sel, const uint32_t *in, uint32_t (*fallback)(void))
{
    if (sel == 0x1a) {
        memcpy(obj + 300, in, 4);
        return 0;
    }
    if (sel != 0x1d) return fallback();
    return 0xffffd58f;
}

uint32_t RGetProp1a(const uint8_t *obj, int sel, uint32_t *out, uint32_t (*fallback)(void))
{
    if (sel != 0x1a) return fallback();
    memcpy(out, obj + 300, 4);
    return 0;
}

uint32_t RGetPropFa01(const uint8_t *obj, uint32_t sel, uint32_t kind, uint32_t *out, uint32_t (*fallback)(void))
{
    if (sel != 0xfa01 || kind != 1) return fallback();
    uint32_t v;
    memcpy(&v, obj + 0x1a4, 4);
    *out = v;
    return v == 0 ? 0xffffd58b : 0;
}

uint32_t RAdjustTableOffsets(uint32_t (*call)(void), uint32_t *t1, uint32_t *t2, uint32_t n)
{
    uint32_t r = call();
    uint32_t *tabs[2] = {t1, t2};
    for (int k = 0; k < 2; k++) {
        uint32_t *t = tabs[k];
        uint32_t *p = t;
        for (uint32_t i = 0; i < t[0]; i++, p += 3)
            p[3] += n * p[1] * 4;
    }
    return r;
}
