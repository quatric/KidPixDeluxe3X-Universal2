#include "../src/Engine/RObjcAccessors2.h"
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
static char log_[16][64];
static int nlog;
static uint32_t msg(void *ctx, uint32_t recv, const char *cls, const char *sel, uint32_t arg)
{
    (void)ctx;
    if (nlog < 16) snprintf(log_[nlog], 64, "%u %s %s %u", recv, cls, sel, arg);
    nlog++;
    return strcmp(sel, "retain") == 0 ? recv : 100 + (uint32_t)nlog;
}
int main(void)
{
    for (unsigned i = 0; i < kRObjcAccessor2Count; i++) {
        const RObjcAccessor2 *a = &kRObjcAccessors2[i];
        RPropBag bag;
        memset(&bag, 0, sizeof bag);
        int found = 0;
        nlog = 0;
        uint32_t r;
        switch (a->kind) {
        case ROBJC2_GET:
            RPropSet(&bag, a->ivar, 0x1234);
            CHECK(RObjcAccessor2Run(&bag, a->address, 0, msg, 0, &found) == 0x1234 && found && nlog == 0);
            break;
        case ROBJC2_LAZY_NEW:
        case ROBJC2_LAZY_ALLOC:
            r = RObjcAccessor2Run(&bag, a->address, 0, msg, 0, &found);
            CHECK(found && r != 0 && RPropGet(&bag, a->ivar) == r && nlog == (a->kind == ROBJC2_LAZY_NEW ? 1 : 2));
            CHECK(RObjcAccessor2Run(&bag, a->address, 0, msg, 0, &found) == r &&
                  nlog == (a->kind == ROBJC2_LAZY_NEW ? 1 : 2));
            break;
        default:
            RPropSet(&bag, a->ivar, 5);
            CHECK(RObjcAccessor2Run(&bag, a->address, 9, msg, 0, &found) == 0 && found);
            CHECK(RPropGet(&bag, a->ivar) == 9 && nlog == 2 && strcmp(log_[0], "5  release 0") == 0);
            nlog = 0;
            RObjcAccessor2Run(&bag, a->address, 9, msg, 0, &found);
            CHECK(nlog == 0);
        }
    }
    {
        RPropBag bag;
        memset(&bag, 0, sizeof bag);
        int found = 1;
        RObjcAccessor2Run(&bag, 0xdeadbeef, 0, msg, 0, &found);
        CHECK(!found);
    }
    printf(fails ? "FAILED %d\n" : "OK %u rows\n", fails ? fails : kRObjcAccessor2Count);
    return fails != 0;
}
