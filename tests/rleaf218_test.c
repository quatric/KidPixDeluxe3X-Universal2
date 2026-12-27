#include "../src/Engine/RLeaf218.h"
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
static char lg[400];
static uint32_t nowTime = 7, notifEvt, nNotify;
static uint32_t doact(A8)
{
    char t[32];
    snprintf(t, sizeof t, "A%x:%x,", b, c);
    strcat(lg, t);
    if (b == 0x2a) w32(c, 0x55);
    return 0;
}
static uint32_t gtime(A8)
{
    return nowTime;
}
static uint32_t gport(A8)
{
    strcat(lg, "P,");
    return 9;
}
static uint32_t sport(A8)
{
    strcat(lg, "S,");
    return 0;
}
static uint32_t inval(A8)
{
    strcat(lg, "I,");
    return 0;
}
static uint32_t gbounds(A8)
{
    strcat(lg, "B,");
    return 0;
}
static uint32_t notif(A8)
{
    nNotify++;
    notifEvt = (uint16_t)r16(b);
    return 0;
}
static uint32_t derefg(A8)
{
    return a;
}
static uint32_t foundf(A8)
{
    return b * 10 + a;
}
static uint32_t lastErr;
static void seterr(uint32_t c)
{
    lastErr = c;
}
int main(void)
{
    RMovieControllerOps ops = {doact, gtime, gport, sport, inval, gbounds, notif};
    uint32_t obj = 0x100;
    w32(obj + 0x54, 1);
    w32(obj + 0x58, 2);
    w32(obj + 0x1c, 3);
    w32(obj + 0x5c, 0x77);
    CHECK(RMovieControllerAction(&G, 5, 8, 0, obj, 0x300, 0x310, &ops) == 1);
    CHECK(r32(obj + 0x30) == 0x55 && r32(obj + 0x24) == 7 && notifEvt == 5 && r16(obj + 0x70) == 0 &&
          r16(obj + 0x60) == 0 && nNotify == 1);
    nowTime = 3;
    RMovieControllerAction(&G, 5, 8, 0, obj, 0x300, 0x310, &ops);
    CHECK(notifEvt == 2);
    w32(0x400, 0x1234);
    RMovieControllerAction(&G, 5, 8, 0x400, obj, 0x300, 0x310, &ops);
    CHECK(r32(obj + 0x30) == 0x400 && notifEvt == 4 && r16(obj + 0x70) == 1);
    w32(0x410, 99);
    RMovieControllerAction(&G, 5, 0xc, 0x410, obj, 0x300, 0x310, &ops);
    CHECK(r32(obj + 0x24) == 99 && notifEvt == 3);
    w32(0x410, 0x2345);
    RMovieControllerAction(&G, 5, 0xe, 0x410, obj, 0x300, 0x310, &ops);
    CHECK(r16(obj + 0x34) == 0x23);
    w32(0x410, (uint32_t)-5);
    RMovieControllerAction(&G, 5, 0xe, 0x410, obj, 0x300, 0x310, &ops);
    CHECK(r16(obj + 0x34) == 0);
    lg[0] = 0;
    RMovieControllerAction(&G, 5, 0x1a, 0, obj, 0x300, 0x310, &ops);
    CHECK(!strncmp(lg, "P,S,I,B,I,", 10) && notifEvt == 1);
    w32(0x410, 4);
    RMovieControllerAction(&G, 5, 0x1d, 0x410, obj, 0x300, 0x310, &ops);
    CHECK(r32(obj + 0x28) == 4);
    lg[0] = 0;
    RMovieControllerAction(&G, 5, 0x1e, 0x410, obj, 0x300, 0x310, &ops);
    CHECK(r32(obj + 0x2c) == 4 && strstr(lg, "A22:1,"));
    /* re-entrancy */
    w16(obj + 0x60, 1);
    nNotify = 0;
    CHECK(RMovieControllerAction(&G, 5, 8, 0, obj, 0x300, 0x310, &ops) == 0 && nNotify == 0 && r16(obj + 0x60) == 1);
    /* lookup: map at 0x800: index handle word +0x20 -> idx 0x1000: 2 entries keys 5 and 9, sub tables */
    w32(0x800 + 0x20, 0x1000);
    w32(0x800 + 4, 0);
    w16(0x1000 + 2, 2);
    w32(0x1000 + 4, 5);
    w16(0x1000 + 8, 0x40);
    w32(0x1000 + 12, 9);
    w16(0x1000 + 16, 0x60);
    w16(0x1000 + 0x40, 2);
    w16(0x1000 + 0x42, 1);
    w16(0x1000 + 0x44, 100);
    w16(0x1000 + 0x46, 3);
    w16(0x1000 + 0x48, 300);
    w16(0x1000 + 0x60, 1);
    w16(0x1000 + 0x62, 7);
    w16(0x1000 + 0x64, 700);
    w32(0x900, 0xaa);
    w32(0x904, 0xbb);
    CHECK(RTwoLevelLookup(&G, 5, 3, 0x800, 0, 0x900, derefg, foundf, seterr) == 0x800 + 3000 && lastErr == 0);
    CHECK(RTwoLevelLookup(&G, 9, 7, 0x800, 0, 0x900, derefg, foundf, seterr) == 0x800 + 7000);
    CHECK(RTwoLevelLookup(&G, 5, 1, 0, 0x800, 0x900, derefg, foundf, seterr) == 0x800 + 1000);
    uint64_t dflt = RTwoLevelLookup(&G, 5, 2, 0x800, 0, 0x900, derefg, foundf, seterr);
    CHECK(lastErr == 0x28a3 && dflt == (0xaaull | (0xbbull << 32)));
    RTwoLevelLookup(&G, 6, 1, 0x800, 0, 0x900, derefg, foundf, seterr);
    CHECK(lastErr == 0x28a3);
    return fails != 0 ? 1 : (printf("rleaf218 OK\n"), 0);
}
