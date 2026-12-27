#include "RLeaf41.h"
#include <string.h>

int RWordEqualsOther(const uint8_t *obj, size_t off, const uint8_t *other)
{
    uint32_t a, b;
    memcpy(&a, other + 8, 4);
    memcpy(&b, obj + off, 4);
    return a == b;
}

uint8_t RBaseSlotByte(const uint8_t *inner, int32_t baseOff, uint8_t (*slot)(const uint8_t *base))
{
    return slot(inner + baseOff);
}

void RDigitReduceRefresh(uint32_t *word, uint32_t v, void (*refresh)(void *owner, int a, int b, int c), void *owner)
{
    *word = v;
    while (*word >= 100)
        *word /= 10;
    refresh(owner, 0, 0, 0);
}

void RFlaggedRun(uint8_t flag, void (*run)(uint8_t *done), void (*notify)(void))
{
    uint8_t done = 0;
    if (flag != 0) {
        run(&done);
        if (done != 0) notify();
    }
}

int RSpanWordsLocked(int32_t begin, int32_t end, uint8_t (*lock)(void), void (*unlock)(void))
{
    uint8_t l = lock();
    if (l != 0) unlock();
    return (end - begin) >> 2;
}

void RSlotOrDirect(void *inner, uint32_t p, uint32_t (*make)(uint32_t p), void (*viaSelf)(uint32_t tmp),
                   void (*direct)(void *inner, uint32_t p))
{
    if (inner == NULL)
        viaSelf(make(p));
    else
        direct(inner, p);
}

void RSwapCallRestore(uint32_t *word, uint32_t (*swap)(uint32_t h), void (*call)(void))
{
    uint32_t v = swap(*word);
    call();
    swap(v);
}

int32_t RIndexedCallErr(int16_t slot, const int16_t *table, int32_t (*fn)(void *item, uint32_t p), uint32_t p,
                        int32_t *errOut)
{
    void *item = NULL;
    if (slot >= 1 && slot <= table[0]) {
        void **items;
        memcpy(&items, (const uint8_t *)table + sizeof(void *), sizeof items);
        item = items[slot - 1];
    }
    if (item == NULL) {
        *errOut = 0x2a73;
        return 0x2a73;
    }
    *errOut = fn(item, p);
    return *errOut;
}
