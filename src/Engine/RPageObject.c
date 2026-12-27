#include "RPageObject.h"
#include <stdlib.h>
#include <string.h>

void RPageObjectSetData(RPageObject *o, const void *src, size_t size)
{
    void *p = malloc(size);
    o->data = p;
    if (p) {
        memcpy(p, src, size);
        o->dataSize = size;
    }
}
void *RPageObjectSetOwner(RPageObject *o, void *owner)
{
    void *old = o->owner;
    o->owner = owner;
    return old;
}
void RPageObjectSetExtent(RPageObject *o, const uint32_t e[2])
{
    o->extent[0] = e[0];
    o->extent[1] = e[1];
}
void RPageObjectSetValue(RPageObject *o, uint32_t v)
{
    o->userValue = v;
}
uint32_t RPageObjectValue(const RPageObject *o)
{
    return o->userValue;
}
size_t RPageObjectDataSize(const RPageObject *o)
{
    return o->dataSize;
}

int RPageObjectEffective(int base, int override_)
{
    return override_ ? override_ : base;
}
int RPageObjectUpdateIfChanged(int *field, int value)
{
    if (value == *field) return 0;
    *field = value;
    return 1;
}
uint16_t RPageObjectSetMovie(void **handleField, void *handle)
{
    *handleField = handle;
    return handle != NULL;
}
