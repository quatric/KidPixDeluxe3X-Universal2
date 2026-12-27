#include "../src/Engine/RLeaf170.h"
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
static uint8_t M[0x4000];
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
static uint32_t img = 5, len;
static int saved, restored, nsuper, nclip;
static float clipv[4];
static uint32_t msgf(uint32_t r, const char *s, uint32_t a, uint32_t b)
{
    if (!strcmp(s, "menuItem")) return 0x40;
    if (!strcmp(s, "image")) return img;
    if (!strcmp(s, "title")) return 0x50;
    if (!strcmp(s, "length")) return len;
    if (!strcmp(s, "saveGraphicsState")) saved++;
    if (!strcmp(s, "restoreGraphicsState")) restored++;
    return 0;
}
static uint32_t stretf(A8)
{
    float v[4] = {1, 2, 30, 40};
    memcpy(M + a, v, 16);
    return 0;
}
static uint32_t clipf(A8)
{
    memcpy(&clipv[0], &a, 4);
    memcpy(&clipv[1], &b, 4);
    memcpy(&clipv[2], &c, 4);
    memcpy(&clipv[3], &d, 4);
    nclip++;
    return 0;
}
static uint32_t superf(A8)
{
    nsuper++;
    return 0;
}
static uint32_t loadv, nload;
static uint32_t loadf(A8)
{
    nload++;
    return loadv;
}
static uint32_t copyf(A8)
{
    return a + 1;
}
static uint32_t emptyf(A8)
{
    return 0xe;
}

int main(void)
{
    uint32_t f[4] = {1, 2, 3, 4};
    RPopUpCellDrawImage(&G, 0x10, f, 0x20, 0x100, msgf, stretf, clipf, superf);
    CHECK(saved == 1 && restored == 1 && nsuper == 1 && nclip == 1 && clipv[0] == 1 && clipv[1] == 5 &&
          clipv[2] == 30 && clipv[3] == 33);
    len = 3;
    nclip = 0;
    RPopUpCellDrawImage(&G, 0x10, f, 0x20, 0x100, msgf, stretf, clipf, superf);
    CHECK(nsuper == 2 && nclip == 0 && saved == 1);
    len = 0;
    img = 0;
    RPopUpCellDrawImage(&G, 0x10, f, 0x20, 0x100, msgf, stretf, clipf, superf);
    CHECK(nsuper == 3 && nclip == 0);
    loadv = 0x70;
    CHECK(RLoadStampCategories(&G, 0x200, 0x18, loadf, copyf, emptyf) == 0x71 && nload == 1);
    CHECK(RLoadStampCategories(&G, 0x200, 0x18, loadf, copyf, emptyf) == 0x71 && nload == 1);
    loadv = 0;
    CHECK(RLoadStampCategories(&G, 0x300, 0x18, loadf, copyf, emptyf) == 0xe && r32(0x318) == 0xe);
    return fails != 0 ? 1 : (printf("rleaf170 OK\n"), 0);
}
