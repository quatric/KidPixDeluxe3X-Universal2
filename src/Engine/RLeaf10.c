#include "RLeaf10.h"
#include <string.h>

int RIsStreamKind(uint32_t k)
{
    return k == 0x74535741u || k == 0x74535746u || k == 0x74334441u;
}
int RSameOrEqualAt4(const void *a, const void *b, uint32_t wa, uint32_t wb)
{
    return a == b ? 1 : wa == wb;
}
int RCmp3(uint32_t a, uint32_t b)
{
    return a == b ? 0 : (b < a ? 1 : -1);
}

int RCmp3Swap16(const uint16_t *a, const uint16_t *b)
{
    uint32_t v = (uint16_t)(*b << 8 | *b >> 8);
    return v == *a ? 0 : (v < *a ? 1 : -1);
}

static uint32_t sw32(uint32_t v)
{
    return v >> 24 | (v & 0xff0000) >> 8 | (v & 0xff00) << 8 | v << 24;
}
static uint16_t sw16(uint16_t v)
{
    return (uint16_t)(v << 8 | v >> 8);
}

int RCmp3Swap32(const uint32_t *a, const uint32_t *b)
{
    uint32_t v = sw32(*b);
    return v == *a ? 0 : (v < *a ? 1 : -1);
}

uint32_t RWord14OrZero(const uint8_t *o)
{
    uint32_t v = 0;
    if (o) memcpy(&v, o + 0x14, 4);
    return v;
}
void RZeroWords(uint32_t *p, int n)
{
    for (int i = 0; i < n; i++)
        p[i] = 0;
}

uint32_t *RFillWords(uint32_t *p, int n, const uint32_t *v)
{
    uint32_t x = *v;
    for (int i = 0; i < n; i++)
        *p++ = x;
    return p;
}

void RScaleStrided(float *p, int count, float k, int stride)
{
    float *end = p + count;
    for (; p != end; p += stride)
        *p = k * *p;
}

int RFloatToFixed(float f)
{
    double d = (double)f * 65536.0;
    return d >= 2147483648.0 ? 0x7fffffff : (int)d;
}

int RTakeZero(int16_t *s)
{
    int was = *s == 0;
    if (!was) *s = 0;
    return was;
}

int RCircularFind(RCNode *head, const uint32_t *value, RCNode **out)
{
    RCNode *p = head->next;
    while (p != head && p->value != *value)
        p = p->next;
    *out = p;
    return p != head;
}

void RInitTreeHeader(uint32_t *b)
{
    b[5] = 0;
    b[1] = 0;
    b[2] = 0;
    b[3] = (uint32_t)(uintptr_t)(b + 1);
    b[4] = (uint32_t)(uintptr_t)(b + 1);
}

void RSet4(uint32_t *p, uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    p[0] = a;
    p[1] = b;
    p[2] = c;
    p[3] = d;
}
void RCopy3IfDst(uint32_t *d, const uint32_t *s)
{
    if (d) {
        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[2];
    }
}
void RCopy2IfDst(uint32_t *d, const uint32_t *s)
{
    if (d) {
        uint32_t b = s[1];
        d[0] = s[0];
        d[1] = b;
    }
}

int RTagDirection(uint8_t b)
{
    if (b == 0xff) return -1;
    if (b == 0x80) return 0;
    return (b & 0x10) ? 1 : 2;
}

int RCountdownAdvance(int32_t *count, uint8_t **cursor)
{
    int32_t n = --*count;
    if (n != 0) *cursor += 2;
    return n != 0;
}

void RCopyFields28(uint8_t *d, const uint8_t *s)
{
    if (!d || !s) return;
    memcpy(d + 0x28, s + 0x28, 4);
    memcpy(d + 0x2c, s + 0x2c, 2);
    memcpy(d + 0x32, s + 0x32, 2);
    memcpy(d + 0x34, s + 0x34, 2);
}

void RSetPtrsIfNonNull(uint32_t *s2c, uint32_t *s30, uint32_t a, uint32_t b)
{
    if (a) *s2c = a;
    if (b) *s30 = b;
}

int RChainContains(const RChain4 *head, const RChain4 *target)
{
    for (const RChain4 *p = head->next; p; p = p->next)
        if (p == target) return 1;
    return 0;
}

void RAlignBitPos(uint32_t *bytePos, uint32_t *bitPos, uint32_t align)
{
    uint32_t v = *bytePos * 8 + *bitPos;
    if (v % align) v = align + v - v % align;
    *bytePos = v >> 3;
    *bitPos = v & 7;
}

int RLineStart(const char *t, int pos)
{
    while (pos > 0 && t[pos - 1] != '\r' && t[pos - 1] != '\n')
        pos--;
    return pos;
}

static void swfield16(uint8_t *p, int off)
{
    uint16_t v;
    memcpy(&v, p + off, 2);
    v = sw16(v);
    memcpy(p + off, &v, 2);
}
static void swfield32(uint8_t *p, int off)
{
    uint32_t v;
    memcpy(&v, p + off, 4);
    v = sw32(v);
    memcpy(p + off, &v, 4);
}

void RSwapRecordA(uint8_t *p)
{
    swfield32(p, 0);
    swfield16(p, 4);
    swfield16(p, 6);
}
void RSwapRecordB(uint8_t *p)
{
    swfield32(p, 0);
    swfield16(p, 4);
    swfield16(p, 0xc);
}
void RZero6(uint32_t *p)
{
    RZeroWords(p, 6);
}
