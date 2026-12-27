#include "RGeometry.h"
#include <string.h>

static int16_t Round16(float v)
{
    return (int16_t)(int)(v + 0.5f);
}
static int16_t Lo(int32_t p)
{
    return (int16_t)p;
}
static int16_t Hi(int32_t p)
{
    return (int16_t)(p >> 16);
}

void RScaleMapRect(const RScaleMap *m, const int32_t c[2], int16_t out[4])
{
    out[0] = Round16((float)Lo(c[0]) * m->sx + m->tx);
    out[1] = Round16((float)Hi(c[0]) * m->sy + m->ty);
    out[2] = Round16((float)Lo(c[1]) * m->sx + m->tx);
    out[3] = Round16((float)Hi(c[1]) * m->sy + m->ty);
}

static void MapRect(int16_t fromX, int16_t fromY, int16_t toX, int16_t toY, float sx, float sy, const int32_t c[2],
                    int16_t out[4])
{
    out[0] = Round16((float)(Lo(c[0]) - fromX) * sx + (float)toX);
    out[1] = Round16((float)(Hi(c[0]) - fromY) * sy + (float)toY);
    out[2] = Round16((float)(Lo(c[1]) - fromX) * sx + (float)toX);
    out[3] = Round16((float)(Hi(c[1]) - fromY) * sy + (float)toY);
}

void RRectMapForward(const RRectMap *m, const int32_t c[2], int16_t out[4])
{
    MapRect(m->ax, m->ay, m->bx, m->by, m->fwdX, m->fwdY, c, out);
}
void RRectMapBack(const RRectMap *m, const int32_t c[2], int16_t out[4])
{
    MapRect(m->bx, m->by, m->ax, m->ay, m->backX, m->backY, c, out);
}

void RTintBlendPixel(const RTintBlend *b, uint8_t coverage, uint32_t *pixel, const uint8_t *mask, int mode)
{
    uint32_t cov = coverage, px = *pixel;
    float c1 = (float)((px & 0xff00) >> 8), c2 = (float)((px >> 16) & 0xff), c3 = (float)(px >> 24);
    float amount;
    if (mode == 1)
        amount = (float)cov / ((float)b->flatDiv * 254.0f);
    else {
        float base = 0;
        if (mask) {
            uint8_t m8 = b->maskInvert ? (uint8_t)~*mask : *mask;
            cov += (uint32_t)((int)m8 / (int)b->maskDiv);
            base = 254.0f;
        }
        amount = 0;
        if (0.0f < b->limit) amount = (float)cov / (base + b->limit);
    }
    float keep = 1.0f - amount;
    float r1 = c1 * keep + (float)b->tint[0] * amount + 0.5f;
    float r2 = keep * c2 + (float)b->tint[1] * amount + 0.5f;
    float r3 = keep * c3 + (float)b->tint[2] * amount + 0.5f;
    if (c3 <= r3) r3 = c3;
    if (c2 <= r2) r2 = c2;
    if (c1 <= r1) r1 = c1;
    *pixel =
        (uint32_t)(int)r3 << 24 | (px & 0xff) | ((uint32_t)(int)r2 & 0xffu) << 16 | ((uint32_t)(int)r1 & 0xffu) << 8;
}

void RLineFit(const float *xy, int lo, int hi, float *intercept, float *slope)
{
    double sx = 0, sy = 0, sxy = 0, sxx = 0;
    for (int i = lo; i < hi; i++)
        sx += (double)xy[2 * i];
    for (int i = lo; i < hi; i++)
        sy += (double)xy[2 * i + 1];
    for (int i = lo; i < hi; i++)
        sxy += (double)(xy[2 * i] * xy[2 * i + 1]);
    for (int i = lo; i < hi; i++)
        sxx += (double)(xy[2 * i] * xy[2 * i]);
    double n = (double)(hi - lo), den = n * sxx - sx * sx, a, s;
    if (den != 0.0 || den != den) {
        a = (sxx * sy - sx * sxy) / den;
        s = (sxy * n - sx * sy) / den;
    } else {
        a = (double)xy[2 * (hi - 1)] * -1048576.0;
        s = 1048576.0;
    }
    *intercept = (float)a;
    *slope = (float)s;
}

void RCenteredBox(uint16_t wBE, uint16_t hBE, int16_t bw, int16_t bh, float out[4])
{
    float x = (float)(bw / 2), y = (float)(bh / 2);
    float w = (float)(uint16_t)(wBE << 8 | wBE >> 8), h = (float)(uint16_t)(hBE << 8 | hBE >> 8);
    out[0] = x;
    out[1] = y;
    if ((float)bw < x + w) out[0] = x - ((x + w) - (float)bw);
    if ((float)bh < y + h) out[1] = y - ((y + h) - (float)bh);
    out[2] = w;
    out[3] = h;
}

#include <math.h>

void RHsbToRgb(float v[3])
{
    float s = v[1], r = v[2], g = r, b = r;
    if (s != 0.0f) {
        float lo, span = r * s;
        lo = r - span;
        float h = v[0] * 6.0f;
        h = h <= 5.0f ? h : h - 6.0f;
        if (0.0f <= h) {
            if (h >= 1.0f || h != h) {
                if (2.0f <= h) {
                    if (h >= 3.0f || h != h) {
                        if (h < 4.0f) {
                            r = lo;
                            g = lo - (h - 4.0f) * span;
                        } else {
                            b = (h - 4.0f) * span + lo;
                            g = lo;
                        }
                    } else {
                        r = lo;
                        b = (h - 2.0f) * span + lo;
                    }
                } else {
                    r = lo - (h - 2.0f) * span;
                    b = lo;
                }
            } else {
                g = span * h + lo;
                b = lo;
            }
        } else {
            b = lo - span * h;
            g = lo;
        }
    }
    v[0] = r;
    v[1] = g;
    v[2] = b;
}

void RScaleStrided16(int16_t *first, const int16_t *end, int stride, float scale)
{
    while (first != end) {
        first[0] = (int16_t)(int)((float)first[0] * scale);
        first[stride] = (int16_t)(int)((float)first[stride] * scale);
        first[2 * stride] = (int16_t)(int)((float)first[2 * stride] * scale);
        first[3 * stride] = (int16_t)(int)((float)first[3 * stride] * scale);
        first += 4 * stride;
    }
}

void RScaleStrided64(int64_t *first, const int64_t *end, int stride, float scale)
{
    while (first != end) {
        for (int k = 0; k < 4; k++)
            first[k * stride] = (int64_t)llroundf((float)first[k * stride] * scale);
        first += 4 * stride;
    }
}

static void Ramp(float *p, unsigned n, float from, float to)
{
    float step = (to - from) / (float)n;
    for (float *e = p + n; p != e; p += 2) {
        p[0] = from;
        p[1] = from;
        from = from + step + step;
    }
}

void RRampFill(float *dst, unsigned count, float a, float b, int mode, float mid)
{
    if (mode == 2) {
        unsigned h = count >> 1;
        Ramp(dst, h, a, mid);
        Ramp(dst + h, count - h, mid, b);
    } else
        Ramp(dst, count, a, b);
}

#include <stdio.h>

int RFormatTimingRecord(const RTimingRecord *r, char *out, unsigned size)
{
    float rate = r->rate <= 0.0f ? 0.0f : r->rate;
    uint32_t count = rate >= 4294967296.0f ? 0xffffffffu : (uint32_t)rate;
    if (count == 0) count = 1;
    unsigned fifth = 4, ninth = 30;
    if (r->c != 30) fifth = ninth = r->c;
    return snprintf(out, size, "%u,%u,%u,%u,%u,%u,%u,%2.1f,%u,%u", (unsigned)r->a, (unsigned)r->b, count,
                    (unsigned)(uint8_t)r->e, fifth, (unsigned)r->d, (unsigned)r->f, (double)r->rate, ninth,
                    (unsigned)r->d);
}

int RParseTimingRecord(RTimingRecord *r, const char *text, uint8_t defaultE)
{
    unsigned a = 1, b = 1, cnt = 0, e = defaultE, fifth = 0, ninth = 0, sixth = 0, tenth = 0, seventh = 0;
    float rate = 0;
    if (text)
        sscanf(text, "%u,%u,%u,%u,%u,%u,%u,%f,%u,%u,", &a, &b, &cnt, &e, &fifth, &sixth, &seventh, &rate, &ninth,
               &tenth);
    r->a = (uint16_t)a;
    r->b = (uint16_t)b;
    if (rate == 0.0f) rate = (float)cnt;
    r->rate = rate;
    r->e = (uint16_t)(uint8_t)e;
    if (ninth == 0) ninth = fifth & 0xffff;
    r->c = (uint16_t)ninth;
    if (tenth == 0) tenth = sixth & 0xffff;
    r->d = (uint16_t)tenth;
    r->f = (uint16_t)seventh;
    return 0;
}

void RAffineFromRects(float out[6], int dx0, int dy0, int dx1, int dy1, int sx0, int sy0, int sx1, int sy1)
{
    float w = (float)(sx1 - sx0), h = (float)(sy1 - sy0);
    float fx = w != 0.0f ? (float)(dx1 - dx0) / w : 1.0f;
    float fy = h != 0.0f ? (float)(dy1 - dy0) / h : 1.0f;
    out[0] = fx;
    out[1] = 0;
    out[2] = 0;
    out[3] = fy;
    out[4] = (float)dx0 - fx * (float)sx0;
    out[5] = (float)dy0 - fy * (float)sy0;
}

void RStepColor(uint8_t rgb[3], int darken)
{
    for (int i = 0; i < 3; i++) {
        if (!darken)
            rgb[i] = rgb[i] < 0xf8 ? (uint8_t)(rgb[i] + 8) : 0xff;
        else
            rgb[i] = rgb[i] < 8 ? 0 : (uint8_t)(rgb[i] - 8);
    }
}

int RScrollPage(short max, short *pos, short value, short mode, short unit, short count, int *notify)
{
    int redraw = 0;
    *notify = 0;
    if (value > -1 && value < max) {
        short page = (short)(unit * count);
        short limit = (short)(max - page);
        if (mode == 0) {
            short p = *pos;
            if (value < p) {
                p = (short)(p - page);
                *pos = p < 0 ? 0 : p;
                redraw = 1;
            } else if ((int)page <= (int)value - (int)p) {
                if ((short)(page + p) < limit) {
                    short prev;
                    do {
                        prev = p;
                        p = (short)(prev + page);
                    } while ((int)prev + (int)page <= (int)value);
                    *pos = prev;
                } else
                    *pos = limit;
                redraw = 1;
            }
        } else {
            if (value < limit) limit = (short)(value - value % unit);
            *pos = limit;
        }
        *notify = 1;
    }
    return redraw;
}

void RInvertUnlessKey(uint8_t saved[3], uint8_t key, uint32_t *pixel)
{
    uint32_t p = *pixel;
    if ((p & 0xff) == key) return;
    saved[0] = (uint8_t)((p & 0xff00) >> 8);
    saved[1] = (uint8_t)((p & 0xff0000) >> 16);
    saved[2] = (uint8_t)(p >> 24);
    *pixel = (~((p & 0xff0000) >> 16) & 0xffu) << 16 | (~((p & 0xff00) >> 8) & 0xffu) << 8 | key | ~(p >> 24) << 24;
}

void RInvertOverKey(uint8_t saved[3], uint8_t keyIn, uint8_t keyOut, uint32_t source, uint32_t *dest)
{
    if ((*dest & 0xff) != keyIn) return;
    saved[0] = (uint8_t)((source & 0xff00) >> 8);
    saved[1] = (uint8_t)((source & 0xff0000) >> 16);
    saved[2] = (uint8_t)(source >> 24);
    *dest = (~((source & 0xff0000) >> 16) & 0xffu) << 16 | (~((source & 0xff00) >> 8) & 0xffu) << 8 | keyOut |
            ~(source >> 24) << 24;
}

long RBitmapStart(long base, long rowBytes, int height, int y, int x)
{
    long a = base;
    if (rowBytes < 0) a = base + (long)(height + 1) * rowBytes;
    return a + (long)y * rowBytes + (long)x * 4;
}

long RBitmapStartRun(long base, long rowBytes, int height, int y, int x, int width, int bitmapRowBytes, int left,
                     int right, unsigned short *runPixels)
{
    (void)height;
    (void)width;
    long a = base;
    if (rowBytes < 0) {
        *runPixels = (unsigned short)(((right - left) * -4 - bitmapRowBytes) >> 2);
        return base + (long)(height + 1) * rowBytes + (long)y * rowBytes + (long)x * 4;
    }
    unsigned r = (unsigned)(bitmapRowBytes + (right - left) * -4) >> 2;
    *runPixels = (unsigned short)r;
    return a + (long)y * rowBytes + ((long)x - (long)(r & 0xffff)) * 4;
}

void RCascadePlace(const short screen[4], short pos[2], short w, short h)
{
    short l = screen[0], t = screen[1], r = screen[2], b = screen[3];
    if (pos[0] == -1 && pos[1] == -1) {
        int sum = (int)t + (int)b;
        pos[0] = (short)(((int)l + (int)r) / 2) - (short)(w / 2);
        pos[1] = (short)((sum - (sum >> 31)) / 2) - (short)(h / 2);
        return;
    }
    short x = (short)(pos[0] + 0x14), y0 = pos[1];
    pos[0] = x;
    pos[1] = (short)(y0 + 0x14);
    if ((int)w < (int)r - (int)x && (int)h < (int)b - (int)(short)(y0 + 0x14)) return;
    pos[0] = l;
    pos[1] = t;
}

int RCopyRectsInvalid(const short bounds[4], int32_t tl1, int32_t br1, int32_t tl2, int32_t br2)
{
    short x1 = (short)tl1, y1 = (short)(tl1 >> 16), x2 = (short)br1, y2 = (short)(br1 >> 16);
    short x3 = (short)tl2, y3 = (short)(tl2 >> 16), x4 = (short)br2, y4 = (short)(br2 >> 16);
    if (x1 < bounds[0] || x3 < bounds[0] || y1 < bounds[1] || y3 < bounds[1] || bounds[2] < x2 || bounds[2] < x4 ||
        bounds[3] < y2 || bounds[3] < y4)
        return 1;
    if ((short)(x2 - x1) != (short)(x4 - x3)) return 1;
    return (short)(y2 - y1) != (short)(y4 - y3);
}

void RRectPlace(int32_t tl, int32_t br, int32_t offset, const short *centre, int32_t out[2])
{
    short x1 = (short)tl, y1 = (short)(tl >> 16), x2 = (short)br, y2 = (short)(br >> 16);
    unsigned ox = (unsigned)offset & 0xffff, oy = ((unsigned)offset >> 16) & 0xffff;
    if (centre) {
        oy = (unsigned short)((short)oy + centre[1] - (short)(((int)y1 + (int)y2) / 2));
        ox = (unsigned short)((short)ox + centre[0] - (short)(((int)x1 + (int)x2) / 2));
    }
    out[0] = (int32_t)(((ox + (unsigned)(unsigned short)x1) & 0xffff) | (oy + (unsigned)(unsigned short)y1) << 16);
    out[1] = (int32_t)(((ox + (unsigned)(unsigned short)x2) & 0xffff) | (oy + (unsigned)(unsigned short)y2) << 16);
}

void RCopyRowsTransparent(uint8_t *dst, const uint8_t *src, int dstStride, int srcStride, unsigned width, int rows)
{
    for (; rows > 0; rows--) {
        for (unsigned i = 0; i < width; i++)
            if (src[i]) dst[i] = src[i];
        dst += dstStride;
        src += srcStride;
    }
}

void RModeCounts(int mode, int flag, int out[3])
{
    switch (mode) {
    case 5:
        out[0] = 6;
        if (flag) {
            out[1] = 2;
            out[2] = 3;
        } else {
            out[1] = 3;
            out[2] = 2;
        }
        break;
    case 6:
        out[0] = 4;
        out[1] = 2;
        out[2] = 2;
        break;
    case 7:
        out[0] = 0x18;
        out[1] = 6;
        out[2] = 4;
        break;
    case 8:
        out[0] = 2;
        if (flag) {
            out[1] = 1;
            out[2] = 2;
        } else {
            out[1] = 2;
            out[2] = 1;
        }
        break;
    default:
        out[0] = out[1] = out[2] = 1;
    }
}

void RRectUnion(short a[4], const short b[4])
{
    int aOk = a[0] < a[2] && a[1] < a[3], bOk = b[0] < b[2] && b[1] < b[3];
    if (aOk) {
        if (bOk) {
            a[0] = b[0] <= a[0] ? b[0] : a[0];
            a[1] = a[1] < b[1] ? a[1] : b[1];
            a[2] = b[2] <= a[2] ? a[2] : b[2];
            a[3] = b[3] <= a[3] ? a[3] : b[3];
        }
    } else if (bOk) {
        a[0] = b[0];
        a[1] = b[1];
        a[2] = b[2];
        a[3] = b[3];
    } else
        a[0] = a[1] = a[2] = a[3] = 0;
}

void RPool32Free(RPool32 *p, int index1)
{
    int i = index1 - 1;
    int *n = p->nodes + i * 3;
    n[2] = 0;
    if (p->usedHead == i) {
        int next = n[0];
        if (next < 0)
            p->usedHead = -1;
        else {
            p->nodes[next * 3 + 1] = next;
            p->usedHead = next;
        }
    } else {
        int prev = n[1];
        p->nodes[prev * 3] = n[0];
        if (n[0] >= 0) p->nodes[n[0] * 3 + 1] = prev;
    }
    n = p->nodes + i * 3;
    if (p->freeHead < 0)
        n[0] = -1;
    else {
        p->nodes[p->freeHead * 3 + 1] = i;
        n[0] = p->freeHead;
    }
    n[1] = i;
    p->freeHead = i;
}

void RPool16Free(RPool16 *p, short index1)
{
    short i = (short)(index1 - 1);
    short *n = p->nodes + i * 4;
    n[2] = 0;
    n[3] = 0;
    if (p->usedHead == i) {
        short next = n[0];
        if (next < 0) {
            p->usedHead = -1;
        } else {
            p->nodes[next * 4 + 1] = next;
            p->usedHead = next;
        }
    } else {
        p->nodes[n[1] * 4] = n[0];
        if (n[0] >= 0) p->nodes[n[0] * 4 + 1] = n[1];
    }
    n = p->nodes + i * 4;
    if (p->freeHead < 0)
        n[0] = -1;
    else {
        p->nodes[p->freeHead * 4 + 1] = i;
        n[0] = p->freeHead;
    }
    n[1] = i;
    p->freeHead = i;
}

void RAffineInvert(const RAffine *m, RAffine *o)
{
    double det = (double)m->a * m->d - (double)m->c * m->b;
    if (det == 0) {
        *o = *m;
        return;
    }
    o->a = (float)(m->d / det);
    o->b = (float)(-m->b / det);
    o->c = (float)(-m->c / det);
    o->d = (float)(m->a / det);
    o->tx = (float)((m->c * m->ty - m->d * m->tx) / det);
    o->ty = (float)((m->b * m->tx - m->a * m->ty) / det);
}

int32_t RAffineMapPoint(const RAffine *m, int mode, short x, short y)
{
    short lo = (short)((short)(int)(m->a * (float)x + m->c * (float)y + m->tx) - (short)(mode == 1));
    short hi = (short)(int)((float)x * m->b + (float)y * m->d + m->ty);
    return (int32_t)((uint32_t)(uint16_t)lo | (uint32_t)(uint16_t)hi << 16);
}

void RClearRect32(uint8_t *base, int step, int rowBytes, short width, short height)
{
    if (width == 0 || height == 0) return;
    for (int y = 0; y < height; y++) {
        uint8_t *p = base + (long)y * rowBytes;
        for (int x = 0; x < width; x++, p += step)
            *(uint32_t *)p = 0;
    }
}

int RRectsEqual(const short a[4], const short b[4])
{
    int aOk = a[0] < a[2] && a[1] < a[3], bOk = b[0] < b[2] && b[1] < b[3];
    if (!aOk && !bOk) return 1;
    return memcmp(a, b, 8) == 0;
}

unsigned short RHitTwoRects(const short f[4], const short s[4], int32_t point)
{
    short x = (short)point, y = (short)(point >> 16);
    if (!(x < f[0] || f[2] <= x || y < f[1] || f[3] <= y)) return 0x3a9;
    if (s[0] <= x && x < s[2] && s[1] <= y && y < s[3]) return 0x3aa;
    return 0xffff;
}

void RCopyRowsPalette16(uint16_t *dst, const uint8_t *src, int dstStride, int srcStride, int width, int rows,
                        const uint16_t palette[256])
{
    for (int r = 0; r < rows; r++) {
        uint16_t *d = (uint16_t *)((uint8_t *)dst + (long)r * dstStride);
        const uint8_t *s = src + (long)r * srcStride;
        for (int x = 0; x < width; x++)
            if (s[x]) d[x] = palette[s[x]];
    }
}
