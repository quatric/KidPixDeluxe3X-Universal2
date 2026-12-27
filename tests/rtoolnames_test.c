#include <stdio.h>
#include <string.h>
#include "../src/Engine/RToolNames.h"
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
    CHECK(!strcmp(RToolName(0), "RealBrush") && !strcmp(RToolName(43), "Splat") &&
          !strcmp(RToolName(139), "WaterCleaner"));
    CHECK(RToolName(141) == 0 && RToolName(140) == 0 && !strcmp(RToolName(138), ""));
    CHECK(RToolIndex("Rainbow") == 40 && RToolIndex("Kaleidoscope") == 134 && RToolIndex("Nope") == -1);
    for (unsigned i = 0; i < RToolCount; i++)
        if (RToolName(i))
            CHECK(RToolIndex(RToolName(i)) >= 0 &&
                  !strcmp(RToolName((unsigned)RToolIndex(RToolName(i))), RToolName(i)));
    printf(fails ? "%d failures\n" : "all passed\n", fails);
    return fails != 0;
}
