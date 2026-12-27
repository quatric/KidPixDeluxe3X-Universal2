#include "RCodec.h"
#include <string.h>

int RLzssDecode(uint8_t *out, const uint8_t *in, uint32_t size, int swapped)
{
    uint8_t ring[1024];
    memset(ring, 0, sizeof ring);
    uint32_t n = 0;
    unsigned flags = 0;
#define PUT(b)                                                                                                         \
    do {                                                                                                               \
        uint8_t v_ = (b);                                                                                              \
        out[n] = v_;                                                                                                   \
        ring[n & 0x3ff] = v_;                                                                                          \
        n++;                                                                                                           \
    } while (0)
    while (n < size) {
        flags >>= 1;
        if ((flags & 0x100) == 0) {
            unsigned f = *in++;
            while ((flags = f | 0xff00) == 0xffff) { // eight literals in a row
                if (size < n + 8) goto literal;
                if (swapped) {
                    for (int g = 0; g < 2; g++) {
                        PUT(in[g * 4 + 3]);
                        PUT(in[g * 4 + 2]);
                        PUT(in[g * 4 + 1]);
                        PUT(in[g * 4]);
                    }
                } else
                    for (int k = 0; k < 8; k++)
                        PUT(in[k]);
                f = in[8];
                in += 9;
                if (n >= size) return 0;
            }
        }
        if (flags & 1) {
        literal:
            PUT(*in++);
            continue;
        }
        {
            unsigned w = swapped ? (unsigned)(in[0] << 8 | in[1]) : (unsigned)(in[0] | in[1] << 8);
            in += 2;
            unsigned len = (w >> 10) + 3, pos = (w + 0x42) & 0x3ff;
            if (n + len > size) len = size - n;
            for (unsigned k = 0; k < len; k++) {
                PUT(ring[pos]);
                pos = (pos + 1) & 0x3ff;
            }
        }
    }
#undef PUT
    return 0;
}

uint32_t RSoundDescriptionFromFormat(const RAudioFormat *f, uint32_t out[7])
{
    uint32_t bits = f->bitsPerChannel, fl = f->flags;
    uint16_t *half = (uint16_t *)out; // half[4] channels, half[5] sample size
    double r = f->rate;
    r = r >= 4294967295.0 ? 4294967295.0 : r;
    r = r <= 0.0 ? 0.0 : r;
    out[0] = 0;
    half[5] = (uint16_t)bits;
    half[4] = (uint16_t)f->channels;
    out[3] = (uint32_t)r << 16;
    out[4] = out[5] = out[6] = 0;
    if (f->formatID != 0x6c70636d) {
        out[1] = f->formatID;
        out[0] = fl;
        return 0;
    }
    uint32_t code = 0;
    if (bits == 0x18) {
        if (!(fl & 4)) return 0;
        out[1] = 0x696e3234;
        half[5] = 0x10;
        return 0;
    }
    if (bits == 8 || bits == 0x10) {
        if (fl & 4)
            code = (!(fl & 2) ? 0xfef80801u : 0) + 0x74776f73;
        else if (bits == 8 && (fl & 2))
            code = 0x72617720;
        else if (bits == 8 && fl != 0)
            code = 0; // the binary leaves the code 0 here
        else
            code = 0x4e4f4e45;
        out[1] = code;
    } else if (bits == 0x20) {
        if (fl & 4) {
            out[1] = (!(fl & 2) ? 0xc8c53b37u : 0) + 0x696e3332;
            half[5] = 0x10;
            return 0;
        }
        if (!(fl & 1)) return 0;
        out[1] = 0x666c3332;
        half[5] = 0x10;
        return 0;
    } else if (bits == 0x40) {
        if (!(fl & 1)) return 0;
        out[1] = 0x666c3634;
        half[5] = 0x10;
        return 0;
    } else {
        switch (fl) {
        case 0:
        case 8:
        case 0x10:
            out[1] = 0x32336e69;
            break;
        default:
            return 0xffffd58c;
        case 2:
        case 10:
        case 0x12:
            out[1] = 0x696e3332;
            break;
        case 3:
        case 0xb:
        case 0x13:
            out[1] = 0x666c3332;
            half[5] = 0x10;
            return 0;
        case 4:
        case 0xc:
        case 0x14:
            out[1] = 0x736f7774;
            break;
        case 6:
        case 0xe:
        case 0x16:
            out[1] = 0x74776f73;
            break;
        }
    }
    half[5] = (uint16_t)(bits < 0x11 ? bits : 0x10);
    return 0;
}

static int Compat(uint32_t a, uint32_t b)
{
    return a == 0 || b == 0 || a == b;
}

int RAudioFormatMatches(const RAudioFormat *a, const RAudioFormat *b)
{
    if (a->rate != 0.0 && b->rate != 0.0 && (a->rate != b->rate || a->rate != a->rate || b->rate != b->rate)) return 0;
    if (!Compat(a->formatID, b->formatID)) return 0;
    uint32_t fa = a->flags, fb = b->flags;
    if (a->formatID != 0 && b->formatID != 0 && fa != 0 && fb != 0) {
        if (a->formatID == 0x6c70636d) {
            uint32_t x = fa & 0x7fffffff, y = fb & 0x7fffffff;
            if (x & y & 8) {
                x = fa & 0x7fffffef;
                y = fb & 0x7fffffef;
            }
            if (x & y & 1) {
                x &= 0xfffffffb;
                y &= 0xfffffffb;
            }
            fa = x;
            if (a->bitsPerChannel < 9 && (x & 8)) fa = x & 0xfffffffd;
            fb = y;
            if (b->bitsPerChannel < 9 && (y & 8)) fb = y & 0xfffffffd;
            if (a->channels < 2 && b->channels < 2) {
                fa &= 0xffffffdf;
                fb &= 0xffffffdf;
            }
        }
        if (fa != fb) return 0;
    }
    return Compat(a->bytesPerPacket, b->bytesPerPacket) && Compat(a->framesPerPacket, b->framesPerPacket) &&
           Compat(a->bytesPerFrame, b->bytesPerFrame) && Compat(a->channels, b->channels) &&
           Compat(a->bitsPerChannel, b->bitsPerChannel);
}

static int Gcd(int a, int b)
{
    while (b) {
        int t = a % b;
        a = b;
        b = t;
    }
    return a;
}

void RRotateWords(uint32_t *first, uint32_t *middle, uint32_t *last)
{
    if (middle == first || last == middle) return;
    int n = (int)(last - first), k = (int)(middle - first), l = n - k;
    if (k == l) {
        for (uint32_t *p = middle; first != middle; first++, p++) {
            uint32_t t = *first;
            *first = *p;
            *p = t;
        }
        return;
    }
    int d = Gcd(n, k);
    uint32_t *a = first, *edge = first + l;
    for (int c = 0; c < d; c++) {
        uint32_t v = *a, *p = a;
        if (k < l) {
            for (int i = 0; i < l / d; i++) {
                uint32_t *q = p;
                if (edge < p) {
                    q = p - l;
                    *p = *q;
                }
                p = q + k;
                *q = *p;
            }
        } else {
            for (int i = 0; i < k / d - 1; i++) {
                uint32_t *q = p;
                if (p < last - k) {
                    q = p + k;
                    *p = *q;
                }
                p = q - l;
                *q = *p;
            }
        }
        *p = v;
        a++;
        edge++;
    }
}

void RCopyRows(uint8_t *dst, const uint8_t *src, int dstStride, int srcStride, unsigned width, int rows)
{
    for (; rows > 0; rows--) {
        for (unsigned i = 0; i < width; i++)
            dst[i] = src[i];
        dst += dstStride;
        src += srcStride;
    }
}

uint32_t RMediaResourceType(uint32_t t, int masked)
{
    switch (t) {
    case 0x41494643:
    case 0x41494646:
    case 0x41552020:
    case 0x43444441:
    case 0x414c4157:
    case 0x4d344120:
    case 0x4d344220:
    case 0x4d345020:
    case 0x4d504733:
    case 0x4d703320:
    case 0x524d4150:
    case 0x534e4420:
    case 0x554c4157:
    case 0x57415645:
        return 0x74574156;
    case 0x4d6f6f56:
    case 0x6d706567:
    case 0x6d706734:
        return 0x744d4f56;
    case 0x5357464c:
        return 0x74535746;
    case 0x2e534749:
    case 0x424d5066:
    case 0x47494666:
    case 0x4a504547:
    case 0x50494354:
    case 0x50444620:
    case 0x50534420:
    case 0x504e4766:
    case 0x54494646:
    case 0x54504943:
        return masked == 1 ? 0x744d424d : 0x74424d50;
    }
    return 0x6e547970;
}

int RJpegReadFrame(const uint8_t *seg, int skip, unsigned *width, unsigned *height, unsigned *depth, unsigned *next)
{
    unsigned len = (unsigned)(seg[0] << 8 | seg[1]);
    if (skip) {
        *next = len;
        return 0;
    }
    unsigned h = (unsigned)(seg[3] << 8 | seg[4]), w = (unsigned)(seg[5] << 8 | seg[6]);
    *next = len;
    if (w == 0 || h == 0) return 0;
    uint8_t comps = seg[7];
    *width = w;
    *height = h;
    if (comps == 3 || comps == 4)
        *depth = 0x20;
    else if (comps == 1)
        *depth = 0x28;
    else
        return -50;
    return 0;
}

int RFftButterflies(double *data, unsigned n, double *const *twiddle, unsigned stages)
{
    unsigned half = 1;
    for (unsigned s = 1; s <= stages; s++) {
        for (unsigned j = 0; j != half; j++) {
            double wr = twiddle[s][2 * j], wi = twiddle[s][2 * j + 1];
            for (unsigned i = j; i < n; i += half * 2) {
                double *lo = data + 2 * i, *hi = data + 2 * (i + half);
                double tr = wr * hi[0] - hi[1] * wi, ti = hi[0] * wi + hi[1] * wr;
                hi[0] = lo[0] - tr;
                hi[1] = lo[1] - ti;
                lo[0] = tr + lo[0];
                lo[1] = ti + lo[1];
            }
        }
        half *= 2;
    }
    return 0;
}

int RBitRead(RBitReader *r, uint32_t *value, unsigned n)
{
    if (r->status) return r->status;
    const uint8_t *p = r->cur;
    if (p - r->start == r->size) {
        r->status = 1;
        return 1;
    }
    if (r->start + r->size < p + ((int)(r->bit + 7 + n) >> 3)) {
        r->status = 2;
        return 2;
    }
    uint32_t v = 0;
    if (n != 0) {
        for (;;) {
            if (r->cached != p) {
                r->cached = p;
                r->cache = *p;
            }
            uint8_t b = r->bit, mask = (uint8_t)(0xff >> (b & 31)), room = (uint8_t)(8 - b);
            if (n < room) {
                v |= (uint32_t)(r->cache & mask) >> ((room - n) & 31);
                r->bit = (uint8_t)(b + n);
                break;
            }
            v |= (uint32_t)(r->cache & mask) << ((n - room) & 31);
            n -= room;
            r->cur++;
            r->bit = 0;
            if (n == 0) break;
            p = r->cur;
        }
        *value = v;
        return r->status;
    }
    return r->status;
}

int RBitReadSigned(RBitReader *r, int32_t *value, unsigned n)
{
    uint32_t v = 0;
    int st = RBitRead(r, &v, n);
    if (st == 0) {
        if (v & (1u << ((n - 1) & 31))) v |= (uint32_t)-1 << (n & 31);
        *value = (int32_t)v;
    }
    return st;
}

int RBitReadMatrix(RBitReader *r, int16_t out[8], int four)
{
    uint32_t t = 0;
    int st = RBitRead(r, &t, 1);
    uint32_t hasScale = t;
    if (st != 0) return st;
    if ((st = RBitRead(r, &t, 1)) != 0) return st;
    uint32_t hasRotate = t;
    if ((st = RBitRead(r, &t, 4)) != 0) return st;
    unsigned w = t & 0xff;
    int count = four ? 4 : 3;
    int16_t scale[4] = {0x100, 0x100, 0x100, 0x100}, rot[4] = {0, 0, 0, 0};
    for (int pass = 0; pass < 2; pass++) {
        if (!(pass == 0 ? hasScale : hasRotate)) continue;
        int16_t *dst = pass == 0 ? scale : rot;
        for (int i = 0; i < count; i++) {
            int32_t v = 0;
            if ((st = RBitReadSigned(r, &v, w)) != 0) return st;
            dst[i] = (int16_t)v;
        }
        if (pass == 0) {
            for (int i = 0; i < 4; i++)
                out[i] = scale[i];
        }
    }
    if (!hasScale)
        for (int i = 0; i < 4; i++)
            out[i] = scale[i];
    for (int i = 0; i < 4; i++)
        out[4 + i] = rot[i];
    return 0;
}

unsigned RReadEdge(RBitReader *r, unsigned flags, REdgeCallback cb, void *ctx)
{
    unsigned w = (flags & 0xf) + 2;
    float v[4] = {0, 0, 0, 0};
    int32_t d = 0;
    uint32_t bit = 0;
    if (!(flags & 0x10)) {
        for (int i = 0; i < 4; i++) {
            if (RBitReadSigned(r, &d, w) != 0) return 2;
            v[i] = (float)d;
        }
        return cb(0x63757276, v, 16, ctx);
    }
    if (RBitRead(r, &bit, 1) != 0) return 2;
    if (bit == 0) {
        if (RBitRead(r, &bit, 1) != 0) return 2;
        if (RBitReadSigned(r, &d, w) != 0) return 2;
        if (bit != 0) {
            v[0] = 0;
            v[1] = (float)d;
        } else {
            v[0] = (float)d;
            v[1] = 0;
        }
    } else {
        if (RBitReadSigned(r, &d, w) != 0) return 2;
        v[0] = (float)d;
        if (RBitReadSigned(r, &d, w) != 0) return 2;
        v[1] = (float)d;
    }
    return cb(0x6c696e65, v, 8, ctx);
}

void RDragBoxFor(RDragBox *b, short ax, short ay, short maxW, short maxH, short x, short y)
{
    int dx = x - ax, dy = y - ay;
    int tooWide = maxW <= (dx < 0 ? -dx : dx);
    int near = (dy < 0 ? -dy : dy) < maxH;
    if (x < ax) {
        if (!tooWide) x = (short)(ax - maxW);
        b->left = x;
        b->right = ax;
    } else {
        b->right = tooWide ? x : (short)(maxW + ax);
        b->left = ax;
    }
    if (y < ay) {
        if (near) y = (short)(ay - maxH);
        b->top = y;
        b->bottom = ay;
    } else {
        if (near) y = (short)(maxH + ay);
        b->bottom = y;
        b->top = ay;
    }
}

void RExpandBits(uint8_t *dst, const uint32_t *mask, int dstStride, int maskStride, int width, int rows, int skip,
                 uint8_t value)
{
    for (int r = 0; r < rows; r++) {
        const uint32_t *row = (const uint32_t *)((const uint8_t *)mask + (long)r * maskStride);
        for (int x = 0; x < width; x++) {
            int i = x + skip;
            if ((row[i >> 5] >> (31 - (i & 31))) & 1) dst[(long)r * dstStride + x] = value;
        }
    }
}

void RDefaultAudioFormat(RAudioFormat *f)
{
    f->rate = 44100.0;
    f->formatID = 0x6c70636d;
    f->flags = 0x29;
    f->bytesPerPacket = 4;
    f->framesPerPacket = 1;
    f->bytesPerFrame = 4;
    f->channels = 2;
    f->bitsPerChannel = 0x20;
}

int RZipFindEnd(RZipEnd *out, const uint8_t *buf, uint32_t size)
{
    if (!buf || size < 0x16) return 0;
    const uint8_t *low = size > 0xffff ? buf + (size - 0x10000) : buf;
    const uint8_t *p = buf + (size - 0x16);
#define LE32(q) ((uint32_t)(q)[0] | (uint32_t)(q)[1] << 8 | (uint32_t)(q)[2] << 16 | (uint32_t)(q)[3] << 24)
#define LE16(q) ((uint16_t)((q)[0] | (q)[1] << 8))
    do {
        if (LE32(p) == 0x06054b50) {
            if (p == low) return 0;
            short entries = (short)LE16(p + 8);
            if (entries == 0 || entries != (short)LE16(p + 10)) return 0;
            int cdSize = (int)LE32(p + 12), cdOffset = (int)LE32(p + 16);
            if (cdSize == 0 || cdOffset == 0) return 0;
            if (cdOffset + cdSize != (int)(p - buf)) return 0;
            unsigned comment = LE16(p + 20);
            if (comment + 0x16 + (unsigned)cdOffset + (unsigned)cdSize != size) return 0;
            out->entries = entries;
            out->offset = cdOffset;
            out->size = cdSize;
            return (int)(comment + 0x16);
        }
        p--;
    } while (p != low);
    return 0;
}

static short Clamp8(int v)
{
    return v <= 0 ? 0 : (v < 0x100 ? v : 0xff);
}

void RGainOffset4(uint8_t px[4], const short params[8])
{
    for (int i = 0; i < 4; i++)
        px[i] = (uint8_t)Clamp8((short)(params[4 + i] + (short)(((unsigned)px[i] * (int)params[i]) >> 8)));
}

void RHotspotFromHeader(const uint8_t *hd, short *x, short *y, short *w, short *h)
{
    *x = *y = *w = *h = 0;
    short guard = 0x30;
    const uint8_t *p = hd + 0x1a;
    for (;;) {
        while (*p != 0x10) {
            if (*p == 0) guard = 0;
            p += p[1];
            if (guard == 0) return;
        }
        if (p[1] != 0) {
            *x = (short)-(p[4] << 8 | p[5]);
            *y = (short)-(p[6] << 8 | p[7]);
            *w = (short)((hd[0x10] << 8 | hd[0x11]) - *x);
            *h = (short)((hd[0x12] << 8 | hd[0x13]) - *y);
            return;
        }
        p += 2;
        if (guard == 0) return;
    }
}

void RAspectShrink(const short in[4], const short outer[4], short out[4])
{
    double w = (double)(short)(in[2] - in[0]), h = (double)(short)(in[3] - in[1]);
    double ratio = (double)(short)(outer[2] - outer[0]) / (double)(short)(outer[3] - outer[1]);
    memcpy(out, in, 8);
    if (ratio <= w / h) {
        unsigned u = (unsigned)(w - ratio * h);
        short half = (short)(((unsigned short)((u >> 15) & 1) + (short)u)) >> 1;
        out[0] = (short)(out[0] + half);
        out[2] = (short)(out[2] - half);
    } else {
        unsigned u = (unsigned)(h - w / ratio);
        short half = (short)(((unsigned short)((u >> 15) & 1) + (short)u)) >> 1;
        out[1] = (short)(out[1] + half);
        out[3] = (short)(out[3] - half);
    }
}

void RAspectGrow(const short in[4], const short outer[4], short out[4])
{
    double w = (double)(short)(in[2] - in[0]), h = (double)(short)(in[3] - in[1]);
    double ratio = (double)(short)(outer[2] - outer[0]) / (double)(short)(outer[3] - outer[1]);
    memcpy(out, in, 8);
    if (w / h <= ratio) {
        unsigned u = (unsigned)(ratio * h - w);
        short half = (short)(((unsigned short)((u >> 15) & 1) + (short)u)) >> 1;
        out[0] = (short)(out[0] - half);
        out[2] = (short)(out[2] + half);
    } else {
        unsigned u = (unsigned)(w / ratio - h);
        short half = (short)(((unsigned short)((u >> 15) & 1) + (short)u)) >> 1;
        out[1] = (short)(out[1] - half);
        out[3] = (short)(out[3] + half);
    }
}

void RSwap32Bytes(uint32_t a[8], uint32_t b[8])
{
    for (int i = 0; i < 8; i++) {
        uint32_t t = a[i];
        a[i] = b[i];
        b[i] = t;
    }
}

int RBitAlign(RBitReader *r, unsigned n)
{
    if (r->status) return r->status;
    unsigned used = (unsigned)(r->cur - r->start);
    if ((long)used == r->size) {
        r->status = 1;
        return 1;
    }
    if (n != 0) {
        unsigned bits = r->bit + used * 8;
        unsigned rem = bits % n;
        if (rem != 0) bits = bits + n - rem;
        if ((unsigned long)r->size < (bits >> 3)) {
            r->status = 2;
            return 2;
        }
        r->cur = r->start + (bits >> 3);
        r->bit = (uint8_t)(bits & 7);
    }
    return r->status;
}

void RScaleStrided32(int32_t *first, const int32_t *end, int stride, float scale)
{
    while (first != end) {
        for (int k = 0; k < 4; k++)
            first[k * stride] = (int32_t)((float)first[k * stride] * scale);
        first += 4 * stride;
    }
}

void RAudioSetChannels(RAudioFormat *f, uint32_t channels, int interleaved)
{
    uint32_t flags = f->flags, per;
    if (f->bytesPerFrame == 0)
        per = (f->bitsPerChannel + 7) >> 3;
    else {
        uint32_t div;
        if (f->formatID == 0x6c70636d) {
            div = 1;
            if ((flags & 0x20) == 0) div = f->channels;
        } else
            div = f->channels;
        per = div ? f->bytesPerFrame / div : 0;
        if (per == 0) per = (f->bitsPerChannel + 7) >> 3;
    }
    f->framesPerPacket = 1;
    f->channels = channels;
    if (!interleaved) {
        f->bytesPerFrame = per;
        flags |= 0x20;
        f->bytesPerPacket = per;
    } else {
        flags &= 0xffffffdf;
        f->bytesPerFrame = per * channels;
        f->bytesPerPacket = per * channels;
    }
    f->flags = flags;
}

static int CharClassFor(unsigned short key, unsigned short ch, int digits)
{
    if ((key >> 8) == 0) {
        unsigned low = key & 0xff;
        if (low == 8) return 1;
        if (low - 0x1c < 4) return 2;
        if (low == 1 || low == 4 || low == 0xb || low == 0xc || low == 0x7f) return 3;
    }
    int control = !((ch > 0x1f && ch != 0x7f) || ch == 0xd || ch == 9);
    if (control) return 6;
    if (digits) return ((ch >> 8) != 0 || (unsigned short)(ch - 0x30) > 9) ? 5 : 0;
    switch (ch) {
    case 9:
    case 0x20:
    case 0x22:
    case 0x28:
    case 0x29:
    case 0x2a:
    case 0x2b:
    case 0x2c:
    case 0x2d:
    case 0x2e:
    case 0x2f:
    case 0x3a:
    case 0x3b:
    case 0x3d:
    case 0x3f:
    case 0x5b:
    case 0x5d:
    case 0x7b:
    case 0x7d:
        return 5;
    }
    return 0;
}

int RCharClassDigits(unsigned short key, unsigned short ch)
{
    return CharClassFor(key, ch, 1);
}
int RCharClassWord(unsigned short key, unsigned short ch)
{
    return CharClassFor(key, ch, 0);
}

unsigned RFindTag(const uint8_t *buf, unsigned size, uint32_t tag)
{
    for (unsigned i = 0xc; i < size - 3U; i++)
        if (buf[i] == (uint8_t)(tag >> 24) && buf[i + 1] == (uint8_t)(tag >> 16) && buf[i + 2] == (uint8_t)(tag >> 8) &&
            buf[i + 3] == (uint8_t)tag)
            return i;
    return 0;
}

void RUtoa(int value, char *out)
{
    short digits[16];
    int n = 0;
    for (;;) {
        int q = value / 10;
        if (q == 0) break;
        digits[n + 1] = (short)((short)value + (short)q * -10);
        value = q;
        n++;
    }
    digits[(short)n + 1] = (short)value;
    int j = 0;
    for (int k = n; k >= 0; k--)
        out[j++] = (char)(digits[k + 1] + '0');
    out[(short)j] = 0;
}

int RNonZeroIndices(const short *table, short n, short *out)
{
    int c = 0;
    for (short i = 0; i < n; i++)
        if (table[i] != 0) out[c++] = (short)(i + 1);
    out[c] = 0;
    return c;
}

int RAudioIsPlainFloat32(const RAudioFormat *f, int expectInterleaved)
{
    if (f->formatID != 0x6c70636d || f->framesPerPacket != 1 || f->bytesPerPacket != f->bytesPerFrame) return 0;
    uint32_t fl = f->flags;
    if (!(fl & 1) || (((fl >> 5) ^ 1) & 1) != (uint32_t)(expectInterleaved == 1) || (fl & 2) ||
        f->bitsPerChannel != 0x20)
        return 0;
    uint32_t per = (fl >> 5 & 1) == 0 ? f->channels : 1;
    return f->bytesPerPacket == per * 4;
}
