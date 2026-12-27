#include "RLeaf55.h"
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
static int16_t rd16(const uint8_t *o, size_t off)
{
    int16_t v;
    memcpy(&v, o + off, 2);
    return v;
}

int RGetShortSlot4(const uint8_t *obj, int16_t idx)
{
    if (idx < 4) return (int)rd16(obj, 0x86 + (size_t)(idx * 2));
    return -1;
}

void RSetShortSlot4(uint8_t *obj, int16_t idx, uint16_t v)
{
    if (idx < 4) memcpy(obj + 0x86 + (size_t)(idx * 2), &v, 2);
}

void RPushBackRoom(RVec55 *v, const void *item, size_t size, void (*grow)(RVec55 *v, uint8_t *end, const void *item))
{
    if (v->end == v->cap) {
        grow(v, v->end, item);
    } else {
        if (v->end != NULL) memcpy(v->end, item, size);
        v->end += size;
    }
}

void RIfSelMinusTwoWordSet(const uint8_t *obj, int sel, void (*call)(void))
{
    if (sel == -2 && rd32(obj, 200) != 0) call();
}

void RIfSelMinusTwoRect(const uint8_t *obj, int sel, void (*call)(void))
{
    if (sel == -2 && rd16(obj, 0xa0) < rd16(obj, 0xa4) && rd16(obj, 0xa2) < rd16(obj, 0xa6)) call();
}

void RIfSelMinusTwoRelease(uint8_t *obj, int sel, void (*call)(uint32_t h))
{
    if (sel == -2) {
        call(rd32(obj, 0xcc));
        wr32(obj, 0x2c, 0);
    }
}

int RStringsThenCmp(const char *a, const char *b, int (*cmp)(void))
{
    if (a != NULL && b != NULL && strcmp(a, b) == 0) return cmp() == 0;
    return 0;
}

int RStringsThenCmpNot(const char *a, const char *b, int (*cmp)(void))
{
    if (a != NULL && b != NULL && strcmp(a, b) == 0) return cmp() != 0;
    return 1;
}

int RClearShort78Then(uint8_t *obj, void (*call)(void))
{
    if (rd16(obj, 0x78) != 0) {
        memset(obj + 0x78, 0, 2);
        call();
    }
    return 0;
}

void RTwoReleaseClear(uint32_t *slot, void (*first)(uint32_t h), void (*second)(uint32_t h))
{
    if (*slot != 0) {
        first(*slot);
        second(*slot);
        *slot = 0;
    }
}
