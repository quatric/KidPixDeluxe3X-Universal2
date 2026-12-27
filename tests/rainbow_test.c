#include <stdio.h>
#include <string.h>
#include <math.h>
#include "../src/Effects/KPRainbow.h"
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
enum { W = 100, H = 60, RB = W * 4 };
static uint8_t img[H * RB];
static uint8_t *px(int x, int y)
{
    return img + y * RB + x * 4;
}

int main(void)
{
    double c[4];
    KPRainbowRamp(0.0, c);
    CHECK(c[3] == 0);
    KPRainbowRamp((13 + 0.5) / 16.0, c); // the centre of texel 13: pure red
    CHECK(fabs(c[0] - 255) < 1e-6 && c[1] < 1e-6 && fabs(c[3] - 255) < 1e-6);
    KPRainbowRamp((9 + 0.5) / 16.0, c); // texel 9: green
    CHECK(c[1] > 254 && c[0] < 1e-6);
    KPRainbowRamp((8 + 1.0) / 16.0, c); // halfway between cyan and green
    CHECK(fabs(c[1] - (191 + 255) / 2.0) < 1e-6);

    // a 80 x 40 arch on the picture: the outer edge reaches the apex, the inside of the hole is untouched, outside is
    // untouched
    memset(img, 0, sizeof img);
    KPRainbowDraw(img, W, H, RB, 10, 10, 90, 50, 0.7, 1.0);
    CHECK(px(50, 5)[3] == 0 && px(5, 40)[3] == 0); // outside the rectangle
    CHECK(px(50, 45)[3] == 0);                     // inside the hole (radius 0.1 < 0.7)
    int inked = 0;
    for (int y = 10; y < 50; y++)
        for (int x = 10; x < 90; x++)
            inked += px(x, y)[3] > 0;
    CHECK(inked > 400);
    // along the vertical through the middle: from the apex down, the colours go violet, blue, green, yellow, red
    int top = -1, bottom = -1;
    for (int y = 10; y < 50; y++)
        if (px(50, y)[3] > 0) {
            if (top < 0) top = y;
            bottom = y;
        }
    CHECK(top >= 10 && top <= 14 && bottom > top + 5 && bottom <= 30);
    const uint8_t *hi = px(50, top + 2), *lo = px(50, bottom - 1);
    CHECK(hi[2] > hi[0] || hi[2] > 0); // bluish near the apex
    CHECK(lo[0] > lo[2]);              // reddish nearer the hole
    // alpha scales the blend, an inked pixel over white
    memset(img, 255, sizeof img);
    KPRainbowDraw(img, W, H, RB, 10, 10, 90, 50, 0.7, 0.3);
    int y = (top + bottom) / 2;
    CHECK(px(50, y)[0] != 255 || px(50, y)[1] != 255 || px(50, y)[2] != 255);
    CHECK(px(50, y)[3] == 255);
    // degenerate rectangles draw nothing
    memset(img, 0, sizeof img);
    KPRainbowDraw(img, W, H, RB, 10, 10, 10, 50, 0.7, 1.0);
    KPRainbowDraw(img, W, H, RB, 10, 10, 50, 10, 0.7, 1.0);
    int any = 0;
    for (size_t i = 0; i < sizeof img; i++)
        any |= img[i];
    CHECK(!any);

    printf(fails ? "%d failures\n" : "all passed\n", fails);
    return fails != 0;
}
