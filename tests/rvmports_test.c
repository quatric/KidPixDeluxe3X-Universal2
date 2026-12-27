#include "../src/Engine/RVm.h"
#include <stdio.h>
#include <string.h>
static int fails, oob;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
#define MEM 0x420000
static uint8_t M[MEM];
static uint32_t r32(uint32_t a)
{
    uint32_t v;
    if (a > MEM - 4) {
        oob++;
        return 0;
    }
    memcpy(&v, M + a, 4);
    return v;
}
static int16_t r16(uint32_t a)
{
    int16_t v;
    if (a > MEM - 2) {
        oob++;
        return 0;
    }
    memcpy(&v, M + a, 2);
    return v;
}
static void w32(uint32_t a, uint32_t v)
{
    if (a > MEM - 4) {
        oob++;
        return;
    }
    memcpy(M + a, &v, 4);
}
static void w16(uint32_t a, int16_t v)
{
    if (a > MEM - 2) {
        oob++;
        return;
    }
    memcpy(M + a, &v, 2);
}
static void w8(uint32_t a, uint8_t v)
{
    if (a > MEM - 1) {
        oob++;
        return;
    }
    M[a] = v;
}
static const RGuest70 G = {r32, r16, w32, w16, w8};

typedef struct Log {
    int n;
    char names[16][40];
    uint32_t slot[16];
    uint32_t args[16][16];
    uint32_t ret;
} Log;
static uint32_t cb(void *ctx, const char *name, uint32_t slot, const uint32_t *args, int nargs)
{
    Log *l = ctx;
    if (l->n < 16) {
        snprintf(l->names[l->n], 40, "%s", name ? name : "<virtual>");
        l->slot[l->n] = slot;
        for (int k = 0; k < nargs && k < 16; k++)
            l->args[l->n][k] = args[k];
    }
    l->n++;
    return l->ret;
}
static void fill(int pattern)
{
    memset(M, 0, MEM);
    if (!pattern) return;
    for (uint32_t a = 0; a + 4 <= MEM; a += 4)
        w32(a, 0x20000 + (a & 0xff0));
}

int main(void)
{
    /* every row runs on zeroed and on patterned memory without leaving the guest image */
    for (unsigned i = 0; i < kRVmPortCount; i++) {
        const RVmPort *p = &kRVmPorts[i];
        uint32_t params[24];
        for (int pat = 0; pat < 2; pat++) {
            for (int k = 0; k < 24; k++)
                params[k] = 0x30000 + 0x400 * k;
            fill(pat);
            Log l;
            memset(&l, 0, sizeof l);
            l.ret = pat ? 0x30000 : 0;
            RVmRun(&G, p, params, 0x3f0000, cb, &l); /* a walk off the stand-in image reads zero and writes nowhere */
            for (int k = 0; k < l.n && k < 16; k++)
                CHECK(l.names[k][0] != 0);
        }
        CHECK(RVmFind(p->address) == p);
    }
    CHECK(RVmFind(0xdeadbeef) == NULL);

    /* a deleting destructor: stores its vtable, releases a held object, then deletes itself */
    {
        const RVmPort *p = RVmFind(0x001aabc8);
        CHECK(p != NULL);
        if (p) {
            uint32_t params[1] = {0x1000};
            Log l;
            memset(&l, 0, sizeof l);
            fill(0);
            w32(0x1004, 0x2222);
            RVmRun(&G, p, params, 0x3f0000, cb, &l);
            CHECK(r32(0x1000) == 0x357a68 && l.n == 2 && strcmp(l.names[0], "_CFRelease") == 0 &&
                  l.args[0][0] == 0x2222);
            CHECK(strcmp(l.names[1], "operator_delete") == 0 && l.args[1][0] == 0x1000);
            memset(&l, 0, sizeof l);
            fill(0);
            RVmRun(&G, p, params, 0x3f0000, cb, &l);
            CHECK(l.n == 1 && strcmp(l.names[0], "operator_delete") == 0);
        }
    }
    /* a singleton getter: creates the object once, then returns it */
    {
        const RVmPort *p = RVmFind(0x001ff062);
        CHECK(p != NULL);
        if (p) {
            Log l;
            memset(&l, 0, sizeof l);
            l.ret = 0x5000;
            fill(0);
            CHECK(RVmRun(&G, p, NULL, 0x3f0000, cb, &l) == 0x5000 && r32(0x37ad00) == 0x5000 && l.n == 2);
            CHECK(strcmp(l.names[0], "operator_new") == 0 && l.args[0][0] == 0xa0 &&
                  strcmp(l.names[1], "sub_001feeac") == 0 && l.args[1][0] == 0x5000);
            memset(&l, 0, sizeof l);
            CHECK(RVmRun(&G, p, NULL, 0x3f0000, cb, &l) == 0x5000 && l.n == 0);
        }
    }
    /* a destructor that walks a vector of reference-counted objects */
    {
        const RVmPort *p = RVmFind(0x000a6074);
        CHECK(p != NULL);
        if (p) {
            uint32_t params[1] = {0x1000};
            Log l;
            memset(&l, 0, sizeof l);
            fill(0);
            w32(0x1000 + 28, 0x2000);
            w32(0x1000 + 32, 0x2008);
            w32(0x1000 + 24, 0x4000);
            w32(0x2000, 0x3000);
            w32(0x2004, 0);
            w32(0x3000 + 0x60, 1);
            RVmRun(&G, p, params, 0x3f0000, cb, &l);
            CHECK(r32(0x3000 + 0x60) == 0 && l.n == 4);
            CHECK(strcmp(l.names[0], "<virtual>") == 0 && l.slot[0] == 4 && l.args[0][0] == 0x3000);
            CHECK(strcmp(l.names[1], "_free") == 0 && l.args[1][0] == 0x4000);
            CHECK(strcmp(l.names[2], "sub_000a15b6") == 0 && l.args[2][0] == 0x1000 + 28);
            CHECK(strcmp(l.names[3], "operator_delete") == 0 && r32(0x1000) == 0x34b670);
        }
    }
    /* a float setter that notifies only when the value changes as a float (so -0.0 equals 0.0) */
    {
        const RVmPort *p = RVmFind(0x001fa25c);
        CHECK(p != NULL);
        if (p) {
            uint32_t params[2] = {0x1000, 0x40200000u}; /* 2.5f */
            Log l;
            memset(&l, 0, sizeof l);
            fill(0);
            w32(0x1000 + 0x11c, 0x2000);
            w32(0x2000 + 0x60, 0x40200000u);
            RVmRun(&G, p, params, 0x3f0000, cb, &l);
            CHECK(l.n == 0);
            w32(0x2000 + 0x60, 0x40000000u);
            RVmRun(&G, p, params, 0x3f0000, cb, &l);
            CHECK(l.n == 1 && l.slot[0] == 0x20 && r32(0x2000 + 0x60) == 0x40200000u);
            params[1] = 0x80000000u; /* -0.0f */
            memset(&l, 0, sizeof l);
            w32(0x2000 + 0x60, 0);
            RVmRun(&G, p, params, 0x3f0000, cb, &l);
            CHECK(l.n == 0 && r32(0x2000 + 0x60) == 0);
        }
    }
    printf(fails ? "FAILED %d\n" : "OK %u ports\n", fails ? fails : kRVmPortCount);
    return fails != 0;
}
