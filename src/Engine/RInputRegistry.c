#include "RInputRegistry.h"
#include <stdlib.h>
#include <string.h>

void RInputRegistryInit(RInputRegistry *r)
{
    r->items = NULL;
    r->count = r->capacity = 0;
}
void RInputRegistryFree(RInputRegistry *r)
{
    free(r->items);
    RInputRegistryInit(r);
}

int RInputRegistryFind(const RInputRegistry *r, void *obj)
{
    for (size_t i = 0; i < r->count; i++)
        if (r->items[i] == obj) return (int)i;
    return -1;
}

int RInputRegister(RInputRegistry *r, void *obj)
{
    if (RInputRegistryFind(r, obj) >= 0) return 0;
    if (r->count == r->capacity) {
        size_t cap = r->capacity ? r->capacity * 2 : 4;
        void **n = realloc(r->items, cap * sizeof *n);
        if (!n) return 0;
        r->items = n;
        r->capacity = cap;
    }
    memmove(r->items + 1, r->items, r->count * sizeof *r->items);
    r->items[0] = obj;
    r->count++;
    return 1;
}

int RInputUnregister(RInputRegistry *r, void *obj)
{
    int i = RInputRegistryFind(r, obj);
    if (i < 0) return 0;
    memmove(r->items + i, r->items + i + 1, (r->count - i - 1) * sizeof *r->items);
    r->count--;
    return 1;
}
