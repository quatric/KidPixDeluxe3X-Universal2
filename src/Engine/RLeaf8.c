#include "RLeaf8.h"
#include <string.h>

void RGetRightBottom(const RBoxShorts *b, int16_t *a, int16_t *c)
{
    *a = b->left;
    *c = b->right;
}
void RGetLeftTop(const RBoxShorts *b, int16_t *a, int16_t *c)
{
    *a = b->top2;
    *c = b->bottom;
}

void RStorePair32(uint8_t *base, int off1, int off2, uint32_t a, uint32_t b)
{
    memcpy(base + off1, &a, 4);
    memcpy(base + off2, &b, 4);
}

void RCopyShortAndSet(uint8_t *dst, const uint8_t *src, int16_t v)
{
    memcpy(dst + 0x1a0, src + 0x38, 2);
    memcpy(dst + 0x1a2, &v, 2);
}

void RLatchShort(uint8_t *obj)
{
    int16_t one = 1;
    memcpy(obj + 0x20c, obj + 0x6a, 2);
    memcpy(obj + 0x210, &one, 2);
}

void RSetWords8c(uint32_t *obj, uint32_t a, uint32_t b)
{
    obj[2] = a;
    obj[3] = b;
}

void RSetWordByte(uint8_t *obj, uint32_t w, uint8_t b)
{
    memcpy(obj + 0x1c, &w, 4);
    obj[0x20] = b;
}
void RGetWordByte(const uint8_t *obj, uint32_t *w, uint8_t *b)
{
    *b = obj[0x20];
    memcpy(w, obj + 0x1c, 4);
}

void RClearByteSetFF(uint8_t *obj)
{
    obj[6] = 0;
    obj[8] = 0xff;
    obj[9] = 0xff;
}

void RResetCursors(uint32_t *obj)
{
    obj[3] = obj[2];
    obj[7] = obj[6];
}

void RClearShortPair(int16_t p[2])
{
    p[0] = p[1] = 0;
}
void RSetShortPair(int16_t p[2], int16_t a, int16_t b)
{
    p[0] = a;
    p[1] = b;
}
void RClearWordPair(uint32_t p[2])
{
    p[0] = p[1] = 0;
}

void RSetWordFlag(uint32_t *p, uint32_t w, uint8_t f)
{
    p[0] = w;
    ((uint8_t *)(p + 1))[0] = f;
}
void RResetWordFlag(uint32_t *p)
{
    RSetWordFlag(p, 0, 1);
}

int RAlphaInfoHasAlpha(int a)
{
    return (unsigned)(a - 1) < 4;
}
uint32_t RChunkKeyHash(uint32_t h, uint32_t type)
{
    return h ^ type;
}
uint32_t RChunkNextFreeAfterClear(void)
{
    return 1;
}
int RCompareIsLess(int cmp)
{
    return (uint32_t)cmp >> 31;
}
int RCFCompareIsLess(int cmp)
{
    return cmp == -1;
}
int RFormatterAccepts(void **objOut, void *str)
{
    *objOut = str;
    return 1;
}
int REnabledUnlessUpdating(int u)
{
    return (char)u == 0;
}
int RCheckboxOn(int state)
{
    return state == 1;
}
