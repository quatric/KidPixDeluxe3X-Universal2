#include "MHKScript.h"
#include <stdlib.h>
#include <string.h>

static uint16_t be16(const uint8_t *p)
{
    return (uint16_t)(p[0] << 8 | p[1]);
}
static uint32_t be32(const uint8_t *p)
{
    return (uint32_t)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3];
}

MHKScript *MHKScriptCreate(const uint8_t *data, size_t length)
{
    size_t words = length / 2;
    if (words < 14) return NULL;
    MHKScript *s = calloc(1, sizeof(*s));
    s->celSet = be16(data + 2);
    s->left = (int16_t)be16(data + 16);
    s->top = (int16_t)be16(data + 18);
    s->right = (int16_t)be16(data + 20);
    s->bottom = (int16_t)be16(data + 22);
    s->commands = calloc(words, sizeof(MHKScriptCommand));
    s->cels = calloc(words, sizeof(MHKScriptCel));
    s->args = calloc(words, sizeof(uint16_t));
    uint32_t celCount = 0, argCount = 0;
    size_t i = 13;
    while (i < words) {
        unsigned word = be16(data + i * 2), op = word >> 8, n = word & 0xff;
        MHKScriptCommand *c = &s->commands[s->commandCount];
        if (op == 0) break;
        c->op = (uint8_t)op;
        if (op == MHKScriptCommandCels) {
            if (i + 1 + 3 * (size_t)n > words) break;
            c->firstItem = celCount;
            c->itemCount = n;
            for (unsigned k = 0; k < n; k++, celCount++) {
                const uint8_t *e = data + (i + 1 + 3 * k) * 2;
                s->cels[celCount].cel = be16(e) & 0x7fff;
                s->cels[celCount].x = (int16_t)be16(e + 2);
                s->cels[celCount].y = (int16_t)be16(e + 4);
            }
            i += 1 + 3 * (size_t)n;
        } else if (op == MHKScriptCommandFrame) {
            i += 1;
        } else {
            size_t count = n / 2;
            if (count < 1) count = 1;
            c->wordCount = (uint8_t)(count - 1);
            c->firstItem = argCount;
            c->itemCount = (uint32_t)(count - 1);
            for (size_t k = 1; k < count && i + k < words; k++)
                s->args[argCount++] = be16(data + (i + k) * 2);
            i += count;
        }
        s->commandCount++;
    }
    return s;
}

void MHKScriptFree(MHKScript *s)
{
    if (!s) return;
    free(s->commands);
    free(s->cels);
    free(s->args);
    free(s);
}

static const int stepTable[89] = {
    7,    8,     9,     10,    11,    12,    13,    14,    16,    17,    19,    21,    23,    25,   28,
    31,   34,    37,    41,    45,    50,    55,    60,    66,    73,    80,    88,    97,    107,  118,
    130,  143,   157,   173,   190,   209,   230,   253,   279,   307,   337,   371,   408,   449,  494,
    544,  598,   658,   724,   796,   876,   963,   1060,  1166,  1282,  1411,  1552,  1707,  1878, 2066,
    2272, 2499,  2749,  3024,  3327,  3660,  4026,  4428,  4871,  5358,  5894,  6484,  7132,  7845, 8630,
    9493, 10442, 11487, 12635, 13899, 15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794, 32767};
static const int indexTable[8] = {-1, -1, -1, -1, 2, 4, 6, 8};

// A tWAV is a Mohawk WAVE: a "Data" chunk of u16 rate, u32 sample count, u8
// bits, u8 channels, u16 encoding (0 PCM, 1 IMA ADPCM) and 28 bytes in all,
// then the samples, big endian. Stereo is averaged down to mono.
size_t MHKSoundDecode(const uint8_t *data, size_t length, int16_t **samples, unsigned *rate)
{
    *samples = NULL;
    const uint8_t *chunk = memmem(data, length, "Data", 4);
    if (!chunk || (size_t)(chunk - data) + 8 + 28 > length) return 0;
    const uint8_t *header = chunk + 8;
    unsigned sampleRate = be16(header);
    size_t count = be32(header + 2);
    unsigned bits = header[6], channels = header[7], encoding = be16(header + 8);
    const uint8_t *body = header + 28;
    size_t bodyLength = length - (size_t)(body - data);
    size_t total = count * channels;
    if (!channels || channels > 2 || total > 1u << 28) return 0;
    int16_t *pcm = calloc(total ? total : 1, sizeof(int16_t));
    if (encoding == 0) {
        for (size_t i = 0; i < total; i++) {
            if (bits == 8)
                pcm[i] = i < bodyLength ? (int16_t)((body[i] - 128) << 8) : 0;
            else
                pcm[i] = i * 2 + 1 < bodyLength ? (int16_t)be16(body + i * 2) : 0;
        }
    } else if (encoding == 1) {
        // IMA ADPCM, high nibble first; a stereo sound alternates the channels nibble by nibble (the high one left, the
        // low one right), each with its own predictor and step (one shared state turned the stereo music of the Sounds
        // libraries to noise)
        int predictor[2] = {0, 0}, index[2] = {0, 0};
        size_t out = 0;
        for (size_t b = 0; b < bodyLength && out < total; b++)
            for (int half = 0; half < 2 && out < total; half++) {
                unsigned nibble = half == 0 ? body[b] >> 4 : body[b] & 15;
                int c = channels == 2 ? half : 0;
                int step = stepTable[index[c]];
                int diff = step >> 3;
                if (nibble & 1) diff += step >> 2;
                if (nibble & 2) diff += step >> 1;
                if (nibble & 4) diff += step;
                predictor[c] += (nibble & 8) ? -diff : diff;
                if (predictor[c] > 32767) predictor[c] = 32767;
                if (predictor[c] < -32768) predictor[c] = -32768;
                index[c] += indexTable[nibble & 7];
                if (index[c] < 0) index[c] = 0;
                if (index[c] > 88) index[c] = 88;
                pcm[out++] = (int16_t)predictor[c];
            }
        // Some files hold slightly fewer samples than their header declares.
        total = out;
    } else {
        free(pcm);
        return 0;
    }
    if (channels == 2) {
        for (size_t i = 0; i + 1 < total; i += 2)
            pcm[i / 2] = (int16_t)((pcm[i] + pcm[i + 1]) >> 1);
        total /= 2;
    }
    *samples = pcm;
    if (rate) *rate = sampleRate;
    return total;
}
