#include "RLeaf17.h"
#include <string.h>

uint8_t *RUninitCopyGuarded(const uint8_t *first, const uint8_t *last, uint8_t *dst, size_t stride, RCopyFn17 copy)
{
    for (; first != last; first += stride) {
        if (dst) copy(dst, first);
        dst += stride;
    }
    return dst;
}

void RFillConstruct(uint8_t *p, int n, const void *value, size_t stride, RCopyFn17 copy)
{
    for (; n != 0; n--) {
        if (p) copy(p, value);
        p += stride;
    }
}

RScanNode *RFindByTemp(RScanNode *first, RScanNode *last, const void *key, void (*make)(void *, const void *),
                       char (*cmp)(void *, const void *), void (*destroy)(void *))
{
    uint8_t tmp[32];
    make(tmp, key);
    for (; last != first; first = first->next)
        if (cmp(tmp, (const uint8_t *)first + sizeof(RScanNode)) != 0) break;
    destroy(tmp);
    return first;
}

void *RAllocNodeCopyWords(void *owner, void *(*alloc)(void *, int, int), const uint32_t *src, int n)
{
    uint8_t *node = alloc(owner, 1, 0);
    if (node != (uint8_t *)(intptr_t)-0x10) memcpy(node + 0x10, src, (size_t)n * 4);
    return node;
}

void RClampedCall(uint8_t *o, int at, int limit, int n, intptr_t arg, void (*call)(uint8_t *, int, intptr_t),
                  void (*call2)(void))
{
    int c = n < limit + 1 ? n : limit;
    call(o + at, c, arg);
    call2();
}

uint16_t RGetOrFFFF(int (*get)(int, int, int, uint16_t *), int a, int b, int c)
{
    uint16_t out = 0;
    return get(a, b, c, &out) == 0 ? out : 0xffff;
}

int32_t RPropertyFA01(const uint8_t *o, int id, int kind, uint32_t *out, int32_t (*fallback)(void))
{
    if (id != 0xfa01 || kind != 1) return fallback();
    uint32_t v;
    memcpy(&v, o + 0x1a4, 4);
    *out = v;
    return v == 0 ? (int32_t)0xffffd58b : 0;
}

int32_t RProperty1A(const uint8_t *o, int id, uint32_t *out, int32_t (*fallback)(void))
{
    if (id != 0x1a) return fallback();
    memcpy(out, o + 300, 4);
    return 0;
}

void *RNamedOrCopy(void *dst, const uint8_t *o, int fieldOff, int value, void (*setName)(void *, int),
                   void (*copy)(void *, const uint8_t *, int))
{
    if (value == 0)
        setName(dst, 1);
    else
        copy(dst, o + fieldOff, value);
    return dst;
}

void RStoreFlagPair(uint32_t *r, uint32_t flag, const uint32_t pair[2], void (*base)(void))
{
    r[1] = flag;
    r[2] = pair[0];
    r[3] = pair[1];
    base();
}

void RCopyFiveWords(uint32_t *r, const uint32_t *s)
{
    for (int i = 0; i < 5; i++)
        r[1 + i] = s[i];
}

uint32_t RSetShortAndVisit(uint8_t *o, int16_t v, uint32_t (*base)(void), void (*visit)(uint8_t *))
{
    uint32_t r = base();
    int16_t z = 0;
    memcpy(o + 0x2a2, &v, 2);
    memcpy(o + 0x2a4, &z, 2);
    if (v == 0) visit(o);
    return r;
}
