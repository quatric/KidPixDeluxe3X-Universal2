#include "../src/Engine/RTrivial.h"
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
static uint32_t gcallee, gtarget, garg;
static int gslot, ghas;
static uint32_t disp(uint32_t c, int isSlot, uint32_t t, uint32_t a, int h)
{
    gcallee = c;
    gslot = isSlot;
    gtarget = t;
    garg = a;
    ghas = h;
    return 7;
}
int main(void)
{
    RPropBag g;
    memset(&g, 0, sizeof g);
    int f = 0;
    CHECK(RGlobalRun(&g, 0x0000325a, 0, &f) == 0x00291fdc && f == 1); /* &DAT_00291fdc */
    CHECK(RGlobalRun(&g, 0x00003250, 0, &f) == 0);                    /* DAT_00370438 unset */
    RGlobalRun(&g, 0x000a7120, 9, &f);
    CHECK(RGlobalRun(&g, 0x000a7120, 0, &f) == 0); /* the setter does not read */
    RGlobalRun(&g, 0xdead, 0, &f);
    CHECK(f == 0);
    unsigned both = 0;
    for (unsigned i = 0; i < kRGlobalAccessorCount; i++)
        if (kRGlobalAccessors[i].kind == RGLOBAL_SET)
            for (unsigned j = 0; j < kRGlobalAccessorCount; j++)
                if (kRGlobalAccessors[j].kind == RGLOBAL_GET &&
                    kRGlobalAccessors[j].data == kRGlobalAccessors[i].data) {
                    RGlobalRun(&g, kRGlobalAccessors[i].address, 0x55, &f);
                    CHECK(RGlobalRun(&g, kRGlobalAccessors[j].address, 0, &f) == 0x55 ||
                          kRGlobalAccessors[j].width < 4);
                    both++;
                }
    uint32_t obj[4] = {0, 0, 0, 0};
    CHECK(kRVptrInitCount > 0);
    for (unsigned i = 0; i < kRVptrInitCount; i++) {
        memset(obj, 0, sizeof obj);
        CHECK(RVptrInitRun(obj, kRVptrInits[i].address, 99) == 1 && obj[0] == kRVptrInits[i].vtable &&
              obj[1] == (kRVptrInits[i].copiesArg ? 99u : 0u));
    }
    CHECK(RVptrInitRun(obj, 0xdead, 1) == 0);
    RPropBag b;
    memset(&b, 0, sizeof b);
    CHECK(kRForwardAccessorCount > 0);
    for (unsigned i = 0; i < kRForwardAccessorCount; i++) {
        const RForwardAccessor *a = &kRForwardAccessors[i];
        RPropSet(&b, a->ivar, 0x1000 + i);
        uint32_t r = RForwardRun(&b, a->address, 5, disp, &f);
        CHECK(f == 1 && gcallee == a->callee && gslot == a->isSlot && gtarget == 0x1000 + i && ghas == a->hasArg &&
              (a->hasArg ? garg == 5 : 1) && r == (a->returns ? 7u : 0u));
    }
    RForwardRun(&b, 0xdead, 0, disp, &f);
    CHECK(f == 0);
    (void)both;
    if (!fails) printf("rtrivial ok\n");
    return fails != 0;
}
