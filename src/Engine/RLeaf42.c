#include "RLeaf42.h"
#include <string.h>

void *RLastMatchingWindow(void *firstWindow, void *(*next)(void *w), void *(*lookup)(void *w),
                          int16_t (*hasFlag)(void *obj, int flag), int16_t (*active)(void *obj), int flag)
{
    void *result = NULL;
    for (void *w = firstWindow; w != NULL; w = next(w)) {
        void *obj = lookup(w);
        if (obj != NULL && hasFlag(obj, flag) != 0 && active(obj) != 0) result = obj;
    }
    return result;
}

uint32_t RNonEmptyRectCall(uint32_t h, const int32_t *rect,
                           uint32_t (*fn)(uint32_t h, uint32_t one, const int32_t *rect), uint32_t *errOut)
{
    if (rect[0] < rect[2] && rect[1] < rect[3]) return fn(h, 1, rect);
    *errOut = 0;
    return 0;
}

void RAddToListIf(uint32_t p, uint32_t list, void (*add)(uint32_t listAt, uint32_t *item))
{
    if (list != 0) add(list + 4, &p);
}

void RRunByFlag(uint8_t flag, void (*whenSet)(void), void (*whenClear)(void))
{
    if (flag != 0)
        whenSet();
    else
        whenClear();
}

int RComposeReturnZero(uint32_t (*first)(void), void (*second)(uint32_t v))
{
    second(first());
    return 0;
}

void RCallIfFound(void *(*find)(void), void (*call)(void *obj))
{
    void *o = find();
    if (o != NULL) call(o);
}

int32_t RIndexedBracketCall(int16_t slot, const int16_t *table, void (*before)(void *item),
                            void (*fn)(void *item, uint32_t a, uint32_t b), void (*after)(void *item), uint32_t a,
                            uint32_t b, int32_t *errOut)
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
    before(item);
    fn(item, a, b);
    after(item);
    *errOut = 0;
    return 0;
}

int RStateIsTwo(int state)
{
    return state == 2;
}
