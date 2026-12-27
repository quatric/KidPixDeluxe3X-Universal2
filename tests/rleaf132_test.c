#include "../src/Engine/RLeaf132.h"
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
static uint8_t M[0x20000];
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
static uint32_t L[64], B[64], nL, clipRect;
static uint32_t cb(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    if (nL < 64) {
        L[nL] = a;
        B[nL] = b;
    }
    nL++;
    return a + 1;
}
static uint32_t view(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return 0x99;
}
static uint32_t clip(uint32_t rect, uint32_t v, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    w32(rect, clipRect);
    w32(rect + 4, 0x000a0014);
    return 0;
}
static char log_[16][40];
static int nlog;
static uint32_t mk[16][1];
static char made[16][2][24];
static int nmade;
static void make(uint32_t out, const char *a, const char *b)
{
    strcpy(made[nmade][0], a);
    strcpy(made[nmade][1], b);
    nmade++;
}
static void logf_(uint32_t s, const char *t, uint32_t lvl)
{
    sprintf(log_[nlog++], "%x/%s/%u", s, t, lvl);
}
static uint32_t getS(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return 0x1000 + a;
}

int main(void)
{
    memset(M, 0, sizeof M);
    w32(0x100 + 0xa0, 0x00000001);
    w32(0x100 + 0xa4, 0x00000002);
    w32(0x100 + 0x90, 0x44);
    w32(0x100 + 0x50, 0x55);
    w32(0x100 + 0x24, 0x66);
    w32(0x100 + 0x88, 0x00800800);
    wb(0x100 + 0x89, 0x0a);
    w16(0x100 + 0x86, 9);
    w32(0x700, 0x300);
    w16(0x300 + 0x84, 5);
    w16(0x300 + 0x7e, 1);
    clipRect = 0x00020001; /* left 1, top 2: below right 0x14? right short is the low half of word +4 = 0x14 */
    w32(0x800 + 4, 0);     /* overwritten by clip */
    nL = 0;
    RRestoreWindowState(&G, 0x100, 0x20, 0x700, 0x800, view, clip, cb, cb, cb, cb);
    /* draw(rect) with the clipped words, focus(p, p + 0x72), show(p, 1), finish */
    CHECK(L[0] == 0x00020001 && B[0] == 0x000a0014);
    CHECK(r32(0x100 + 0x5c) == 0x44 && r32(0x100 + 0x4c) == 0x55 && r32(0x100 + 0x1c) == 0x66 &&
          r32(0x100 + 0x88) == 0x00000a00);
    CHECK(L[1] == 0x100 && B[1] == 0x100 + 0x72 && L[2] == 0x100 && B[2] == 1 && nL == 4 && r16(0x100 + 0x38) == 9);
    CHECK(r16(0x300 + 0x82) == 0 && r16(0x300 + 0x84) == 4);
    /* empty clip: the original words are drawn */
    clipRect = 0x00020030;
    nL = 0;
    w16(0x300 + 0x7e, 0);
    RRestoreWindowState(&G, 0x100, 0x20, 0x700, 0x800, view, clip, cb, cb, cb, cb);
    CHECK(L[0] == 1 && B[0] == 2);
    /* alert strings */
    memset(M, 0, sizeof M);
    w32(0x500, 1);
    nmade = 0;
    nlog = 0;
    CHECK(RAlertKindStrings(&G, 0x500, 0x600, 0x800, make, make, getS, logf_, cb, cb) == 0);
    CHECK(!strcmp(made[0][0], "GeneralStrings") && !strcmp(made[0][1], "AppName") &&
          !strcmp(log_[0], "1800/Rembrandt/4") && r16(0x600) == 0);
    w32(0x500, 0);
    nmade = 0;
    nlog = 0;
    w16(0x600, 7);
    RAlertKindStrings(&G, 0x500, 0x600, 0x800, make, make, getS, logf_, cb, cb);
    CHECK(nmade == 2 && !strcmp(made[0][1], "Kid Pix 3D") && !strcmp(made[1][1], "fatal") && r16(0x600) == 1);
    w32(0x500, 2);
    nmade = 0;
    RAlertKindStrings(&G, 0x500, 0x600, 0x800, make, make, getS, logf_, cb, cb);
    CHECK(!strcmp(made[0][1], "volLocked") && r16(0x600) == 0);
    w32(0x500, 4);
    nmade = 0;
    RAlertKindStrings(&G, 0x500, 0x600, 0x800, make, make, getS, logf_, cb, cb);
    CHECK(!strcmp(made[0][1], "volWriteProtect"));
    w32(0x500, 3);
    nmade = 0;
    w16(0x600, 7);
    RAlertKindStrings(&G, 0x500, 0x600, 0x800, make, make, getS, logf_, cb, cb);
    CHECK(nmade == 0 && r16(0x600) == 0);
    w32(0x500, 9);
    w16(0x600, 7);
    RAlertKindStrings(&G, 0x500, 0x600, 0x800, make, make, getS, logf_, cb, cb);
    CHECK(r16(0x600) == 7);
    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
