#include <stdio.h>
#include <stdlib.h>
#include "../src/Engine/RInputRegistry.h"
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            exit(1);                                                                                                   \
        }                                                                                                              \
    } while (0)
int main(void)
{
    RInputRegistry r;
    RInputRegistryInit(&r);
    int a, b, c;
    CHECK(RInputRegister(&r, &a) && RInputRegister(&r, &b) && RInputRegister(&r, &c));
    CHECK(!RInputRegister(&r, &b));
    CHECK(r.count == 3 && r.items[0] == &c && r.items[2] == &a);
    CHECK(RInputUnregister(&r, &b) && r.count == 2 && r.items[1] == &a);
    CHECK(!RInputUnregister(&r, &b));
    CHECK(RInputRegistryFind(&r, &a) == 1 && RInputRegistryFind(&r, &b) == -1);
    CHECK(RInputDefaultHandler() == 0);
    RInputRegistryFree(&r);
    printf("rinputregistry ok\n");
    return 0;
}
