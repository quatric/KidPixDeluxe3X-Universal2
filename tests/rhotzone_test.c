#include <stdio.h>
#include <stdlib.h>
#include "../src/Engine/RHotZone.h"
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            exit(1);                                                                                                   \
        }                                                                                                              \
    } while (0)
int main(void)
{
    RHotBox b = {10, 20, 50, 60};
    CHECK(RHotBoxContains(&b, 1, 1, (20u << 16) | 10));
    CHECK(!RHotBoxContains(&b, 1, 1, (20u << 16) | 50));
    CHECK(!RHotBoxContains(&b, 1, 1, (60u << 16) | 10));
    CHECK(!RHotBoxContains(&b, 1, 2, (30u << 16) | 30));
    double last = 0, el;
    CHECK(!RIdleGate(0.15, 0, &last, &el));
    CHECK(RIdleGate(0.3, 0, &last, &el) && last == 0.3 && el == 0.3);
    CHECK(!RIdleGate(0.35, 0, &last, &el));
    CHECK(RQuickTimeEraserResourceId(1) == 0xdfa);
    printf("rhotzone ok\n");
    return 0;
}
