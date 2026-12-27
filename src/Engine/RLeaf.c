#include "RLeaf.h"

uint32_t RVecGet32(const uint32_t *b, const uint32_t *e, int16_t i)
{
    if (i >= 0 && (uint32_t)i < (uint32_t)(e - b)) return b[i];
    return 0;
}
uint16_t RVecGet16(const uint16_t *b, const uint16_t *e, int16_t i)
{
    if (i >= 0 && (uint32_t)i < (uint32_t)(e - b)) return b[i];
    return 0;
}

uint32_t *RCopy12(const uint32_t *f, const uint32_t *l, uint32_t *d)
{
    for (; f != l; f += 3) {
        if (d) {
            d[0] = f[0];
            d[1] = f[1];
            d[2] = f[2];
        }
        d += 3;
    }
    return d;
}
uint32_t *RCopy8(const uint32_t *f, const uint32_t *l, uint32_t *d)
{
    for (long n = (l - f) / 2; n > 0; n--) {
        d[0] = f[0];
        d[1] = f[1];
        d += 2;
        f += 2;
    }
    return d;
}
uint32_t *RCopyBack8(const uint32_t *f, const uint32_t *l, uint32_t *d)
{
    for (long n = (l - f) / 2; n > 0; n--) {
        d[-2] = l[-2];
        d[-1] = l[-1];
        d -= 2;
        l -= 2;
    }
    return d;
}
uint32_t *RCopyBack12(const uint32_t *f, const uint32_t *l, uint32_t *d)
{
    for (long n = (l - f) / 3; n > 0; n--) {
        d[-3] = l[-3];
        d[-2] = l[-2];
        d[-1] = l[-1];
        d -= 3;
        l -= 3;
    }
    return d;
}
uint8_t *RCopyBack3(const uint8_t *f, const uint8_t *l, uint8_t *d)
{
    for (long n = (l - f) / 3; n > 0; n--) {
        d[-3] = l[-3];
        d[-2] = l[-2];
        d[-1] = l[-1];
        d -= 3;
        l -= 3;
    }
    return d;
}

int RFixedMul16(int a, int b)
{
    return (int)((double)a * 1.52587890625e-05 * (double)b * 1.52587890625e-05 * 65536.0);
}
void RInvertRGB3(const uint8_t in[3], uint8_t out[3])
{
    for (int i = 0; i < 3; i++)
        out[i] = (uint8_t)~in[i];
}

int RPointInRecord(int16_t id, int16_t l, int16_t t, int16_t r, int16_t b, const int16_t p[2])
{
    if (id == -1) return 0;
    return !(p[0] < l || r <= p[0] || p[1] < t) && p[1] < b;
}
void RSwap4x16(const uint16_t in[4], uint16_t out[4])
{
    for (int i = 0; i < 4; i++)
        out[i] = (uint16_t)((in[i] << 8) | (in[i] >> 8));
}
int RCompareTriple(const int *a, const int *b)
{
    if (!a || !b) return 0;
    for (int i = 0; i < 3; i++)
        if (a[i] != b[i]) return a[i] - b[i];
    return 0;
}
const uint32_t *const *RUpperBound(const uint32_t *const *first, const uint32_t *const *last, const uint32_t *key)
{
    long n = last - first;
    while (n > 0) {
        long half = n >> 1;
        if (*first[half] <= *key) {
            first += half + 1;
            n = n - half - 1;
        } else
            n = half;
    }
    return first;
}
void RClampToLimit(int16_t limit, int16_t v, int16_t *out, int16_t *clamped)
{
    if (limit < v) {
        *out = limit;
        *clamped = 1;
    } else {
        *out = v;
        *clamped = 0;
    }
}
float RUnitScale254(int16_t u)
{
    return u == 0 ? 254.0f : (float)(int)u * 254.0f;
}
void RSplitTens(uint32_t n, int16_t *tens, int16_t *units)
{
    int16_t t = (int16_t)(n / 10);
    *tens = (int16_t)(*tens + t);
    *units = (int16_t)((int16_t)n + *units + t * -10);
}
int RCompareUnsigned(uint32_t a, uint32_t b)
{
    return b <= a ? (a != b) : -1;
}
void RPairAt(const int16_t *p, int16_t count, int16_t i, int16_t *hi, int16_t *lo)
{
    if (i < 0 || count <= i) {
        *hi = 0;
        *lo = 0;
        return;
    }
    *hi = p[i * 2];
    *lo = p[i * 2 + 1];
}
int RHasHandleForMode(int16_t mode, const void *a, const void *b)
{
    if (mode == 0x1975) return a != 0;
    if (mode == 0x1976) return b != 0;
    return 0;
}
const void *RPickHandle(const void *p, const void *s, int16_t o)
{
    const void *v = p;
    if (v == 0 || o != 0) {
        v = s;
        if (v != 0 && o == 0) v = 0;
    }
    return v;
}
void RRowShift(int16_t *top, int16_t *bottom, int16_t rowH, int16_t row, int16_t target)
{
    int16_t d = (int16_t)((target - *top) + rowH * row);
    *top = (int16_t)(*top + d);
    *bottom = (int16_t)(*bottom + d);
}
uint32_t RLookupDescending(const uint32_t *p, int16_t count, uint32_t key, uint32_t fallback)
{
    for (int16_t i = 0; i != count; i++) {
        if (p[i * 2] < key) return fallback;
        if (key == p[i * 2]) return p[i * 2 + 1];
    }
    return fallback;
}

uint32_t RThumbKindFor(uint32_t t)
{
    switch (t) {
    case 0x74535746:
    case 0x74334441:
    case 0x74424d50:
    case 0x74574156:
        return 0x7454484d;
    case 0x74545854:
        return 0x74415458;
    default:
        return 0;
    }
}

void RFourCCText(uint32_t code, int16_t reversed, char out[5])
{
    int16_t i = (int16_t)(((reversed == 0) ? 0xfffe : 0) + 3);
    int base = i;
    for (; i >= 0; i--) {
        uint8_t b = (uint8_t)code;
        if (b < 0x20 || b == 0x7f || b > 0xd8) b = 0x2e;
        out[i] = (char)b;
        code >>= 8;
    }
    out[base + 1] = 0;
}

uint32_t RUnpackAttr(uint32_t v, uint16_t *hi, uint16_t *mid, uint16_t *low2, uint16_t *low8)
{
    *hi = (uint16_t)(v >> 21);
    *mid = (uint16_t)((v & 0x1ffc00) >> 10);
    *low2 = (uint16_t)((v >> 8) & 3);
    *low8 = (uint8_t)v;
    return v;
}

#include <math.h>
double RLineDistance(double offset, double slope, float x, float y)
{
    return fabs(((double)x * slope - (double)y) + offset) / sqrt(slope * slope + 1.0);
}

void RLineFromPoints(float p2, float p3, float p4, float p5, float *slope, float *intercept)
{
    *slope = (p4 - p2) / (p3 - p5);
    *intercept = (p3 * p4 - p5 * p2) / (p3 - p5);
}

int RDialogKeyCommand(int key, int acceptEnter3)
{
    if (key == 0xd || (acceptEnter3 && key == 3)) return 0x574;
    if (key == 0x1b) return 0x573;
    return 0;
}

void RRegionOffset(int16_t box[4], int16_t (*rects)[4], uint16_t count, int16_t dx, int16_t dy)
{
    box[0] += dx;
    box[2] += dx;
    box[1] += dy;
    box[3] += dy;
    for (uint16_t i = 0; i < count; i++) {
        rects[i][0] += dx;
        rects[i][2] += dx;
        rects[i][1] += dy;
        rects[i][3] += dy;
    }
}

static uint32_t sw32(const uint8_t *p)
{
    return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3];
}
static void put32(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
    p[2] = (uint8_t)(v >> 16);
    p[3] = (uint8_t)(v >> 24);
}
static void put16(uint8_t *p, uint16_t v)
{
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
}
void RSwapHeader28(uint8_t h[28])
{
    /* host order is little endian: swapping bytes of a stored big-endian value yields native */
    static const int w32[] = {0, 8, 4, 16, 20};
    static const int w16[] = {12, 14, 24, 26};
    for (int i = 0; i < 5; i++)
        put32(h + w32[i], sw32(h + w32[i]));
    for (int i = 0; i < 4; i++) {
        uint16_t v = (uint16_t)(h[w16[i]] << 8 | h[w16[i] + 1]);
        put16(h + w16[i], v);
    }
}

uint32_t RBytesPerSample(uint32_t f, int16_t fallbackBits)
{
    uint32_t bits = (uint32_t)(int)fallbackBits;
    if (f == 0x666c3634)
        bits = 0x40;
    else if (f == 0x32336e69 || f == 0x666c3332 || f == 0x696e3332)
        bits = 0x20;
    else if (f == 0x696e3234)
        bits = 0x18;
    return bits >> 3;
}

int32_t RWalkStart(int32_t base, int32_t stride, int16_t a, int16_t b)
{
    int32_t r = base;
    if (stride < 0) r = base + (((int)a - (int)b) + 1) * stride;
    return r;
}

const uint32_t *const *RLowerBound(const uint32_t *const *first, const uint32_t *const *last, const uint32_t *key)
{
    long n = last - first;
    while (n > 0) {
        long half = n >> 1;
        if (*first[half] < *key) {
            first += half + 1;
            n = n - half - 1;
        } else
            n = half;
    }
    return first;
}

int RReadBE16x2(const uint8_t *s, uint32_t avail, uint16_t out[2], uint32_t *consumed)
{
    if (!s || avail < 4) return 0;
    out[0] = (uint16_t)(s[0] << 8 | s[1]);
    out[1] = (uint16_t)(s[2] << 8 | s[3]);
    if (consumed) *consumed = 4;
    return 1;
}

int RReadBE16Then32(const uint8_t *s, uint32_t *avail, uint16_t *sh, uint32_t *l, int *consumed)
{
    uint32_t a = *avail;
    if (a > 5) {
        *sh = (uint16_t)(s[0] << 8 | s[1]);
        *avail -= 2;
        *consumed += 2;
        *l = (uint32_t)s[2] << 24 | (uint32_t)s[3] << 16 | (uint32_t)s[4] << 8 | s[5];
        *avail -= 4;
        *consumed += 4;
    }
    return a > 5;
}

const uint8_t *RReadBE16x4(const uint8_t *s, uint16_t out[4])
{
    for (int i = 0; i < 4; i++)
        out[i] = (uint16_t)(s[2 * i] << 8 | s[2 * i + 1]);
    return s + 8;
}

int16_t RRowOfMiddle(int16_t top, int16_t bottom, int16_t listTop, int16_t rowH)
{
    int16_t mid = (int16_t)(((int)top + (int)bottom) / 2);
    return (int16_t)((mid - listTop) / (int)rowH);
}
