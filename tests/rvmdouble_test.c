#include "../src/Engine/RVm.h"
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
static uint8_t M[0x1000];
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
static uint32_t nocall(void *c, const char *n, uint32_t s, const uint32_t *a, int na)
{
    return 0;
}
#define IMM(v)      {0, (v), 0, 0}
#define TMP(lo, hi) {7, (lo), (hi), 0}
#define NONE        {8, 0, 0, 0}
static uint32_t lo(double d)
{
    uint64_t v;
    memcpy(&v, &d, 8);
    return (uint32_t)v;
}
static uint32_t hi(double d)
{
    uint64_t v;
    memcpy(&v, &d, 8);
    return (uint32_t)(v >> 32);
}
static double run(const RVmOp *ops, int n, uint32_t *out)
{
    RVmPort p = {0, n, ops, 0};
    *out = RVmRun(&G, &p, NULL, 0x800, nocall, NULL);
    return 0;
}
int main(void)
{
    /* t0:t1 = 6.0 ; t2:t3 = 4.0 ; t4:t5 = t0:t1 / t2:t3 ; return D2I(t4:t5 * 10.0) */
    RVmOp ops[] = {
        {RVM_STORE, {7, 0, 0, 4}, IMM(lo(6.0)), {NONE}, 0, -1, NULL, 0, 0, 0},
        {RVM_STORE, {7, 1, 0, 4}, IMM(hi(6.0)), {NONE}, 0, -1, NULL, 0, 0, 0},
        {RVM_STORE, {7, 2, 0, 4}, IMM(lo(4.0)), {NONE}, 0, -1, NULL, 0, 0, 0},
        {RVM_STORE, {7, 3, 0, 4}, IMM(hi(4.0)), {NONE}, 0, -1, NULL, 0, 0, 0},
        {RVM_DARITH, TMP(0, 1), TMP(2, 3), {NONE}, 0, 4, NULL, 0, 5, RVM_DDIV},
        {RVM_STORE, {7, 6, 0, 4}, IMM(lo(10.0)), {NONE}, 0, -1, NULL, 0, 0, 0},
        {RVM_STORE, {7, 7, 0, 4}, IMM(hi(10.0)), {NONE}, 0, -1, NULL, 0, 0, 0},
        {RVM_DARITH, TMP(4, 5), TMP(6, 7), {NONE}, 0, 8, NULL, 0, 9, RVM_DMUL},
        {RVM_DARITH, TMP(8, 9), NONE, {NONE}, 0, 10, NULL, 0, -1, RVM_D2I},
        {RVM_RET, {7, 10, 0, 0}, NONE, {NONE}, 0, -1, NULL, 0, 0, 0},
    };
    uint32_t r;
    run(ops, 10, &r);
    CHECK(r == 15);
    /* I2D, U2D, F2D, D2F, DNAN, DSET, D2U, DABS */
    RVmOp o2[] = {
        {RVM_DARITH, IMM(0xfffffffe), NONE, {NONE}, 0, 0, NULL, 0, 1, RVM_I2D},
        {RVM_DARITH, TMP(0, 1), NONE, {NONE}, 0, 2, NULL, 0, 3, RVM_DABS},
        {RVM_DARITH, TMP(2, 3), NONE, {NONE}, 0, 4, NULL, 0, -1, RVM_D2I},
        {RVM_RET, {7, 4, 0, 0}, NONE, {NONE}, 0, -1, NULL, 0, 0, 0},
    };
    run(o2, 4, &r);
    CHECK(r == 2);
    RVmOp o3[] = {
        {RVM_DARITH, IMM(0xfffffffe), NONE, {NONE}, 0, 0, NULL, 0, 1, RVM_U2D},
        {RVM_DARITH, TMP(0, 1), NONE, {NONE}, 0, 2, NULL, 0, -1, RVM_D2U},
        {RVM_RET, {7, 2, 0, 0}, NONE, {NONE}, 0, -1, NULL, 0, 0, 0},
    };
    run(o3, 3, &r);
    CHECK(r == 0xfffffffe);
    float f = 2.5f;
    uint32_t fb;
    memcpy(&fb, &f, 4);
    RVmOp o4[] = {
        {RVM_DARITH, IMM(fb), NONE, {NONE}, 0, 0, NULL, 0, 1, RVM_F2D},
        {RVM_DARITH, TMP(0, 1), NONE, {NONE}, 0, 2, NULL, 0, -1, RVM_D2F},
        {RVM_RET, {7, 2, 0, 0}, NONE, {NONE}, 0, -1, NULL, 0, 0, 0},
    };
    run(o4, 3, &r);
    CHECK(r == fb);
    RVmOp o5[] = {
        {RVM_STORE, {7, 0, 0, 4}, IMM(0), {NONE}, 0, -1, NULL, 0, 0, 0},
        {RVM_STORE, {7, 1, 0, 4}, IMM(0x7ff80000u), {NONE}, 0, -1, NULL, 0, 0, 0},
        {RVM_DARITH, TMP(0, 1), NONE, {NONE}, 0, 2, NULL, 0, -1, RVM_DNAN},
        {RVM_DARITH, TMP(0, 1), TMP(0, 1), {NONE}, 0, 3, NULL, 0, -1, RVM_DSET + RVM_NE},
        {RVM_DARITH, TMP(0, 1), TMP(0, 1), {NONE}, 0, 4, NULL, 0, -1, RVM_DSET + RVM_LE},
        {RVM_DARITH, TMP(0, 1), NONE, {NONE}, 0, 5, NULL, 0, -1, RVM_D2I},
        {RVM_RET, {7, 2, 0, 0}, NONE, {NONE}, 0, -1, NULL, 0, 0, 0},
    };
    run(o5, 7, &r);
    CHECK(r == 1);
    RVmOp o6[] = {
        {RVM_STORE, {7, 0, 0, 4}, IMM(0), {NONE}, 0, -1, NULL, 0, 0, 0},
        {RVM_STORE, {7, 1, 0, 4}, IMM(0x7ff80000u), {NONE}, 0, -1, NULL, 0, 0, 0},
        {RVM_DARITH, TMP(0, 1), TMP(0, 1), {NONE}, 0, 2, NULL, 0, -1, RVM_DSET + RVM_NE},
        {RVM_DARITH, TMP(0, 1), TMP(0, 1), {NONE}, 0, 3, NULL, 0, -1, RVM_DSET + RVM_LE},
        {RVM_RET, {7, 2, 0, 0}, NONE, {NONE}, 0, -1, NULL, 0, 0, 0},
    };
    run(o6, 5, &r);
    CHECK(r == 1);
    run(o6, 4, &r);
    CHECK(r == 0);
    printf(fails ? "FAILED %d\n" : "OK\n", fails);
    return fails != 0;
}
