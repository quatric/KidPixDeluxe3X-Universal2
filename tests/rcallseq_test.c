#include "../src/Engine/RCallSeq.h"
#include <stdio.h>
static int fails, ncalls;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
static uint32_t seen[8];
static intptr_t rec(uint32_t target, const intptr_t *args, int nargs, void *ctx)
{
    (void)args;
    (void)nargs;
    (void)ctx;
    if (ncalls < 8) seen[ncalls] = target;
    return 100 + ncalls++;
}
int main(void)
{
    CHECK(kRCallSeqCount >= 100);
    for (unsigned i = 1; i < kRCallSeqCount; i++)
        CHECK(kRCallSeqs[i - 1].addr < kRCallSeqs[i].addr);
    const RCallSeq *s = RCallSeqFind(0x00009efc);
    CHECK(s && s->count == 3 && s->nlocals == 2);
    if (!s) return 1;
    intptr_t params[4] = {1, 2, 3, 4}, locals[4] = {0};
    intptr_t r = RCallSeqRun(s, params, locals, rec, NULL);
    CHECK(ncalls == 3 && seen[0] == 0x00009e62 && seen[1] == 0x00009ebe && seen[2] == 0x00009e6e && r == 0);
    CHECK(RCallSeqFind(5) == NULL);
    if (!fails) printf("rcallseq ok\n");
    return fails != 0;
}
