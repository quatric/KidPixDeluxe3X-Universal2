#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/Engine/RIma.h"
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            exit(1);                                                                                                   \
        }                                                                                                              \
    } while (0)
int main(void)
{
    CHECK(RImaStepTable[0] == 7 && RImaStepTable[88] == 32767 && RImaStepTable[40] == 337);
    static int32_t diff[RImaSteps * 16];
    RImaBuildDiffTable(diff);
    CHECK(diff[0] == 0 && diff[7] == 7 + 3 + 1 + 0 && diff[8] == 0 && diff[15] == -(7 + 3 + 1) &&
          diff[16 + 4] == 8 + 1);
    /* two nibbles per byte, high nibble first: 0x7F = 7 then 15 */
    uint8_t data[2] = {0x77, 0x08};
    int16_t out[4];
    RImaState st = {0, 0};
    uint8_t hi = 0xF0;
    size_t used = RImaDecode(out, 2, data, 4, 0, &hi, &st, diff);
    CHECK(used == 2 && hi == 0xF0);
    CHECK(out[0] == 11); /* step 7: 7 + 3 + 1 + 0 */
    CHECK(st.index <= 88 && out[1] > out[0]);
    /* zero nibbles only decay by step>>3, index falls back to 0 */
    uint8_t zeros[4] = {0};
    RImaState z = {100, 10};
    uint8_t zh = 0xF0;
    int16_t zo[8];
    RImaDecode(zo, 2, zeros, 8, 0, &zh, &z, diff);
    CHECK(zo[0] == 100 + diff[10 * 16] && z.index == 2);
    /* saturation */
    RImaState sat = {32000, 88};
    uint8_t sh2 = 0xF0;
    uint8_t big[1] = {0x70};
    int16_t so[1];
    RImaDecode(so, 2, big, 1, 0, &sh2, &sat, diff);
    CHECK(so[0] == 32767 && sat.predictor == 32767 && sat.index == 88);
    /* one nibble per byte: low nibble when mode is not 0xF0, consumes a byte per sample */
    uint8_t onb[3] = {0x01, 0x02, 0x03};
    int16_t oo[3];
    RImaState os = {0, 0};
    uint8_t om = 0x0F;
    CHECK(RImaDecode(oo, 2, onb, 3, 1, &om, &os, diff) == 3);
    printf("rima ok\n");
    return 0;
}
