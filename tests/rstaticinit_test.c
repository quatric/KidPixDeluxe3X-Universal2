#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/Engine/RStaticInit.h"
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            exit(1);                                                                                                   \
        }                                                                                                              \
    } while (0)
static uint8_t image[0x20000];
int main(void)
{
    const uint32_t base = 0x370000;
    CHECK(RStaticInitCount > 25 && RStaticWriteCount > 100);
    /* FUN_00006608 sets the template rect at 0x37a6c0 to (0, 0, 40, 40) */
    CHECK(RStaticInitRun(0x6608, 0, 0xffff, image, sizeof image, base) == 0);
    CHECK(RStaticInitRun(0x6608, 1, 0, image, sizeof image, base) == 0);
    CHECK(image[0x37a6c4 - base] == 0);
    int n = RStaticInitRun(0x6608, 1, 0xffff, image, sizeof image, base);
    CHECK(n == 4 && image[0x37a6c4 - base] == 0x28 && image[0x37a6c6 - base] == 0x28 && image[0x37a6c0 - base] == 0);
    /* FUN_00003aa0: color bytes and an ARGB word */
    CHECK(RStaticInitRun(0x3aa0, 1, 0xffff, image, sizeof image, base) == 5);
    CHECK(image[0x3717e1 - 0x370000] == 0xff && image[0x379ee8 - base + 3] == 0xff);
    CHECK(RStaticInitRun(0x1234, 1, 0xffff, image, sizeof image, base) == -1);
    CHECK(RStaticInitRun(0x6608, 1, 0xffff, image, 16, base) == -1);
    /* every function in the table applies cleanly over the data segment range */
    static uint8_t big[0x40000];
    for (int i = 0; i < RStaticInitCount; i++)
        CHECK(RStaticInitRun(RStaticInits[i].function, 1, 0xffff, big, sizeof big, 0x36f000) == RStaticInits[i].count);
    printf("rstaticinit ok\n");
    return 0;
}
