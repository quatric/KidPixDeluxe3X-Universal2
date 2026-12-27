#include "../src/Engine/RLeaf181.h"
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
static uint8_t M[0x2000];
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
static uint32_t vself, vslot, nfb, nrel;
static uint32_t vc(uint32_t s, uint32_t sl, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    vself = s;
    vslot = sl;
    if (sl == 4) nrel++;
    return 0;
}
static uint32_t fbf(A8)
{
    nfb++;
    return 0;
}
static uint32_t castv;
static uint32_t castf(A8)
{
    return castv;
}
static const char *rdStr = "abc";
static uint32_t readf(A8)
{
    strcpy((char *)M + c, rdStr);
    return 0;
}
static char slog[256];
static uint32_t drawn[8], nd, insets, ins2;
static uint32_t msgf(uint32_t r, const char *s, uint32_t a, uint32_t b)
{
    strcat(slog, s);
    strcat(slog, "|");
    if (!strcmp(s, "graphicsPort")) return 0x99;
    if (!strcmp(s, "imageNamed:")) return 0x77;
    return 1;
}
static uint32_t dimf(A8)
{
    drawn[0] = a;
    drawn[1] = b;
    drawn[2] = f;
    nd++;
    return 0;
}
static uint32_t insf(A8)
{
    insets++;
    ins2 = f;
    return 0;
}
static uint32_t drinf(A8)
{
    drawn[3] = a;
    drawn[4] = d;
    drawn[5] = e;
    return 0;
}

int main(void)
{
    w32(0x100 + 0x74, 0x300);
    w32(0x100 + 0xac, 0x310);
    w32(0x200 + 8, 0x73636874);
    RDispatchChunkKind(&G, 0x100, 0x200, vc, fbf);
    CHECK(vself == 0x300 && vslot == 8);
    w32(0x200 + 8, 0x44ef);
    w16(0x100 + 0xb4, 0x4653);
    RDispatchChunkKind(&G, 0x100, 0x200, vc, fbf);
    CHECK(vself == 0x310 && vslot == 0x24);
    vslot = 0;
    w16(0x100 + 0xb4, 1);
    RDispatchChunkKind(&G, 0x100, 0x200, vc, fbf);
    CHECK(vslot == 0 && nfb == 0);
    w32(0x200 + 8, 0x1234);
    RDispatchChunkKind(&G, 0x100, 0x200, vc, fbf);
    CHECK(nfb == 1);
    /* cached string */
    castv = 0x400;
    w32(0x400 + 8, 10);
    w32(0x400 + 4, 0);
    strcpy((char *)M + 0x500, "old");
    CHECK(RRefreshCachedString(&G, 1, 0x30, 0x500, 0x600, 0x700, castf, readf, vc) == 1 &&
          strcmp((char *)M + 0x500, "abc") == 0 && nrel == 1);
    CHECK(RRefreshCachedString(&G, 1, 0x30, 0x500, 0x600, 0x700, castf, readf, vc) == 0 && nrel == 2);
    w32(0x400 + 8, 2);
    CHECK(RRefreshCachedString(&G, 1, 0x30, 0x500, 0x600, 0x700, castf, readf, vc) == 0 && nrel == 2);
    M[0x500] = 0;
    w32(0x400 + 4, 2);
    CHECK(RRefreshCachedString(&G, 1, 0x30, 0x500, 0x600, 0x700, castf, readf, vc) == 1 && nrel == 2 &&
          r32(0x404) == 2 && strcmp((char *)M + 0x500, "abc") == 0);
    /* frame item */
    w32(0x800 + 28, 1);
    w32(0x800 + 44, 5);
    w32(0x800 + 48, 6);
    M[0x800 + 68] = 1;
    RDrawFrameItem(&G, 0x800, 0x900, 0x980, msgf, dimf, insf, drinf);
    CHECK(nd == 1 && drawn[0] == 0x99 && drawn[1] == 1 && drawn[2] == 6 && insets == 1 && ins2 == 0xc0800000 &&
          drawn[3] == 0x77 && drawn[5] == 0x3f800000);
    M[0x800 + 68] = 0;
    insets = 0;
    RDrawFrameItem(&G, 0x800, 0x900, 0x980, msgf, dimf, insf, drinf);
    CHECK(nd == 2 && insets == 0);
    w32(0x800 + 44, 0);
    RDrawFrameItem(&G, 0x800, 0x900, 0x980, msgf, dimf, insf, drinf);
    CHECK(nd == 2);
    return fails != 0 ? 1 : (printf("rleaf181 OK\n"), 0);
}
