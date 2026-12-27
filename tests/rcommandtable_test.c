// The extracted command table of FUN_00047dfc: sorted, no duplicates, and spot checks against the decompilation.
#include <stdio.h>
#include "../src/Engine/RCommandTable.h"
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
    for (int i = 1; i < RCOMMAND_COUNT; i++)
        CHECK(RCommandEvents[i - 1].command < RCommandEvents[i].command);
    CHECK(RCommandEventFor(102) == 0x19cc && RCommandEventFor(103) == 0x19f5 && RCommandEventFor(211) == 0x1a00 &&
          RCommandEventFor(219) == 0x107);
    CHECK(RCommandEventFor(101) == 0 && RCommandEventFor(111) == -1 && RCommandEventFor(9999) == -1);
    printf(fails ? "%d failed\n" : "all passed\n", fails);
    return fails != 0;
}
