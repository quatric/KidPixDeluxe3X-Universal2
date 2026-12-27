#include "RLeaf23.h"
#include <string.h>
#include <strings.h>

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

void RMakeHeapWords(uint32_t *first, uint32_t *last, void *cmp, void (*sift)(uint32_t *, int, int, uint32_t, void *))
{
    int n = (int)(last - first);
    if (n > 1) {
        for (int i = (n - 2) / 2;; i--) {
            sift(first, i, n, first[i], cmp);
            if (i == 0) break;
        }
    }
}

void RIntroLoopWords(uint32_t *first, uint32_t *last, int depth, void *cmp,
                     uint32_t *(*median3)(uint32_t *, uint32_t *, uint32_t *, void *),
                     uint32_t *(*partition)(uint32_t *, uint32_t *, uint32_t, void *), void (*heapSort)(void))
{
    while (last - first > 16) {
        if (depth == 0) {
            heapSort();
            return;
        }
        depth--;
        uint32_t *p = median3(first, first + (last - first) / 2, last - 1, cmp);
        uint32_t *cut = partition(first, last, *p, cmp);
        RIntroLoopWords(cut, last, depth, cmp, median3, partition, heapSort);
        last = cut;
    }
}

uint32_t RItemFieldAt(uint8_t *const *begin, uint8_t *const *end, int idx, uint8_t **cache,
                      const uint8_t *(*resolve)(const uint8_t *))
{
    if (idx >= 0 && (size_t)idx < (size_t)(end - begin)) {
        uint8_t *item = begin[idx];
        *cache = item;
        if (item != NULL) return w32(resolve(item), 0x200);
    }
    return 0;
}

int RFindItemIndex(uint8_t *const *begin, uint8_t *const *end, uint32_t key, uint8_t **cache,
                   const uint8_t *(*resolve)(const uint8_t *), char (*match)(uint32_t, uint32_t))
{
    if (key != 0) {
        for (size_t i = 0; i < (size_t)(end - begin); i++) {
            uint8_t *item = begin[i];
            *cache = item;
            if (item != NULL && match(key, w32(resolve(item), 0x200)) != 0) return (int16_t)i;
        }
    }
    return -1;
}

void RSelectItem(uint8_t *owner, uint8_t *const *begin, uint8_t *const *end, int idx, void (*set)(uint8_t *, int, int))
{
    if (idx >= 0 && (size_t)idx < (size_t)(end - begin) && begin[idx] != NULL) {
        set(begin[idx], 0x2000, 1);
        set(begin[idx], 0x2002, 1);
        s16(owner, 0x6f2, (int16_t)idx);
    }
}

void RForEachNameMatch(uint8_t *const **begin, uint8_t *const **end, const char *name,
                       const char *(*resolve)(const uint8_t *), void (*act)(unsigned))
{
    for (unsigned i = 0; i < (unsigned)(*end - *begin); i++) {
        uint8_t *item = (*begin)[i];
        if (item != NULL && strcasecmp(name, resolve(item)) == 0) act(i);
    }
}

int RStoreTableWord(uint32_t **table, int idx, uint32_t v, void (*grow)(uint32_t **, int))
{
    if (v != 0) {
        grow(table, idx);
        uint32_t *slot = *table + idx;
        if (*slot != v) {
            *slot = v;
            return 1;
        }
    }
    return 0;
}

void RNotifyThenBase(const uint8_t *o, void (*notify)(int, int, int, int, int, int), void (*base)(void))
{
    if (g16(o, 0x22a) != 0) notify((int16_t)(g16(o, 0x22a) + 2), 0, 1, 0, 0, 0);
    base();
}

int RStoreShortThenCall(uint8_t *o, int16_t v, short (*call)(void))
{
    s16(o, 0x22a, v);
    return call();
}

void RSetPaneIds(uint8_t *o, void (*base)(void), int16_t (*lookup)(uint32_t, int, int))
{
    base();
    int16_t s = g16(o, 0x22a), b = g16(o, 0x5e);
    s16(o, 0x224, s == 0 ? (int16_t)(b + 3) : s);
    s16(o, 0x226, s == 0 ? b : (int16_t)(s + 1));
    if (s != 0) s16(o, 0x228, lookup(0x808031, (int16_t)(s + 2), 0));
}

int RPositiveShort(short (*call)(void))
{
    return 0 < call();
}

void RCallWithCopy(const uint32_t *src, void (*call)(uint32_t *))
{
    uint32_t copy[3] = {*src, 0, 0};
    call(copy);
}

void RSetDataThenDraw(const uint8_t *o, uint32_t v, short (*set)(uint32_t, uint32_t), void (*draw)(uint32_t))
{
    uint32_t h = w32(o, 0x3c);
    if (h != 0 && v != 0 && set(h, v) == 0) draw(h);
}

int RKeyDispatch(const uint8_t *o, uint16_t key, void (*post)(uint32_t, int, const uint32_t *),
                 void (*forward)(uint32_t, uint16_t))
{
    uint32_t cmd;
    if ((char)key == '\r')
        cmd = 0x574;
    else if ((char)key == 0x1b)
        cmd = 0x573;
    else {
        if (w32(o, 0xa4) != 0) forward(w32(o, 0xa4), key);
        return 1;
    }
    post(w32(o, 0xb0), g16(o, 0xb4), &cmd);
    return 1;
}
