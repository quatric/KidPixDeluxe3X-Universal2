#include "../src/Engine/RCtors.h"
#include <stdio.h>
#include <string.h>
static int fails, nvt, ncalls, nrel;
static uint32_t vt[8], vtoff[8], tgt[8];
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
static void hv(void *o, uint32_t off, uint32_t addr, void *c)
{
    (void)o;
    (void)c;
    vtoff[nvt] = off;
    vt[nvt++] = addr;
}
static void hc(uint32_t t, const intptr_t *a, int n, void *c)
{
    (void)a;
    (void)n;
    (void)c;
    tgt[ncalls++] = t;
}
static void hr(void *o, void *c)
{
    (void)o;
    (void)c;
    nrel++;
}
int main(void)
{
    CHECK(kRCtorCount >= 500);
    for (unsigned i = 1; i < kRCtorCount; i++)
        CHECK(kRCtors[i - 1].addr < kRCtors[i].addr);
    uint8_t obj[0x400];
    memset(obj, 0xff, sizeof obj);
    RCtorHooks h = {hv, hc, hr, NULL};
    const RCtor *c = RCtorFind(0x000068c0);
    CHECK(c != NULL);
    if (!c) return 1;
    RCtorRun(c, obj, &h);
    CHECK(nvt == 2 && vt[0] == 0x355e48 && vtoff[0] == 0 && vt[1] == 0x355e74 && vtoff[1] == 4);
    CHECK(obj[8] == 0 && obj[11] == 0 && obj[12] == 0xff);
    c = RCtorFind(0x00015b08);
    CHECK(c != NULL);
    if (c) {
        nvt = 0;
        RCtorRun(c, obj, &h);
        CHECK(ncalls == 1 && tgt[0] == 0x0001ac5c && nvt == 2 && vtoff[1] == 0x3c * 4);
    }
    c = RCtorFind(0x00016396);
    CHECK(c != NULL);
    if (c) {
        RCtorRun(c, obj, &h);
        CHECK(nrel == 1 && ncalls == 2 && tgt[1] == 0x000183aa);
    }
    CHECK(RCtorFind(2) == NULL);
    if (!fails) printf("rctors ok\n");
    return fails != 0;
}
