// RCodec: the LZSS decoder (both variants), round-tripped through an encoder written here, and the sound description
// conversion.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "../src/Engine/RCodec.h"
#include "../src/Engine/RGeometry.h"
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)

// A greedy encoder for the format: window of the last 1024 output bytes, matches of 3 to 66 bytes, flag bit 1 =
// literal.
static size_t encode(const uint8_t *src, size_t n, uint8_t *dst, int be)
{
    size_t i = 0, o = 0;
    while (i < n) {
        size_t flagAt = o++;
        uint8_t flag = 0;
        for (int bit = 0; bit < 8 && i < n; bit++) {
            size_t bestLen = 0, bestPos = 0;
            for (size_t back = 1; back <= 1000 && back <= i; back++) {
                size_t l = 0;
                while (l < 66 && i + l < n && src[i + l - back] == src[i + l])
                    l++;
                if (l > bestLen) {
                    bestLen = l;
                    bestPos = back;
                }
            }
            if (bestLen >= 3) {
                unsigned slot = (unsigned)((i - bestPos) & 0x3ff); // the window slot of the first byte copied
                unsigned w = ((unsigned)(bestLen - 3) << 10) | ((slot - 0x42) & 0x3ff);
                if (be) {
                    dst[o++] = (uint8_t)(w >> 8);
                    dst[o++] = (uint8_t)w;
                } else {
                    dst[o++] = (uint8_t)w;
                    dst[o++] = (uint8_t)(w >> 8);
                }
                i += bestLen;
            } else {
                flag |= (uint8_t)(1 << bit);
                dst[o++] = src[i++];
            }
        }
        dst[flagAt] = flag;
    }
    return o;
}

static unsigned edgeCapture(uint32_t tag, const float *v, unsigned size, void *ctx)
{
    struct {
        uint32_t tag;
        float v[4];
        unsigned size;
    } *e = ctx;
    e->tag = tag;
    e->size = size;
    for (int i = 0; i < 4; i++)
        e->v[i] = i < (int)(size / 4) ? v[i] : 0;
    return 77;
}

int main(void)
{
    enum { N = 6000 };
    static uint8_t src[N], enc[N * 2], dec[N + 16];
    srand(7);
    for (int i = 0; i < N; i++)
        src[i] = (uint8_t)(i % 97 < 60 ? "kid pix three d "[i % 16]
                                       : rand()); // text-like runs with noise: references and literals
    size_t e = encode(src, N, enc, 0);
    CHECK(e < N);
    memset(dec, 0xaa, sizeof dec);
    CHECK(RLzssDecode(dec, enc, N, 0) == 0 && memcmp(dec, src, N) == 0 && dec[N] == 0xaa);
    // a size that cuts the last item
    memset(dec, 0xaa, sizeof dec);
    RLzssDecode(dec, enc, N - 5, 0);
    CHECK(memcmp(dec, src, N - 5) == 0 && dec[N - 5] == 0xaa);
    // the big endian variant: references read as big endian words. (Eight literals in a row take the byte-reversing
    // path, so test data without a full literal group.)
    static uint8_t rep[N];
    for (int i = 0; i < N; i++)
        rep[i] = i < 16 ? (uint8_t)('A' + i) : rep[i - 16];
    size_t e2 = encode(rep, N, enc, 1);
    memset(dec, 0, sizeof dec);
    // the first 16 bytes are literals and a literal group flag is 0xff only when eight in a row: the encoder's first
    // flag byte is 0xff, so reverse groups of four there
    RLzssDecode(dec, enc, N, 1);
    uint8_t want[16];
    memcpy(want, rep, 16);
    for (int g = 0; g < 16; g += 4) {
        uint8_t t[4];
        for (int k = 0; k < 4; k++)
            t[k] = want[g + 3 - k];
        memcpy(want + g, t, 4);
    }
    CHECK(e2 < N &&
          memcmp(dec, want, 16) ==
              0); // only the literal groups are compared: later references read the reversed window, as in the binary
    // a stream of one 0xff group, swapped and plain
    uint8_t one[10] = {0xff, 1, 2, 3, 4, 5, 6, 7, 8, 0}, o8[8];
    RLzssDecode(o8, one, 8, 0);
    CHECK(o8[0] == 1 && o8[7] == 8);
    RLzssDecode(o8, one, 8, 1);
    CHECK(o8[0] == 4 && o8[3] == 1 && o8[4] == 8 && o8[7] == 5);

    // sound descriptions
    uint32_t d[7];
    RAudioFormat pcm16 = {44100.0, 0x6c70636d, 4, 4, 1, 4, 2, 16}; // signed integer, little endian
    CHECK(RSoundDescriptionFromFormat(&pcm16, d) == 0 && d[1] == 0x736f7774 && ((uint16_t *)d)[4] == 2 &&
          ((uint16_t *)d)[5] == 16 && d[3] == (44100u << 16));
    pcm16.flags = 6;
    RSoundDescriptionFromFormat(&pcm16, d);
    CHECK(d[1] == 0x74776f73);
    RAudioFormat pcm8 = {8000.0, 0x6c70636d, 0, 1, 1, 1, 1, 8};
    RSoundDescriptionFromFormat(&pcm8, d);
    CHECK(d[1] == 0x4e4f4e45 && ((uint16_t *)d)[5] == 8);
    pcm8.flags = 2;
    RSoundDescriptionFromFormat(&pcm8, d);
    CHECK(d[1] == 0x72617720);
    pcm8.flags = 1;
    RSoundDescriptionFromFormat(&pcm8, d);
    CHECK(d[1] == 0);
    RAudioFormat f32 = {48000.0, 0x6c70636d, 1, 4, 1, 4, 2, 32};
    RSoundDescriptionFromFormat(&f32, d);
    CHECK(d[1] == 0x666c3332 && ((uint16_t *)d)[5] == 16);
    f32.flags = 4;
    RSoundDescriptionFromFormat(&f32, d);
    CHECK(d[1] == (uint32_t)(0xc8c53b37u + 0x696e3332u));
    f32.flags = 6;
    RSoundDescriptionFromFormat(&f32, d);
    CHECK(d[1] == 0x696e3332);
    f32.flags = 0;
    memset(d, 0, sizeof d);
    CHECK(RSoundDescriptionFromFormat(&f32, d) == 0 && d[1] == 0); // 32 bit, not float, not integer: no code
    RAudioFormat f64 = {1.0, 0x6c70636d, 1, 8, 1, 8, 1, 64};
    RSoundDescriptionFromFormat(&f64, d);
    CHECK(d[1] == 0x666c3634);
    RAudioFormat p24 = {1.0, 0x6c70636d, 4, 3, 1, 3, 1, 24};
    RSoundDescriptionFromFormat(&p24, d);
    CHECK(d[1] == 0x696e3234 && ((uint16_t *)d)[5] == 16);
    RAudioFormat odd = {1.0, 0x6c70636d, 0x7f, 3, 1, 3, 1, 12};
    CHECK(RSoundDescriptionFromFormat(&odd, d) == 0xffffd58c);
    RAudioFormat adpcm = {22050.0, 0x696d6134, 0x55, 34, 64, 0, 1, 4};
    CHECK(RSoundDescriptionFromFormat(&adpcm, d) == 0 && d[1] == 0x696d6134 && d[0] == 0x55);
    { // format matching: zero fields are wildcards
        RAudioFormat a = {44100.0, 0x6c70636d, 4, 4, 1, 4, 2, 16}, b = a;
        CHECK(RAudioFormatMatches(&a, &b));
        b.rate = 0;
        b.channels = 0;
        CHECK(RAudioFormatMatches(&a, &b));
        b.rate = 48000.0;
        CHECK(!RAudioFormatMatches(&a, &b));
        b = a;
        b.flags = 4 | 0x80000000u;
        CHECK(RAudioFormatMatches(&a, &b)); // the top bit does not count
        b.flags = 0;
        CHECK(RAudioFormatMatches(&a, &b)); // no flags: any
        b.flags = 4 | 8;
        CHECK(!RAudioFormatMatches(&a, &b));
        b = a;
        b.formatID = 0x696d6134;
        CHECK(!RAudioFormatMatches(&a, &b));
        a.channels = 1;
        b = a;
        a.flags = 4 | 0x20;
        b.flags = 4;
        CHECK(RAudioFormatMatches(&a, &b)); // non-interleaved ignored for mono
        a.channels = 2;
        b.channels = 2;
        CHECK(!RAudioFormatMatches(&a, &b));
    }
    { // rotate
        uint32_t w[7] = {1, 2, 3, 4, 5, 6, 7};
        RRotateWords(w, w + 2, w + 7);
        CHECK(w[0] == 3 && w[4] == 7 && w[5] == 1 && w[6] == 2);
        uint32_t v[6] = {1, 2, 3, 4, 5, 6};
        RRotateWords(v, v + 3, v + 6);
        CHECK(v[0] == 4 && v[3] == 1 && v[5] == 3);
        uint32_t u[8] = {1, 2, 3, 4, 5, 6, 7, 8};
        RRotateWords(u, u + 5, u + 8);
        CHECK(u[0] == 6 && u[2] == 8 && u[3] == 1 && u[7] == 5);
        RRotateWords(u, u, u + 8);
        CHECK(u[0] == 6);
    }
    { // copy rows
        uint8_t src[40], dst[64];
        for (int i = 0; i < 40; i++)
            src[i] = (uint8_t)i;
        memset(dst, 0xee, sizeof dst);
        RCopyRows(dst, src, 16, 10, 7, 3);
        CHECK(dst[0] == 0 && dst[6] == 6 && dst[7] == 0xee && dst[16] == 10 && dst[22] == 16 && dst[32] == 20 &&
              dst[38] == 26);
    }
    CHECK(RMediaResourceType(0x57415645, 0) == 0x74574156 && RMediaResourceType(0x6d706734, 0) == 0x744d4f56 &&
          RMediaResourceType(0x4a504547, 0) == 0x74424d50 && RMediaResourceType(0x4a504547, 1) == 0x744d424d &&
          RMediaResourceType(0x5357464c, 1) == 0x74535746 && RMediaResourceType(0x12345678, 0) == 0x6e547970);
    { // JPEG frame
        uint8_t sof[] = {0, 17, 8, 0x01, 0x00, 0x02, 0x80, 3, 0, 0, 0};
        unsigned w = 0, h = 0, d = 0, next = 0;
        CHECK(RJpegReadFrame(sof, 0, &w, &h, &d, &next) == 0 && w == 640 && h == 256 && d == 32 && next == 17);
        sof[7] = 1;
        RJpegReadFrame(sof, 0, &w, &h, &d, &next);
        CHECK(d == 40);
        sof[7] = 2;
        CHECK(RJpegReadFrame(sof, 0, &w, &h, &d, &next) == -50);
        CHECK(RJpegReadFrame(sof, 1, &w, &h, &d, &next) == 0 && next == 17);
    }
    { // FFT of 8 points against a direct DFT
        enum { N = 8 };
        double x[N][2], in[N][2], tw1[2], tw2[4], tw3[8];
        for (int i = 0; i < N; i++) {
            x[i][0] = (double)((i * 7) % 5) - 1.5;
            x[i][1] = (double)(i % 3) * 0.5;
        }
        double *tw[4] = {0, tw1, tw2, tw3};
        for (int s = 1; s <= 3; s++)
            for (int j = 0; j < (1 << (s - 1)); j++) {
                double ang = -3.14159265358979323846 * j / (double)(1 << (s - 1));
                tw[s][2 * j] = cos(ang);
                tw[s][2 * j + 1] = sin(ang);
            }
        for (int i = 0; i < N; i++) {
            int r = ((i & 1) << 2) | (i & 2) | ((i & 4) >> 2);
            in[r][0] = x[i][0];
            in[r][1] = x[i][1];
        } // bit reversed
        CHECK(RFftButterflies(&in[0][0], N, tw, 3) == 0);
        for (int k = 0; k < N; k++) {
            double re = 0, im = 0;
            for (int i = 0; i < N; i++) {
                double ang = -2 * 3.14159265358979323846 * i * k / N;
                re += x[i][0] * cos(ang) - x[i][1] * sin(ang);
                im += x[i][0] * sin(ang) + x[i][1] * cos(ang);
            }
            CHECK(fabs(re - in[k][0]) < 1e-9 && fabs(im - in[k][1]) < 1e-9);
        }
    }
    { // bit reader: 0xA5 0x3C = 1010 0101 0011 1100
        const uint8_t bytes[2] = {0xa5, 0x3c};
        RBitReader r = {bytes, 2, bytes, 0, 0, 0, 0};
        uint32_t v = 0;
        CHECK(RBitRead(&r, &v, 3) == 0 && v == 5);    // 101
        CHECK(RBitRead(&r, &v, 7) == 0 && v == 0x14); // 0 0101 00
        r = (RBitReader){bytes, 2, bytes, 0, 0, 0, 0};
        RBitRead(&r, &v, 12);
        CHECK(v == 0xa53); // across the byte boundary
        CHECK(RBitRead(&r, &v, 4) == 0 && v == 0xc);
        CHECK(RBitRead(&r, &v, 1) == 1); // at the end
        r = (RBitReader){bytes, 2, bytes, 0, 0, 0, 0};
        CHECK(RBitRead(&r, &v, 17) == 2 && RBitRead(&r, &v, 1) == 2); // overrun is sticky
    }
    { // drag box
        RDragBox b;
        RDragBoxFor(&b, 100, 100, 20, 10, 150,
                    105); // far right (not near horizontally ... see the literal rule), y within maxH
        CHECK(b.left == 100 && b.right == 150 && b.top == 100 && b.bottom == 110);
        RDragBoxFor(&b, 100, 100, 20, 10, 105, 60);
        CHECK(b.left == 100 && b.right == 120 && b.top == 60 && b.bottom == 100);
        RDragBoxFor(&b, 100, 100, 20, 10, 95, 95);
        CHECK(b.left == 80 && b.right == 100 && b.top == 90 && b.bottom == 100);
        RDragBoxFor(&b, 100, 100, 20, 10, 40, 100);
        CHECK(b.left == 40 && b.right == 100 && b.top == 100 && b.bottom == 110);
    }
    { // bit expansion
        uint32_t mask[4] = {0xa0000000u, 0, 0x80000001u,
                            0}; // rows 8 bytes apart: row 0 = 1010..., row 1 = 1 then 31 zero ...
        uint8_t dst[40];
        memset(dst, 0, sizeof dst);
        RExpandBits(dst, mask, 10, 8, 4, 2, 0, 7);
        CHECK(dst[0] == 7 && dst[1] == 0 && dst[2] == 7 && dst[3] == 0 && dst[10] == 7 && dst[11] == 0);
        memset(dst, 0, sizeof dst);
        RExpandBits(dst, mask, 10, 8, 4, 1, 2, 9); // skip two bits: bits 2..5 = 1 0 0 0
        CHECK(dst[0] == 9 && dst[1] == 0 && dst[2] == 0 && dst[3] == 0);
        uint32_t wide[3] = {0, 1, 0};
        memset(dst, 0, sizeof dst);
        RExpandBits(dst, wide, 40, 12, 40, 1, 0,
                    5); // the last bit of the second word is pixel 63: out of 40: so row stays empty
        CHECK(dst[0] == 0 && dst[39] == 0);
        uint32_t two[2] = {0x00000001u, 0x80000000u};
        memset(dst, 0, sizeof dst);
        RExpandBits(dst, two, 40, 8, 40, 1, 0, 5); // bit 31 and bit 32
        CHECK(dst[31] == 5 && dst[32] == 5 && dst[30] == 0 && dst[33] == 0);
    }
    { // placement helpers
        short scr[4] = {0, 20, 1000, 720}, pos[2] = {-1, -1};
        RCascadePlace(scr, pos, 300, 200);
        CHECK(pos[0] == 350 && pos[1] == 270);
        RCascadePlace(scr, pos, 300, 200);
        CHECK(pos[0] == 370 && pos[1] == 290);
        pos[0] = 690;
        pos[1] = 100;
        RCascadePlace(scr, pos, 300, 200);
        CHECK(pos[0] == 0 && pos[1] == 20); // no room: starts over
        short bnd[4] = {0, 0, 100, 100};
        CHECK(!RCopyRectsInvalid(bnd, 0x000a0005, 0x001e0025, 0x00280028,
                                 0x003c0048)); // (5,10)-(37,30) and (40,40)-(72,60): same size, inside
        CHECK(RCopyRectsInvalid(bnd, 0x000a0005, 0x001e0025, 0x00280028, 0x003c0058)); // widths differ
        CHECK(RCopyRectsInvalid(bnd, 0x000a0005, 0x001e0025, 0x00280028, 0x00780048)); // runs past the bottom
        int32_t out[2];
        short c[2] = {50, 60};
        RRectPlace(0x000a0005, 0x001e0025, 0x00020001, 0, out);
        CHECK(out[0] == 0x000c0006 && out[1] == 0x00200026);
        RRectPlace(0x000a0005, 0x001e0025, 0x00000000, c, out); // middle (21, 20): shift by 29, 40
        CHECK(out[0] == (int32_t)(((10 + 40) << 16) | (5 + 29)) && out[1] == (int32_t)(((30 + 40) << 16) | (37 + 29)));
        uint8_t d[8] = {1, 1, 1, 1, 1, 1, 1, 1}, s[4] = {0, 9, 0, 8};
        RCopyRowsTransparent(d, s, 4, 2, 2, 2); // two rows of 2 bytes, source rows 2 apart
        CHECK(d[0] == 1 && d[1] == 9 && d[4] == 1 && d[5] == 8);
        int m[3];
        RModeCounts(5, 1, m);
        CHECK(m[0] == 6 && m[1] == 2 && m[2] == 3);
        RModeCounts(5, 0, m);
        CHECK(m[1] == 3 && m[2] == 2);
        RModeCounts(8, 0, m);
        CHECK(m[0] == 2 && m[1] == 2 && m[2] == 1);
        RModeCounts(7, 0, m);
        CHECK(m[0] == 24 && m[1] == 6 && m[2] == 4);
        RModeCounts(1, 0, m);
        CHECK(m[0] == 1 && m[1] == 1 && m[2] == 1);
        RAudioFormat df;
        RDefaultAudioFormat(&df);
        CHECK(df.rate == 44100.0 && df.flags == 0x29 && df.channels == 2 && df.bitsPerChannel == 32);
    }
    { // rectangle union and the pools
        short a[4] = {10, 10, 20, 20}, b[4] = {5, 15, 30, 25};
        RRectUnion(a, b);
        CHECK(a[0] == 5 && a[1] == 10 && a[2] == 30 && a[3] == 25);
        short e[4] = {0, 0, 0, 0};
        short c[4] = {1, 2, 3, 4};
        RRectUnion(e, c);
        CHECK(e[0] == 1 && e[1] == 2 && e[2] == 3 && e[3] == 4);
        RRectUnion(c, (short[4]){7, 7, 7, 9});
        CHECK(c[0] == 1 && c[2] == 3); // an empty second: the first stays
        short z[4] = {5, 5, 5, 5};
        RRectUnion(z, (short[4]){0, 0, 0, 0});
        CHECK(z[0] == 0 && z[1] == 0 && z[2] == 0 && z[3] == 0);

        // used list 0 -> 1 -> 2 -> 3, free list empty; free node 2 (1 based 3), then the head (1 based 1)
        int nodes[12] = {1, -1, 1, 2, 0, 1, 3, 1, 1, -1, 2, 1};
        RPool32 p = {0, 0, -1, nodes};
        RPool32Free(&p, 3);
        CHECK(nodes[3 + 0] == 3 && nodes[9 + 1] == 1); // 1.next = 3, 3.prev = 1
        CHECK(p.freeHead == 2 && nodes[6] == -1 && nodes[7] == 2 && nodes[8] == 0);
        RPool32Free(&p, 1); // the head: 1 becomes the head and its own prev
        CHECK(p.usedHead == 1 && nodes[4] == 1 && p.freeHead == 0 && nodes[0] == 2 && nodes[1] == 0 && nodes[2] == 0 &&
              nodes[7] == 0); // the old free head now points back to it
        short sn[16] = {1, -1, 1, 1, 2, 0, 1, 1, -1, 1, 1, 1, -1, -1, 0, 0};
        RPool16 q = {0, 0, -1, 0, sn};
        RPool16Free(&q, 2); // middle of 0 -> 1 -> 2
        CHECK(sn[0] == 2 && sn[8 + 1] == 0 && q.freeHead == 1 && sn[4] == -1 && sn[5] == 1 && sn[6] == 0 && sn[7] == 0);
        RPool16Free(&q, 1);
        CHECK(q.usedHead == 2 && sn[8 + 1] == 2 && q.freeHead == 0 && sn[0] == 1);
    }
    { // zip end record
        uint8_t z[200];
        memset(z, 0, sizeof z);
        // 100 bytes of "files", a 40 byte directory at 100, the end record (22 bytes + 5 byte comment) at 140: total
        // 167
        uint8_t *e = z + 140;
        e[0] = 0x50;
        e[1] = 0x4b;
        e[2] = 5;
        e[3] = 6;
        e[8] = 2;
        e[10] = 2;
        e[12] = 40;
        e[16] = 100;
        e[20] = 5;
        RZipEnd info = {0, 0, 0, 0};
        CHECK(RZipFindEnd(&info, z, 167) == 27 && info.entries == 2 && info.offset == 100 && info.size == 40);
        CHECK(RZipFindEnd(&info, z, 168) == 0); // wrong total
        e[10] = 3;
        CHECK(RZipFindEnd(&info, z, 167) == 0); // entry counts differ
        CHECK(RZipFindEnd(&info, z, 10) == 0 && RZipFindEnd(&info, 0, 167) == 0);
    }
    { // gain and offset
        uint8_t px[4] = {100, 255, 10, 0};
        short prm[8] = {256, 128, 512, 256, 0, -10, 0, 7};
        RGainOffset4(px, prm);
        CHECK(px[0] == 100 && px[1] == 117 && px[2] == 20 && px[3] == 7);
        uint8_t hi[4] = {255, 255, 0, 0};
        short boost[8] = {1024, 256, 256, 256, 0, 0, -5, 0};
        RGainOffset4(hi, boost);
        CHECK(hi[0] == 255 && hi[1] == 255 && hi[2] == 0);
    }
    { // hot spot tags: 0x1a bytes of header, then a filler tag 0x20 of length 4, then tag 0x10 with x = 0x0003, y =
      // 0x0005
        uint8_t hd[64];
        memset(hd, 0, sizeof hd);
        hd[0x10] = 0;
        hd[0x11] = 32;
        hd[0x12] = 0;
        hd[0x13] = 16;
        uint8_t *p = hd + 0x1a;
        p[0] = 0x20;
        p[1] = 4;
        p += 4;
        p[0] = 0x10;
        p[1] = 8;
        p[4] = 0;
        p[5] = 3;
        p[6] = 0;
        p[7] = 5;
        short x, y, w, h;
        RHotspotFromHeader(hd, &x, &y, &w, &h);
        CHECK(x == -3 && y == -5 && w == 35 && h == 21);
        memset(hd + 0x1a, 0, 8);
        RHotspotFromHeader(hd, &x, &y, &w, &h);
        CHECK(x == 0 && y == 0 && w == 0 && h == 0);
    }
    { // aspect fitting
        short in[4] = {0, 0, 200, 100}, outer[4] = {0, 0, 100, 100}, r[4];
        RAspectShrink(in, outer, r);
        CHECK(r[0] == 50 && r[1] == 0 && r[2] == 150 && r[3] == 100); // the 2:1 box trimmed to 1:1
        short tall[4] = {0, 0, 100, 200};
        RAspectShrink(tall, outer, r);
        CHECK(r[0] == 0 && r[1] == 50 && r[2] == 100 && r[3] == 150);
        RAspectGrow(in, outer, r);
        CHECK(r[0] == 0 && r[1] == -50 && r[2] == 200 && r[3] == 150); // grown to 1:1 by adding on the short side
        RAspectGrow(tall, outer, r);
        CHECK(r[0] == -50 && r[1] == 0 && r[2] == 150 && r[3] == 200);
        uint32_t a[8] = {1, 2, 3, 4, 5, 6, 7, 8}, b[8] = {9, 9, 9, 9, 9, 9, 9, 9};
        RSwap32Bytes(a, b);
        CHECK(a[0] == 9 && a[7] == 9 && b[0] == 1 && b[7] == 8);
    }
    { // align, 32 bit scale, channels, affine, clear
        const uint8_t bytes[4] = {1, 2, 3, 4};
        RBitReader r = {bytes, 4, bytes, 0, 0, 0, 0};
        uint32_t v;
        RBitRead(&r, &v, 3);
        CHECK(RBitAlign(&r, 8) == 0 && r.cur == bytes + 1 && r.bit == 0);
        RBitRead(&r, &v, 1);
        CHECK(RBitAlign(&r, 16) == 0 && r.cur == bytes + 2 && r.bit == 0);
        CHECK(RBitAlign(&r, 64) == 2 && RBitAlign(&r, 8) == 2);
        int32_t s32[8] = {10, 11, 12, 13, 14, 15, 16, -9};
        RScaleStrided32(s32, s32 + 8, 1, 0.5f);
        CHECK(s32[0] == 5 && s32[1] == 5 && s32[7] == -4);
        RAudioFormat f = {44100.0, 0x6c70636d, 0, 4, 1, 4, 2, 16};
        RAudioSetChannels(&f, 1, 0); // per channel size 4 / 2 = 2 (interleaved source), now one non-interleaved channel
        CHECK(f.channels == 1 && f.bytesPerFrame == 2 && f.bytesPerPacket == 2 && (f.flags & 0x20) &&
              f.framesPerPacket == 1);
        RAudioSetChannels(&f, 2, 1); // non-interleaved source: the size is the per channel one
        CHECK(f.channels == 2 && f.bytesPerFrame == 4 && !(f.flags & 0x20));
        RAudioFormat g = {1.0, 0x696d6134, 0, 0, 0, 0, 0, 12};
        RAudioSetChannels(&g, 3, 1);
        CHECK(g.bytesPerFrame == 6); // (12 + 7) / 8 = 2, times 3
    }
    {
        RAffine m = {2, 0, 0, 4, 10, 20}, inv;
        RAffineInvert(&m, &inv);
        CHECK(inv.a == 0.5f && inv.d == 0.25f && inv.tx == -5.0f && inv.ty == -5.0f && inv.b == 0 && inv.c == 0);
        int32_t p = RAffineMapPoint(&m, 0, 3, 5);
        CHECK((short)p == 16 && (short)(p >> 16) == 40);
        p = RAffineMapPoint(&m, 1, 3, 5);
        CHECK((short)p == 15);
        uint32_t bmp[3 * 3];
        for (int i = 0; i < 9; i++)
            bmp[i] = 0xffffffffu;
        RClearRect32((uint8_t *)bmp, 4, 12, 2, 2);
        CHECK(bmp[0] == 0 && bmp[1] == 0 && bmp[2] == 0xffffffffu && bmp[3] == 0 && bmp[4] == 0 &&
              bmp[6] == 0xffffffffu);
    }
    { // character classes, tags, numbers
        CHECK(RCharClassDigits(8, 'a') == 1 && RCharClassDigits(0x1d, 'a') == 2 && RCharClassDigits(4, 'a') == 3 &&
              RCharClassDigits(0x7f, 'a') == 3);
        CHECK(RCharClassDigits(0x141, '7') == 0 && RCharClassDigits(0x141, 'x') == 5 &&
              RCharClassDigits(0x141, 0x3b1) == 5 && RCharClassDigits(0x141, 5) == 6 &&
              RCharClassDigits(0x141, 9) == 5);
        CHECK(RCharClassWord(0x141, 'x') == 0 && RCharClassWord(0x141, ' ') == 5 && RCharClassWord(0x141, '(') == 5 &&
              RCharClassWord(0x141, '7') == 0 && RCharClassWord(0x141, 0x7f) == 6 && RCharClassWord(0x141, 13) == 0);
        const uint8_t img[24] = {0,   0,   0,   0,   0, 0, 0, 0, 0,   0,   0,   0,
                                 'T', 'a', 'g', '1', 0, 0, 0, 0, 'S', 'N', 'D', ' '};
        CHECK(RFindTag(img, 24, 0x54616731) == 12 && RFindTag(img, 24, 0x534e4420) == 20 &&
              RFindTag(img, 24, 0x41424344) == 0 && RFindTag(img, 20, 0x534e4420) == 0);
        char num[16];
        RUtoa(0, num);
        CHECK(strcmp(num, "0") == 0);
        RUtoa(7, num);
        CHECK(strcmp(num, "7") == 0);
        RUtoa(12045, num);
        CHECK(strcmp(num, "12045") == 0);
        short tbl[5] = {0, 3, 0, 0, 9}, idx[6];
        CHECK(RNonZeroIndices(tbl, 5, idx) == 2 && idx[0] == 2 && idx[1] == 5 && idx[2] == 0);
        RAudioFormat pf = {44100.0, 0x6c70636d, 1, 8, 1, 8, 2, 32}; // float, interleaved stereo
        CHECK(RAudioIsPlainFloat32(&pf, 1));
        CHECK(!RAudioIsPlainFloat32(&pf, 0));
        pf.flags = 1 | 0x20;
        pf.bytesPerFrame = pf.bytesPerPacket = 4;
        CHECK(RAudioIsPlainFloat32(&pf, 0));
        pf.flags |= 2;
        CHECK(!RAudioIsPlainFloat32(&pf, 0));
    }
    { // rectangle equality, hit test, palette copy
        short a[4] = {0, 0, 10, 10}, b[4] = {0, 0, 10, 10}, e1[4] = {5, 5, 5, 9}, e2[4] = {0, 0, 0, 0};
        CHECK(RRectsEqual(a, b) && RRectsEqual(e1, e2) && !RRectsEqual(a, e2));
        b[3] = 11;
        CHECK(!RRectsEqual(a, b));
        short f[4] = {0, 0, 10, 10}, s[4] = {20, 20, 30, 30};
        CHECK(RHitTwoRects(f, s, (5 << 16) | 5) == 0x3a9 && RHitTwoRects(f, s, (25 << 16) | 25) == 0x3aa &&
              RHitTwoRects(f, s, (15 << 16) | 15) == 0xffff && RHitTwoRects(f, f, (5 << 16) | 5) == 0x3a9);
        uint16_t pal[256];
        for (int i = 0; i < 256; i++)
            pal[i] = (uint16_t)(0x1000 + i);
        uint16_t dst[8] = {1, 1, 1, 1, 1, 1, 1, 1};
        uint8_t src[4] = {0, 5, 7, 0};
        RCopyRowsPalette16(dst, src, 8, 2, 2, 2, pal);
        CHECK(dst[0] == 1 && dst[1] == 0x1005 && dst[4] == 0x1007 && dst[5] == 1);
    }
    {
        const uint8_t bytes[] = {0x90, 0x7D, 0xC0};
        RBitReader r = {bytes, 3, bytes, 0, 0, 0, 0};
        int16_t m[8] = {0};
        CHECK(RBitReadMatrix(&r, m, 0) == 0);
        CHECK(m[0] == 1 && m[1] == -1 && m[2] == 7 && m[3] == 0x100 && m[4] == 0 && m[7] == 0);
        r = (RBitReader){bytes, 3, bytes, 0, 0, 0, 0};
        int16_t m4[8] = {0};
        CHECK(RBitReadMatrix(&r, m4, 1) == 0 && m4[0] == 1 && m4[1] == -1 && m4[2] == 7 && m4[3] == 0);
        const uint8_t none[] = {0x00, 0x00};
        r = (RBitReader){none, 2, none, 0, 0, 0, 0};
        CHECK(RBitReadMatrix(&r, m, 0) == 0 && m[0] == 0x100 && m[3] == 0x100 && m[4] == 0);
        const uint8_t shortb[] = {0x90};
        r = (RBitReader){shortb, 1, shortb, 0, 0, 0, 0};
        CHECK(RBitReadMatrix(&r, m, 0) == 2);
        int32_t sv = 0;
        const uint8_t sb[] = {0xC0};
        r = (RBitReader){sb, 1, sb, 0, 0, 0, 0};
        CHECK(RBitReadSigned(&r, &sv, 3) == 0 && sv == -2);
    }
    {
        typedef struct {
            uint32_t tag;
            float v[4];
            unsigned size;
        } Edge;
        static Edge e;
        unsigned (*cb)(uint32_t, const float *, unsigned, void *) = edgeCapture;
        /* flags 0x10 | 1 -> width 3; bits: 0 (general=0) 1 (vertical) 110 (-2) */
        const uint8_t a[] = {0x70};
        RBitReader r = {a, 1, a, 0, 0, 0, 0};
        CHECK(RReadEdge(&r, 0x11, cb, &e) == 77 && e.tag == 0x6c696e65 && e.size == 8 && e.v[0] == 0 && e.v[1] == -2);
        /* general: 1, x = 011 (3), y = 101 (-3): 1 011 101 0 */
        const uint8_t g[] = {0xBA};
        r = (RBitReader){g, 1, g, 0, 0, 0, 0};
        CHECK(RReadEdge(&r, 0x11, cb, &e) == 77 && e.v[0] == 3 && e.v[1] == -3);
        /* curve, width 2: 01 10 11 00 -> 1, -2, -1, 0 */
        const uint8_t c[] = {0x6C};
        r = (RBitReader){c, 1, c, 0, 0, 0, 0};
        CHECK(RReadEdge(&r, 0x0, cb, &e) == 77 && e.tag == 0x63757276 && e.size == 16 && e.v[0] == 1 && e.v[1] == -2 &&
              e.v[2] == -1 && e.v[3] == 0);
        r = (RBitReader){c, 1, c, 0, 0, 0, 0};
        CHECK(RReadEdge(&r, 0x7, cb, &e) == 2);
    }
    printf(fails ? "%d failed\n" : "all passed\n", fails);
    return fails != 0;
}
