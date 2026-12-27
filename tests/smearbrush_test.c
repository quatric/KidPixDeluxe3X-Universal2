#include <stdio.h>
#include <string.h>
#include "../src/Effects/KPSmearBrush.h"
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)

enum { W = 24, H = 24, RB = W * 4 };
static uint8_t img[H * RB];
static uint8_t *px(int x, int y)
{
    return img + y * RB + x * 4;
}
// left half red, right half blue (the edge at x = 12)
static void halves(void)
{
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            uint8_t *p = px(x, y);
            p[0] = x < 12 ? 255 : 0;
            p[1] = 0;
            p[2] = x < 12 ? 0 : 255;
            p[3] = 255;
        }
}

int main(void)
{
    enum { PEN = 4 };
    uint8_t carry[PEN * PEN * 4], pad[PEN * PEN];
    KPSmearBrushReset(carry, PEN);
    CHECK(carry[0] == 255 && carry[PEN * PEN * 4 - 1] == 255);

    // full strength: the paint under the old square (red, red, blue, blue across the edge) is laid two pixels on
    halves();
    memset(pad, 127, sizeof pad);
    int left = 10, top = 10;
    CHECK(KPSmearBrushStep(img, W, H, RB, carry, pad, PEN, PEN, PEN, &left, &top, 2, 0) == 1);
    CHECK(left == 12 && top == 10);
    // old square x = 10..13 held red, red, blue, blue; they now sit at x = 12..15
    CHECK(px(12, 10)[0] == 255 && px(12, 10)[2] == 0); // red carried over what was blue
    CHECK(px(13, 10)[0] == 255 && px(13, 10)[2] == 0);
    CHECK(px(14, 10)[0] == 0 && px(14, 10)[2] == 255);
    CHECK(px(15, 10)[0] == 0 && px(15, 10)[2] == 255);
    CHECK(px(11, 10)[0] == 255 && px(16, 10)[2] == 255); // outside the new square: as it was
    CHECK(px(12, 9)[0] == 0 && px(12, 14)[0] == 0);      // rows outside the square too

    // partial coverage: carried * w + picture * (1 - w), w = coverage / 127, rounded
    halves();
    memset(pad, 64, sizeof pad);
    left = 10;
    top = 10;
    KPSmearBrushStep(img, W, H, RB, carry, pad, PEN, PEN, PEN, &left, &top, 2, 0);
    float w = 64 * 0.007874016f;
    int want = (int)(255 * w + 0 * (1 - w) + 0.5f); // red carried over blue (red channel 0)
    CHECK(px(12, 10)[0] == want);
    int wantB = (int)(0 * w + 255 * (1 - w) + 0.5f);
    CHECK(px(12, 10)[2] == wantB);

    // coverage 0 leaves the picture; a coverage above 127 overshoots and clamps
    halves();
    memset(pad, 0, sizeof pad);
    pad[0] = 255; // the square's first pixel only, w = 2.0
    left = 10;
    top = 10;
    KPSmearBrushStep(img, W, H, RB, carry, pad, PEN, PEN, PEN, &left, &top, 2, 0);
    CHECK(px(12, 10)[0] == 255);                       // carried red: 255 * 2 + 0 * (-1) = 510, clamped
    CHECK(px(12, 10)[2] == 0);                         // blue: 0 * 2 + 255 * (-1) < 0, clamped to 0
    CHECK(px(13, 10)[2] == 255 && px(13, 10)[0] == 0); // untouched

    // the guard: near the edge nothing is laid, but the brush moved and picked up
    halves();
    memset(pad, 127, sizeof pad);
    left = 2;
    top = 10;
    CHECK(KPSmearBrushStep(img, W, H, RB, carry, pad, PEN, PEN, PEN, &left, &top, 1, 0) == 0);
    CHECK(left == 3);
    CHECK(px(3, 10)[0] == 255 && px(5, 10)[0] == 255); // unchanged (it was red anyway); check a blue spot instead
    left = 18;
    top = 10; // x = 18 is not below 24 - 5
    int before = px(19, 10)[2];
    CHECK(KPSmearBrushStep(img, W, H, RB, carry, pad, PEN, PEN, PEN, &left, &top, 1, 0) == 0 &&
          px(19, 10)[2] == before);
    CHECK(carry[0] == 0 && carry[2] == 255); // picked up blue from x = 18
    // the corner must be below the far limit: at x = width - pen - 2 it works
    halves();
    left = 16;
    top = 10;
    CHECK(KPSmearBrushStep(img, W, H, RB, carry, pad, PEN, PEN, PEN, &left, &top, 1, 0) == 1);

    // pick-up slides the square inside the picture
    halves();
    left = -2;
    top = 0;
    KPSmearBrushStep(img, W, H, RB, carry, pad, PEN, PEN, PEN, &left, &top, 0, 0);
    CHECK(carry[0] == 255 && carry[2] == 0); // the picture's own corner, red
    left = 12;
    top = 0; // hangs over the right edge? no: 12 + 4 <= 24; use 22
    left = 22;
    KPSmearBrushStep(img, W, H, RB, carry, pad, PEN, PEN, PEN, &left, &top, 0, 0);
    CHECK(carry[0] == 0 && carry[2] == 255); // x = 20..23, blue

    // a narrower pad than the pen: only its own pixels are laid, the carried square keeps pen columns
    halves();
    uint8_t thin[2 * PEN];
    memset(thin, 127, sizeof thin);
    left = 10;
    top = 10;
    KPSmearBrushStep(img, W, H, RB, carry, thin, 2, PEN, PEN, &left, &top, 2, 0);
    CHECK(px(12, 10)[0] == 255 && px(13, 10)[0] == 255 && px(14, 10)[0] == 0); // two columns only

    printf(fails ? "%d failures\n" : "all passed\n", fails);
    return fails != 0;
}
