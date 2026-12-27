#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/Engine/RSoundFile.h"
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            exit(1);                                                                                                   \
        }                                                                                                              \
    } while (0)
int main(void)
{
    uint8_t wav[64];
    memset(wav, 0, sizeof wav);
    memcpy(wav, "RIFF", 4);
    memcpy(wav + 8, "WAVE", 4);
    memcpy(wav + 12, "fmt ", 4);
    wav[16] = 16;
    wav[20] = 1;
    wav[22] = 1;
    wav[34] = 16; /* PCM, mono, 16 bits */
    memcpy(wav + 36, "data", 4);
    wav[40] = 4;
    wav[7] = 52; /* total size, read as big endian bytes: b4..b7 */
    RSoundFileGlobals g = {0, 0};
    CHECK(RSoundFindChunk(wav, 60, 0x666d7420) == 12 && RSoundFindChunk(wav, 60, 0x64617461) == 36 &&
          RSoundFindChunk(wav, 60, 0x66616374) == 0);
    int r = RWavValidate(wav, 60, &g);
    CHECK(r == 0 || r == 4);     /* sizes follow the original's byte order */
    CHECK(g.notSixteenBit == 1); /* the bit count is read big endian (0x1000) */
    wav[20] = 3;
    CHECK(RWavValidate(wav, 60, &g) == 0xb);
    memcpy(wav + 12, "xxxx", 4);
    CHECK(RWavValidate(wav, 60, &g) == 9);
    memcpy(wav + 12, "fmt ", 4);
    wav[20] = 1;
    memcpy(wav + 36, "dat_", 4);
    CHECK(RWavValidate(wav, 60, &g) == 10);
    uint8_t aif[80];
    memset(aif, 0, sizeof aif);
    memcpy(aif, "FORM", 4);
    memcpy(aif + 8, "AIFF", 4);
    memcpy(aif + 12, "COMM", 4);
    aif[19] = 18;
    aif[20] = 0;
    aif[21] = 2; /* channels 2 */
    aif[22] = 0;
    aif[23] = 0;
    aif[24] = 0;
    aif[25] = 4; /* frames 4 */
    aif[26] = 0;
    aif[27] = 16; /* 16 bits */
    memcpy(aif + 40, "SSND", 4);
    aif[47] = 8 + 16;
    CHECK(RAiffValidate(aif, 70, &g) == 0 && g.notSixteenBit == 0);
    RSoundFileGlobals g2 = {0, 0};
    memcpy(aif + 12, "zzzz", 4);
    CHECK(RAiffValidate(aif, 70, &g2) == 2);
    memcpy(aif + 12, "COMM", 4);
    memcpy(aif + 40, "zzzz", 4);
    CHECK(RAiffValidate(aif, 70, &g2) == 3);
    uint32_t sz = 0;
    memcpy(aif + 40, "SSND", 4);
    CHECK(RSoundDecodedSize(aif, 70, 1, &sz, &g2) == 0 && g2.channels == 2 && sz == 2 * 4 / 2 + 0x100);
    CHECK(RSoundDecodedSize(aif, 70, 0, &sz, &g2) == 0);
    sz = 7;
    memcpy(aif + 12, "zzzz", 4);
    CHECK(RSoundDecodedSize(aif, 70, 1, &sz, &g2) == 2 && sz == 0);
    memcpy(wav + 36, "data", 4);
    CHECK(RSoundDecodedSize(wav, 60, 1, &sz, &g2) == 0 && sz == 60 + 0x100);
    printf("rsoundfile ok\n");
    return 0;
}
