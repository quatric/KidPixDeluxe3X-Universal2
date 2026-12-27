#include "../src/Engine/RLeaf200.h"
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
static int nAdd, nAddB, nEnter, nLeave, nFin, nS40, nS44;
/* item id -> item address: id n lives at 0x1000 + n * 0x40; id 9 is missing */
static uint32_t findf(A8)
{
    if (b == 9) {
        w32(d, 0);
        return 0;
    }
    w32(d, 0x1000 + b * 0x40);
    return 1;
}
static uint32_t enterf(A8)
{
    nEnter++;
    return 0;
}
static uint32_t leavef(A8)
{
    nLeave++;
    return 0;
}
static uint32_t addf(A8)
{
    nAdd++;
    return 0;
}
static uint32_t addbf(A8)
{
    nAddB++;
    return 0;
}
static uint32_t finf(A8)
{
    nFin++;
    return 0;
}
static uint32_t vcf(uint32_t s, uint32_t slot, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    if (slot == 0x40) nS40++;
    if (slot == 0x44) nS44++;
    return 0;
}
static char lg[200];
static uint32_t gw, gh;
static uint32_t msgf(uint32_t r, const char *s, uint32_t a, uint32_t b)
{
    strcat(lg, s);
    strcat(lg, ",");
    return strcmp(s, "enclosingScrollView") == 0 ? 0x55 : 0;
}
static void stret(uint32_t sc, uint32_t out)
{
    float f = 50.0f;
    uint32_t v;
    memcpy(&v, &f, 4);
    w32(out + 12, v);
}
static void sup(uint32_t s, uint32_t w, uint32_t h)
{
    gw = w;
    gh = h;
}
static uint32_t fb(float f)
{
    uint32_t v;
    memcpy(&v, &f, 4);
    return v;
}
int main(void)
{
    /* items: ids 1, 2, 3 (last = 3); flag of item 3 is word +0x34 */
    uint32_t self = 0x100;
    w32(self + 8, 0xd0c);
    w32(self + 0x14, 0x200);
    w32(self + 0x18, 0x218);
    for (int i = 0; i < 3; i++) {
        w32(0x200 + i * 8, i + 1);
        w16(0x204 + i * 8, 0);
    }
    w32(0x1000 + 3 * 0x40 + 0x34, 0);
    w32(0x1000 + 2 * 0x40 + 8, 0x74424d50);
    w16(0x1000 + 2 * 0x40 + 12, 1); /* item 2 is skipped */
    RToggleItemsSelection(&G, self, 7, 0x300, findf, enterf, leavef, addf, addbf, finf, vcf);
    CHECK(nEnter == 1 && nLeave == 1 && nFin == 1 && nAdd == 2 && nS40 == 2 && nAddB == 0);
    w32(0x1000 + 3 * 0x40 + 0x34, 1);
    RToggleItemsSelection(&G, self, 7, 0x300, findf, enterf, leavef, addf, addbf, finf, vcf);
    CHECK(nAddB == 2 && nS44 == 2 && nAdd == 2);
    /* last item missing: only finish runs */
    w32(0x218 - 8, 9);
    RToggleItemsSelection(&G, self, 7, 0x300, findf, enterf, leavef, addf, addbf, finf, vcf);
    CHECK(nEnter == 2 && nFin == 3);
    /* set size: visible height 50 wins over adjusted 40; adjusted 80 wins over 50 */
    RFrameCollectionSetSize(&G, 1, 123, fb(40.0f), 0x400, msgf, stret, sup);
    CHECK(gw == 123 && gh == fb(50.0f));
    RFrameCollectionSetSize(&G, 1, 5, fb(80.0f), 0x400, msgf, stret, sup);
    CHECK(gh == fb(80.0f));
    CHECK(strstr(lg, "adjustSizeToFit:,enclosingScrollView,layout,") != 0);
    return fails != 0 ? 1 : (printf("rleaf200 OK\n"), 0);
}
