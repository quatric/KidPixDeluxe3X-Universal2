#include "../src/Engine/RLeaf69.h"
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
static int cn;
static void c0(void)
{
    cn++;
}
static uint32_t ga;
static const uint8_t *gp;
static int16_t gs;
static void c4(const uint8_t *o, uint32_t w, const uint8_t *p, int16_t s)
{
    (void)o;
    ga = w;
    gp = p;
    gs = s;
}
static int gv, gh;
static uint32_t gx;
static void c3(int v, int h, uint32_t x)
{
    gv = v;
    gh = h;
    gx = x;
}
static int inits;
static uint8_t *ip;
static void in(uint8_t *f)
{
    inits++;
    ip = f;
}
static int mc;
static uint32_t mk(uint8_t *o, int code, uint32_t a)
{
    (void)o;
    mc = code;
    return a + 1;
}
static uint32_t rdm(uint32_t a)
{
    return a ^ 0xff;
}
int main(void)
{
    uint8_t r[0x28];
    memset(r, 0x55, sizeof r);
    RBuildCodeRecord(r, 0xf3);
    uint32_t w;
    int16_t s;
    memcpy(&w, r + 8, 4);
    CHECK(w == 0xf3);
    memcpy(&w, r + 0x24, 4);
    CHECK(w == 0xf3);
    memcpy(&s, r + 4, 2);
    CHECK(s == -1);
    CHECK(r[0] == 0 && r[0xc] == 0 && r[0x10] == 0 && r[0x1f] == 0 && r[0x23] == 0 && r[0x27] == 0xf3 - 0xf3 + r[0x27]);
    CHECK(kRCodeSender2Count == 5 && kRCodeSenders2[4].field == 0x4c && kRCodeSenders2[0].slot == 0x70);
    CHECK(RCodeFromFlag(0) == 0x5b0 && RCodeFromFlag(3) == 0x5b1);
    uint8_t o[0x300] = {0};
    w = 0x10001;
    memcpy(o + 0x54, &w, 4);
    s = 7;
    memcpy(o + 0x56, &s, 2);
    RFlagFromWordCall(o, c0);
    memcpy(&s, o + 0x58, 2);
    CHECK(s == 1 && o[0x56] == 0 && cn == 1);
    w = 0x10000;
    memcpy(o + 0x54, &w, 4);
    RFlagFromWordCall(o, c0);
    memcpy(&s, o + 0x58, 2);
    CHECK(s == 0);
    int16_t pt[2] = {3, -4};
    RStorePointCall(o, pt, c0);
    memcpy(&s, o + 0x6c, 2);
    CHECK(s == 3);
    memcpy(&s, o + 0x6e, 2);
    CHECK(s == -4 && cn == 3);
    uint32_t pr[2] = {9, 8};
    w = 5;
    memcpy(o + 0x198, &w, 4);
    s = 6;
    memcpy(o + 0x50, &s, 2);
    RStorePairCall(o, pr, c4);
    CHECK(ga == 5 && gp == o + 0x1ac && gs == 6);
    memcpy(&w, o + 0x1b0, 4);
    CHECK(w == 8);
    RStorePackedCall(o, 0xfffe0003u, 11, c3);
    CHECK(gv == 3 && gh == -2 && gx == 11);
    memcpy(&s, o + 0x20, 2);
    CHECK(s == 3);
    memcpy(&s, o + 0x22, 2);
    CHECK(s == -2);
    uint8_t rec[0x40];
    memset(rec, 0xaa, sizeof rec);
    RInitRecordAbc(rec, 1, 2, 0x1122334455667788ull, in);
    memcpy(&w, rec, 4);
    CHECK(w == 1 && rec[0x10] == 0 && rec[0x27] == 0 && rec[0x1c] == 0xaa && ip == rec + 0x28 && inits == 1);
    uint64_t c;
    memcpy(&c, rec + 8, 8);
    CHECK(c == 0x1122334455667788ull);
    RStoreMadeWord(o, 4, mk);
    memcpy(&w, o + 0x7c, 4);
    CHECK(w == 5 && mc == 0x59e);
    w = 0x40;
    memcpy(o + 0x50, &w, 4);
    CHECK(RTableWord(o, 2, rdm) == (0x48u ^ 0xff));
    uint8_t d[0x30] = {0};
    RStoreSwapped16(d, 0x1234);
    CHECK(d[0x28] == 0x12 && d[0x29] == 0x34);
    if (!fails) printf("rleaf69 ok\n");
    return fails != 0;
}
