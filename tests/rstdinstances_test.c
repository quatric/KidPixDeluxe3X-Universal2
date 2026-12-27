#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/Engine/RStdInstances.h"
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            exit(1);                                                                                                   \
        }                                                                                                              \
    } while (0)
static int destroyed[8], nd;
static void d(uint32_t v)
{
    destroyed[nd++] = (int)v;
}
int main(void)
{
    CHECK(kRStdInstanceCount == 86);
    int cnt[5] = {0};
    for (unsigned i = 0; i < kRStdInstanceCount; i++)
        cnt[kRStdInstances[i].kind]++;
    CHECK(cnt[RSTD_ERASE4] == 22 && cnt[RSTD_COPYBACK4] == 50 && cnt[RSTD_COPYBACK2] == 2 &&
          cnt[RSTD_DESTROY_BACK] == 12);
    uint32_t v[5] = {1, 2, 3, 4, 5};
    uint8_t *end = (uint8_t *)(v + 5);
    CHECK(RStdErase4(&end, (uint8_t *)(v + 1)) == (void *)(v + 1) && v[1] == 3 && v[3] == 5 &&
          end == (uint8_t *)(v + 4));
    CHECK(RStdErase4(&end, (uint8_t *)(v + 3)) == (void *)(v + 3) && end == (uint8_t *)(v + 3));
    uint32_t src[3] = {7, 8, 9}, dst[5] = {0};
    CHECK(RStdCopyBackward(src, src + 3, dst + 5, 4) == dst + 2 && dst[2] == 7 && dst[4] == 9 && dst[1] == 0);
    uint16_t s2[2] = {1, 2}, d2[4] = {0};
    CHECK(RStdCopyBackward(s2, s2 + 2, d2 + 4, 2) == d2 + 2 && d2[3] == 2);
    uint32_t arr[3] = {10, 20, 30};
    uint8_t *begin = (uint8_t *)arr, *e = (uint8_t *)(arr + 3);
    CHECK(RStdDestroyBackward(&e, &begin, d) == d && nd == 3 && destroyed[0] == 30 && destroyed[2] == 10 && e == begin);
    printf("rstdinstances ok\n");
    return 0;
}
