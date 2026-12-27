#include "RLeaf18.h"
#include <string.h>

int RCallWithShortOut(int (*call)(int *), int16_t *out)
{
    int wide = *out;
    int r = call(&wide);
    if (r == 0) *out = (int16_t)wide;
    return r;
}

int RCallWithUShortOut(int (*call)(uint32_t *), uint16_t *out)
{
    uint32_t wide = *out;
    int r = call(&wide);
    if (r == 0) *out = (uint16_t)wide;
    return r;
}

void *RAllocNodeAt(void *owner, void *(*alloc)(void *, int, int), const uint32_t *src, int n, int payloadOff,
                   int sentinelOff)
{
    uint8_t *node = alloc(owner, 1, 0);
    if (node != (uint8_t *)(intptr_t)-sentinelOff) memcpy(node + payloadOff, src, (size_t)n * 4);
    return node;
}

void RCopyRetained(RRetained *dst, const RRetained *src, void (*copyRest)(void *, const void *))
{
    dst->target = NULL;
    if (src->target) {
        uint8_t *t = src->target;
        int32_t c;
        memcpy(&c, t + 4, 4);
        c++;
        memcpy(t + 4, &c, 4);
        dst->target = src->target;
    }
    copyRest(&dst->next, &src->next);
}

void RInsertAndLink(uint8_t *o, uint8_t *item, int append, void (*insertEnd)(uint8_t *, uint8_t **),
                    void (*insertBefore)(uint8_t *, void *, uint8_t **), void *where)
{
    if (append == 0)
        insertEnd(o + 0x50, &item);
    else
        insertBefore(o + 0x50, where, &item);
    memcpy(item + 0x1b0, &o, sizeof o);
}

void RDrainVector(uint8_t *o, RPtrVec *v, void (*a)(uint8_t *, void *), void (*b)(uint8_t *, void *))
{
    for (void **p = v->begin; p != v->end; p++) {
        void *item = *p;
        a(o, item);
        b(o, item);
    }
    v->end = v->begin;
}

void RDestroyItems12(uint8_t *o, RByteVec *v, void (*base)(uint8_t *), void (*destroy)(uint8_t *))
{
    base(o);
    for (uint8_t *p = v->begin; p != v->end; p += 0xc)
        destroy(p);
    v->end = v->begin;
}

void RChunkInsertionSort(uint8_t *first, uint8_t *last, int chunk, void (*sort)(uint8_t *, uint8_t *))
{
    ptrdiff_t remaining = last - first;
    while (remaining / 4 >= chunk) {
        uint8_t *next = first + (size_t)chunk * 4;
        sort(first, next);
        first = next;
        remaining -= (ptrdiff_t)chunk * 4;
    }
    sort(first, last);
}

void RMergeSortDriver(uint8_t *first, uint8_t *last, uint8_t *buf, void (*chunkSort)(uint8_t *, uint8_t *, int),
                      void (*mergeA)(uint8_t *, uint8_t *, uint8_t *, int),
                      void (*mergeB)(uint8_t *, uint8_t *, uint8_t *, int))
{
    long n = (last - first) >> 2;
    uint8_t *bufEnd = buf + n * 4;
    chunkSort(first, last, 7);
    for (int step = 7; step < n; step <<= 2) {
        mergeA(first, last, buf, step);
        mergeB(buf, bufEnd, first, step * 2);
    }
}

void RInitSized4(uint32_t out[3], const uint8_t *begin, const uint8_t *end, uint64_t (*alloc)(int, int))
{
    int n = (int)((end - begin) >> 2);
    out[0] = (uint32_t)n;
    out[1] = 0;
    out[2] = 0;
    uint64_t r = alloc(n, 0);
    out[2] = (uint32_t)r;
    out[1] = (uint32_t)(r >> 32);
}

uint32_t RKindForMode(int mode)
{
    return mode == 1 ? 0x7454484du : 0x74415458u;
}

uint32_t RSwapAndClear(uint8_t *r, uint32_t v)
{
    uint32_t old;
    memcpy(&old, r + 0x38, 4);
    memcpy(r + 0x38, &v, 4);
    memset(r + 0x50, 0, 4);
    return old;
}
