#include "RLeaf62.h"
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
static uint16_t rdu16(const uint8_t *o, size_t off)
{
    uint16_t v;
    memcpy(&v, o + off, 2);
    return v;
}

uint32_t RMergeChunks(int32_t first, int32_t last, uint32_t buf, int32_t chunk,
                      uint32_t (*merge)(int32_t, int32_t, int32_t, uint32_t))
{
    int32_t left = last - first, words;
    for (;;) {
        words = left >> 2;
        left -= chunk * 8;
        if (words < chunk * 2) break;
        buf = merge(first, first + chunk * 4, first + chunk * 8, buf);
        first += chunk * 8;
    }
    if (words < chunk) chunk = words;
    merge(first, first + chunk * 4, last, buf);
    return buf;
}

static int32_t rowBase(const uint8_t *src)
{
    int32_t stride = (int32_t)rd32(src, 0x1c), base = (int32_t)rd32(src, 0x18);
    if (stride < 0) base += ((int)rd16(src, 2) - (int)rd16(src, 6) + 1) * stride;
    return base;
}

void RRowBaseStore(uint8_t *dst, const uint8_t *src, uint32_t *out)
{
    wr32(dst, 0x104, rd32(src, 0x1c));
    *out = (uint32_t)rowBase(src);
    wr32(dst, 0x108, *out);
}

void RRowBasePoint(uint8_t *dst, const uint8_t *src, uint32_t pt, uint32_t *out)
{
    wr32(dst, 0x100, rd32(src, 0x1c));
    int32_t base = rowBase(src);
    base += (int)(int16_t)(pt >> 16) * (int32_t)rd32(src, 0x1c) + (int16_t)pt * 4;
    *out = (uint32_t)base;
    wr32(dst, 0x10c, *out);
}

int RRowBaseTiled(const uint8_t *obj, const uint8_t *src, uint32_t *out)
{
    int32_t base = rowBase(src);
    int d = (int)rd16(obj, 0x122) - (int)rd16(obj, 0x13a);
    if (d < 0) d = -d;
    base += (d % (int)rdu16(obj, 0x17a)) * (int32_t)rd32(src, 0x1c);
    int dh = (int)rd16(obj, 0x120) - (int)rd16(obj, 0x138);
    int w = (int)rdu16(obj, 0x178);
    *out = (uint32_t)(base + dh % w);
    return dh / w;
}

void RPushBackCtor(RVec55 *v, void *arg, void (*construct)(uint8_t *, void *),
                   void (*grow)(RVec55 *, uint8_t *, void *))
{
    uint8_t *end = v->end;
    if (end == v->cap) {
        grow(v, end, arg);
        return;
    }
    if (end) {
        memset(end, 0, 0x18);
        construct(end, arg);
    }
    v->end += 0x18;
}

void RVecInit24(RVec55 *v, int n, uint8_t *(*alloc)(int))
{
    v->begin = v->end = v->cap = NULL;
    if (n != 0) {
        v->begin = v->end = alloc(n);
        v->cap = v->begin + (size_t)n * 0x18;
    }
}

void RVecCopy24(RVec55 *dst, const RVec55 *src, void (*init)(RVec55 *, int))
{
    init(dst, (int)((src->end - src->begin) / 0x18));
    uint8_t *d = dst->begin;
    for (uint8_t *s = src->begin; s != src->end; s += 0x18) {
        if (d) memcpy(d, s, 0x18);
        d += 0x18;
    }
    dst->end = d;
}
