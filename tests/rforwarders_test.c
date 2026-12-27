#include "../src/Engine/RForwarders.h"
#include <stdio.h>
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
int main(void)
{
    CHECK(kRForwarderCount >= 1200);
    for (unsigned i = 1; i < kRForwarderCount; i++)
        CHECK(kRForwarders[i - 1].addr < kRForwarders[i].addr);
    const RForwarder *f = RForwarderFind(0x00002aaf);
    CHECK(f && f->target == 0x00002a80 && f->nargs == 0);
    CHECK(RForwarderFind(0x2a80) == NULL);
    CHECK(RForwarderResolve(0x00002aaf) == RForwarderResolve(0x00002a80));
    CHECK(RForwarderResolve(0x1) == 0x1);
    for (unsigned i = 0; i < kRForwarderCount; i++)
        CHECK(RForwarderResolve(kRForwarders[i].addr) != kRForwarders[i].addr ||
              kRForwarders[i].target == kRForwarders[i].addr);
    if (!fails) printf("rforwarders ok\n");
    return fails != 0;
}
