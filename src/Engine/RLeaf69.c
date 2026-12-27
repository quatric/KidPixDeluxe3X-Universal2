#include "RLeaf69.h"
#include <string.h>

static uint32_t rd32(const uint8_t *o, size_t off)
{
    uint32_t v;
    memcpy(&v, o + off, 4);
    return v;
}
static void wr32(uint8_t *o, size_t off, uint32_t v)
{
    memcpy(o + off, &v, 4);
}
static int16_t rd16(const uint8_t *o, size_t off)
{
    int16_t v;
    memcpy(&v, o + off, 2);
    return v;
}
static void wr16(uint8_t *o, size_t off, int16_t v)
{
    memcpy(o + off, &v, 2);
}

void RBuildCodeRecord(uint8_t rec[0x28], uint32_t code)
{
    memset(rec, 0, 0x28);
    wr16(rec, 4, (int16_t)0xffff);
    wr32(rec, 8, code);
    wr32(rec, 0x24, code);
}

const RCodeSender2 kRCodeSenders2[] = {
    {0x000e3df4, 0xf3, 0, 0x70}, {0x000e3e84, 0xf2, 0, 0x70},     {0x000e3f14, 0xf1, 0, 0x70},
    {0x000e3fa4, 0xf0, 0, 0x70}, {0x000cd130, 0xdfa, 0x4c, 0x38},
};
const unsigned kRCodeSender2Count = sizeof kRCodeSenders2 / sizeof kRCodeSenders2[0];

uint32_t RCodeFromFlag(int16_t flag)
{
    return 0x5b1u - (flag == 0);
}

void RFlagFromWordCall(uint8_t *obj, void (*call)(void))
{
    wr16(obj, 0x58, rd16(obj, 0x54) != 0);
    wr16(obj, 0x56, 0);
    call();
}

void RStorePointCall(uint8_t *obj, const int16_t pt[2], void (*call)(void))
{
    wr16(obj, 0x6c, pt[0]);
    wr16(obj, 0x6e, pt[1]);
    call();
}

void RStorePairCall(uint8_t *obj, const uint32_t pt[2],
                    void (*call)(const uint8_t *, uint32_t, const uint8_t *, int16_t))
{
    wr32(obj, 0x1ac, pt[0]);
    wr32(obj, 0x1b0, pt[1]);
    call(obj, rd32(obj, 0x198), obj + 0x1ac, rd16(obj, 0x50));
}

void RStorePackedCall(uint8_t *obj, uint32_t pt, uint32_t extra, void (*call)(int, int, uint32_t))
{
    int16_t v = (int16_t)pt, h = (int16_t)(pt >> 16);
    call(v, h, extra);
    wr16(obj, 0x20, v);
    wr16(obj, 0x22, h);
}

void RInitRecordAbc(uint8_t *rec, uint32_t a, uint32_t b, uint64_t c, void (*init)(uint8_t *))
{
    wr32(rec, 0, a);
    wr32(rec, 4, b);
    memcpy(rec + 8, &c, 8);
    wr32(rec, 0x10, 0);
    wr32(rec, 0x14, 0);
    wr32(rec, 0x18, 0);
    wr32(rec, 0x20, 0);
    wr32(rec, 0x24, 0);
    init(rec + 0x28);
}

void RStoreMadeWord(uint8_t *obj, uint32_t a, uint32_t (*make)(uint8_t *, int, uint32_t))
{
    wr32(obj, 0x7c, make(obj, 0x59e, a));
}

uint32_t RTableWord(const uint8_t *obj, uint32_t idx, uint32_t (*rd)(uint32_t))
{
    return rd(rd32(obj, 0x50) + idx * 4);
}

void RStoreSwapped16(uint8_t *dst, uint16_t v)
{
    uint16_t s = (uint16_t)((v << 8) | (v >> 8));
    memcpy(dst + 0x28, &s, 2);
}
