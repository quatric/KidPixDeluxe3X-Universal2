#include <stdio.h>
#include "../src/Engine/RStampSets.h"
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
    RStampSets s;
    RStampSetsInit(&s);
    CHECK(RStampSetsSelect(&s, 0) == -1 && RStampSetsNext(&s) == -1 && RStampSetsShow(&s, 0) == -1); // no sets
    CHECK(RStampSetsAdd(&s, 3) == 0 && RStampSetsAdd(&s, 2) == 1);
    CHECK(RStampSetsNext(&s) == -1); // nothing selected: stays
    CHECK(RStampSetsSelect(&s, 1) == 1 && RStampSetsSelect(&s, 3) == -1 && s.selection[0] == 1);
    CHECK(RStampSetsNext(&s) == 2 && RStampSetsNext(&s) == 2); // stops at the last
    CHECK(RStampSetsShow(&s, 1) == -1 && s.current == 1);      // set 1 has no selection yet
    CHECK(RStampSetsSelect(&s, 0) == 0 && RStampSetsShow(&s, 0) == 2 &&
          RStampSetsShow(&s, 1) == 0);                    // each set remembers its own
    CHECK(RStampSetsShow(&s, 5) == -1 && s.current == 1); // out of range changes nothing
    for (int i = 2; i < RSTAMP_MAX_SETS; i++)
        RStampSetsAdd(&s, 1);
    CHECK(RStampSetsAdd(&s, 1) == -1);
    if (!fails) printf("stampsets_test: ok\n");
    return fails;
}
