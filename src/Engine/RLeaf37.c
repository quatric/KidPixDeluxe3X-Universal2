#include "RLeaf37.h"
#include <string.h>

void RDestroyItemsFree(RVecSE2 *v, size_t stride, void (*destroy)(uint8_t *), void (*release)(uint8_t *))
{
    for (uint8_t *p = v->begin; p != v->end; p += stride)
        destroy(p);
    if (v->begin != NULL) release(v->begin);
}

void RTreeEraseRangeReset(RTreeHdr *t, void *first, void *last, void *(*next)(void *),
                          void (*erase)(RTreeHdr *, void *), void (*destroyAll)(RTreeHdr *, void *))
{
    if (t->leftmost == first && last == t->header) {
        destroyAll(t, t->root);
        t->leftmost = last;
        t->root = NULL;
        t->rightmost = last;
        t->count = 0;
    } else {
        while (last != first) {
            void *n = next(first);
            erase(t, first);
            first = n;
        }
    }
}

uint8_t *RCopyRangeBy(uint8_t *first, uint8_t *last, uint8_t *dst, size_t stride, char (*next)(uint8_t **, uint8_t **),
                      void (*copyOne)(uint8_t *, const uint8_t *))
{
    while (next(&first, &last) != 0) {
        copyOne(dst, first);
        first += stride;
        dst += stride;
    }
    return dst;
}

int RIsOtherPid(int v, int (*getpid_)(void))
{
    return (unsigned)(v + 1) > 1 && v != getpid_();
}

void RShowHook(uint8_t *o, int flag, uint32_t handleOff, void (*a)(uint8_t *, int), int (*b)(void), void (*c)(uint32_t))
{
    uint32_t h;
    a(o + 0x48, flag);
    memcpy(&h, o + handleOff, 4);
    if (b() > 2 && flag != 0 && h != 0) c(h);
}

void RCircularListClear(RLNode *head, void (*pre)(RLNode **, RLNode **, const void *), const void *tag,
                        void (*release)(RLNode *))
{
    RLNode *first = head->next, *cursor = head;
    pre(&cursor, &first, tag);
    RLNode *p = head->next;
    while (p != head) {
        RLNode *n = p->next;
        release(p);
        p = n;
    }
    head->next = head;
    head->prev = head;
}

void *RCreateInit(size_t size, uint32_t a, uint32_t b, uint32_t c, void *(*alloc)(size_t),
                  void (*ctor)(void *, uint32_t, uint32_t), short (*init)(void *, uint32_t), void (*destroy)(void *))
{
    void *o = alloc(size);
    ctor(o, a, b);
    if (o != NULL && init(o, c) != 0) {
        destroy(o);
        o = NULL;
    }
    return o;
}
