#include "RLeaf29.h"
#include <string.h>

static uint32_t w32(const uint8_t *o, int off)
{
    uint32_t v;
    memcpy(&v, o + off, 4);
    return v;
}
static int16_t g16(const uint8_t *o, int off)
{
    int16_t v;
    memcpy(&v, o + off, 2);
    return v;
}
static void s16(uint8_t *o, int off, int16_t v)
{
    memcpy(o + off, &v, 2);
}
static void s32(uint8_t *o, int off, uint32_t v)
{
    memcpy(o + off, &v, 4);
}

void RSetShortAt(uint8_t *o, int index, int16_t v)
{
    s16(o, 0x8e + index * 2, v);
}

int RForEachEntryCall2(const uint8_t *o, const uint8_t *base, uint32_t b, uint32_t c, void *(*resolve)(uint32_t),
                       void (*call)(void *, uint32_t, uint32_t))
{
    if (base != NULL) {
        for (int16_t i = 0; i < g16(o, 0x90); i++) {
            uint32_t h = w32(base + i * 0xb8, 0x98);
            void *t = h != 0 ? resolve(h) : NULL;
            if (t != NULL) call(t, b, c);
        }
    }
    return 1;
}

void RToggleHandleAndStore(uint8_t *o, int16_t v, void (*a)(uint32_t), void (*b)(uint32_t), void (*c)(uint32_t))
{
    uint32_t h = w32(o, 0x58);
    if (h != 0) {
        if (v == 0) {
            a(h);
            b(h);
        } else
            c(h);
    }
    s16(o, 0x7a, v);
}

void RCallThenRefresh(uint8_t *o, void (*call)(uint8_t *, int), void (*refresh)(uint32_t, int, int, int))
{
    call(o, 0);
    refresh(w32(o, 0x64), 0, 0, 0);
}

uint8_t *RAllocCopy8(const uint8_t *first, const uint8_t *last, uint8_t *(*alloc)(void))
{
    uint8_t *p = alloc(), *d = p;
    for (; first != last; first += 8, d += 8)
        if (d != NULL) memcpy(d, first, 8);
    return p;
}

uint8_t *RAllocConstruct12(const uint8_t *first, const uint8_t *last, uint8_t *(*alloc)(void),
                           void (*ctor)(uint8_t *, const uint8_t *))
{
    uint8_t *p = alloc(), *d = p;
    for (; first != last; first += 0xc, d += 0xc)
        if (d != NULL) ctor(d, first);
    return p;
}

void RPushBackStride(RVecStride *v, size_t stride, const uint8_t *item, void (*grow)(RVecStride *, const uint8_t *),
                     void (*construct)(uint8_t *, const uint8_t *))
{
    if (v->end == v->cap) {
        grow(v, item);
        return;
    }
    if (v->end != NULL) construct(v->end, item);
    v->end += stride;
}

void RInitVectorN(RVecStride *v, size_t n, size_t stride, uint8_t *(*alloc)(size_t))
{
    v->begin = v->end = v->cap = NULL;
    if (n != 0) {
        v->begin = alloc(n);
        v->end = v->begin;
        v->cap = v->begin + n * stride;
    }
}

void RResizeFillWords(RWordVec *v, size_t n, const uint32_t *value, void (*prepare)(RWordVec *, size_t))
{
    prepare(v, n);
    uint32_t x = *value;
    uint32_t *p = v->begin;
    for (size_t i = n; i != 0; i--)
        *p++ = x;
    v->end = v->begin + n;
}

void RSetShortNotify(uint8_t *o, int16_t v, void *(*get)(void), void (*set)(void *, uint32_t, int16_t))
{
    if (g16(o, 0x58) != v) {
        s16(o, 0x58, v);
        if (w32(o, 0x40) != 0) {
            void *it = get();
            if (it != NULL) set(it, w32(o, 0x40), g16(o, 0x58));
        }
    }
}

void RResetPairThenTail(uint8_t *o, void (*init)(uint8_t *), void (*tail)(void))
{
    s16(o, 0x120, 0);
    s16(o, 0x122, 1);
    init(o + 0x124);
    tail();
}

void RMoveRectByPoint(uint8_t *o, uint32_t p, uint32_t extra, void (*place)(uint8_t *, int, int),
                      void (*notify)(uint8_t *, int, int, uint32_t))
{
    int16_t hi = (int16_t)(p >> 16), lo = (int16_t)p;
    int16_t dy = (int16_t)(hi - g16(o, 0x22)), dx = (int16_t)(lo - g16(o, 0x20));
    s16(o, 0x64, (int16_t)(g16(o, 0x64) + dx));
    s16(o, 0x68, (int16_t)(g16(o, 0x68) + dx));
    s16(o, 0x66, (int16_t)(g16(o, 0x66) + dy));
    s16(o, 0x6a, (int16_t)(g16(o, 0x6a) + dy));
    place(o, g16(o, 0x64), g16(o, 0x66));
    notify(o, lo, hi, extra);
}

void RInitControlRecord(uint8_t *r)
{
    static const int zeroWords[] = {0x8c, 0x88, 0x84, 0x80, 0x78, 0x74, 0x68, 0x6c, 4, 0};
    for (size_t i = 0; i < sizeof zeroWords / sizeof zeroWords[0]; i++)
        s32(r, zeroWords[i], 0);
    r[0x7c] = 0;
    r[0x70] = 0;
    s16(r, 0x90, 1);
    s16(r, 0x92, 1);
    s32(r, 0x94, 0x1e);
}

void RForEachListValue(RListNode *s, uint32_t (*conv)(uint32_t), void (*apply)(uint32_t, int))
{
    for (RListNode *n = s->next; n != s; n = n->next)
        apply(conv(n->value), 1);
}

void RStoreBE32At(uint8_t *p, uint32_t v)
{
    p[2] = (uint8_t)(v >> 24);
    p[3] = (uint8_t)(v >> 16);
    p[4] = (uint8_t)(v >> 8);
    p[5] = (uint8_t)v;
}

int RReadRgba(const void *src, uint8_t out[4], int flag, int (*read)(const void *, uint32_t *, int))
{
    uint32_t val = 0;
    int r = read(src, &val, 4 - (flag == 0));
    if (r == 0) {
        out[0] = (uint8_t)val;
        out[1] = (uint8_t)(val >> 8);
        out[2] = (uint8_t)(val >> 16);
        out[3] = flag != 0 ? (uint8_t)(val >> 24) : 0xff;
    }
    return r;
}

int RKeyMatchesAndClear(const uint8_t *o, const int32_t *key, char (*check)(const int32_t *))
{
    return (uint32_t)*key == w32(o, 4) && check(key) == 0;
}

void RCallWithZeroRecord(uint32_t a, uint32_t b, uint32_t c, uint32_t d,
                         void (*call)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t[4]))
{
    uint32_t rec[4] = {0, 0, 0, 0};
    call(a, b, c, d, rec);
}

void RDispatchHandlers(const RHandlerEntry *begin, const RHandlerEntry *end, uint32_t owner, uint32_t k, uint32_t a,
                       uint32_t b)
{
    for (const RHandlerEntry *e = begin; e != end; e++)
        if (e->key == k) e->fn(e->ctx, owner, k, a, b);
}

void RSetPendingRequest(uint8_t *o, uint32_t a, uint32_t b, void (*reset)(void), void (*run)(uint8_t *, int))
{
    if (a == 0) {
        s32(o, 0x78, 0);
        reset();
        return;
    }
    o[0x7c] = 1;
    s32(o, 0x78, 2);
    s32(o, 0x80, a);
    s32(o, 0x84, b);
    run(o, 0);
    o[0x7c] = 0;
}

void RLazyWordThenTail(uint8_t *o, uint32_t (*make)(void), void (*tail)(void))
{
    if (w32(o, 0x11c) == 0) s32(o, 0x11c, make());
    tail();
}

int RBelowLimitAndClear(const uint8_t *o, const uint32_t *key, uint32_t limit, char (*check)(uint32_t))
{
    return w32(o, 0x1c0) < limit && check(*key) == 0;
}

void RUnlessByteThenTail(const uint8_t *o, void (*a)(void), void (*b)(void))
{
    if (o[0x308] == 0) a();
    b();
}
