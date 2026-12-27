#include "RLeaf2.h"
#include <math.h>
#include <stdlib.h>

int RReadBE16x2Checked(const uint8_t *s, uint32_t avail, uint16_t out[2], uint32_t *consumed)
{
    if (s && avail > 3) {
        uint16_t raw = (uint16_t)(s[0] | s[1] << 8); /* the raw first short is read in host order */
        if (raw > 0xb) {
            out[0] = (uint16_t)(s[0] << 8 | s[1]);
            out[1] = (uint16_t)(s[2] << 8 | s[3]);
            if (consumed) *consumed = 4;
            return 1;
        }
    }
    return 0;
}

int RReadBE16Then32Tagged(uint16_t *tag, const uint8_t *s, uint32_t *avail, uint16_t *sh, uint32_t *l, int *consumed)
{
    uint32_t a = *avail;
    if (a > 5) {
        *sh = (uint16_t)(s[0] << 8 | s[1]);
        *avail -= 2;
        *consumed += 2;
        *l = (uint32_t)s[2] << 24 | (uint32_t)s[3] << 16 | (uint32_t)s[4] << 8 | s[5];
        *avail -= 4;
        *consumed += 4;
        *tag = 0xb;
    }
    return a > 5;
}

int32_t RWalkNext(int32_t base, int32_t stride, int16_t a, int16_t b)
{
    int32_t r = base + stride;
    if (stride < 0) r = (base + (((int)a - (int)b) + 1) * stride) - stride;
    return r;
}

double RPointDistance(float x1, float y1, float x2, float y2)
{
    if (x1 != x2 || isnan(x1) || isnan(x2) || y2 != y1 || isnan(y2) || isnan(y1))
        return sqrt((double)((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2)));
    return 0.0001;
}

void RMapRectF(float sx, float sy, float ox, float oy, const float in[4], float out[4])
{
    float x = in[0];
    out[1] = in[1] * sy + oy;
    out[0] = x * sx + ox;
    out[2] = in[2] * sx;
    out[3] = in[3] * sy;
}

uint32_t RMapPointRound(float sx, float sy, float ox, float oy, const int16_t pt[2])
{
    int16_t x = (int16_t)(int)((float)(int)pt[0] * sx + ox + 0.5);
    int16_t y = (int16_t)(int)((float)(int)pt[1] * sy + oy + 0.5);
    return (uint32_t)(uint16_t)y << 16 | (uint16_t)x;
}

uint32_t *RCopyWords(const uint32_t *f, const uint32_t *l, uint32_t *d, size_t w)
{
    for (long n = (l - f) / (long)w; n > 0; n--) {
        for (size_t i = 0; i < w; i++)
            d[i] = f[i];
        d += w;
        f += w;
    }
    return d;
}
uint32_t *RCopyWordsBack(const uint32_t *f, const uint32_t *l, uint32_t *d, size_t w)
{
    for (long n = (l - f) / (long)w; n > 0; n--) {
        l -= w;
        d -= w;
        for (size_t i = 0; i < w; i++)
            d[i] = l[i];
    }
    return d;
}

static uint32_t be32(const uint8_t *p)
{
    return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3];
}
static void le32(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
    p[2] = (uint8_t)(v >> 16);
    p[3] = (uint8_t)(v >> 24);
}
uint32_t RSwapHeader20(const uint8_t *s, uint8_t *d, uint32_t avail)
{
    if (!s || !d || avail < 0x14) return 0;
    for (int i = 0; i < 4; i++)
        le32(d + 4 * i, be32(s + 4 * i));
    d[16] = s[17];
    d[17] = s[16];
    d[18] = s[19];
    d[19] = s[18];
    return 0x14;
}

void RCopyPairs3(const uint32_t in[6], uint32_t out[6], int order)
{
    if (order == -1) {
        uint32_t a = in[4], b = in[5], c = in[2], d = in[3], e = in[0], f = in[1];
        out[0] = a;
        out[1] = b;
        out[2] = c;
        out[3] = d;
        out[4] = e;
        out[5] = f;
    } else {
        for (int i = 0; i < 6; i++)
            out[i] = in[i];
    }
}

uint32_t RColorBytesToFloat(const uint8_t rgba[4], float out[4], uint32_t flags)
{
    for (int i = 0; i < 4; i++)
        out[i] = (float)rgba[i] / 255.0f;
    return flags | 2;
}

void RSwapHalves2(uint32_t a, uint32_t b, uint32_t out[2])
{
    out[0] = a >> 16 | a << 16;
    out[1] = b >> 16 | b << 16;
}

void RSizeOrDefault(int16_t l, int16_t t, int16_t r, int16_t b, int16_t *w, int16_t *h)
{
    *w = (int16_t)((r + 1) - l);
    *h = (int16_t)((b + 1) - t);
    if (*w == 0 || *h == 0) {
        *w = 0x1a;
        *h = 0x1a;
    }
}

uint32_t RSelectorCount(uint32_t sel, uint32_t mask, uint32_t explicitCount)
{
    if (sel == 0) return explicitCount;
    if (sel == 0x10000) {
        uint32_t v = mask - (mask >> 1 & 0x55555555);
        v = (v >> 2 & 0x33333333) + (v & 0x33333333);
        return (v + (v >> 4) & 0x0f0f0f0f) * 0x01010101 >> 24;
    }
    return sel & 0xffff;
}

void RPinInclusive(const int16_t r[4], int16_t p[2])
{
    if (p[0] < r[0])
        p[0] = r[0];
    else if (r[2] < p[0])
        p[0] = r[2];
    if (p[1] < r[1])
        p[1] = r[1];
    else if (r[3] < p[1])
        p[1] = r[3];
}

void RMatMul3(double o[9], const double a[9], const double b[9])
{
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            o[i * 3 + j] = a[i * 3] * b[j] + a[i * 3 + 1] * b[3 + j] + a[i * 3 + 2] * b[6 + j];
}

void RScaleIntsStrided(int *p, const int *end, int stride, float f)
{
    for (; p != end; p += stride) {
        *p = (int)((float)*p * f);
        p += stride;
        *p = (int)((float)*p * f);
        p += stride;
        *p = (int)((float)*p * f);
        p += stride;
        *p = (int)((float)*p * f);
    }
}

uint32_t *RPartition32(uint32_t *first, uint32_t *last, uint32_t pivot, RLess32 less)
{
    uint32_t *p;
    for (;;) {
        do {
            p = first;
            first = p + 1;
        } while (less(*p, pivot));
        do {
            last--;
        } while (less(pivot, *last));
        if (last <= p) break;
        uint32_t t = *p;
        *p = *last;
        *last = t;
        first = p + 1;
    }
    return p;
}

uint32_t *RLowerBoundCmp(uint32_t *first, uint32_t *last, uint32_t key, RLess32 less)
{
    long n = last - first;
    while (n > 0) {
        long half = n >> 1;
        if (less(first[half], key)) {
            first += half + 1;
            n = n - half - 1;
        } else
            n = half;
    }
    return first;
}

uint32_t *RUpperBoundCmp(uint32_t *first, uint32_t *last, uint32_t key, RLess32 less)
{
    long n = last - first;
    while (n > 0) {
        long half = n >> 1;
        if (!less(key, first[half])) {
            first += half + 1;
            n = n - half - 1;
        } else
            n = half;
    }
    return first;
}

int RKeyClass(uint16_t key, uint16_t ch, uint32_t flags, int honourFlags)
{
    if (honourFlags && (flags & 0x1000)) return 4;
    if ((key >> 8) == 0) {
        uint32_t k = key & 0xff;
        if (k == 8) return 1;
        if (k - 0x1c < 4) return 2;
        if (k < 0xd) {
            if (!(k < 0xb && k != 1) || k == 4) return 3;
        } else if (k == 0x7f)
            return 3;
    }
    if (ch == 0xd || (ch > 0x1f && ch != 0x7f) || ch == 9) return 0;
    return 6;
}

void RLineSlopeIntercept(float x1, float y1, float x2, float y2, float *slope, float *intercept)
{
    float dx = x2 - x1;
    if (dx != 0.0f || isnan(dx)) {
        *intercept = (x2 * y1 - y2 * x1) / dx;
        *slope = (y2 - y1) / dx;
    } else {
        *intercept = x2 * -1048576.0f;
        *slope = 1048576.0f;
    }
}

void RRectCenterOn(int16_t r[4], const int16_t pt[2])
{
    int16_t dv = (int16_t)((pt[1] - (int16_t)((r[3] - r[1]) / 2)) - r[1]);
    int16_t nl = (int16_t)(pt[0] - (int16_t)((r[2] - r[0]) / 2));
    int16_t old = r[0];
    r[0] = nl;
    r[2] = (int16_t)(r[2] + (nl - old));
    r[1] = (int16_t)(r[1] + dv);
    r[3] = (int16_t)(r[3] + dv);
}

uint32_t RMedian3(uint32_t a, uint32_t b, uint32_t c, RLess32 less)
{
    int t;
    if (!less(a, b)) {
        if (less(a, c)) return a;
        t = less(b, c);
    } else {
        if (less(b, c)) return b;
        t = less(a, c);
        b = a;
    }
    if (t) b = c;
    return b;
}

void RScaleShortsStrided(int16_t *p, const int16_t *end, int stride, float f)
{
    for (; p != end; p += stride) {
        *p = (int16_t)(int)((float)(int)*p * f);
        p += stride;
        *p = (int16_t)(int)((float)(int)*p * f);
        p += stride;
        *p = (int16_t)(int)((float)(int)*p * f);
        p += stride;
        *p = (int16_t)(int)((float)(int)*p * f);
    }
}

void RBlitIndexed16(uint8_t *dst, const uint8_t *src, int16_t dstStride, int16_t srcStride, int16_t width,
                    int16_t height, const uint16_t t[256])
{
    for (int y = 0; y < height; y++) {
        uint16_t *d = (uint16_t *)dst;
        const uint8_t *s = src;
        for (int x = 0; x < width; x++)
            *d++ = t[*s++];
        src += srcStride;
        dst += dstStride;
    }
}

void RClockAccumulate(RClockAcc *c, double now)
{
    double d = now - c->last, e = d;
    if (4294967295.0 <= d) e = 4294967295.0;
    if (e <= 0.0) e = 0.0;
    c->accumulated += (uint32_t)e;
    if (c->limit <= c->accumulated) c->accumulated -= c->limit;
    c->last = now;
}

void RUpdateYRange(const float *v, size_t count, float *minY, float *maxY)
{
    for (size_t i = 0; i < count; i++) {
        float y = v[i * 3 + 1];
        if (*maxY <= y && y != *maxY) *maxY = y;
        if (y < *minY) *minY = y;
    }
}

int RWalkSoundAtoms(const uint8_t *b, size_t len, uint32_t *frma, uint8_t *enda)
{
    size_t pos = 0;
    for (;;) {
        if (pos + 8 > len) return 0;
        uint32_t size = (uint32_t)b[pos] << 24 | (uint32_t)b[pos + 1] << 16 | (uint32_t)b[pos + 2] << 8 | b[pos + 3];
        if ((int32_t)size < 8) return 0;
        uint32_t type =
            (uint32_t)b[pos + 4] << 24 | (uint32_t)b[pos + 5] << 16 | (uint32_t)b[pos + 6] << 8 | b[pos + 7];
        int end = 0;
        if (type == 0x656e6461) {
            if (enda && pos + 10 <= len) *enda = b[pos + 9];
        } else if (type == 0x66726d61) {
            if (frma && pos + 12 <= len)
                *frma =
                    (uint32_t)b[pos + 8] << 24 | (uint32_t)b[pos + 9] << 16 | (uint32_t)b[pos + 10] << 8 | b[pos + 11];
        } else if (type == 0)
            end = 1;
        pos += size;
        if (end) return 1;
    }
}

int RSwapHeader20Checked(const uint8_t *s, uint32_t avail, uint8_t *d)
{
    if (!s || avail < 0x14 || !d) return 0;
    le32(d, be32(s));
    for (int i = 1; i < 4; i++) {
        uint32_t v = be32(s + 4 * i);
        le32(d + 4 * i, v);
        if (v == 0) return 0;
    }
    uint16_t sh = (uint16_t)(s[16] << 8 | s[17]);
    d[16] = (uint8_t)sh;
    d[17] = (uint8_t)(sh >> 8);
    if (sh == 0) return 0;
    d[18] = s[19];
    d[19] = s[18];
    return 1;
}

int64_t RMemSeek(RMemStream *s, int32_t offset, int whence, int *err)
{
    uint32_t pos;
    if (whence == 1)
        pos = s->position;
    else if (whence == 2)
        pos = s->size + s->base;
    else if (whence == 0)
        pos = s->base;
    else {
        *err = 22;
        return -1;
    }
    pos += (uint32_t)offset;
    if (pos != 0 && pos - s->base <= s->size && s->base <= pos) {
        *err = 0;
        s->position = pos;
        return (int64_t)(int32_t)(pos - s->base);
    }
    *err = 22;
    return -1;
}

int *RFindWord(int *first, int *last, int value)
{
    for (; first != last; first++)
        if (*first == value) return first;
    return last;
}

int *RFindRecord24(int *first, int *last, int value)
{
    for (; first != last; first += 6)
        if (*first == value) return first;
    return last;
}

float RPointLineDistance(float x1, float y1, float x2, float y2, float px, float py)
{
    float dx = x1 - x2, dy = y1 - y2;
    float len = sqrtf(dx * dx + dy * dy);
    float r = 0.0f;
    if (len != 0.0f) r = fabsf((px - x2) * dy - dx * (py - y2)) / len;
    return r;
}

void RParseSoundHeader(const uint8_t *s, RSoundHeaderFields *o)
{
#define B16(off) (uint16_t)(s[off] << 8 | s[(off) + 1])
    o->rate = B16(0xc);
    o->f1c = B16(0xe);
    o->f14 = B16(0x10);
    o->f28 = B16(0x12);
    o->f2c = B16(0x14);
    o->f2e = B16(0x16);
    o->f32 = B16(0x18);
    o->f30 = B16(0x1a);
    o->f34 = B16(0x1c);
    o->f38 = 0;
#undef B16
}

void RPaletteTo1555(const uint8_t *p, uint16_t out[256])
{
    uint8_t last = p[3];
    for (int i = 0; i < 256; i++) {
        if ((int16_t)last < (int16_t)i) {
            out[i] = 0;
            continue;
        }
        if (p[2] == 0x10) {
            out[i] = (uint16_t)(p[4 + i * 2] | p[5 + i * 2] << 8);
        } else if (p[2] == 0x20) {
            uint32_t u = (uint32_t)p[4 + i * 4] | (uint32_t)p[5 + i * 4] << 8 | (uint32_t)p[6 + i * 4] << 16 |
                         (uint32_t)p[7 + i * 4] << 24;
            out[i] = (uint16_t)((u >> 31) << 15) | ((uint16_t)(u >> 9) & 0x7c00) | ((uint16_t)(u >> 3) & 0x1f) |
                     ((uint16_t)(u >> 6) & 0x3e0);
        } else {
            const uint8_t *q = p + i * 3;
            out[i] = (uint16_t)((q[6] >> 3) << 10 | (q[5] >> 3) << 5 | (q[4] >> 3));
        }
    }
}

void RPaletteToARGB(const uint8_t *p, uint32_t out[256])
{
    uint8_t last = p[3];
    for (int i = 0; i < 256; i++) {
        uint32_t v = 0;
        if ((int16_t)i <= (int16_t)last) {
            if (p[2] == 0x20) {
                v = (uint32_t)p[4 + i * 4] | (uint32_t)p[5 + i * 4] << 8 | (uint32_t)p[6 + i * 4] << 16 |
                    (uint32_t)p[7 + i * 4] << 24;
            } else if (p[2] == 0x10) {
                uint32_t u = (uint32_t)(p[4 + i * 2] | p[5 + i * 2] << 8);
                v = ((((u & 0x7c00) >> 10) * 0xff) / 0x1f & 0xff) << 16 |
                    ((((u & 0x3e0) >> 5) * 0xff) / 0x1f & 0xff) << 8 | (((u & 0x1f) * 0xff) / 0x1f & 0xff) |
                    (uint32_t)((int32_t)(int16_t)u >> 31) << 24;
            } else {
                const uint8_t *q = p + i * 3;
                v = (uint32_t)q[6] << 16 | (uint32_t)q[5] << 8 | q[4];
            }
        }
        out[i] = v;
    }
}

static int jpegFind(const uint8_t *b, size_t len, uint8_t target, size_t *off)
{
    size_t i = 0;
    uint8_t c;
    do {
        if (i >= len) return 0;
        c = b[i++];
        while (c == 0xff) {
            if (i >= len) return 0;
            c = b[i++];
        }
        while (c == 0) {
            size_t j = i;
            while (j < len && b[j] != 0xff)
                j++;
            if (j + 1 >= len) return 0;
            c = b[j + 1];
            i = j + 2;
        }
    } while (c != target);
    *off = i - 2;
    return 1;
}

int RFindJpegMarkers(const uint8_t *buf, size_t len, size_t *dqtOffset, size_t *sofOffset)
{
    return jpegFind(buf, len, 0xdb, dqtOffset) && jpegFind(buf, len, 0xc0, sofOffset);
}

#include <string.h>
void *RMoveBackWords(const void *first, const void *last, void *dstEnd)
{
    size_t n = ((size_t)((const uint8_t *)last - (const uint8_t *)first)) & ~(size_t)3;
    uint8_t *d = (uint8_t *)dstEnd - n;
    memmove(d, first, n);
    return d;
}

void *RMoveForward(const void *first, const void *last, void *dst)
{
    size_t n = (size_t)((const uint8_t *)last - (const uint8_t *)first);
    memmove(dst, first, n);
    return (uint8_t *)dst + n;
}

void *RVecErase(RByteVec *v, uint8_t *pos, size_t es)
{
    uint8_t *next = pos + es;
    if (v->end != next) memmove(pos, next, (size_t)(v->end - next));
    v->end -= es;
    return pos;
}

void *RVecEraseRange4(RByteVec *v, uint8_t *first, uint8_t *last)
{
    uint8_t *end = v->end;
    if (end != last) {
        memmove(first, last, (size_t)(end - last));
        end = v->end;
    }
    v->end = first + (((size_t)(end - last)) & ~(size_t)3);
    return first;
}

void RCopyCountedList12(uint32_t *dst, const uint32_t *src)
{
    const uint32_t *smaller = src[0] < dst[0] ? src : dst;
    memmove(dst, src, (size_t)smaller[0] * 12 + 4);
}

void RAdjustHeap(uint8_t *base, size_t elem, long hole, long len, const void *value, RHeapLess less)
{
    long top = hole, child = hole;
    while (child = hole * 2 + 2, child < len) {
        long left = hole * 2 + 1;
        if (less(base + child * elem, base + left * elem)) child = left;
        memcpy(base + hole * elem, base + child * elem, elem);
        hole = child;
    }
    if (child == len) {
        memcpy(base + hole * elem, base + (len - 1) * elem, elem);
        hole = len - 1;
    }
    long parent = (hole - 1) / 2;
    while (top < hole && less(base + parent * elem, value)) {
        memcpy(base + hole * elem, base + parent * elem, elem);
        hole = parent;
        parent = (hole - 1) / 2;
    }
    memcpy(base + hole * elem, value, elem);
}

uint8_t RRefBlockRelease(RRefBlock *b)
{
    if (!b) return 2;
    int ok = b->magic == RREF_MAGIC;
    if (--b->count == 0) b->destroy(b->ctx, b);
    return ok ? 0 : 2;
}

void RBufReset(RBuf *b)
{
    b->c4 = b->c5 = b->c6 = 0;
    if (b->data) {
        if (!b->own)
            free(b->data);
        else
            b->own = 0;
        b->data = NULL;
    }
    b->length = 0;
    if (b->aux) free(b->aux);
}

int RNormalizeCounted12(uint32_t *list)
{
    uint32_t *e = list + 1, *end = e + list[0] * 3;
    int result = e == end;
    for (; e != end; e += 3)
        if (e[1] == 0 || e[2] == 0) {
            e[1] = e[2] = 0;
            result = 1;
        }
    return result;
}
