#include "../src/Engine/RLeaf108.h"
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
static uint8_t M[0x8000];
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
static void wf(uint32_t a, float f)
{
    memcpy(M + a, &f, 4);
}
static float rf(uint32_t a)
{
    float f;
    memcpy(&f, M + a, 4);
    return f;
}
static uint32_t A[8][8], calls, ret = 0x1234;
static uint32_t call(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    if (calls < 8) {
        A[calls][0] = a;
        A[calls][1] = b;
        A[calls][2] = c;
        A[calls][3] = d;
        A[calls][4] = e;
        A[calls][5] = f;
    }
    calls++;
    return ret;
}
static int pcalls;
static uint32_t pf[4], pthr[4];
static int32_t pv[4][4], pn[4];
static uint32_t thr(uint32_t t)
{
    return t + 1000;
}
static int pol(uint32_t t, uint32_t fl, const int32_t *v, uint32_t n)
{
    if (pcalls < 4) {
        pthr[pcalls] = t;
        pf[pcalls] = fl;
        pn[pcalls] = n;
        for (uint32_t i = 0; i < n && i < 4; i++)
            pv[pcalls][i] = v[i];
    }
    pcalls++;
    return 0;
}
#define RESET                                                                                                          \
    do {                                                                                                               \
        calls = 0;                                                                                                     \
        pcalls = 0;                                                                                                    \
    } while (0)
static uint32_t nodeFn(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    calls++;
    return 0x900;
}
static uint32_t setFn(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    A[0][0] = a;
    A[0][1] = b;
    calls += 10;
    return 0;
}
int main(void)
{
    w32(0x100 + 0x148, 0x3ff);
    w32(0x900 + 0xc, 0xa00);
    wf(0xa00, 1.0f);
    wf(0xa04, 2.0f);
    wf(0x100 + 0x140, 0.5f);
    wf(0x100 + 0x144, 0.25f);
    RESET;
    RAccumulateNudge(&G, 0x100, 1, 0xb00, nodeFn, setFn, call);
    CHECK(r32(0x100 + 0x148) == 0x400 && calls == 0);
    RAccumulateNudge(&G, 0x100, 1, 0xb00, nodeFn, setFn, call);
    CHECK(r32(0x100 + 0x148) == 0 && rf(0xb00) == 1.5f && rf(0xb04) == 2.25f && A[0][0] == 0x900 && A[0][1] == 0xb00);
    RESET;
    RInitGlobalRect(&G, 1, 0xffff, 0x300, 0x2f0, call);
    CHECK(r32(0x2f0) == 0x1234 && r32(0x308) == 0x44480000 && r32(0x1234 + 8) == 0x44480000 &&
          r32(0x1234 + 12) == 0x44160000 && r32(0x31c) == 0x40000000);
    RESET;
    RInitGlobalRect(&G, 2, 0xffff, 0x300, 0x2f0, call);
    CHECK(calls == 0);
    w32(0x400 + 200, 0x420);
    w16(0x420 + 0x6e2, 1);
    for (int i = 0; i < 3; i++)
        M[0x500 + 0x17 + i] = 10 + i;
    w32(0x600, 0);
    RESET;
    RApplyPaletteColor(&G, 0x400, 0x500, 0x600, 0x610, call, call);
    CHECK(calls == 2 && r32(0x600) == (10 | 11 << 8 | 12 << 16) && A[1][0] == 0x400 + 0xa0);
    w16(0x420 + 0x6e2, 0x15);
    RESET;
    RApplyPaletteColor(&G, 0x400, 0x500, 0x600, 0x610, call, call);
    CHECK(calls == 0);
    w32(0x700 + 8, 0x710);
    w32(0x720 + 8, 0x77);
    w16(0x720 + 0xc, 3);
    w32(0x720 + 0x20, 0x00040002);
    w32(0x720 + 0x24, 0x00080006);
    w32(0x700 + 0x14, 0x5);
    ret = 0x66;
    RESET;
    RCopyCenter(&G, 0x700, 0x720, call, call, call, call);
    CHECK(r32(0x70c) == 0x77 && r16(0x710) == 3 && r32(0x714) == 0x66 && r32(0x718) == (6u << 16 | 4) && calls == 4);
    ret = 0x1234;
    w32(0x800 + 0x260, 0x900);
    w32(0x800 + 0x264, 0x910);
    w32(0x900, 0x55);
    w32(0x910 + 0x100, 0x920);
    w32(0x920, 0x930);
    w32(0x930, 0xabc);
    w32(0x800 + 0xb50, 0x9);
    w32(0xa00, 0x940);
    w32(0x940, 0xdef);
    w32(0xa04, 0);
    RESET;
    RSetArraySlot(&G, 0x800, 0xa00, 0, call, call);
    CHECK(r32(0x900) == 0xdef && calls == 2);
    RESET;
    RSetArraySlot(&G, 0x800, 0xa00, -1, call, call);
    CHECK(calls == 0);
    RESET;
    RSetArraySlot(&G, 0x800, 0xa00, 4, call, call);
    CHECK(calls == 0);
    w8(0xc00, 1);
    w32(0xc04, 1);
    w32(0xc10, 5);
    RESET;
    CHECK(RGuardedHookOut(&G, 0xc00, 0xc04, 3, 4, 5, 6, 7, 0xc20, 0xc30, call, call) == 0x1234 && r32(0xc30) == 0 &&
          A[0][5] == 0xc20);
    CHECK(RGuardedHookOut(&G, 0xc00, 0xc04, 0, 4, 5, 6, 7, 0xc20, 0, call, call) == 0);
    w32(0xd00 + 4, 0x44);
    w32(0xd00 + 8, 100);
    RESET;
    RSetThreadDeadline(&G, 0xd00, 700, 1, thr, pol);
    CHECK(pcalls == 2 && pf[0] == 1 && pthr[0] == 1068 && pf[1] == 3 && pv[1][0] == 600 && M[0xd26] == 1 &&
          M[0xd25] == 0);
    RESET;
    RSetThreadDeadline(&G, 0xd00, 700, 0, thr, pol);
    CHECK(pcalls == 1);
    RESET;
    RSetThreadTimeConstraint(&G, 0xd00, 1, 2, 3, 4, thr, pol);
    CHECK(pcalls == 1 && pf[0] == 2 && pn[0] == 4 && pv[0][3] == 4 && r32(0xd18) == 1 && M[0xd25] == 1);
    char *j = RJoinPath("a/b", "c.txt");
    CHECK(j && strcmp(j, "a/b/c.txt") == 0);
    free(j);
    CHECK(RJoinPath(NULL, "x") == NULL && RJoinPath("x", NULL) == NULL);
    w16(0xe00 + 0x108, 10);
    w16(0xe00 + 0x10c, 21);
    w16(0xe00 + 0x10a, -4);
    w16(0xe00 + 0x10e, 1);
    w32(0xe00 + 0x130, 1);
    w32(0xe00 + 0x134, 2);
    w32(0xe00 + 0x138, 3);
    RESET;
    RCenterEach(&G, 0xe00, 0xf00, call);
    CHECK(calls == 3 && A[0][1] == 1 && A[1][1] == 2 && A[1][2] == ((uint32_t)(uint16_t)(-1) << 16 | 15) &&
          A[2][1] == 3);
    w32(0x1000, 0x1100);
    ret = 0x1000;
    RESET;
    CHECK(RMakePictHandle(&G, 9, 7, 8, call) == 0x1000 && r32(0x1100) == 0x56 && r32(0x1104) == 9 &&
          r32(0x1114) == 0x6170706c && r16(0x1120) == 7 && r16(0x1154) == -1);
    ret = 0;
    CHECK(RMakePictHandle(&G, 9, 7, 8, call) == 0);
    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
