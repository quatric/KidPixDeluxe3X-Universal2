#include "RLeaf53.h"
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

static const struct {
    uint32_t addr;
    const char *name;
} kNames[] = {
    {0x0011c0ea, "RChooseFileDialogWindow"},
    {0x001a0dee, "VideoRecordingWindow"},
    {0x001a6e17, "YouTubePublishWindow"},
    {0x001b06ca, "MovieFrameWindow"},
    {0x001b93fb, "SlideShowControlsWindow"},
    {0x001bcad1, "KPXPrefPanelNib"},
    {0x001c0de3, "RPreferencesDrawingPage"},
    {0x001c0ded, "RPreferencesGeneralPage"},
    {0x001c16e6, "RPreferencesHelpPage"},
    {0x001c1ab0, "RPreferencesSlideShowPage"},
    {0x001c1c97, "RPreferencesUpdatePage"},
    {0x001e08ed, "ExportAccessoryView"},
    {0x001e1509, "ImportFromGarageBandAccessoryView"},
    {0x001e17d0, "ImportGraphicAccessoryView"},
    {0x001e262a, "ImportSoundAccessoryView"},
    {0x001e2c18, "SaveAsTemplateAccesseryView"},
};

const char *RNameFor(uint32_t addr)
{
    for (size_t i = 0; i < sizeof kNames / sizeof kNames[0]; i++)
        if (kNames[i].addr == addr) return kNames[i].name;
    return NULL;
}

int RWord78IsTwo(const uint8_t *obj)
{
    return rd32(obj, 0x78) == 2;
}
int RByteDIsZero(const uint8_t *obj)
{
    return obj[0xd] == 0;
}
uint32_t RByteDErr(const uint8_t *obj)
{
    return obj[0xd] == 0 ? 0xffffd59fu : 0;
}
int RBit0At60(const uint8_t *obj)
{
    return obj[0x60] & 1;
}
int RMaskedEquals54(const uint8_t *obj, uint16_t mask)
{
    return ((uint16_t)rd16(obj, 0x54) & mask) == mask;
}
int RWordCcSet(const uint8_t *obj)
{
    return rd32(obj, 0xcc) != 0xffffffffu;
}
int RFirstEqualsSecond(const double *p)
{
    return p[0] == p[1];
}
int RSecondEqualsFourth(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    (void)a;
    (void)c;
    return b == d;
}
int RSecondNonZero(uint32_t a, uint32_t b)
{
    (void)a;
    return b != 0;
}
int RTopBitClear4(const uint8_t *obj)
{
    return (int)((rd32(obj, 4) >> 31) ^ 1);
}
uint32_t RShortCErr(const uint8_t *obj)
{
    return rd16(obj, 0xc) == 0 ? 0x2a75u : 0;
}
int32_t RMul(double a, int32_t b)
{
    return (int32_t)a * b;
}
uint32_t RWordMinus4(const uint32_t *p)
{
    return *p - 4;
}
uint32_t RWordPlus8(const uint32_t *p)
{
    return *p + 8;
}
uint32_t RDiffDiv24(const uint32_t *a, const uint32_t *b)
{
    return (*a - *b) * 0xaaaaaaabu;
}
uint16_t RByteSwapDeref(uint16_t v)
{
    return (uint16_t)(v << 8 | v >> 8);
}
int RRatio16(int a, int b)
{
    return (int)(((double)a / (double)b) * 65536.0);
}
void RDecWord4(uint8_t *obj)
{
    wr32(obj, 4, rd32(obj, 4) - 1);
}
void RStoreDivPlus(uint8_t *obj, int32_t d, int32_t v)
{
    wr32(obj, 0x30, (uint32_t)((int32_t)(0x3e80000 / (int64_t)d) + v));
}

void RZeroTenThen(uint32_t *words, uint32_t p, void (*init)(uint32_t *words, uint32_t p))
{
    memset(words, 0, 10 * sizeof *words);
    init(words, p);
}

void RStoreAligned16(uint8_t *obj, uint32_t v, void (*call)(void))
{
    wr32(obj, 0xc, (v + 0xf) & 0xfffffff0u);
    call();
}

void RCopyTenToThen(uint8_t *obj, const uint32_t *src, void (*call)(void))
{
    memcpy(obj + 0x68, src, 10 * sizeof *src);
    call();
}

void RSetByte10Then(uint8_t *obj, uint8_t v, void (*call)(void))
{
    obj[0x10] = v;
    call();
}

void RResetShortsAde0(uint8_t *obj)
{
    wr16(obj, 0x22, rd16(obj, 0xd4) != 0);
    wr16(obj, 0xe2, 0);
    wr16(obj, 0xe0, 0);
    wr16(obj, 0x24, 0);
}

void RBracketedCount(uint8_t *obj, void (*fn)(uint32_t a, uint32_t b, uint32_t c, uint32_t d), uint32_t a,
                     const uint8_t *blk, uint32_t d)
{
    wr16(obj, 0x2c, (int16_t)(rd16(obj, 0x2c) + 1));
    fn(a, rd32(blk, 4), rd32(blk, 8), d);
    wr16(obj, 0x2c, (int16_t)(rd16(obj, 0x2c) - 1));
}
