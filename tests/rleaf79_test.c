#include "../src/Engine/RLeaf79.h"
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
static uint8_t M[0x20000];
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
static int log_[8], nlog;
static uint32_t arg_[8];
static uint32_t rel(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    log_[nlog] = 1;
    arg_[nlog++] = a;
    return 0;
}
static uint32_t base(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    log_[nlog] = 2;
    arg_[nlog++] = a;
    return 0;
}
static uint32_t del(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    log_[nlog] = 3;
    arg_[nlog++] = a;
    return 0;
}
static uint32_t alloc_(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h)
{
    log_[nlog] = 4;
    arg_[nlog++] = a;
    return 0x5000;
}
static uint32_t vself, vslot, vret;
static uint32_t vc(uint32_t self, uint32_t slot, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    vself = self;
    vslot = slot;
    return vret;
}
int main(void)
{
    uint32_t o = 0x1000;
    w32(o + 0x43 * 4, 0x77);
    RDeletingDtor(&G, o, 0x353268, 0x43, rel, base, del);
    CHECK(r32(o) == 0x353268 && nlog == 3 && log_[0] == 1 && arg_[0] == 0x77 && log_[1] == 2 && arg_[1] == o &&
          log_[2] == 3 && arg_[2] == o);
    nlog = 0;
    w32(o + 6 * 4, 0);
    RDeletingDtor(&G, o, 0x35f3a8, 6, rel, base, del);
    CHECK(nlog == 2 && log_[0] == 2 && log_[1] == 3);
    vself = 0;
    vret = 9;
    CHECK(RGuardedSlot(&G, o, 0x58, 0xc, 0, vc) == 0 && vself == 0);
    CHECK(RGuardedSlot(&G, o, 0x1c, 0x1c, 7, vc) == 7);
    w32(o + 0x1c, 0x3000);
    CHECK(RGuardedSlot(&G, o, 0x1c, 0x1c, 7, vc) == 9 && vself == 0x3000 && vslot == 0x1c);
    vself = 0;
    RFlagThenSlot(&G, o, vc);
    CHECK(r16(o + 0x34) == 1 && vself == 0);
    w32(o + 0x3c, 0x3100);
    RFlagThenSlot(&G, o, vc);
    CHECK(vself == 0x3100 && vslot == 0x18);
    w32(o + 0xc, 0);
    vself = 0;
    CHECK(RVBaseSlot98(&G, o, vc) == 0 && vself == 0);
    w32(o + 0xc, 0x4000);
    w32(0x4000, 0x4100);
    w32(0x4100 - 0xc, 0x20);
    vret = 0x1ff;
    CHECK(RVBaseSlot98(&G, o, vc) == 0xff && vself == 0x4020 && vslot == 0x98);
    nlog = 0;
    w32(0x6000, 0);
    CHECK(RLazyNewSingleton(&G, 0x6000, 0xb8, alloc_, base) == 0x5000 && nlog == 2 && arg_[0] == 0xb8 &&
          arg_[1] == 0x5000 && r32(0x6000) == 0x5000);
    nlog = 0;
    CHECK(RLazyNewSingleton(&G, 0x6000, 0xb8, alloc_, base) == 0x5000 && nlog == 0);
    w32(0x6004, 0);
    vself = 0;
    CHECK(RLazyMadeSingleton(&G, 0x6004, alloc_, vc) == 0x5000 && vself == 0x500c && vslot == 0x10);
    vself = 0;
    CHECK(RLazyMadeSingleton(&G, 0x6004, alloc_, vc) == 0x5000 && vself == 0);
    if (!fails) printf("rleaf79 ok\n");
    return fails;
}
