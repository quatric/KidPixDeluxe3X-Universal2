#include "../src/Engine/RGuarded.h"
#include <stdio.h>
static int fails, ncalls;
static uint32_t last;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
static intptr_t rec(uint32_t t, const intptr_t *a, int n, void *c)
{
    (void)a;
    (void)n;
    (void)c;
    last = t;
    ncalls++;
    return 42;
}
int main(void)
{
    CHECK(kRGuardedCount >= 10);
    for (unsigned i = 1; i < kRGuardedCount; i++)
        CHECK(kRGuarded[i - 1].addr < kRGuarded[i].addr);
    const RGuarded *g = RGuardedFind(0x0002c033);
    CHECK(g && g->notEqual && g->count == 1);
    if (!g) return 1;
    intptr_t p[2] = {0, 0};
    CHECK(RGuardedRun(g, p, rec, NULL) == 0 && ncalls == 0);
    p[0] = 5;
    RGuardedRun(g, p, rec, NULL);
    CHECK(ncalls == 1 && last == 0x0014e843);
    g = RGuardedFind(0x001846ba);
    CHECK(g && !g->notEqual && g->value == 0x6a8);
    if (g) {
        ncalls = 0;
        p[1] = 1;
        RGuardedRun(g, p, rec, NULL);
        CHECK(ncalls == 0);
        p[1] = 0x6a8;
        RGuardedRun(g, p, rec, NULL);
        CHECK(ncalls == 1);
    }
    CHECK(RGuardedFind(3) == NULL);
    if (!fails) printf("rguarded ok\n");
    return fails != 0;
}
