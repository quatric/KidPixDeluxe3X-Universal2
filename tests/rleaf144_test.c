#include "../src/Engine/RLeaf144.h"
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
static char lg[40][96];
static int nl;
static uint32_t isRunning, connected, boolVal, idxSel = 2, sameOpts, optsNull, mediaMatch = 1;
static uint32_t msg(uint32_t recv, const char *sel, uint32_t a, uint32_t b)
{
    snprintf(lg[nl++], 96, "%x %s %x", recv, sel, a);
    if (!strcmp(sel, "userInfo")) return 0x11;
    if (!strcmp(sel, "objectForKey:")) return 0x12;
    if (!strcmp(sel, "unsignedLongValue")) return 2;
    if (!strcmp(sel, "indexOfSelectedItem")) return idxSel;
    if (!strcmp(sel, "captureDeviceAtIndex:")) return 0x77;
    if (!strcmp(sel, "isConnected")) return connected;
    if (!strcmp(sel, "attributeForKey:")) return 0x13;
    if (!strcmp(sel, "boolValue")) return boolVal;
    if (!strcmp(sel, "isRunning")) return isRunning;
    if (!strcmp(sel, "contentView")) return 0x1000 + 56 == 0 ? 0 : r32(0x1000 + 56);
    if (!strcmp(sel, "RVideoRecordingWindowController_captureSession")) return 0x55;
    if (!strcmp(sel, "connections")) return 0x61;
    if (!strcmp(sel, "count")) return 2;
    if (!strcmp(sel, "objectAtIndex:")) return 0x70 + a;
    if (!strcmp(sel, "mediaType")) return 0x80;
    if (!strcmp(sel, "isEqualToString:")) return mediaMatch;
    if (!strcmp(sel, "compressionOptionsWithIdentifier:")) return optsNull ? 0 : 0x90;
    if (!strcmp(sel, "compressionOptionsForConnection:")) return 0x91;
    if (!strcmp(sel, "isEqualToCompressionOptions:")) return sameOpts;
    return 0;
}
static uint32_t msg3(uint32_t recv, const char *sel, uint32_t a, uint32_t b, uint32_t c)
{
    snprintf(lg[nl++], 96, "%x %s %x %x", recv, sel, a, b);
    return 0;
}
static int has(const char *s)
{
    for (int i = 0; i < nl; i++)
        if (strstr(lg[i], s)) return 1;
    return 0;
}

int main(void)
{
    uint32_t S = 0x1000;
    w32(S + 104, 0xa1);
    w32(S + 108, 0xa2);
    w32(S + 44, 0xb1);
    w32(S + 48, 0xb2);
    w32(S + 56, 0xb3);
    w32(S + 68, 0xb4);
    w32(S + 100, 0xb5);
    w32(S + 136, 0xb6);
    w32(S + 148, 0xb7);
    /* no device -> setter with the list device */
    RVideoDeviceListChanged(&G, S, 0x10, 0x20, 0x30, msg);
    CHECK(has("setVideoCaptureDevice: 77"));
    nl = 0;
    idxSel = 9;
    RVideoDeviceListChanged(&G, S, 0x10, 0x20, 0x30, msg);
    CHECK(nl == 4);
    idxSel = 2;
    w32(S + 128, 0xd1);
    connected = 1;
    boolVal = 0;
    isRunning = 0;
    nl = 0;
    RVideoDeviceListChanged(&G, S, 0x10, 0x20, 0x30, msg);
    CHECK(has("startPreview") && has("validateStartRecordButton"));
    isRunning = 1;
    nl = 0;
    RVideoDeviceListChanged(&G, S, 0x10, 0x20, 0x30, msg);
    CHECK(!has("startPreview"));
    connected = 0;
    w32(S + 56, 0xb1);
    w32(S + 184, 8);
    nl = 0;
    RVideoDeviceListChanged(&G, S, 0x10, 0x20, 0x30, msg);
    CHECK(has("finishRecord") && has("stopPreview") && has("setContentView: b2") && has("b4 setEnabled: 0"));
    w32(S + 184, 0);
    nl = 0;
    RVideoDeviceListChanged(&G, S, 0x10, 0x20, 0x30, msg);
    CHECK(has("b5 stopRun") && !has("finishRecord"));
    /* audio setter */
    w32(S + 132, 0xe1);
    w32(S + 144, 1);
    nl = 0;
    RSetAudioCaptureDevice(&G, S, 0xe1, 0x40, 0x50, 0x60, msg, msg3);
    CHECK(nl == 0);
    RSetAudioCaptureDevice(&G, S, 0xe2, 0x40, 0x50, 0x60, msg, msg3);
    CHECK(r32(S + 132) == 0xe2 && has("b5 stopRun") && has("e2 retain") && has("e1 release") &&
          has("uninitializeCaptureDeviceInput: 1090") && has("withCaptureDevice: 1090 e2"));
    CHECK(has("60 compressionOptionsWithIdentifier: 50") && has("b7 setCompressionOptions:forConnection: 90"));
    sameOpts = 1;
    nl = 0;
    RSetAudioCaptureDevice(&G, S, 0xe3, 0x40, 0x50, 0x60, msg, msg3);
    CHECK(!has("setCompressionOptions"));
    sameOpts = 0;
    optsNull = 1;
    nl = 0;
    RSetAudioCaptureDevice(&G, S, 0xe4, 0x40, 0x50, 0x60, msg, msg3);
    CHECK(!has("setCompressionOptions"));
    /* video setter */
    optsNull = 0;
    w32(S + 128, 0xd1);
    w32(S + 140, 0);
    w32(S + 56, 0xb1);
    w32(S + 184, 8);
    nl = 0;
    RSetVideoCaptureDevice(&G, S, 0xd2, 0x41, 0x51, 0x61, msg, msg3);
    CHECK(r32(S + 128) == 0xd2 && has("finishRecord") && has("stopPreview") && !has("uninitializeCaptureDeviceInput") &&
          has("setCompressionOptions"));
    CHECK(strstr(lg[nl - 2], "startPreview") && strstr(lg[nl - 1], "validateStartRecordButton"));
    nl = 0;
    RSetVideoCaptureDevice(&G, S, 0, 0x41, 0x51, 0x61, msg, msg3);
    CHECK(has("b1 setContentView: 0") && !has("startPreview") && strstr(lg[nl - 1], "validateStartRecordButton"));
    if (!fails) printf("rleaf144 OK\n");
    return fails != 0;
}
