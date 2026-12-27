#include "RMsAdpcm.h"

const int32_t RMsAdpcmCoef2[7] = {0, -256, 0, 64, 0, -208, -232};
const int32_t RMsAdpcmCoef1[7] = {256, 512, 0, 192, 240, 460, 392};
const int32_t RMsAdpcmAdapt[16] = {230, 230, 230, 230, 307, 409, 512, 614, 768, 614, 512, 409, 307, 230, 230, 230};

static void put16be(uint8_t *p, uint16_t v)
{
    p[0] = (uint8_t)(v >> 8);
    p[1] = (uint8_t)v;
}
static uint16_t raw16(const uint8_t *p)
{
    return (uint16_t)(p[0] | p[1] << 8);
} /* the original swaps twice */

/* One sample: returns the new sample and updates the adaptive step. */
static int16_t step(unsigned nib, uint16_t *delta, int16_t s1, int16_t s2, int idx)
{
    int d = (int16_t)*delta;
    int16_t nd = (int16_t)((uint32_t)(d * RMsAdpcmAdapt[nib]) >> 8);
    *delta = nd > 15 ? (uint16_t)nd : 0x10;
    int v = (int)nib;
    if (nib & 8) v -= 16;
    int p = v * d + ((s2 * RMsAdpcmCoef2[idx] + s1 * RMsAdpcmCoef1[idx]) >> 8);
    if (p >= 0x8000)
        p = 0x7fff;
    else if (p < -0x8000)
        p = -0x8000;
    return (int16_t)p;
}

void RMsAdpcmDecode(const uint8_t *src, uint32_t *inputBytes, uint8_t *dst, int channels, uint32_t blockBytes,
                    uint32_t samplesPerBlock)
{
    uint32_t total = *inputBytes;
    uint32_t out = 0;
    uint32_t blocks = total / blockBytes + 1 - (total % blockBytes == 0);
    int highFirst = 1;
    for (uint32_t b = 0; b != blocks; b++) {
        int16_t s1L, s2L, s1R = 0, s2R = 0;
        uint16_t dL, dR = 0;
        int idxL, idxR = 0;
        if (channels == 1) {
            idxL = (int8_t)src[0];
            dL = raw16(src + 1);
            s1L = (int16_t)(src[3] | src[4] << 8);
            s2L = (int16_t)(src[5] | src[6] << 8);
            src += 7;
            put16be(dst, (uint16_t)s2L);
            put16be(dst + 2, (uint16_t)s1L);
            dst += 4;
            out += 4;
        } else {
            idxL = (int8_t)src[0];
            idxR = (int8_t)src[1];
            dL = raw16(src + 2);
            dR = raw16(src + 4);
            s1L = (int16_t)(src[6] | src[7] << 8);
            s1R = (int16_t)(src[8] | src[9] << 8);
            s2L = (int16_t)(src[10] | src[11] << 8);
            s2R = (int16_t)(src[12] | src[13] << 8);
            src += 14;
            put16be(dst, (uint16_t)s2L);
            put16be(dst + 2, (uint16_t)s2R);
            put16be(dst + 4, (uint16_t)s1L);
            put16be(dst + 6, (uint16_t)s1R);
            dst += 8;
            out += 8;
        }
        for (uint32_t n = 2; n < samplesPerBlock; n++) {
            if (channels == 1) {
                unsigned nib;
                if (highFirst) {
                    nib = (unsigned)(*src >> 4);
                    highFirst = 0;
                } else {
                    nib = (unsigned)(*src & 0xf);
                    src++;
                    highFirst = 1;
                }
                int16_t v = step(nib, &dL, s1L, s2L, idxL);
                s2L = s1L;
                s1L = v;
                put16be(dst, (uint16_t)v);
                dst += 2;
                out += 2;
            } else {
                unsigned nl = (unsigned)(*src >> 4) & 0xf;
                int16_t vl = step(nl, &dL, s1L, s2L, idxL);
                s2L = s1L;
                s1L = vl;
                put16be(dst, (uint16_t)vl);
                dst += 2;
                out += 2;
                unsigned nr = (unsigned)(*src & 0xf);
                src++;
                int16_t vr = step(nr, &dR, s1R, s2R, idxR);
                s2R = s1R;
                s1R = vr;
                put16be(dst, (uint16_t)vr);
                dst += 2;
                out += 2;
            }
        }
    }
    *inputBytes = out;
}
