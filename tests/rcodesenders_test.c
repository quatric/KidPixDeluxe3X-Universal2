#include <stdio.h>
#include <stdlib.h>
#include "../src/Engine/RCodeSenders.h"
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            exit(1);                                                                                                   \
        }                                                                                                              \
    } while (0)
int main(void)
{
    int g = -1;
    CHECK(RCodeSenderLookup(0x0004e102, &g) == 0xf0 && g == 0);
    CHECK(RCodeSenderLookup(0x1, &g) == 0);
    for (unsigned i = 0; i < kRCodeSenderCount; i++)
        CHECK(kRCodeSenders[i].code != 0);
    printf("rcodesenders ok\n");
    return 0;
}
