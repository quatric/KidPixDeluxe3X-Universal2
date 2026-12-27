#include "../src/Engine/RMicro.h"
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
int main(void)
{
    CHECK(kRMicroCount >= 100);
    static uint8_t obj[0x2000];
    const RMicroFn *f = RMicroFind(0x0000de32);
    CHECK(f && f->count == 1);
    intptr_t args[2] = {(intptr_t)obj, 0x1234};
    RMicroRun(f, args);
    CHECK(obj[286] == 0x34 && obj[287] == 0x12);
    f = RMicroFind(0x001af1a0);
    memset(obj, 0xff, 16);
    intptr_t a1[1] = {(intptr_t)obj};
    RMicroRun(f, a1);
    CHECK(obj[0] == 0 && obj[7] == 0 && obj[8] == 0 && obj[9] == 0 && obj[10] == 1 && obj[11] == 0);
    for (unsigned i = 0; i < kRMicroCount; i++) {
        const RMicroFn *g = &kRMicroFns[i];
        CHECK(g->count > 0 && g->first + g->count <= 100000);
    }
    CHECK(RMicroFind(1) == NULL);
    if (!fails) printf("rmicro ok\n");
    return fails != 0;
}
