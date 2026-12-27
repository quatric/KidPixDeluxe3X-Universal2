#include "../src/Engine/RLeaf129.h"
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
static uint8_t M[0x10000];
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
static char sels[16][40];
static uint32_t lr[16], la[16], n;
static uint32_t msg(uint32_t r, const char *sel, uint32_t a, uint32_t b)
{
    if (n < 16) {
        strcpy(sels[n], sel);
        lr[n] = r;
        la[n] = a;
    }
    n++;
    return 0x50 + n;
}
static uint32_t strRet = 1;
static uint32_t msg3(uint32_t r, const char *sel, uint32_t a, uint32_t b, uint32_t c)
{
    return strRet;
}
static float arcs[4][5];
static int na;
static void arc(uint32_t p, float cx, float cy, float rad, float s, float e)
{
    if (na < 4) {
        arcs[na][0] = cx;
        arcs[na][1] = cy;
        arcs[na][2] = rad;
        arcs[na][3] = s;
        arcs[na][4] = e;
    }
    na++;
}
static double mx, val;
static void setmax(uint32_t o, double v)
{
    mx = v;
}
static void setval(uint32_t o, double v)
{
    val = v;
}

int main(void)
{
    n = 0;
    na = 0;
    uint32_t p = RRoundedRectPath(0x10, 10, 20, 100, 60, 50, arc, msg);
    CHECK(p == 0x51 && na == 4 && !strcmp(sels[1], "closePath") && lr[1] == p);
    CHECK(arcs[0][2] == 30.0f && arcs[0][0] == 40.0f && arcs[0][1] == 50.0f && arcs[0][3] == 180 &&
          arcs[0][4] == 270); /* radius clipped to min(w, h) / 2 */
    CHECK(arcs[1][0] == 80.0f && arcs[1][1] == 50.0f && arcs[1][3] == 270 && arcs[1][4] == 360);
    CHECK(arcs[2][0] == 80.0f && arcs[2][1] == 50.0f + 0 && arcs[2][3] == 0 && arcs[2][4] == 90);
    CHECK(arcs[3][0] == 40.0f && arcs[3][1] == 50.0f && arcs[3][3] == 90 && arcs[3][4] == 180);
    na = 0;
    n = 0;
    RRoundedRectPath(0x10, 0, 0, 100, 60, 5, arc, msg);
    CHECK(arcs[0][2] == 5.0f && arcs[2][0] == 95.0f && arcs[2][1] == 55.0f);
    /* progress */
    memset(M, 0, sizeof M);
    n = 0;
    w32(0x100 + 88, 0x20);
    w32(0x100 + 92, 0x21);
    RUploadProgress(&G, 0x100, 5000000000ull, 10000000000ull, 0x30, 0x31, 0x32, setmax, setval, msg, msg3);
    CHECK(mx == 1e10 && val == 5e9 && n == 1 && !strcmp(sels[0], "setIndeterminate:"));
    n = 0;
    RUploadProgress(&G, 0x100, 7, 7, 0x30, 0x31, 0x32, setmax, setval, msg, msg3);
    CHECK(mx == 7 && val == 7 && !strcmp(sels[n - 1], "startAnimation:") && !strcmp(sels[n - 2], "setIndeterminate:") &&
          la[n - 2] == 1 && !strcmp(sels[n - 3], "setStringValue:") && lr[n - 3] == 0x21);
    n = 0;
    strRet = 0;
    RUploadProgress(&G, 0x100, 7, 7, 0x30, 0x31, 0x32, setmax, setval, msg, msg3);
    CHECK(n == 4);
    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
