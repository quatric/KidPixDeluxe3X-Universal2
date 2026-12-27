#include "../src/Engine/RLeaf143.h"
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
static char log_[16][80];
static int nl;
static uint32_t running;
static uint32_t msg(uint32_t recv, const char *sel, uint32_t a, uint32_t b)
{
    snprintf(log_[nl++], 80, "%x %s", recv, sel);
    return strcmp(sel, "isRunning") == 0 ? running : strcmp(sel, "window") == 0 ? 0x999 : 0;
}
static uint32_t msg3(uint32_t recv, const char *sel, uint32_t a, uint32_t b, uint32_t c)
{
    snprintf(log_[nl++], 80, "%x %s %x", recv, sel, c);
    return 0;
}

int main(void)
{
    w32(0x100 + 184, 0x10);
    RRecordingStarted(&G, 0x100);
    CHECK(r32(0x100 + 184) == 0x11);
    w32(0x100 + 136, 0x11);
    w32(0x100 + 148, 0x22);
    w32(0x100 + 164, 0x33);
    w32(0x100 + 68, 0x44);
    w32(0x100 + 76, 0x55);
    w32(0x100 + 96, 0x66);
    running = 0;
    w32(0x100 + 184, 0xf);
    RCountDownEnded(&G, 0x100, 0x77, 1, 2, msg, msg3);
    CHECK(r32(0x100 + 184) == 0x7 && nl == 1);
    running = 1;
    nl = 0;
    RCountDownEnded(&G, 0x100, 0x77, 1, 2, msg, msg3);
    CHECK(r32(0x100 + 184) == 0xc && nl == 9 && r32(0x100 + 152) == 1 && r32(0x100 + 156) == 2);
    CHECK(strcmp(log_[1], "22 setDelegate:") == 0 && strstr(log_[6], "makeFirstResponder:") &&
          strstr(log_[7], "forTextField: 66") && strstr(log_[8], "installTimeUpdateTimerWithSelector:"));
    if (!fails) printf("rleaf143 OK\n");
    return fails != 0;
}
