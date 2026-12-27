#include "../src/Engine/RLeaf209.h"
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
/* strings are ids: id k has length lens[k]; "stringValue" of a field returns its own id, trimming keeps the id */
static uint32_t lens[64];
static uint32_t popupOn = 1, wsAvail = 7, enabledArg = 99, nParts, partIds[8];
static uint32_t msgf(uint32_t r, const char *s, uint32_t a, uint32_t b)
{
    if (!strcmp(s, "stringValue")) return r; /* field id doubles as string id */
    if (!strcmp(s, "length")) return lens[r];
    if (!strcmp(s, "isEnabled")) return popupOn;
    if (!strcmp(s, "whitespaceAndNewlineCharacterSet")) return wsAvail;
    if (!strcmp(s, "stringByTrimmingCharactersInSet:")) return r;
    if (!strcmp(s, "componentsSeparatedByString:")) return 50;
    if (!strcmp(s, "count")) return nParts;
    if (!strcmp(s, "objectAtIndex:")) return partIds[a];
    if (!strcmp(s, "setEnabled:")) {
        enabledArg = a;
        return 0;
    }
    if (!strcmp(s, "integerValue")) return r == 40 ? 12 : 0;
    if (!strcmp(s, "alloc")) return 0x600;
    if (!strcmp(s, "initWithBytesNoCopy:length:freeWhenDone:")) return 0x610 + a;
    if (!strcmp(s, "retain")) return r + 1;
    if (!strcmp(s, "autorelease")) return r + 2;
    return 0;
}
static uint32_t convf(A8)
{
    return a ^ 0xff;
}
static uint32_t gotId, closed;
static uint32_t findRet;
static uint32_t findf(A8)
{
    gotId = c;
    w32(e, 0xabc);
    w32(e + 12, 0x900);
    w32(e + 16, 8);
    return findRet;
}
static uint32_t closef(A8)
{
    closed = a;
    return 0;
}
static uint32_t mkdata(A8)
{
    return a + b;
}
int main(void)
{
    uint32_t self = 0x1000;
    w32(self + 52, 1);
    w32(self + 56, 2);
    w32(self + 60, 3);
    w32(self + 64, 4);
    w32(self + 68, 5);
    w32(self + 80, 6);
    lens[1] = 5;
    lens[3] = 4;
    lens[4] = 2;
    lens[5] = 9;
    lens[10] = 3;
    lens[11] = 5;
    nParts = 2;
    partIds[0] = 10;
    partIds[1] = 11;
    RValidatePublishForm(&G, self, 8, 9, msgf);
    CHECK(enabledArg == (uint32_t)-1 && (r32(self + 152) & 6) == 6);
    /* a piece of length 1 fails the tag check */
    w32(self + 152, 0);
    lens[11] = 1;
    RValidatePublishForm(&G, self, 8, 9, msgf);
    CHECK(enabledArg == 0 && (r32(self + 152) & 6) == 2);
    /* the check ran once: further runs keep the flag */
    lens[11] = 5;
    RValidatePublishForm(&G, self, 8, 9, msgf);
    CHECK(enabledArg == 0);
    /* a piece over 30 characters fails; short tags clear bit 2 */
    w32(self + 152, 0);
    lens[11] = 31;
    RValidatePublishForm(&G, self, 8, 9, msgf);
    CHECK(enabledArg == 0);
    w32(self + 152, 0);
    lens[5] = 1;
    RValidatePublishForm(&G, self, 8, 9, msgf);
    CHECK(enabledArg == 0);
    /* empty title or disabled popup */
    w32(self + 152, 0);
    lens[3] = 0;
    enabledArg = 99;
    RValidatePublishForm(&G, self, 8, 9, msgf);
    CHECK(enabledArg == 0 && r32(self + 152) == 0);
    lens[3] = 4;
    popupOn = 0;
    RValidatePublishForm(&G, self, 8, 9, msgf);
    CHECK(enabledArg == 0);
    /* chunk reader */
    uint32_t c = 0x2000;
    w32(c + 4, 0x77);
    M[c + 8] = 0;
    CHECK(RChunkOfType(&G, c, 5, 0x1234, 40, 0x500, 0x2400, msgf, convf, findf, closef, mkdata) == 0x610 + 0x900 + 2);
    CHECK(gotId == 12 && closed == 0xabc);
    CHECK(RChunkOfType(&G, c, 5, 0x52674463, 40, 0x500, 0x2400, msgf, convf, findf, closef, mkdata) ==
          0x900 + 8 + 1 + 2);
    CHECK(RChunkOfType(&G, c, 5, 0x1234, 41, 0x500, 0x2400, msgf, convf, findf, closef, mkdata) == 0);
    findRet = 1;
    CHECK(RChunkOfType(&G, c, 5, 0x1234, 40, 0x500, 0x2400, msgf, convf, findf, closef, mkdata) == 0);
    findRet = 0;
    M[c + 8] = 1;
    CHECK(RChunkOfType(&G, c, 5, 0x1234, 40, 0x500, 0x2400, msgf, convf, findf, closef, mkdata) == 0);
    w32(c + 4, 0);
    M[c + 8] = 0;
    CHECK(RChunkOfType(&G, c, 5, 0x1234, 40, 0x500, 0x2400, msgf, convf, findf, closef, mkdata) == 0);
    return fails != 0 ? 1 : (printf("rleaf209 OK\n"), 0);
}
