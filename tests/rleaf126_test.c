#include "../src/Engine/RLeaf126.h"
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
static float rf(uint32_t a)
{
    float f;
    memcpy(&f, M + a, 4);
    return f;
}

static char log_[32][48];
static uint32_t lr[32], la[32], n;
/* scripted replies: selector-specific, keyed also by receiver where needed */
static uint32_t shortW = 100, shortH = 50, selIndex = 3, idx = 3, hasDevice = 1, connected = 1, attr = 0, userLen = 5,
                keysN = 2, haveChunk = 1;
static uint32_t msg(uint32_t r, const char *sel, uint32_t a, uint32_t b)
{
    if (n < 32) {
        strcpy(log_[n], sel);
        lr[n] = r;
        la[n] = a;
    }
    n++;
    if (!strcmp(sel, "objectForKey:"))
        return r == 0x700   ? (a == 1   ? 0x11
                               : a == 2 ? 0x12
                               : a == 3 ? 0x13
                               : a == 4 ? 0x14
                                        : 0x15)
               : r == 0x500 ? (haveChunk ? 0x77 : 0)
                            : (idx ? 0x30 : 0);
    if (!strcmp(sel, "shortValue")) return r == 0x11 ? shortW : r == 0x12 ? shortH : r == 0x13 ? (uint32_t)-4 : 9;
    if (!strcmp(sel, "bytes")) return 0x900;
    if (!strcmp(sel, "unsignedLongValue")) return idx;
    if (!strcmp(sel, "indexOfSelectedItem")) return selIndex;
    if (!strcmp(sel, "isConnected")) return connected;
    if (!strcmp(sel, "boolValue")) return attr;
    if (!strcmp(sel, "length")) return userLen;
    if (!strcmp(sel, "allKeys")) return 0x600;
    if (!strcmp(sel, "count")) return keysN;
    if (!strcmp(sel, "objectAtIndex:")) return 0x40 + a;
    return 0x55;
}
static uint32_t cbn;
static uint32_t cbs, stopAfter = 99;
static uint32_t cb(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    if (cbn++ == stopAfter) wb(d, 1);
    return 0;
}
static uint32_t fail(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    return 0x300 + a;
}

int main(void)
{
    memset(M, 0, sizeof M);
    n = 0;
    w32(0x900, 0xabcd);
    RSetCanvasFromOptions(&G, 0x100, 0x700, 1, 2, 3, 4, 5, msg);
    CHECK(rf(0x100 + 64) == 100.0f && rf(0x100 + 68) == 50.0f && rf(0x100 + 56) == -4.0f && rf(0x100 + 60) == 9.0f &&
          r32(0x100 + 52) == 0xabcd);
    memset(M, 0, sizeof M);
    shortW = 0;
    RSetCanvasFromOptions(&G, 0x100, 0x700, 1, 2, 3, 4, 5, msg);
    CHECK(rf(0x100 + 64) == 0.0f && r32(0x100 + 52) == 0);
    shortW = 100;
    shortH = (uint32_t)-1;
    RSetCanvasFromOptions(&G, 0x100, 0x700, 1, 2, 3, 4, 5, msg);
    CHECK(rf(0x100 + 64) == 0.0f);
    /* audio device list */
    memset(M, 0, sizeof M);
    n = 0;
    w32(0x200 + 112, 0x20);
    w32(0x200 + 116, 0x21);
    w32(0x200 + 132, 0);
    w32(0x200 + 100, 0x22);
    RAudioDeviceListChanged(&G, 0x200, 0x10, 7, 8, msg);
    CHECK(!strcmp(log_[n - 1], "RVideoRecordingWindowController_setAudioCaptureDevice:") && lr[n - 1] == 0x200);
    w32(0x200 + 132, 0x23);
    n = 0;
    connected = 1;
    attr = 0;
    RAudioDeviceListChanged(&G, 0x200, 0x10, 7, 8, msg);
    CHECK(!strcmp(log_[n - 1], "boolValue"));
    attr = 1;
    n = 0;
    RAudioDeviceListChanged(&G, 0x200, 0x10, 7, 8, msg);
    CHECK(!strcmp(log_[n - 1], "stopRun") && lr[n - 1] == 0x22);
    wb(0x200 + 184, 8);
    n = 0;
    RAudioDeviceListChanged(&G, 0x200, 0x10, 7, 8, msg);
    CHECK(!strcmp(log_[n - 1], "RVideoRecordingWindowController_finishRecord"));
    selIndex = 4;
    n = 0;
    RAudioDeviceListChanged(&G, 0x200, 0x10, 7, 8, msg);
    CHECK(n == 4);
    selIndex = 3;
    /* sign-in sheet */
    memset(M, 0, sizeof M);
    n = 0;
    userLen = 5;
    w32(0x300 + 52, 0x31);
    RSignInSheetEnded(&G, 0x300, 0x32, 1, 0x33, msg);
    CHECK(!strcmp(log_[n - 1], "RYouTubePublishWindowController_validateNextButton") && (r32(0x300 + 152) & 1) == 0);
    w32(0x300 + 140, 0x44);
    n = 0;
    RSignInSheetEnded(&G, 0x300, 0x32, 1, 0x33, msg);
    CHECK(!strcmp(log_[n - 1], "RYouTubePublishWindowController_finishWindowWithCode:") && r32(0x300 + 140) == 0 &&
          !strcmp(log_[n - 3], "presentError:"));
    n = 0;
    RSignInSheetEnded(&G, 0x300, 0x32, 0, 0x33, msg); /* username set, no pending error: returns */
    CHECK(n == 3);
    n = 0;
    RSignInSheetEnded(&G, 0x300, 0x32, 7, 0x33, msg);
    CHECK(!strcmp(log_[n - 1], "RYouTubePublishWindowController_finishWindowWithCode:"));
    /* composite enumeration */
    memset(M, 0, sizeof M);
    w32(0x400 + 4, 0x500);
    n = 0;
    cbn = 0;
    stopAfter = 99;
    haveChunk = 1;
    keysN = 2;
    CHECK(REnumerateComposite(&G, 0x400, 0x800, cb, fail, msg) == 0 && cbn == 2);
    cbn = 0;
    stopAfter = 0;
    CHECK(REnumerateComposite(&G, 0x400, 0x800, cb, fail, msg) == 0 && cbn == 1);
    haveChunk = 0;
    cbn = 0;
    CHECK(REnumerateComposite(&G, 0x400, 0x800, cb, fail, msg) == 0x303 && cbn == 0);
    CHECK(REnumerateComposite(&G, 0x400, 0x800, 0, fail, msg) == 0);
    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
