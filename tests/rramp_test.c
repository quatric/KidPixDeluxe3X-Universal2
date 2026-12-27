#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/Engine/RRamp.h"
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            exit(1);                                                                                                   \
        }                                                                                                              \
    } while (0)
int main(void)
{
    const int16_t id[8] = {256, 256, 256, 256, 0, 0, 0, 0};
    uint8_t c[4] = {10, 20, 300 & 0xff, 0};
    RColorTransform(c, id);
    CHECK(c[0] == 10 && c[1] == 20);
    const int16_t dim[8] = {128, 128, 128, 256, 0, 0, 0, 0};
    uint8_t d[4] = {200, 100, 50, 7};
    RColorTransform(d, dim);
    CHECK(d[0] == 100 && d[1] == 50 && d[2] == 25 && d[3] == 7);
    const int16_t up[8] = {256, 256, 256, 256, 100, 0, -300, 0};
    uint8_t e[4] = {200, 5, 50, 1};
    RColorTransform(e, up);
    CHECK(e[0] == 255 && e[1] == 5 && e[2] == 0 && e[3] == 1);
    uint8_t out[768];
    memset(out, 0xee, sizeof out);
    uint8_t one[8] = {1, 0, 0, 9, 8, 7, 0, 0};
    RBuildRamp(out, one, id);
    CHECK(out[0] == 9 && out[1] == 8 && out[2] == 7 && out[765] == 9 && out[767] == 7);
    /* two stops: black at 0 to white at 255 */
    uint8_t two[2 + 5 + 5 + 1];
    memset(two, 0, sizeof two);
    two[0] = 2;
    two[2] = 0;
    two[3] = 0;
    two[4] = 0;
    two[5] = 0;
    two[7] = 255;
    two[8] = 255;
    two[9] = 255;
    two[10] = 255;
    memset(out, 0xee, sizeof out);
    RBuildRamp(out, two, id);
    CHECK(out[0] == 0 && out[3] == 1 && out[3 * 128] == 128 && out[3 * 254] == 254);
    CHECK(out[0x2fd] == 255 && out[0x2fe] == 255 && out[0x2ff] == 255);
    /* three stops, red then green then blue, 128 steps then 127 */
    uint8_t three[2 + 15 + 1];
    memset(three, 0, sizeof three);
    three[0] = 3;
    three[2] = 0;
    three[3] = 255;
    three[7] = 128;
    three[9] = 255;
    three[12] = 255;
    three[15] = 255;
    memset(out, 0xee, sizeof out);
    RBuildRamp(out, three, id);
    CHECK(out[0] == 255 && out[1] == 0 && out[3 * 128 + 1] == 255 && out[3 * 128] == 0);
    printf("rramp ok\n");
    return 0;
}
