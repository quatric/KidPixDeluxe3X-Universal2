#include "RLeaf44.h"
#include <string.h>

static uint32_t rd32(const uint8_t *o, size_t off)
{
    uint32_t v;
    memcpy(&v, o + off, 4);
    return v;
}

void RVecFill12(RVec44 *v, size_t n, const uint32_t *src, void (*init)(RVec44 *v, size_t n))
{
    init(v, n);
    uint8_t *p = v->begin;
    for (size_t i = 0; i < n; i++, p += 12) {
        memcpy(p, src, 12);
    }
    v->end = v->begin + n * 12;
}

int RFindEntryByIdSub(const uint8_t *const *b, const uint8_t *const *e, int32_t sub, uint32_t id, uint32_t *out2,
                      uint32_t *out3)
{
    for (; b != e; b++) {
        const uint8_t *p = *b;
        int16_t s;
        memcpy(&s, p + 4, 2);
        if (rd32(p, 0) == id && (sub == -1 || s == sub)) {
            memcpy(out2, p + 6, 8);
            *out3 = rd32(p, 0x10);
            return 0;
        }
    }
    return -1;
}

uint32_t *RCopyTenWordsFixed(uint32_t *dst, const uint8_t *src, void (*fix)(uint32_t *tmp, uint32_t w7, int one))
{
    uint32_t t[10];
    memcpy(t, src + 0x44, sizeof t);
    fix(t, t[7], 1);
    memcpy(dst, t, sizeof t);
    return dst;
}

int RRemoveMatching12(RVec44 *v, uint32_t a, uint32_t b, void (*erase)(RVec44 *v, uint8_t *item))
{
    long n = (long)((v->end - v->begin) / 12);
    for (long i = n - 1; i >= 0; i--) {
        uint8_t *it = v->begin + i * 12;
        if (rd32(it, 0) == a && rd32(it, 4) == b) erase(v, it);
    }
    return 0;
}

RLNode44 *RListLowerBound(RLNode44 *first, RLNode44 *last, uint16_t key)
{
    long n = 0;
    for (RLNode44 *p = first; p != last; p = p->next)
        n++;
    while (n > 0) {
        long half = n >> 1;
        RLNode44 *p = first;
        for (long i = 0; i < half; i++)
            p = p->next;
        if (p->val < key) {
            first = p->next;
            n = n - half - 1;
        } else {
            n = half;
        }
    }
    return first;
}

int RShortResultVirt(int16_t (*fn)(int a, int b, int c, int d), int a, int b, int c, int d)
{
    return (int)fn(a, b, c, d);
}

void RCopyQuadsApply(const uint8_t *obj, void (*apply)(const uint8_t *obj, uint32_t *q8, uint32_t *q18),
                     void (*finish)(const uint8_t *obj))
{
    uint32_t q18[4], q8[4];
    memcpy(q18, obj + 0x18, 16);
    memcpy(q8, obj + 8, 16);
    apply(obj, q8, q18);
    finish(obj);
}

int RSetFlagsChoose(uint8_t *obj, char (*check)(void), void (*yes)(void), void (*no)(void))
{
    obj[0x1c9] = 1;
    obj[0x1c8] = 0;
    if (check() != 0)
        yes();
    else
        no();
    return 0;
}

void RReleaseTriple(uint8_t *obj, void (*first)(uint32_t h), void (*second)(uint32_t h), void (*third)(void))
{
    uint16_t s;
    memcpy(&s, obj + 0xc, 2);
    if (s != 0) {
        memset(obj + 0xc, 0, 2);
        first(rd32(obj, 8));
        second(rd32(obj, 4));
        third();
    }
}
