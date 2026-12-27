#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/Engine/RGlyphWalk.h"
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL %s:%d\n", __FILE__, __LINE__);                                                                \
            exit(1);                                                                                                   \
        }                                                                                                              \
    } while (0)
typedef struct {
    int n;
    uint32_t recs[8][5];
    int stopAt;
} Seen;
static int cb(void *c, const uint32_t r[5])
{
    Seen *s = c;
    memcpy(s->recs[s->n++], r, 20);
    return s->n == s->stopAt;
}
int main(void)
{
    uint8_t d[128] = {0};
    /* group 0: entries at 16 (2 entries), extra list at 32; group 1: entries at 24 (1 entry), extra at 48 */
    uint8_t groups[16] = {0, 0, 0, 7, 0, 16, 0, 32, 0, 0, 0, 9, 0, 40, 0, 48};
    d[16 + 1] = 2;
    d[18 + 1] = 65;
    d[20 + 1] = 1;
    d[22 + 1] = 66;
    d[24 + 1] = 2; /* ids 65->loc1, 66->loc2 */
    d[40 + 1] = 1;
    d[42 + 1] = 70;
    d[44 + 1] = 2; /* group1: id 70 -> loc2 */
    d[32 + 1] = 1;
    d[34 + 1] = 5;
    d[36 + 1] = 2; /* extra: off 5 for loc 2 */
    d[48 + 1] = 0;
    uint8_t locs[20] = {0, 0, 1, 0, 0, 9, 0x03, 0x0a, 0, 0, 0, 0, 2, 0, 0, 3, 0x01, 0x02, 0, 0};
    RGlyphTable t = {d, 128, groups, 2, 100, 50, locs, 2, 1000};
    Seen s = {0};
    s.stopAt = -1;
    CHECK(RGlyphWalk(&t, cb, &s) == 0 && s.n == 3);
    CHECK(s.recs[0][0] == 7 && s.recs[0][1] == 65 && s.recs[0][2] == 0 && s.recs[0][3] == 256 + 1000);
    CHECK(s.recs[0][4] == (2u << 24) + (3u << 16) + 9);
    CHECK(s.recs[1][1] == 66 && s.recs[1][2] == 105 && s.recs[1][3] == 512 + 1000 &&
          s.recs[1][4] == (2u << 24) + (1u << 16) + 3);
    CHECK(s.recs[2][0] == 9 && s.recs[2][1] == 70);
    Seen s2 = {0};
    s2.stopAt = 2;
    CHECK(RGlyphWalk(&t, cb, &s2) == 0 && s2.n == 2);
    t.nLocs = 1;
    Seen s3 = {0};
    s3.stopAt = -1;
    CHECK(RGlyphWalk(&t, cb, &s3) == 2 && s3.n == 1);
    groups[5] = 0;
    CHECK(RGlyphWalk(&t, cb, &s3) == 2);
    printf("rglyphwalk ok\n");
    return 0;
}
