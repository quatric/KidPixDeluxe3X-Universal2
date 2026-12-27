#include "../src/Engine/RCtorScripts.h"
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
static void w8(uint32_t a, uint8_t v)
{
    M[a] = v;
}
static const RGuest70 G = {r32, r16, w32, w16, w8};
static uint32_t bc, bobj;
static int bn, nbase;
static void base(uint32_t callee, uint32_t obj, const uint32_t *args, int n)
{
    (void)args;
    bc = callee;
    bobj = obj;
    bn = n;
    nbase++;
}
int main(void)
{
    uint32_t params[8] = {0, 0x100, 0x2222, 0x3333, 0x4444, 0x5555, 0x6666, 0x7777};
    memset(M, 0xee, sizeof M);
    CHECK(RCtorScriptRun(&G, 0x100, 0x0009d850, params, base) ==
          1); /* base call, vtable, two arguments, zero, a code address */
    CHECK(nbase == 1 && bc == 0x9d800 && bobj == 0x100 && r32(0x100) == 0x34b518 && r32(0x100 + 0x958) == 0x2222 &&
          r32(0x100 + 0x95c) == 0x3333 && r32(0x100 + 0x960) == 0 && r32(0x104) == 0x9cf4d);
    CHECK(RCtorScriptRun(&G, 0x100, 0xdeadbeef, params, base) == 0);
    /* every script runs and its stores land (checked against a replay of the script on a second memory) */
    for (unsigned i = 0; i < kRCtorScriptCount; i++) {
        const RCtorScript *s = &kRCtorScripts[i];
        memset(M, 0xee, sizeof M);
        nbase = 0;
        CHECK(RCtorScriptRun(&G, 0x100, s->address, params, base) == 1);
        int calls = 0, last_store_off = -1;
        (void)last_store_off;
        for (int k = 0; k < s->nops; k++)
            if (s->ops[k].kind == 0) calls++;
        CHECK(nbase == calls);
        for (int k = s->nops - 1; k >= 0; k--) {
            const RCtorOp *op = &s->ops[k];
            if (op->kind != 1) continue;
            uint32_t want = op->a[0].isParam ? params[op->a[0].v] : op->a[0].v;
            int later = 0;
            for (int j = k + 1; j < s->nops; j++)
                if (s->ops[j].kind == 1 && s->ops[j].target < op->target + (uint32_t)op->width &&
                    op->target < s->ops[j].target + (uint32_t)s->ops[j].width)
                    later = 1;
            if (later) continue;
            uint32_t got = op->width == 4   ? r32(0x100 + op->target)
                           : op->width == 2 ? (uint16_t)r16(0x100 + op->target)
                                            : M[0x100 + op->target];
            uint32_t mask = op->width == 4 ? 0xffffffffu : op->width == 2 ? 0xffffu : 0xffu;
            CHECK(got == (want & mask));
        }
    }
    CHECK(kRCtorScriptCount > 20);
    if (!fails) printf("rctorscripts ok\n");
    return fails != 0;
}
