#include "RLeaf9.h"
#include <string.h>

static void st16(uint8_t *p, int16_t v)
{
    memcpy(p, &v, 2);
}
static void st32(uint8_t *p, uint32_t v)
{
    memcpy(p, &v, 4);
}

void RSetShortIfNonZero(uint8_t *obj, int16_t v)
{
    if (v) st16(obj + 0x60, v);
}
void RSetShortAtIfObj(uint8_t *obj, int off, int16_t v)
{
    if (obj) st16(obj + off, v);
}
void RSetThreeShorts(uint8_t *o, int16_t a, int16_t b, int16_t c)
{
    st16(o + 0x3c, a);
    st16(o + 0x3e, b);
    st16(o + 0x40, c);
}
void RGetThreeBytes(const uint8_t *o, uint8_t *a, uint8_t *b, uint8_t *c)
{
    *a = o[0x5b6];
    *b = o[0x5b7];
    *c = o[0x5b8];
}
void RInitFlag7c(uint8_t *o)
{
    o[0x7c] = 1;
    st32(o + 0x50, 0);
    st32(o + 0x78, 0);
}
void RCopy3From14(uint32_t *d, const uint8_t *s)
{
    memcpy(d, s + 0x14, 12);
}
void RCopy4From14(uint32_t *d, const uint8_t *s)
{
    memcpy(d, s + 0x14, 16);
}

void RRetainCount(uint8_t *o)
{
    if (!o) return;
    uint32_t n;
    memcpy(&n, o + 0x10, 4);
    st32(o + 0x10, n + 1);
}

void RInitFlagsWord(uint32_t *o, int16_t v)
{
    o[0] = 0;
    st16((uint8_t *)o + 4, v);
    o[0xc] &= 0xfffffffcu;
}

int RInitMarker(uint8_t *o)
{
    st32(o + 0x98, 0);
    st32(o + 0x9c, 0xbff00000u);
    st32(o + 0xa0, 0xffffffffu);
    return 0;
}

void RCopy3To4(uint8_t *o, const uint32_t *p)
{
    st32(o + 4, p[0]);
    st32(o + 8, p[1]);
    st32(o + 0xc, p[2]);
}
void RCopyWordIfDst(uint32_t *d, const uint32_t *s)
{
    if (d) *d = *s;
}

void RCopyShortByteIfDst(uint8_t *d, const uint8_t *s)
{
    if (!d) return;
    memcpy(d, s, 2);
    d[2] = s[2];
}

void RZero3(uint32_t *p)
{
    p[0] = p[1] = p[2] = 0;
}
void RZero4Words(uint32_t *p)
{
    p[0] = p[1] = p[2] = p[3] = 0;
}
void RSet3(uint32_t *p, uint32_t a, uint32_t b, uint32_t c)
{
    p[0] = a;
    p[1] = b;
    p[2] = c;
}

void RSetCycle(uint32_t *o, uint32_t a, uint32_t b, uint32_t c)
{
    o[1] = a;
    o[2] = b;
    o[3] = c;
    o[4] = a;
}

void RSwapShorts(uint16_t *p, int bytes)
{
    for (; bytes > 0; bytes -= 2, p++)
        *p = (uint16_t)(*p << 8 | *p >> 8);
}

int RInHalfOpen(const uint32_t r[2], uint32_t x)
{
    return !(r[1] <= x || x < r[0]);
}

int RSkipBlanks(const char *s, int start)
{
    const char *p = s + start;
    while (*p == ' ' || *p == '\t')
        p++;
    return (int)(p - s);
}

uint32_t RSwapWord(uint32_t *slot, uint32_t v)
{
    uint32_t old = *slot;
    *slot = v;
    return old;
}
int RRecordsBytes(uint16_t n)
{
    return n ? (int)n * 0x30 + 2 : 0;
}

int RStepBelowLimit(uint16_t *cur, uint32_t limit)
{
    *cur = (uint16_t)(*cur + 1);
    return *cur < limit;
}

void RSetFourShorts(uint8_t *o, int16_t a, int16_t b, int16_t c, int16_t d)
{
    st16(o + 0x178, a);
    st16(o + 0x17a, b);
    st16(o + 0x17c, c);
    st16(o + 0x17e, d);
}
