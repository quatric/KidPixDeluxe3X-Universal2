#include "../src/Engine/RExterns.h"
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
    CHECK(kRExternCount >= 700);
    for (unsigned i = 1; i < kRExternCount; i++)
        CHECK(kRExterns[i - 1].addr < kRExterns[i].addr);
    CHECK(RExternCountOf(RX_STRING_DISPOSE) > 90 && RExternCountOf(RX_OBJC_SEND) > 150 &&
          RExternCountOf(RX_DELETE) > 80);
    const RExternEntry *e = RExternFind(0x00016396 + 0);
    CHECK(e == NULL);
    unsigned total = 0;
    for (int k = 0; k <= RX_STRING_DISPOSE; k++)
        total += RExternCountOf(k);
    CHECK(total == kRExternCount);
    for (unsigned i = 0; i < kRExternCount; i++) {
        CHECK(kRExterns[i].symbol[0] != 0 && kRExterns[i].nstmts >= 1);
        if (kRExterns[i].klass == RX_OBJC_SEND) CHECK(strstr(kRExterns[i].text, "objc_msgSend") != NULL);
    }
    CHECK(RExternFind(kRExterns[5].addr) == &kRExterns[5] && RExternFind(1) == NULL);
    if (!fails) printf("rexterns ok\n");
    return fails != 0;
}
