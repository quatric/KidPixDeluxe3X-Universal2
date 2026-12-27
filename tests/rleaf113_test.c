#include "../src/Engine/RLeaf113.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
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
static void w8(uint32_t a, uint8_t v)
{
    M[a] = v;
}
static const RGuest70 G = {r32, r16, w32, w16, w8};
static uint32_t ret, calls, A[8][2];
static char lastSel[40];
static uint32_t lastA, lastRecv;
static uint32_t call(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    if (calls < 8) {
        A[calls][0] = a;
        A[calls][1] = b;
    }
    calls++;
    return ret;
}
static uint32_t msgRet;
static uint32_t msg(uint32_t r, const char *s, uint32_t a, uint32_t b)
{
    lastRecv = r;
    strcpy(lastSel, s);
    lastA = a;
    return strcmp(s, "object") == 0 ? msgRet : msgRet;
}
static uint32_t vc(uint32_t s, uint32_t sl, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    calls += 100;
    return 0;
}
int main(void)
{
    w32(0x104, 0x55);
    ret = 0x66;
    CHECK(REnumerateChunks(&G, 0x100, 0, 9, call, msg) == 0x66);
    msgRet = 0x77;
    CHECK(REnumerateChunks(&G, 0x100, 5, 9, call, msg) == 0x77 && lastRecv == 9 && lastA == 0x55 &&
          strstr(lastSel, "enumerateChunks"));
    float rect[4] = {0, 10, 5, 20};
    CHECK(RFitHeight(0, 0, rect) == 0.0f && RFitHeight(0, 3, rect) == 30.0f);
    w32(0x200 + 68, 0x99);
    msgRet = 0;
    CHECK(RImageToDraw(&G, 0x200, 0x11, msg) == 0x99);
    msgRet = 1;
    CHECK(RImageToDraw(&G, 0x200, 0x11, msg) == 0x11);
    msgRet = 0;
    w32(0x200 + 68, 0);
    CHECK(RImageToDraw(&G, 0x200, 0x11, msg) == 0x11);
    w32(0x300 + 112, 0xa00);
    w32(0x300 + 116, 0xb00);
    w32(0x300 + 184, 0);
    msgRet = 2;
    RUpdateDevicePopUp(&G, 0x300, 112, 116, msg);
    CHECK(lastRecv == 0xa00 && lastA == 1);
    w32(0x300 + 184, 8);
    RUpdateDevicePopUp(&G, 0x300, 112, 116, msg);
    CHECK(lastA == 0);
    w32(0x300 + 184, 0);
    msgRet = 0;
    RUpdateDevicePopUp(&G, 0x300, 112, 116, msg);
    CHECK(lastA == 0);
    ret = 0x400;
    msgRet = 0x888;
    CHECK(RInitRegistryDelegate(&G, 0x500, 0x700, 0x600, call, msg) == 0x400 && r32(0x420) == 0x888 &&
          r32(0x404) == 0x600);
    ret = 0;
    CHECK(RInitRegistryDelegate(&G, 0x500, 0x700, 0x600, call, msg) == 0);
    w8(0x800, 0);
    calls = 0;
    ret = 0;
    CHECK(RSetSpatialEnable(&G, 1, 0x800, 0x810, call) == 0 && M[0x800] == 1 && M[0x810] == 1 && calls == 1);
    RSetSpatialEnable(&G, 2, 0x800, 0x810, call);
    CHECK(calls == 1);
    RSetSpatialEnable(&G, 0, 0x800, 0x810, call);
    CHECK(calls == 2 && M[0x800] == 0);
    w32(0x900 + 100, 5);
    w32(0x900 + 104, 6);
    w32(0x900 + 60, 7);
    w32(0x900 + 64, 8);
    w32(0x900 + 68, 9);
    w32(0x900 + 152, 0xf);
    msgRet = 6;
    CHECK(RPickValidation(&G, 0x900, 1, msg) == 1);
    msgRet = 8;
    CHECK(RPickValidation(&G, 0x900, 1, msg) == 2);
    msgRet = 9;
    CHECK(RPickValidation(&G, 0x900, 1, msg) == 2 && r32(0x998) == 0xd);
    msgRet = 3;
    CHECK(RPickValidation(&G, 0x900, 1, msg) == 0);
    w32(0xa00 + 40, 0xb00);
    CHECK(RLazyDocument(&G, 0xa00, msg, vc) == 0xb00);
    w32(0xa00 + 40, 0);
    w32(0xa00 + 32, 0);
    CHECK(RLazyDocument(&G, 0xa00, msg, vc) == 0);
    w32(0xa00 + 32, 0xc00);
    msgRet = 1;
    CHECK(RLazyDocument(&G, 0xa00, msg, vc) == 0);
    msgRet = 0;
    calls = 0;
    CHECK(RLazyDocument(&G, 0xa00, msg, vc) == 0 && calls == 0);
    uint8_t ps[] = {3, 'x', 'a', 'b', 'c', 'd'};
    char *c = RPascalToCString(ps);
    CHECK(c && strcmp(c, "abc") == 0);
    free(c);
    CHECK(RPascalToCString(NULL) == NULL);
    w32(0xd00 + 4, 0xe00);
    w16(0xf00, 5);
    calls = 0;
    RControlBounds(&G, 0xd00, 0xf00, call);
    CHECK(r16(0xf00) == 0 && calls == 1 && A[0][0] == 0xe00 && A[0][1] == 0xf00);
    w32(0x1000, 0x1100);
    w32(0x1200 + 0x14, 0x1300);
    w32(0x1308, 0x42);
    ret = 0x1200;
    CHECK(RFindRegistered(&G, 0x1000, 7, call) == 0x42);
    ret = 0x1104;
    CHECK(RFindRegistered(&G, 0x1000, 7, call) == 0);
    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
