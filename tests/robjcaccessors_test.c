#include "../src/Engine/RObjcAccessors.h"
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
    RPropBag b;
    memset(&b, 0, sizeof b);
    int f = 0;
    CHECK(RObjcAccessorRun(&b, 0x001a4574, 0, &f) == 0 && f == 1); /* getter of _delegate, never set */
    RObjcAccessorRun(&b, 0x001a457f, 0x1234, &f);                  /* set-if-changed setter */
    CHECK(RObjcAccessorRun(&b, 0x001a4574, 0, &f) == 0x1234);
    CHECK(RObjcAccessorRun(&b, 0x001a4592, 0, &f) == 0); /* _countDownTimer non-nil test */
    RPropSet(&b, "_countDownTimer", 5);
    CHECK(RObjcAccessorRun(&b, 0x001a4592, 0, &f) == 1);
    RObjcAccessorRun(&b, 0xdeadbeef, 0, &f);
    CHECK(f == 0);
    /* every setter stores a value that its ivar getter reads back at the right width */
    unsigned tested = 0;
    for (unsigned i = 0; i < kRObjcAccessorCount; i++) {
        const RObjcAccessor *s = &kRObjcAccessors[i];
        if (s->kind != ROBJC_SET) continue;
        for (unsigned j = 0; j < kRObjcAccessorCount; j++) {
            const RObjcAccessor *g = &kRObjcAccessors[j];
            if (g->kind != ROBJC_GET || strcmp(g->ivar, s->ivar) != 0) continue;
            RObjcAccessorRun(&b, s->address, 0x12345678u, &f);
            uint32_t want = s->width == 1 ? 0x78 : s->width == 2 ? 0x5678 : 0x12345678u;
            if (g->width < s->width) want &= g->width == 1 ? 0xff : 0xffff;
            CHECK(RObjcAccessorRun(&b, g->address, 0, &f) == want);
            tested++;
        }
    }
    CHECK(tested > 0);
    CHECK(kRObjcAccessorCount > 40);
    if (!fails) printf("robjcaccessors ok\n");
    return fails != 0;
}
