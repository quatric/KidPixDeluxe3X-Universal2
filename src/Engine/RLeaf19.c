#include "RLeaf19.h"
#include <string.h>

uint8_t *RVectorEraseStride(uint8_t **end, uint8_t *pos, size_t stride, void (*move)(uint8_t *, uint8_t *, uint8_t *))
{
    if (pos + stride != *end) move(pos + stride, *end, pos);
    *end -= stride;
    return pos;
}

uint8_t *RVectorEraseRange(uint8_t **end, uint8_t *first, uint8_t *last, size_t stride,
                           uint8_t *(*move)(uint8_t *, uint8_t *, uint8_t *), void (*destroy)(uint8_t *, uint8_t *))
{
    uint8_t *newEnd = move(last, *end, first);
    destroy(newEnd, *end);
    *end -= (size_t)(last - first) / stride * stride;
    return first;
}

void RVectorResize(size_t size, size_t n, void (*eraseTail)(void), void (*insertFill)(size_t))
{
    if (n < size)
        eraseTail();
    else
        insertFill(n - size);
}

int RKeyLess(const uint8_t *a, const uint8_t *b, char (*same)(const uint8_t *, const uint8_t *),
             int (*fallback)(const uint8_t *, const uint8_t *))
{
    if (same(a, b) == 0) return fallback(a, b);
    uint32_t x, y;
    memcpy(&x, a + 8, 4);
    memcpy(&y, b + 8, 4);
    return x < y;
}

void RBaseThenEither(void *obj, int v, void (*base)(void *, int), void (*a)(void), void (*b)(void))
{
    base(obj, v);
    if (v != 0)
        a();
    else
        b();
}

void RAroundBusyCount(uint8_t *o, void (*set)(int), void *(*get)(void), void (*use)(void *, int))
{
    int16_t n;
    set(0);
    memcpy(&n, o + 0x4e, 2);
    n++;
    memcpy(o + 0x4e, &n, 2);
    use(get(), 0);
    memcpy(&n, o + 0x4e, 2);
    n--;
    memcpy(o + 0x4e, &n, 2);
    set(0);
}

void RPushDefaults(uint8_t *owner, int n, void (*reserve)(uint8_t *, int), void (*push)(uint8_t *, const uint32_t[6]))
{
    reserve(owner + 0x24, n);
    for (int i = 0; i < n; i++) {
        uint32_t e[6] = {1, 0, 0, 0, 0, 0};
        push(owner + 0x24, e);
    }
    owner[0x20] = 1;
}

int RBothHold(char (*a)(void), char (*b)(void))
{
    if (a() == 0) return 0;
    return b() != 0;
}

void RDotCode(uint8_t *o, const uint8_t code[2], void (*fallback)(uint8_t *, const uint8_t[2]))
{
    if (code[1] == 2 && code[0] == '.') {
        int16_t one = 1;
        memcpy(o + 0x7c, &one, 2);
    } else {
        fallback(o, code);
    }
}

uint32_t RLookupHigh(uint32_t v, uint16_t *out, uint32_t (*lookup)(uint32_t *, uint32_t),
                     uint32_t (*find)(uint32_t, uint32_t))
{
    if ((int16_t)(v >> 16) != 0) {
        uint32_t handle = 0;
        uint32_t r = lookup(&handle, v >> 16);
        if (handle != 0) {
            *out = (uint16_t)find(handle, (v - 1) * 0x10000);
            return r;
        }
    }
    *out = 0xffff;
    return 0;
}

void RScaledBlockCall(const uint32_t *obj, uint32_t *value, uint32_t extra, void (*call)(uint32_t *, uint32_t *))
{
    uint32_t scale = obj[0x84 / 4];
    uint32_t block[4] = {*value / scale, obj[0x88 / 4], extra, 0};
    uint32_t flags[2] = {1, 0};
    (void)extra;
    call(block, flags);
    *value = block[0] * scale;
}

void RIfTestedRun(void *obj, short (*test)(void), void (*a)(void *), void (*b)(void))
{
    if (test() != 0) {
        a(obj);
        b();
    }
}

void RReleaseWordThenClear(uint8_t *o, void *(*get)(void), void (*release)(void *, uint32_t, int))
{
    uint32_t w;
    memcpy(&w, o + 0x40, 4);
    if (w != 0) release(get(), w, 0);
    memset(o + 0x34, 0, 2);
}
