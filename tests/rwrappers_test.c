#include "../src/Engine/RWrappers.h"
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
    CHECK(kRWrapperCount >= 50);
    for (unsigned i = 1; i < kRWrapperCount; i++)
        CHECK(kRWrappers[i - 1].addr < kRWrappers[i].addr);
    const RWrapper *w = RWrapperFind(0x0011d270);
    CHECK(w && w->target == 0x0011ccbe && w->nargs == 4 && w->mode == 0);
    intptr_t params[3] = {10, 20, 30}, out[6];
    RWrapperArgs(w, params, out);
    CHECK(out[0] == 10 && out[1] == 20 && out[2] == 30 && out[3] == 1);
    w = RWrapperFind(0x0011d29a);
    CHECK(w && w->mode == 3 && w->args[3].value == 0 && RWrapperResult(w, 7) == 7);
    w = RWrapperFind(0x000776d0);
    CHECK(w && w->mode == 2 && RWrapperResult(w, 0) == 1 && RWrapperResult(w, 5) == 0);
    w = RWrapperFind(0x000923ac);
    CHECK(w && w->args[1].kind == RW_STR);
    RWrapperArgs(w, params, out);
    CHECK(!strcmp((const char *)out[1], "UserDictionary"));
    CHECK(RWrapperFind(5) == NULL);
    if (!fails) printf("rwrappers ok\n");
    return fails != 0;
}
