#include "RLeaf15.h"
#include <string.h>

uint8_t *RCopyBackwardWith(const uint8_t *first, const uint8_t *last, uint8_t *dstEnd, size_t stride, RCopyFn copy)
{
    for (size_t n = (size_t)(last - first) / stride; n > 0; n--) {
        last -= stride;
        dstEnd -= stride;
        copy(dstEnd, last);
    }
    return dstEnd;
}

uint8_t *RCopyForwardWith(const uint8_t *first, const uint8_t *last, uint8_t *dst, size_t stride, RCopyFn copy)
{
    for (size_t n = (size_t)(last - first) / stride; n > 0; n--) {
        copy(dst, first);
        first += stride;
        dst += stride;
    }
    return dst;
}

void RListCopyCircular(RListNode *head, const RListNode *src, void (*add)(RListNode *, RListNode *, const void *))
{
    head->next = head;
    head->prev = head;
    for (const RListNode *p = src->next; p != src; p = p->next)
        add(head, head, (const uint8_t *)p + 8);
}

void RListCopyRange(RListNode *head, const RListNode *first, const RListNode *last,
                    void (*add)(RListNode *, RListNode *, const void *))
{
    head->next = head;
    head->prev = head;
    for (; first != last; first = first->next)
        add(head, head, (const uint8_t *)first + 8);
}

void RVectorDestroyItems(void *const *begin, void *const *end, void (*destroy)(void *), void (*release)(void))
{
    for (; begin != end; begin++)
        destroy(*begin);
    release();
}

int RCopyChecked(void *dst, void *src, void (*copy)(void *, void *))
{
    if (!dst) return 1;
    if (src) copy(src, dst);
    return 0;
}

void RStoreAndBase76506(uint8_t *o, const uint32_t p[2], int16_t s, void (*base)(void))
{
    memcpy(o + 0x1a, &s, 2);
    memcpy(o + 0x12, &p[0], 4);
    memcpy(o + 0x16, &p[1], 4);
    base();
}

void RStoreAndBase120560(uint8_t *o, uint32_t first, const uint32_t p[2], void (*base)(void))
{
    memcpy(o + 8, &first, 4);
    memcpy(o + 0xc, &p[0], 4);
    memcpy(o + 0x10, &p[1], 4);
    base();
}

int32_t RRunOrError(int found, int32_t err, int32_t (*run)(void))
{
    return found ? run() : err;
}

void RResetOnMinus2(uint8_t *owner, int code, void (*release)(uint8_t *))
{
    uint8_t *r;
    memcpy(&r, owner + 200, sizeof r);
    if (code == -2 && r) {
        memset(r + 0x74, 0, 2);
        release(r + 0x60);
        memset(r + 0x60, 0, sizeof(void *));
    }
}

int RCompareResult(int arg, int cmp)
{
    if (!arg) return 5;
    return cmp == 0 ? 0 : 2;
}

int RBaseThenRegister(int code, int r, void (*reg)(void))
{
    if (code == 2 && r == 0) reg();
    return r;
}

int RUnlessNotSetFlag(uint8_t *o, uint32_t code, int (*fallback)(void))
{
    if (code != 0x6e6f7421u) return fallback();
    o[0x54] = 1;
    return 0;
}

void RPartialThenBase(const uint8_t *o, void (*partial)(void), void (*base)(void))
{
    int32_t n;
    memcpy(&n, o + 0x4c, 4);
    if (n > 0) partial();
    base();
}

void RChainIfSet(void *obj, void *x, void (*a)(void *, void *), void *(*b)(void *), void (*c)(void *))
{
    if (!obj) return;
    a(obj, x);
    c(b(obj));
}
