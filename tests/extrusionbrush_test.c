#include <stdio.h>
#include <string.h>
#include "../src/Effects/KPExtrusionBrush.h"
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
enum { W = 16, H = 16, RB = W * 4 };
static uint8_t img[H * RB];
static uint8_t *px(int x, int y)
{
    return img + y * RB + x * 4;
}
static void grey(uint8_t v)
{
    memset(img, v, sizeof img);
}

int main(void)
{
    uint8_t pad[16], glint[16], red[3] = {255, 0, 0};
    memset(pad, 254, sizeof pad);
    memset(glint, 0, sizeof glint);

    // colour only: full coverage 254 * 0.003937008 = 0.99999 -> the brush colour
    grey(100);
    KPExtrusionBrushStamp(img, W, H, RB, pad, 4, 4, NULL, 0, 0, 1, red, 4, 4);
    CHECK(px(4, 4)[0] == 255 && px(4, 4)[1] == 0 && px(4, 4)[2] == 0);
    CHECK(px(7, 7)[0] == 255 && px(8, 8)[0] != 255);

    // shadow: 3 down and right of the pad, darkened by 254 * 0.0001968504 = 5 percent
    CHECK(px(8, 7)[1] ==
          (int)(100 * (1.0f - 254 * 0.0001968504f))); // x = 8 is past the pad (4..7), inside the shadow (7..10)
    CHECK(px(10, 10)[1] == (int)(100 * (1.0f - 254 * 0.0001968504f)));
    CHECK(px(11, 11)[1] == 100 && px(10, 3)[1] == 100);

    // highlight: only the upper left half plus two columns/rows (here all 4 of 4/2+2), mixed to white
    grey(0);
    memset(glint, 127, sizeof glint);
    memset(pad, 0, sizeof pad); // no colour, no shadow
    KPExtrusionBrushStamp(img, W, H, RB, pad, 4, 4, glint, 4, 4, 1, red, 4, 4);
    CHECK(px(5, 5)[0] == (int)(127 * 0.001968504f * 255 + 0.5f));
    CHECK(px(4, 4)[0] == 0 && px(9, 9)[0] == 0);

    // the half-plus-two limit with a larger pad: 8 x 8 keeps rows and columns below 8/2 + 2 = 6
    uint8_t big[64], bigGlint[64];
    memset(big, 0, sizeof big);
    memset(bigGlint, 127, sizeof bigGlint);
    grey(0);
    KPExtrusionBrushStamp(img, W, H, RB, big, 8, 8, bigGlint, 8, 8, 1, red, 2, 2);
    CHECK(px(3, 3)[0] != 0 && px(8, 3)[0] != 0); // x = 2 + 1 + 5 = 8, the column index 5 < 6
    CHECK(px(9, 3)[0] == 0 && px(3, 9)[0] == 0); // index 6 is out

    // clipping at the picture's edges does not write outside
    grey(50);
    memset(pad, 254, sizeof pad);
    KPExtrusionBrushStamp(img, W, H, RB, pad, 4, 4, glint, 4, 4, 1, red, -2, -2);
    CHECK(px(0, 0)[0] == 255 && px(1, 1)[0] == 255);
    KPExtrusionBrushStamp(img, W, H, RB, pad, 4, 4, glint, 4, 4, 1, red, 14, 14);
    CHECK(px(15, 15)[0] == 255);

    printf(fails ? "%d failures\n" : "all passed\n", fails);
    return fails != 0;
}
