#include "RLeaf56.h"
#include <string.h>
#include <strings.h>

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
static void wr16(uint8_t *o, size_t off, int16_t v)
{
    memcpy(o + off, &v, 2);
}

uint32_t RLazyWord8(uint8_t *obj, uint32_t (*make)(uint32_t h))
{
    if (rd32(obj, 8) == 0 && rd32(obj, 4) != 0) wr32(obj, 8, make(rd32(obj, 4)));
    return rd32(obj, 8);
}

void RReleaseWhenWord8(uint8_t *obj, void (*release)(uint32_t h))
{
    if (rd32(obj, 8) != 0) {
        release(rd32(obj, 4));
        wr32(obj, 8, 0);
    }
}

void *RAllocZeroed(size_t size, void *(*alloc)(size_t size))
{
    void *p = alloc(size);
    if (p != NULL) memset(p, 0, size);
    return p;
}

int RTableBytes(const uint8_t *obj)
{
    uint16_t n = (uint16_t)rd16(obj, 0xe);
    return n != 0 ? (int)n * 0x30 + 2 : 0;
}

void RDeleteListsIf(uint8_t *obj, void (*del)(uint32_t first, uint32_t count))
{
    if (rd32(obj, 0xf0) != 0xffffffffu) {
        del(rd32(obj, 0xf0), rd32(obj, 0xf4));
        wr32(obj, 0xf0, 0xffffffffu);
    }
}

void RReleaseSlotBoth(uint32_t *slot, void (*fn)(uint32_t h, int a, int b))
{
    if (*slot != 0) {
        fn(*slot, 1, 1);
        *slot = 0;
    }
}

void *RDupShortsAt(const uint8_t *obj, uint16_t *count, void *(*alloc)(size_t bytes))
{
    uint16_t n = *count;
    uint16_t stored = (uint16_t)rd16(obj, 0xfa48);
    *count = stored;
    if (n == 0) n = stored;
    void *p = alloc((size_t)n * 2);
    if (p != NULL) memmove(p, obj + 0x48, (size_t)n * 2);
    return p;
}

void RRowStart(const uint8_t *blk, uint32_t *out)
{
    uint32_t v = rd32(blk, 0x18);
    int32_t stride = (int32_t)rd32(blk, 0x1c);
    *out = v;
    if (stride < 0) *out = v + (uint32_t)(((int32_t)rd16(blk, 2) - (int32_t)rd16(blk, 6)) + 1) * (uint32_t)stride;
}

void RSetModeFloatBits(uint8_t *obj, void (*call)(void))
{
    call();
    wr16(obj, 0x30, 2);
    wr32(obj, 0xf4, rd32(obj, 8) != 0x1e ? 0x40400000u : 0x3ecccccdu);
}

int RParseTrueText(int status, const char *text)
{
    if (status != 0) return -1;
    if (strcasecmp(text, "TRUE") == 0) return 1;
    return strcasecmp(text, "TRUE_2") == 0 ? 2 : 0;
}

uint32_t RFoundWord48(const uint8_t *found)
{
    return found != NULL ? rd32(found, 0x48) : 0;
}

uint32_t RGuardedRunOr1(const uint8_t *obj, uint32_t (*run)(void))
{
    return rd32(obj, 4) != 0 ? run() : 1;
}

int RCallIfWord174(const uint8_t *obj, void (*call)(void))
{
    if (rd32(obj, 0x174) != 0) call();
    return 0;
}

void RCallIfShortD2(const uint8_t *obj, void (*call)(int v))
{
    if (rd16(obj, 0xd2) != 0) call(0);
}

void RCallIfShort5b4(const uint8_t *obj, void (*call)(void))
{
    if (rd16(obj, 0x5b4) != 0) call();
}

void RSecondIfFirstZero(int (*first)(void), void (*second)(void))
{
    if (first() == 0) second();
}

uint32_t RLazyCreate1c(uint8_t *obj, int create, uint32_t (*make)(void))
{
    if (rd32(obj, 0x1c) == 0 && create != 0) wr32(obj, 0x1c, make());
    return rd32(obj, 0x1c);
}

void RDeleteIfSet(void *p, void (*del)(void *p))
{
    if (p != NULL) del(p);
}

void RDeleteAndClear2c(uint8_t *obj, void (*del)(uint32_t h))
{
    if (rd32(obj, 0x2c) != 0) del(rd32(obj, 0x2c));
    wr32(obj, 0x2c, 0);
}
