#include "../src/Engine/RLeaf195.h"
#include <stdio.h>
#include <string.h>
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
static uint8_t M[0x8000];
static uint32_t r32(uint32_t a)
{
    uint32_t v;
    memcpy(&v, M + a, 4);
    return v;
}
static int16_t r16(uint32_t a)
{
    int16_t v;
    memcpy(&v, M + a, 2);
    return v;
}
static void w32(uint32_t a, uint32_t v)
{
    memcpy(M + a, &v, 4);
}
static void w16(uint32_t a, int16_t v)
{
    memcpy(M + a, &v, 2);
}
static void wb(uint32_t a, uint8_t v)
{
    M[a] = v;
}
static const RGuest70 G = {r32, r16, w32, w16, wb};
#define A8 uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h
/* in-memory byte stream: slot 8 size, 0xc load, 0x10 flush */
static uint8_t stream[16];
static uint32_t streamSize = 4, nflush, nload;
static uint32_t vc(uint32_t s, uint32_t sl, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    if (sl == 8) {
        w32(a, streamSize);
        return 0;
    }
    if (sl == 0xc) {
        nload++;
        M[c] = stream[a];
        return 0;
    }
    if (sl == 0x10) {
        nflush++;
        if (b == 1) stream[a] = M[c];
        return 0;
    }
    return 0;
}
static double rf(uint32_t a, uint32_t b)
{
    return 0.5;
}
static char log_[512];
static uint32_t nums[8], nn;
static int nend;
static void putsf(uint32_t o, const char *t)
{
    strcat(log_, t);
    strcat(log_, "|");
}
static void putn(uint32_t o, uint32_t v)
{
    nums[nn++] = v;
}
static uint32_t colf(A8)
{
    strcat(log_, "C|");
    return 0;
}
static uint32_t endf(A8)
{
    nend++;
    return 0;
}
static uint32_t baseR;
static uint32_t basef(A8)
{
    return baseR;
}
static uint32_t mallocf(A8)
{
    return 0x6000;
}
static uint32_t ucR;
static uint32_t ucf(A8)
{
    return ucR;
}
static uint32_t nfree;
static uint32_t freef(A8)
{
    nfree++;
    return 0;
}

int main(void)
{
    /* bit writer on a fresh object w at 0x100: write 4 bits 0xA then 8 bits 0x5C */
    uint32_t w = 0x100;
    w32(w + 8, 0);
    w32(w + 0xc, 0);
    w32(w + 0x10, 0);
    w16(w + 0x14, 0);
    wb(w + 0x16, 0);
    CHECK(RPutBits(&G, w, 4, 0xA, 0x200, vc) == 0 && M[w + 0x16] == 0xA0 && r32(w + 0xc) == 4);
    CHECK(RPutBits(&G, w, 8, 0x5C, 0x200, vc) == 0);
    /* second call splits: top 4 bits (0x5) fill the low nibble of byte 0, then a new byte index 1 */
    CHECK(r32(w + 8) == 1 && r32(w + 0xc) == 4 && nflush >= 1 && stream[0] == 0xA5);
    /* scaling */
    w32(0x300, 1);
    w32(0x304, 2);
    w32(0x308, 32);
    w32(0x30c, 0x400);
    float v[8] = {1, 2, 3, 4, 5, 6, 7, 8};
    memcpy(M + 0x400, v, 32);
    RScaleChannelBuffers(&G, 0x300, 0, 0, rf);
    float o[8];
    memcpy(o, M + 0x400, 32);
    CHECK(o[0] == 0.5f && o[3] == 2.0f && o[4] == 2.5f && o[7] == 4.0f);
    /* gradient printer: linear with 2 stops, ratio byte first */
    M[0x500] = 0x10;
    w32(0x508, 0x600);
    M[0x600 + 0x18] = 2;
    M[0x600 + 0x19] = 10;
    M[0x600 + 0x19 + 5] = 20;
    RPrintGradient(&G, 0x500, 1, "t", putsf, putn, colf, endf);
    CHECK(strcmp(log_, "t|{|linear gradient| =|t|\t{ratio = |, color = |C|}|t|\t{ratio = |, color = |C|}|t|}|") == 0 &&
          nums[0] == 10 && nums[1] == 20 && nend == 4);
    log_[0] = 0;
    nend = 0;
    M[0x500] = 0;
    RPrintGradient(&G, 0x500, 1, 0, putsf, putn, colf, endf);
    CHECK(strcmp(log_, "|{solid color = |C|}|") == 0 && nend == 0);
    log_[0] = 0;
    M[0x500] = 0x41;
    RPrintGradient(&G, 0x500, 1, "x", putsf, putn, colf, endf);
    CHECK(strcmp(log_, "x|{|clipped bitmap| = {}}|") == 0 && nend == 1);
    log_[0] = 0;
    M[0x500] = 0x30;
    RPrintGradient(&G, 0x500, 1, 0, putsf, putn, colf, endf);
    CHECK(strcmp(log_, "|") == 0);
    /* indexed bitmap: record at 0x700 (hdr); p1 at 0x800 with word +0x28 -> 0x900 holding hdr pointer at word 0 */
    w32(0x800 + 0x28, 0x900);
    w32(0x900, 0x700);
    w32(0x904, 0x780);
    M[0x700] = 4;
    w16(0x701, 16);
    w16(0x703, 8);
    w16(0x705, 9);
    CHECK(RDecodeIndexedBitmap(&G, 0x800, 0, 0, 0xa00, basef, mallocf, ucf, freef) == 0);
    CHECK(M[0x82c] == 16 && r32(0x830) == 10 && r16(0x908) == 16 && r32(0x90c) == 32 && r32(0x834) == 0x6000 &&
          r32(0xa00) == 8 * 32 + 30);
    ucR = 1;
    CHECK(RDecodeIndexedBitmap(&G, 0x800, 0, 0, 0xa00, basef, mallocf, ucf, freef) == 1 && nfree == 1);
    M[0x700] = 7;
    CHECK(RDecodeIndexedBitmap(&G, 0x800, 0, 0, 0xa00, basef, mallocf, ucf, freef) == 1);
    baseR = 5;
    CHECK(RDecodeIndexedBitmap(&G, 0x800, 0, 0, 0xa00, basef, mallocf, ucf, freef) == 5);
    return fails != 0 ? 1 : (printf("rleaf195 OK\n"), 0);
}
