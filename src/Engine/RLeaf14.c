#include "RLeaf14.h"
#include <string.h>

int RActIfSet70(const uint8_t *o, void (*act)(const uint8_t *))
{
    uint32_t w;
    memcpy(&w, o + 0x70, 4);
    if (w) act(o);
    return w != 0;
}

void *RAllocAndInit(void *owner, void *(*alloc)(void *, int, int), void (*init)(void *, void *), void *arg)
{
    uint8_t *n = alloc(owner, 1, 0);
    if (n + 0x10 != NULL) init(n + 0x10, arg);
    return n;
}

void *RAllocAndStore(void *owner, void *(*alloc)(void *, int, int), const uint32_t *value)
{
    uint8_t *n = alloc(owner, 1, 0);
    if (n != (uint8_t *)(intptr_t)-0x10) memcpy(n + 0x10, value, 4);
    return n;
}

uint8_t *RVectorErase4(uint8_t **end, uint8_t *pos, void (*move)(uint8_t *, uint8_t *, uint8_t *))
{
    if (pos + 4 != *end) move(pos + 4, *end, pos);
    *end -= 4;
    return pos;
}

int RMirrorShortThen(uint8_t *o, int (*base)(uint8_t *))
{
    memcpy(o + 0x72, o + 0x70, 2);
    return base(o);
}

int16_t RProbeThenReact(int16_t (*probe)(void *, void *), void *a, void *b, void (*react)(void))
{
    int16_t r = probe(a, b);
    if (r != 0) react();
    return r;
}

int RFindOrFallback(void *o, int key, int (*find)(void *, int), void (*fallback)(void *, int))
{
    int r = find(o, key);
    if (r == 0) fallback(o, 0);
    return r;
}

void RSetModeFlag(uint8_t *o, int flag, void *(*get)(int), void (*set)(void *, uint32_t, int))
{
    uint32_t v;
    memcpy(&v, o + 0x3c, 4);
    set(get(1), v, flag);
    int16_t f = (int16_t)flag;
    memcpy(o + 0x34, &f, 2);
}

int RUnlessNot(uint32_t code, int (*fallback)(void))
{
    return code != 0x6e6f7421u ? fallback() : 0;
}
int RLookupOr(int (*lookup)(void), int dflt)
{
    int r = lookup();
    return r == 0 ? dflt : r;
}
int RActIfNonEmpty(const uint32_t r[2], int flag, int (*act)(void))
{
    return (r[1] != r[0] && flag != 0) ? act() : 0;
}
