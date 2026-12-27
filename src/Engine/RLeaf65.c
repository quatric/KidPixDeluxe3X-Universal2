#include "RLeaf65.h"
#include <stdlib.h>
#include <string.h>

static int16_t rd16(const uint8_t *o, size_t off)
{
    int16_t v;
    memcpy(&v, o + off, 2);
    return v;
}
static uint32_t rd32(const uint8_t *o, size_t off)
{
    uint32_t v;
    memcpy(&v, o + off, 4);
    return v;
}

void RPaletteExpand(uint8_t *dst, const uint8_t *src, int16_t dstStride, int16_t srcStride, int16_t w, int16_t h,
                    const uint32_t *pal, int skipZero)
{
    for (int y = 0; y < h; y++) {
        const uint8_t *s = src + (ptrdiff_t)y * srcStride;
        uint8_t *d = dst + (ptrdiff_t)y * dstStride;
        for (int16_t n = w; (int16_t)(n - 1) != -1; n--, s++, d += 4)
            if (!skipZero || *s != 0) memcpy(d, &pal[*s], 4);
    }
}

void RInsertItem8(uint32_t *pos, const uint32_t item[8], char (*less)(const uint32_t *, const uint32_t *))
{
    uint32_t tmp[8];
    memcpy(tmp, item, sizeof tmp);
    while (less(tmp, pos - 8)) {
        memcpy(pos, pos - 8, 32);
        pos -= 8;
    }
    memcpy(pos, tmp, 32);
}

void RFillWords65(RVec55 *v, int n, const uint32_t *val, void (*prepare)(RVec55 *, int))
{
    prepare(v, n);
    uint32_t x = *val;
    uint32_t *p = (uint32_t *)v->begin;
    for (int i = n; i != 0; i--)
        *p++ = x;
    v->end = v->begin + (size_t)n * 4;
}

void RMapPointScaled65(const uint8_t *obj, int16_t *out, const int16_t *in, int16_t (*scale)(int, uint32_t))
{
    int16_t r;
    if (rd16(obj, 0x56) == 0)
        r = (int16_t)(in[0] + rd16(obj, 0x24) - rd16(obj, 0x28));
    else
        r = (int16_t)(scale(in[0] - rd16(obj, 0x28), rd32(obj, 0x5c)) + rd16(obj, 0x24));
    out[1] = r;
    if (rd16(obj, 0x58) == 0)
        r = (int16_t)(in[1] + rd16(obj, 0x26) - rd16(obj, 0x2a));
    else
        r = (int16_t)(scale(in[1] - rd16(obj, 0x2a), rd32(obj, 0x60)) + rd16(obj, 0x26));
    out[0] = r;
}

void (*RForEachNode(RLNode65 *first, RLNode65 *last, void (*f)(uint32_t)))(uint32_t)
{
    for (; first != last; first = first->next)
        f(first->payload);
    return f;
}

void RFreeChain(RChain65 *c)
{
    while (c->head) {
        RSNode65 *n = c->head;
        c->head = n->next;
        free(n);
    }
}

void RDestroyRecords24(RVec55 *v, void (*destroy)(uint8_t *), void (*fin)(RVec55 *))
{
    for (uint8_t *p = v->begin; p != v->end; p += 0x18)
        destroy(p);
    fin(v);
}
