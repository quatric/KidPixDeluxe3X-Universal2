#include <stdio.h>
#include <stdlib.h>
#include "../src/Engine/RMadonna.h"
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            exit(1);                                                                                                   \
        }                                                                                                              \
    } while (0)
int main(void)
{
    CHECK(RMadonnaSubOffset(0) == 0x11c && RMadonnaSubOffset(3) == 0x11c + 3 * 0xfc0);
    CHECK(RMadonnaConstant() == 0xdc0);
    int16_t e[3] = {1, -2, 300};
    RMadonnaDoubleExtents(e);
    CHECK(e[0] == 2 && e[1] == -4 && e[2] == 600);
    printf("rmadonna ok\n");
    return 0;
}
