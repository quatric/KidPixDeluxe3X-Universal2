#include "RLeaf39.h"
#include <string.h>

void RSortWordsDriver(uint32_t *first, uint32_t *last, char (*cmp)(uint32_t, uint32_t),
                      void (*introLoop)(uint32_t *, uint32_t *, int, void *),
                      void (*insertion)(uint32_t *, uint32_t *, void *))
{
    if (first == last) return;
    int depth = 0;
    for (ptrdiff_t n = last - first; n != 1; n >>= 1)
        depth++;
    introLoop(first, last, depth * 2, (void *)cmp);
    if (last - first > 16) {
        uint32_t *p = first + 16;
        insertion(first, p, (void *)cmp);
        for (; last != p; p++) {
            uint32_t v = *p;
            uint32_t *q = p;
            while (cmp(v, q[-1]) != 0) {
                *q = q[-1];
                q--;
            }
            *q = v;
        }
        return;
    }
    insertion(first, last, (void *)cmp);
}

RWVec *RVectorAssignWords(RWVec *dst, const RWVec *src,
                          uint32_t *(*alloc)(RWVec *, size_t, const uint32_t *, const uint32_t *),
                          void (*release)(uint32_t *))
{
    if (src != dst) {
        const uint32_t *sb = src->begin;
        size_t n = (size_t)(src->end - sb);
        if ((size_t)(dst->cap - dst->begin) < n) {
            uint32_t *nb = alloc(dst, n, sb, src->end);
            if (dst->begin != NULL) release(dst->begin);
            dst->begin = nb;
            dst->cap = nb + n;
        } else {
            size_t used = (size_t)(dst->end - dst->begin);
            if (used < n) {
                memmove(dst->begin, sb, used * 4);
                uint32_t *tail = dst->end;
                const uint32_t *rest = src->begin + (size_t)(tail - dst->begin);
                memmove(tail, rest, (size_t)(src->end - rest) * 4);
            } else {
                memmove(dst->begin, sb, n * 4);
            }
        }
        dst->end = dst->begin + n;
    }
    return dst;
}

uint32_t RAllocFill(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t (*allocN)(uint32_t, uint32_t, int),
                    void (*ctor)(uint8_t *, uint32_t), void (*fill)(uint32_t, uint32_t, uint32_t, uint8_t *),
                    void (*dtor)(uint8_t *))
{
    uint8_t scratch[1];
    uint32_t u = allocN(a, b, 0);
    ctor(scratch, a);
    fill(c, d, u, scratch);
    dtor(scratch);
    return u;
}

uint32_t RSwapPairCall(uint32_t p1, const uint32_t *p2, const uint32_t *p3, uint32_t p4, uint32_t p5,
                       void (*call)(uint32_t, const uint32_t *, const uint32_t *, uint32_t, uint32_t, char))
{
    uint32_t l14 = *p3, l10 = *p2;
    call(p1, &l10, &l14, p4, p5, (char)l10);
    return p1;
}

void RCallWithRangeWords(const uint8_t *o, void (*call)(uint32_t, uint32_t, char))
{
    uint32_t a, b;
    memcpy(&a, o + 4, 4);
    memcpy(&b, o + 8, 4);
    call(a, b, (char)a);
}

int RWordLessAt(const uint8_t *a, size_t offA, const uint8_t *b, size_t offB)
{
    int32_t x, y;
    memcpy(&x, a + offA, 4);
    memcpy(&y, b + offB, 4);
    return x < y;
}

void RChooseSlot(int16_t sel, void (*a)(void), void (*b)(void))
{
    if (sel == 0)
        a();
    else if (sel == 1)
        b();
}
