#include "RIma.h"

const int16_t RImaStepTable[RImaSteps] = {
    7,    8,     9,     10,    11,    12,    13,    14,    16,    17,    19,    21,    23,    25,   28,
    31,   34,    37,    41,    45,    50,    55,    60,    66,    73,    80,    88,    97,    107,  118,
    130,  143,   157,   173,   190,   209,   230,   253,   279,   307,   337,   371,   408,   449,  494,
    544,  598,   658,   724,   796,   876,   963,   1060,  1166,  1282,  1411,  1552,  1707,  1878, 2066,
    2272, 2499,  2749,  3024,  3327,  3660,  4026,  4428,  4871,  5358,  5894,  6484,  7132,  7845, 8630,
    9493, 10442, 11487, 12635, 13899, 15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794, 32767};

const int16_t RImaIndexAdjust[16] = {-1, -1, -1, -1, 2, 4, 6, 8, -1, -1, -1, -1, 2, 4, 6, 8};

void RImaBuildDiffTable(int32_t diff[RImaSteps * 16])
{
    for (int s = 0; s < RImaSteps; s++) {
        int16_t step = RImaStepTable[s];
        for (unsigned n = 0; n < 16; n++) {
            int d = 0;
            if (n & 4) d = step;
            if (n & 2) d += step >> 1;
            if (n & 1) d += step >> 2;
            d += step >> 3;
            if (n & 8) d = -d;
            diff[s * 16 + n] = d;
        }
    }
}

size_t RImaDecode(int16_t *dst, int dstStrideBytes, const uint8_t *src, int count, int oneNibblePerByte,
                  uint8_t *highFirst, RImaState *state, const int32_t diff[RImaSteps * 16])
{
    const uint8_t *start = src;
    int pred = state->predictor;
    unsigned index = state->index;
    uint8_t mode = *highFirst;
    for (int i = 0; i < count; i++) {
        unsigned nib;
        if (oneNibblePerByte) {
            nib = mode == 0xF0 ? (unsigned)(*src >> 4) : (unsigned)(*src & 0xf);
            src++;
        } else if (mode == 0xF0) {
            nib = (unsigned)(*src >> 4);
            mode = 0x0F;
        } else {
            nib = (unsigned)(*src & 0xf);
            src++;
            mode = 0xF0;
        }
        pred += diff[index * 16 + nib];
        if (pred < -32768) pred = -32768;
        if (pred > 32767) pred = 32767;
        *dst = (int16_t)pred;
        dst = (int16_t *)((uint8_t *)dst + dstStrideBytes);
        int ni = (int)RImaIndexAdjust[nib] + (int)index;
        if (ni > 88) ni = 88;
        if (ni < 0) ni = 0;
        index = (unsigned)ni;
    }
    *highFirst = mode;
    state->predictor = (int16_t)pred;
    state->index = (uint16_t)index;
    return (size_t)(src - start);
}
