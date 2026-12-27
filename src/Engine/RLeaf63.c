#include "RLeaf63.h"
#include <stdlib.h>
#include <string.h>

static uint32_t rd32(const uint8_t *o, size_t off)
{
    uint32_t v;
    memcpy(&v, o + off, 4);
    return v;
}
static void wr32(uint8_t *o, size_t off, uint32_t v)
{
    memcpy(o + off, &v, 4);
}

uint32_t RSwapCurrent(uint8_t *obj, uint32_t item, uint32_t (*rd)(uint32_t), void (*release)(uint32_t, int, int))
{
    uint32_t prev = rd32(obj, 0x10);
    if (prev != item) {
        wr32(obj, 0x18, prev);
        wr32(obj, 0x10, item);
        if (prev) release(rd(prev + 8), 0, 1);
    }
    return 0;
}

uint32_t RReleaseAllSlots(const uint8_t *obj, uint32_t (*rd)(uint32_t), void (*release)(uint32_t, int, int))
{
    for (uint32_t p = rd32(obj, 0x20); p != rd32(obj, 0x24); p += 4) {
        uint32_t rec = rd(p), sub = rd(rec + 4);
        if (sub) release(rd(sub + 8), 0, 0);
    }
    return 0;
}

void RDestroyWordVec(RWordVec63 *v, void (*destroy)(uint32_t), void (*fin)(RWordVec63 *))
{
    if (!v) return;
    for (uint32_t *p = v->begin; p != v->end; p++)
        destroy(*p);
    fin(v);
    free(v);
}

void RFreeList(RNode63 *head, void (*destroy)(void *))
{
    RNode63 *n = head->next;
    while (n != head) {
        RNode63 *next = n->next;
        destroy((uint8_t *)n + 8);
        free(n);
        n = next;
    }
}

void RWithTempList(uint32_t a, uint32_t b, uint32_t c, uint32_t d, void (*build)(RNode63 *, uint32_t, uint32_t),
                   void (*use)(uint32_t, uint32_t, RNode63 *))
{
    RNode63 list = {&list, &list};
    build(&list, c, d);
    use(a, b, &list);
    while (list.next != &list) {
        RNode63 *next = list.next->next;
        free(list.next);
        list.next = next;
    }
}
