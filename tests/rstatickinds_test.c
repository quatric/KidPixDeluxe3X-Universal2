#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/Engine/RStaticKinds.h"
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            exit(1);                                                                                                   \
        }                                                                                                              \
    } while (0)
int main(void)
{
    CHECK(kRStaticKindCount == 136);
    const RStaticKind *k = RStaticKindFor(0x0000647e);
    CHECK(k && (k->flags & RSK_NAMES) && (k->flags & RSK_ATEXIT) && strcmp(k->names, "AlphabetSounds.strings") == 0);
    k = RStaticKindFor(0x00006716);
    CHECK(k && strcmp(k->names, "KPD3.cfg|KPD3.ini") == 0);
    k = RStaticKindFor(0x000039e6);
    CHECK(k && (k->flags & RSK_BIND_APP) && (k->flags & RSK_CONSTS));
    CHECK(RStaticKindFor(0x1) == NULL);
    unsigned binds = 0;
    for (unsigned i = 0; i < kRStaticKindCount; i++)
        binds += (kRStaticKinds[i].flags & RSK_BIND_APP) != 0;
    CHECK(binds > 20);
    printf("rstatickinds ok\n");
    return 0;
}
