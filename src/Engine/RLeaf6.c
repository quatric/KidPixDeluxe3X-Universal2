#include "RLeaf6.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

int16_t RExchangeUnlessMinus1(int16_t *slot, int16_t v)
{
    int16_t old = *slot;
    if (v != -1) *slot = v;
    return old;
}

int16_t RExchangeAndClear(int16_t *slot, int16_t *other, int16_t v)
{
    int16_t old = *slot;
    *slot = v;
    *other = 0;
    return old;
}

void RAddKpxSuffix(char *name)
{
    int16_t at = (int16_t)((int16_t)strlen(name) - 4);
    if (at < 1 || strncmp(name + at, ".kpx", 4) != 0) strcat(name, ".kpx");
}

void RSetResetShort(int32_t *slot, int16_t *flag, int32_t v)
{
    if (*slot != v) {
        *slot = v;
        *flag = 0;
    }
}

uint32_t RPackHsv(const int16_t hs[2], uint8_t b, uint16_t c)
{
    return ((uint32_t)(int32_t)hs[1] << 10) | ((uint32_t)(int32_t)hs[0] << 21) | b | ((uint32_t)c << 8);
}

void RSharedBufRelease(RSharedBuf *b)
{
    if (--b->uses < 1 && b->data) {
        free(b->data);
        b->data = NULL;
        b->len = 0;
    }
}

int RSizeForFS(int16_t kind)
{
    return kind != 0x4653 ? 0x14 : 0;
}
int RSizeForFS2(int16_t kind)
{
    return kind != 0x4653 ? 0x2d : 0x14;
}
int RSizeForFV(int16_t kind)
{
    return kind != 0x4656 ? 0x37 : 0x2d;
}
int RSizeForFV2(int16_t kind)
{
    return kind != 0x4656 ? 0x41 : 0x37;
}
int16_t RSizeFor48a8(int16_t kind)
{
    return kind == 0x48a8 ? 0x41 : (kind == 0x48a9 ? 0x57 : 0);
}
int16_t RSizeFor48a8b(int16_t kind)
{
    return kind == 0x48a8 ? 0x57 : (kind == 0x48a9 ? 99 : 0);
}

void RRangeSetHi(RRange *r, uint16_t v)
{
    r->hi = v;
    if (v < r->lo) {
        r->lo = v;
        r->cur = v;
    }
    r->count = (int16_t)((int16_t)r->hi + 1 - (int16_t)r->lo);
}

void RRangeSetLo(RRange *r, uint16_t v)
{
    r->lo = v;
    if (r->hi < v) r->hi = v;
    r->cur = r->lo;
}

void RRectDoubleToShort(const double in[4], int16_t out[4])
{
    for (int i = 0; i < 4; i++)
        out[i] = (int16_t)(int)in[i];
}

void RRectSwapXY(const int16_t in[4], int16_t out[4])
{
    int16_t a = in[0], b = in[1], c = in[2], d = in[3];
    out[0] = b;
    out[1] = a;
    out[2] = d;
    out[3] = c;
}

void RToPolar(int16_t x, int16_t y, int16_t *r, int16_t *theta)
{
    if (x == 0 && y == 0) {
        *r = 0;
        *theta = 0;
        return;
    }
    float fx = (float)x;
    *r = (int16_t)(int)sqrtf(fx * fx + (float)y * (float)y);
    *theta = (int16_t)(int)atan2((double)y, (double)x);
}

int RDecayStep(float f, uint16_t unit, int16_t mult)
{
    if (mult == 0) return 0;
    int16_t s = (int16_t)((int)(int16_t)(int)f / (int)unit);
    int16_t m = 0x14;
    if (s < 0x15) m = s;
    return (int16_t)((0x15 - m) * mult);
}

void RScaleBE16Pair(float out[4], const uint16_t be[2], float sx, float sy)
{
    uint16_t a = be[0], b = be[1];
    out[0] = 0;
    out[1] = 0;
    out[2] = (float)(uint16_t)(a << 8 | a >> 8) * sx;
    out[3] = (float)(uint16_t)(b << 8 | b >> 8) * sy;
}

int RMinus1ToZero(int v)
{
    return v == -1 ? 0 : v;
}

char *RToLowerAscii(char *s)
{
    size_t n = strlen(s);
    for (int i = (int)n; i >= 0; i--)
        if ((uint8_t)(s[i] + 0xbf) < 0x1a) s[i] += ' ';
    return s;
}

static void be16(uint8_t *p, uint16_t v)
{
    p[0] = (uint8_t)(v >> 8);
    p[1] = (uint8_t)v;
}
static void be32(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)(v >> 24);
    p[1] = (uint8_t)(v >> 16);
    p[2] = (uint8_t)(v >> 8);
    p[3] = (uint8_t)v;
}

void RBuildImageHeader(uint8_t h[0x18], uint16_t width, uint16_t height, int16_t depth, uint32_t extra,
                       const char *name)
{
    uint16_t bytes = (uint16_t)((depth >> 3) * width);
    uint16_t words = (uint16_t)(((int16_t)bytes >> 2) + ((bytes & 3) != 0));
    uint8_t code = (depth == 0x18 || depth == 0x20) ? 4 : (depth == 8 ? 2 : 3);
    be16(h, width);
    be16(h + 2, height);
    be16(h + 4, (uint16_t)(words * 4));
    be16(h + 6, (uint16_t)(0x0f00 | code));
    strcpy((char *)h + 8, name);
    be32(h + 0x10, (uint32_t)((int16_t)(words * 4) * (int)(int16_t)height));
    be32(h + 0x14, extra);
}

void RInitFiveTables(int16_t *t0, int16_t *t1, int16_t *t2, int16_t *t3, int16_t *t4)
{
    int16_t *t[5] = {t0, t1, t2, t3, t4};
    for (int i = 0; i < 5; i++) {
        t[i][0] = 0;
        memset(t[i] + 1, 0xff, 0xfe);
    }
}

int16_t RRangeLookup(const uint16_t starts[0x81], const int16_t values[0x80], uint16_t x)
{
    uint32_t i = 0;
    while (x < starts[i] || starts[i + 1] <= x) {
        if (++i == 0x80) return 0;
    }
    uint32_t n = 0;
    while (n != 0x80 && (int16_t)starts[n] != -1)
        n++;
    return (int)i <= (int)n - 1 ? values[i] : 0;
}

int RFlagListAny(int16_t ownerFlag, RFlagNode *head)
{
    if (ownerFlag) return 1;
    for (RFlagNode *p = head; p; p = p->prev)
        if (p->flag) return 1;
    for (RFlagNode *p = head; p; p = p->next)
        if (p->flag) return 1;
    return 0;
}

void RFlagListSet(int16_t *ownerFlag, RFlagNode *head, int16_t v, int16_t all)
{
    *ownerFlag = v;
    if (!all) return;
    for (RFlagNode *p = head; p; p = p->prev)
        p->flag = v;
    for (RFlagNode *p = head; p; p = p->next)
        p->flag = v;
}

void RFlagListEach(RFlagNode *head, void (*fn)(void *, int16_t, void *), void *ctx)
{
    for (RFlagNode *p = head; p; p = p->next)
        if (p->data) fn(p->data, p->id, ctx);
}
