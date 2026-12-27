#include "RLeaf34.h"
#include <string.h>

static uint32_t w32(const uint8_t *o, int off)
{
    uint32_t v;
    memcpy(&v, o + off, 4);
    return v;
}
static int16_t g16(const uint8_t *o, int off)
{
    int16_t v;
    memcpy(&v, o + off, 2);
    return v;
}
static void s16(uint8_t *o, int off, int16_t v)
{
    memcpy(o + off, &v, 2);
}
static void s32(uint8_t *o, int off, uint32_t v)
{
    memcpy(o + off, &v, 4);
}

int RRetryWhenZero(int (*base)(void), int (*call)(int, uint32_t))
{
    int r = base();
    if (r == 0) {
        r = call(0, 0x3fd00000);
        if (r == 0) r = -0x2692;
    }
    return r;
}

int RLatchOrTest(uint8_t *o, char (*test)(void))
{
    if (o[0x10] == 0) {
        o[0x10] = 1;
        return o[8];
    }
    if (o[8] == 0) return test() == 0;
    return 1;
}

void RForceFlagAround(uint8_t *o, void (*inner)(uint8_t *))
{
    char c = 0;
    if (o[0x169] != 0) {
        c = 1;
        if (o[0x168] != 1) {
            o[0x168] = 1;
            c = 0;
        }
    }
    inner(o);
    if (o[0x169] != 0 && (uint8_t)c != o[0x168]) o[0x168] = (uint8_t)c;
}

void RClearFlagBits(uint8_t *o, uint32_t mask)
{
    if ((mask & 1) != 0 && (w32(o, 0x64) & 1) != 0) {
        o[0x43] = 0;
        s32(o, 0x58, w32(o, 0x58) + 1);
    }
    if ((mask & 2) != 0 && (w32(o, 0x64) & 2) != 0) s32(o, 0x58, w32(o, 0x58) + 1);
    s32(o, 0x64, w32(o, 0x64) & ~mask);
}

void RDecrementShort(uint8_t *o)
{
    s16(o, 0x18, (int16_t)(g16(o, 0x18) - 1));
}

void RStoreWordAt40(uint8_t *b, uint32_t v)
{
    s32(b, 0x40, v);
}

void RReorderArgsCall(uint32_t a, const uint32_t rec[3], uint32_t b, uint32_t c,
                      void (*call)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, const uint32_t *))
{
    uint32_t mid = rec[1];
    call(a, rec[2], b, c, rec[0], &mid);
}

int RAskThenSpan(const uint8_t *o, int haveTarget, uint32_t *out, int (*ask)(void))
{
    if (!haveTarget) return 7;
    int r = ask();
    if (r == 0) *out = w32(o, 0x2c) - w32(o, 0x28);
    return r;
}

void RForEachLine(const char *text, void (*line)(const char *, size_t))
{
    if (text == NULL) return;
    while (*text != '\0') {
        const char *e = text;
        while (*e != '\0' && *e != '\r')
            e++;
        line(text, (size_t)(e - text));
        text = e;
        if (*e != '\0') text = e + 1;
    }
}
