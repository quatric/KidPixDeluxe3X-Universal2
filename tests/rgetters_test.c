#include "../src/Engine/RGetters.h"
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
    int cnt[8] = {0};
    for (unsigned i = 0; i < kRGetterCount; i++) {
        CHECK(kRGetters[i].kind <= RG_STUB);
        cnt[kRGetters[i].kind]++;
    }
    CHECK(kRGetterCount >= 700 && cnt[RG_STUB] > 100 && cnt[RG_EMPTY] > 200 && cnt[RG_CONST] > 200);
    uint8_t obj[0x400];
    memset(obj, 0, sizeof obj);
    const RGetterEntry *e;
    CHECK((e = RGetterFind(0x3264)) && RGetterRun(e, obj) == 3);
    CHECK((e = RGetterFind(0x0000ddd8)) && RGetterRun(e, obj) == 0);
    obj[0x48] = 0x78;
    obj[0x49] = 0x56;
    obj[0x4a] = 0x34;
    obj[0x4b] = 0x12;
    CHECK(RGetterRun(RGetterFind(0x0000ddd8), obj) == 0x12345678);
    obj[0xfe] = 0xff;
    obj[0xff] = 0xff;
    CHECK(RGetterRun(RGetterFind(0x0000ddf4), obj) == -1);
    CHECK(RGetterRun(RGetterFind(0x00025a32), obj) == 0x24);
    obj[0x58] = 0x10;
    CHECK(RGetterRun(RGetterFind(0x0000deaa), obj) == 0x10 + 0x2a);
    CHECK(RGetterFind(0x1) == NULL);
    if (!fails) printf("rgetters ok\n");
    return fails != 0;
}
