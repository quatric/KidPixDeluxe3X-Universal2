#include "RLeaf49.h"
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
static void wr16(uint8_t *o, size_t off, int16_t v)
{
    memcpy(o + off, &v, 2);
}

int REscapeKeyPost(uint32_t key, void (*post)(uint32_t msg))
{
    if (key == 0x1b) post(0x573);
    return 1;
}

void RForEachPairAt37c(const uint8_t *obj, void (*fn)(uint32_t a, uint32_t b))
{
    int16_t n = rd16(obj, 0x6a);
    for (int16_t i = 0; i < n; i++)
        fn(rd32(obj, 0x37c + (size_t)i * 8), rd32(obj, 0x380 + (size_t)i * 8));
}

int RAskKeysThenFixed(const uint32_t *b, const uint32_t *e, int (*ask)(uint32_t key), void (*finish)(void))
{
    for (; b != e; b++) {
        int r = ask(*b);
        if (r != 0) return r;
    }
    int r = ask(0x7454484d);
    if (r != 0) return r;
    r = ask(0x74415458);
    if (r != 0) return r;
    finish();
    return 0;
}

void RInsertionSortWords(uint32_t *b, uint32_t *e, char (*less)(uint32_t a, uint32_t b))
{
    if (e == b) return;
    for (uint32_t *cur = b + 1; cur != e; cur++) {
        uint32_t v = *cur;
        if (less(v, *b) != 0) {
            memmove(b + 1, b, (size_t)(cur - b) * 4);
            *b = v;
        } else {
            uint32_t *p = cur;
            while (less(v, p[-1]) != 0) {
                *p = p[-1];
                p--;
            }
            *p = v;
        }
    }
}

uint32_t RCountPlusU16(const uint8_t *b, const uint8_t *e, uint16_t extra)
{
    uint32_t n = 0;
    if (e != b) n = (uint32_t)(e - b) >> 2;
    return (n + extra) & 0xffff;
}

uint32_t RStride24ShortAt(const uint8_t *b, const uint8_t *e, uint32_t idx, void (*sync)(void))
{
    sync();
    uint32_t n = (uint32_t)((e - b) / 0x18);
    if (idx < n) return (uint16_t)rd16(b + (size_t)idx * 0x18, 0xc);
    return 0;
}

void RSetEightShorts(uint8_t *obj, uint16_t v, void (*apply)(uint8_t *at, uint16_t v))
{
    apply(obj + 4, v);
    apply(obj + 0xe4, v);
    for (size_t off = 0x36; off <= 0xde; off += 0x18)
        wr16(obj, off, (int16_t)v);
}

void RReleaseIfSame(uint8_t *obj, uint32_t h, void (*release)(uint32_t h))
{
    uint32_t w = rd32(obj, 0x7c);
    if (w == h && w != 0) {
        release(w);
        wr32(obj, 0x7c, 0);
    }
}

void RReleaseUnlessUsed(uint8_t *obj, int16_t (*used)(uint32_t h), void (*drop)(uint32_t h))
{
    uint32_t h = rd32(obj, 0x54);
    if (h != 0) {
        if (used(h) == 0) drop(h);
        wr32(obj, 0x54, 0);
    }
}

void RTwoCallsClear4(uint8_t *obj, void (*first)(uint32_t h), void (*second)(uint32_t h))
{
    uint32_t h = rd32(obj, 4);
    if (h != 0) {
        first(h);
        second(h);
        wr32(obj, 4, 0);
    }
}

void RTileRectCell(uint8_t *obj, int32_t div, void (*sync)(void))
{
    sync();
    int32_t w = (int32_t)rd16(obj, 0x18) - rd16(obj, 0x14);
    int32_t h = (int32_t)rd16(obj, 0x1a) - rd16(obj, 0x16);
    int32_t idx = (int32_t)(uint16_t)rd16(obj, 0x1c) - 1;
    int16_t cw = (int16_t)(w / div), ch = (int16_t)(h / div);
    int16_t l = (int16_t)(rd16(obj, 0x14) + (int16_t)(cw * (int16_t)(idx % div)));
    int16_t t = (int16_t)(rd16(obj, 0x16) + (int16_t)(ch * (int16_t)(idx / div)));
    wr16(obj, 0x14, l);
    wr16(obj, 0x16, t);
    wr16(obj, 0x18, (int16_t)(cw + l));
    wr16(obj, 0x1a, (int16_t)(ch + t));
}
