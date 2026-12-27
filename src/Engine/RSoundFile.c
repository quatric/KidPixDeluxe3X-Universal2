#include "RSoundFile.h"

static uint32_t be32(const uint8_t *p)
{
    return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3];
}
static uint32_t le32(const uint8_t *p)
{
    return (uint32_t)p[3] << 24 | (uint32_t)p[2] << 16 | (uint32_t)p[1] << 8 | p[0];
}
static uint16_t be16(const uint8_t *p)
{
    return (uint16_t)(p[0] << 8 | p[1]);
}
static uint16_t le16(const uint8_t *p)
{
    return (uint16_t)(p[1] << 8 | p[0]);
}

uint32_t RSoundFindChunk(const uint8_t *b, uint32_t length, uint32_t id)
{
    uint32_t found = 0;
    uint32_t i = 0xc;
    int done = 0;
    while (i < length - 3u && !done) {
        if ((uint8_t)(id >> 24) == b[i] && (uint8_t)(id >> 16) == b[i + 1] && (uint8_t)(id >> 8) == b[i + 2] &&
            (uint8_t)id == b[i + 3]) {
            done = 1;
            found = i;
        } else
            i++;
    }
    return found;
}

int RWavValidate(const uint8_t *b, uint32_t length, RSoundFileGlobals *g)
{
    static const uint32_t optional[] = {0x736d706c, 0x66616374, 0x63756520, 0x706c7374, 0x6c697374,
                                        0x4c495354, 0x6c61626c, 0x6c747874, 0x6e6f7465, 0x696e7374};
    uint32_t fmt = RSoundFindChunk(b, length, 0x666d7420);
    if (fmt == 0) return 9;
    const uint8_t *f = b + fmt;
    uint32_t remaining = (be32(b + 4) - 0xc) - be32(f + 4);
    uint16_t tag = le16(f + 8);
    uint16_t bits = be16(f + 0x16);
    if (tag == 1)
        g->notSixteenBit = bits != 0x10;
    else if (tag != 2)
        return 0xb;
    for (unsigned i = 0; i < sizeof optional / sizeof optional[0]; i++) {
        uint32_t o = RSoundFindChunk(b, length, optional[i]);
        if (o) remaining = (remaining - 8) - be32(b + o + 4);
    }
    uint32_t data = RSoundFindChunk(b, length, 0x64617461);
    if (data == 0) return 10;
    uint32_t dsize = be32(b + data + 4);
    return (remaining - 8 <= dsize) ? 0 : 4;
}

int RAiffValidate(const uint8_t *b, uint32_t length, RSoundFileGlobals *g)
{
    uint32_t comm = RSoundFindChunk(b, length, 0x434f4d4d);
    if (comm == 0) return 2;
    const uint8_t *c = b + comm;
    uint16_t channelsRaw = (uint16_t)(c[8] | c[9] << 8);
    uint32_t framesRaw = le32(c + 10);
    uint16_t bits = be16(c + 0xe);
    g->notSixteenBit = bits != 0x10;
    RSoundFindChunk(b, length, 0x494e5354);
    uint32_t ssnd = RSoundFindChunk(b, length, 0x53534e44);
    if (ssnd == 0) return 3;
    uint32_t size = be32(b + ssnd + 4) - 8;
    int16_t sb = (int16_t)bits;
    uint16_t adj = (uint16_t)(sb < 0 ? bits + 7 : bits);
    uint32_t expected =
        ((framesRaw >> 24 | (framesRaw & 0xff0000) >> 8 | (framesRaw & 0xff00) << 8 | framesRaw << 24)) *
        (uint32_t)(int32_t)(int16_t)(uint16_t)(channelsRaw << 8 | channelsRaw >> 8) *
        (uint32_t)(int32_t)((int16_t)adj >> 3);
    return (expected <= size) ? 0 : 4;
}

int RSoundDecodedSize(const uint8_t *b, uint32_t length, int enabled, uint32_t *outSize, RSoundFileGlobals *g)
{
    if (!enabled) return 0;
    if (b[0] == 'F') {
        uint32_t comm = RSoundFindChunk(b, length, 0x434f4d4d);
        if (comm == 0) {
            *outSize = 0;
            return 2;
        }
        g->channels = (int16_t)be16(b + comm + 8);
        uint32_t frames = be32(b + comm + 10);
        *outSize = (uint32_t)(((int)(int16_t)g->channels * (int)frames) >> 1) + 0x100;
        return 0;
    }
    if (b[0] == 'R') {
        int status = 0;
        uint32_t fmt = RSoundFindChunk(b, length, 0x666d7420);
        int16_t tag = 0, bits = 0;
        uint32_t frames = 0;
        if (fmt == 0) {
            *outSize = 0;
            status = 9;
        } else {
            tag = (int16_t)(b[fmt + 8] | b[fmt + 9] << 8);
            uint16_t ch = (uint16_t)(b[fmt + 10] | b[fmt + 11] << 8);
            bits = (int16_t)(b[fmt + 0x16] | b[fmt + 0x17] << 8);
            g->channels = (int16_t)ch;
            uint32_t fact = RSoundFindChunk(b, length, 0x66616374);
            if (fact == 0) {
                uint32_t data = RSoundFindChunk(b, length, 0x64617461);
                if (data == 0) {
                    *outSize = 0;
                    status = 10;
                } else if (tag == 2)
                    frames = le32(b + data + 4) * 2;
                else {
                    int16_t s3 = bits < 0 ? (int16_t)(bits + 7) : bits;
                    frames = (le32(b + data + 4) / (uint32_t)(int32_t)(int16_t)ch) / (uint32_t)(int32_t)(s3 >> 3);
                }
            } else
                frames = le32(b + fact + 8);
            if (tag == 2)
                *outSize = frames * 2 * (uint32_t)(int32_t)(int16_t)ch;
            else {
                int16_t s4 = bits < 0 ? (int16_t)(bits + 7) : bits;
                *outSize = (uint32_t)((int32_t)(int16_t)ch * (int32_t)frames * (int32_t)(s4 >> 3));
            }
            *outSize += 0x100;
        }
        if (tag == 2) return status;
        *outSize = length + 0x100;
        return status;
    }
    return 0;
}
