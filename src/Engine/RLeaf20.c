#include "RLeaf20.h"
#include <string.h>

void RCallWithPairRecord(uint32_t p1, uint32_t p2, int a, uint32_t b, uint32_t c,
                         void (*call)(const uint8_t[12], int, uint32_t, uint32_t))
{
    uint8_t rec[12] = {0};
    memcpy(rec + 4, &p1, 4);
    memcpy(rec + 8, &p2, 4);
    call(rec, a, b, c);
}

void RCountedPair(uint8_t *o, uint32_t a, uint32_t b, uint32_t c,
                  void (*first)(uint8_t *, uint32_t, uint32_t, uint32_t),
                  void (*second)(uint8_t *, uint32_t, int, uint32_t, uint32_t))
{
    int32_t n;
    memcpy(&n, o + 0x4c, 4);
    if (n > 0) {
        first(o + 0x1c, a, b, c);
        second(o + 0x34, a, 0, b, c);
    } else {
        first(o, a, b, c);
    }
}

int RFindThenInsertNext(void *owner, void *item, void *key, int (*find)(void *, void *, uint32_t **),
                        void (*insert)(void *, uint32_t *, void *))
{
    uint32_t *node = NULL;
    int r = find(owner, key, &node);
    if (r != 0) {
        node = *(uint32_t **)node;
        insert(owner, node, item);
    }
    return r != 0;
}

void RTwoPassQuery(uint8_t *o, void *arg, void *(*get)(void *),
                   int (*query)(void *, uint8_t *, uint32_t, uint8_t *, int))
{
    if (query(get(arg), 0, 0, o + 0x5c, 1) == 0) {
        uint32_t size;
        memcpy(&size, o + 0x5c, 4);
        query(get(arg), o + 0x4c, size, o + 0x5c, 1);
    }
}

int RCheckedStore(uint8_t *o, uint32_t a, uint32_t c, uint32_t (*mk)(uint32_t, uint32_t, uint32_t),
                  short (*check)(uint32_t), int (*next)(void))
{
    uint32_t key = mk(0x74574156, a, c);
    if (check(key) != 0) {
        memcpy(o + 0x3c, &c, 4);
        return next();
    }
    return 0x28a3;
}

int RCheckedChain(uint32_t a, uint32_t b, uint32_t (*mk)(uint32_t, uint32_t, uint32_t), short (*check)(uint32_t),
                  void (*pre)(uint32_t, int), int (*post)(uint32_t, int))
{
    uint32_t key = mk(a, b, 0);
    if (check(key) == 0) return 0;
    pre(key, 0);
    return post(key, 0);
}

void RTrimToLast(uint8_t **begin, uint8_t **end, void *ctx, uint8_t *slot, void (*destroy)(void *, uint8_t *))
{
    size_t n = (size_t)(*end - *begin) >> 3;
    if (n > 1) destroy(ctx, *begin + (n - 1) * 8);
    destroy(ctx, slot);
    *end = *begin;
}

uint32_t RLookupKeyed(const uint8_t *p, uint32_t *(*find)(const uint32_t[2]))
{
    if (p == NULL) return 0;
    uint32_t key[2];
    memcpy(&key[0], p + 8, 4);
    key[1] = 0;
    memcpy(&key[1], p + 0xc, 2);
    return *find(key);
}

int RWithModeTwo(uint8_t *ctx, void (*build)(void), void (*consume)(void))
{
    uint32_t mode;
    memcpy(&mode, ctx + 4, 4);
    if (mode == 1) {
        uint32_t two = 2;
        memcpy(ctx + 4, &two, 4);
    }
    build();
    consume();
    memcpy(ctx + 4, &mode, 4);
    return 0;
}

void RTwoFlagCalls(int flagA, int flagB, uint32_t arg, void (*a)(uint32_t), void (*b)(void))
{
    if (flagA != 0) a(arg);
    if (flagB != 0) b();
}

int RCallWithZeroed(short (*call)(uint8_t[8], uint32_t *))
{
    uint8_t rec[8] = {0};
    uint32_t out = 0;
    return call(rec, &out);
}

uint32_t *RFillRangeValue(uint32_t *first, uint32_t *last, const uint32_t *value,
                          char (*next)(uint32_t **, uint32_t **))
{
    uint32_t v = *value;
    while (next(&first, &last) != 0)
        *first++ = v;
    return first;
}

void RPrepThenAct(uint32_t a, void *(*get)(void), void (*prep)(uint32_t), short (*test)(void), void (*act)(void))
{
    void *tag = get();
    prep(a);
    if (test() != 0 && tag != NULL) act();
}

void RVtableAdopt(void **dst, void *const *src, long vbaseOffset)
{
    dst[0] = src[0];
    *(void **)((uint8_t *)dst + vbaseOffset) = src[1];
}

void RClampedConvCall(void *obj, uint32_t b, uint32_t c, uint32_t d, uint32_t (*conv)(uint32_t),
                      void (*call)(void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))
{
    uint32_t cc = conv(c);
    uint32_t cb = conv(b);
    call(obj, cb, cc, d, 0x80000000u, 0x7fffffffu);
}
