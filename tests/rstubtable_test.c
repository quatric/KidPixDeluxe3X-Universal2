#include "../src/Engine/RStubTable.h"
#include <stdio.h>
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
static uint32_t L[5];
static uint32_t call(uint32_t f, uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    L[0] = f;
    L[1] = a;
    L[2] = b;
    L[3] = c;
    L[4] = d;
    return 7;
}
int main(void)
{
    int found;
    CHECK(RStubRun(0x0000e5fb, call, &found) == 7 && found && L[0] == 0x154fa && L[1] == 0x379e64 && L[2] == 0);
    RStubRun(0x000508ba, call, &found);
    CHECK(found && L[0] == 0x329e4 && L[1] == 0 && L[2] == 0);
    RStubRun(0x00063086, call, &found);
    CHECK(L[1] == 1);
    RStubRun(0x00000001, call, &found);
    CHECK(!found);
    for (unsigned i = 1; i < kRStubRowCount; i++)
        CHECK(kRStubRows[i - 1].address < kRStubRows[i].address);
    CHECK(kRStubRowCount == 60);
    if (fails) return 1;
    puts("rstubtable ok");
    return 0;
}
