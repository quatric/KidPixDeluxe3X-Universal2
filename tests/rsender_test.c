#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include "../src/Engine/RSender.h"
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            exit(1);                                                                                                   \
        }                                                                                                              \
    } while (0)
int main(void)
{
    RSenderEvent e;
    RSenderBuild(&e, 5, 9, 77, 3);
    CHECK(sizeof e == 0x28 && offsetof(RSenderEvent, source) == 0x14 && offsetof(RSenderEvent, targetCopy) == 0x24);
    CHECK(e.kind == 0 && e.what == 0xffff && e.target == 9 && e.targetCopy == 9);
    CHECK(e.source == 5 && e.value == 77 && e.code == 3 && e.extra == 0);
    RSenderBuildExtra(&e, 1, 2, 3, 4, 99);
    CHECK(e.extra == 99 && e.source == 1);
    printf("rsender ok\n");
    return 0;
}
