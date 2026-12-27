#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/Engine/RMsAdpcm.h"
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            exit(1);                                                                                                   \
        }                                                                                                              \
    } while (0)
static int16_t be(const uint8_t *p)
{
    return (int16_t)(p[0] << 8 | p[1]);
}
int main(void)
{
    /* mono block: predictor 0 (coef 256,0), delta 16 (stored low byte first), samples 100 and 50,
       then two bytes of nibbles 0x7, 0x1, 0x8, 0xF */
    uint8_t blk[7 + 2] = {0, 16, 0, 100, 0, 50, 0, 0x71, 0x8f};
    uint8_t out[16];
    uint32_t n = 9;
    RMsAdpcmDecode(blk, &n, out, 1, 9, 6);
    CHECK(n == 12);                             /* 6 frames x 2 bytes */
    CHECK(be(out) == 50 && be(out + 2) == 100); /* header: older sample first */
    /* sample 3: nibble 7, delta 16, pred = 100*256>>8 = 100 -> 100 + 7*16 = 212 */
    CHECK(be(out + 4) == 212);
    /* delta becomes 16*614>>8 = 38 after nibble 7; nibble 1 adds 38 to the repeated predictor */
    CHECK(be(out + 6) == 250);
    /* delta is then 38*230>>8 = 34; nibble 8 is -8: 250 - 8*34 */
    CHECK(be(out + 8) == -22);
    /* stereo: one block, nibbles 0 for both channels leave the predictions unchanged */
    uint8_t st[14 + 1] = {0, 0, 16, 0, 16, 0, 10, 0, 20, 0, 0, 0, 0, 0, 0};
    uint8_t so[16];
    uint32_t sn = 15;
    RMsAdpcmDecode(st, &sn, so, 2, 15, 3);
    CHECK(sn == 12);
    CHECK(be(so) == 0 && be(so + 2) == 0 && be(so + 4) == 10 && be(so + 6) == 20);
    CHECK(be(so + 8) == 10 && be(so + 10) == 20);
    CHECK(RMsAdpcmAdapt[8] == 768 && RMsAdpcmCoef1[5] == 460 && RMsAdpcmCoef2[6] == -232);
    printf("rmsadpcm ok\n");
    return 0;
}
