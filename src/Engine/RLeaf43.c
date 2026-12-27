#include "RLeaf43.h"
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
static void wr16(uint8_t *o, size_t off, uint16_t v)
{
    memcpy(o + off, &v, 2);
}

int RCallIfShort84(const uint8_t *obj, void (*call)(void))
{
    uint16_t s;
    memcpy(&s, obj + 0x84, 2);
    if (s != 0) call();
    return 0;
}

int RShortResult4(int16_t (*fn)(int a, int b, int c, int d), int a, int b, int c, int d)
{
    return (int)fn(a, b, c, d);
}

void RSetU16At94(uint8_t *obj, uint32_t v)
{
    wr16(obj, 0x94, (uint16_t)v);
}

void RCallWithSeven(void (*call)(int v))
{
    call(7);
}

void RFillTwoWords(uint32_t *out, uint32_t (*first)(void), uint32_t (*second)(void))
{
    out[0] = first();
    out[1] = second();
}

void RSetRectIfNonEmpty(uint8_t *obj, const int16_t *rect, void (*apply)(uint32_t h), void (*finish)(void))
{
    if (rect[0] < rect[2] && rect[1] < rect[3]) {
        memcpy(obj + 0x150, rect, 4);
        memcpy(obj + 0x154, rect + 2, 4);
        uint32_t h = rd32(obj, 0x14c);
        if (h != 0) {
            apply(h);
            finish();
        }
    }
}

void RResetPaneState(uint8_t *obj, void (*release)(uint8_t *obj, uint32_t h))
{
    if (rd32(obj, 0xe0) != 0) release(obj, rd32(obj, 0xe0));
    if (rd32(obj, 0xe8) != 0) release(obj, rd32(obj, 0xe8));
    wr32(obj, 0xdc, 0);
    wr32(obj, 0xe0, 0);
    wr32(obj, 0xe8, 0);
    wr16(obj, 0x118, 0);
    wr16(obj, 0xa6, 0);
    wr16(obj, 0xa8, 0xffff);
}

void RCallWithPair(uint32_t a, uint32_t b, void (*apply)(uint32_t *pair))
{
    uint32_t pair[2] = {a, b};
    apply(pair);
}

void RCopyPairCall(const uint32_t *src, void (*apply)(uint32_t *pair))
{
    uint32_t pair[2] = {src[0], src[1]};
    apply(pair);
}

void RSwapShortsCall(uint8_t *rec, const int16_t *src, void (*apply)(uint8_t *rec, int16_t *tmp))
{
    uint16_t s;
    memcpy(&s, rec + 0x14, 2);
    if (rec != NULL && s == 0) {
        int16_t tmp[2] = {src[1], src[0]};
        apply(rec, tmp);
        wr16(rec, 0x1e, 1);
    }
}

void RTwoCallsIf34(const uint8_t *obj, void (*first)(uint32_t h), void (*second)(void))
{
    uint32_t h = rd32(obj, 0x34);
    if (h != 0) {
        first(h);
        second();
    }
}

void RIfMessage3e83(const uint8_t *msg, uint32_t (*get)(int v), void (*run)(uint32_t h))
{
    if (rd32(msg, 8) == 0x3e83) {
        int16_t s;
        memcpy(&s, msg + 0x20, 2);
        run(get(s));
    }
}

void RReleaseWord11c(uint8_t *obj, uint32_t (*get)(uint32_t h), void (*first)(uint32_t v), void (*second)(uint32_t v))
{
    uint32_t h = rd32(obj, 0x11c);
    if (h != 0) {
        uint32_t v = get(h);
        first(v);
        second(v);
        wr32(obj, 0x11c, 0);
    }
}

void RNotifyOwnerCc(const uint8_t *self, void (*notify)(uint32_t owner))
{
    uint32_t o = rd32(self, 0xcc);
    if (o != 0) notify(o);
}

const uint8_t *RLowerBound24(const uint8_t *b, const uint8_t *e, uint32_t key,
                             char (*less)(uint32_t item, uint32_t key))
{
    ptrdiff_t n = (e - b) / 0x18;
    while (n > 0) {
        ptrdiff_t half = n >> 1;
        const uint8_t *mid = b + half * 0x18;
        if (less(rd32(mid, 4), key) != 0) {
            b = mid + 0x18;
            n = n - half - 1;
        } else {
            n = half;
        }
    }
    return b;
}

void RSetPointRun(uint8_t *obj, const uint32_t *src, void (*first)(int v), void (*second)(uint32_t h))
{
    memcpy(obj + 0x4a, &src[0], 4);
    memcpy(obj + 0x4e, &src[1], 4);
    first(-1);
    second(rd32(obj, 0x44));
}

uint32_t RStride24WordAt(const uint8_t *b, const uint8_t *e, uint32_t idx, void (*sync)(void))
{
    sync();
    uint32_t n = (uint32_t)((e - b) / 0x18);
    if (idx < n) return rd32(b + (size_t)idx * 0x18, 0);
    return 0;
}
