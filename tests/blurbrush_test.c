#include <stdio.h>
#include <string.h>
#include "../src/Effects/KPBlurBrush.h"
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)

enum { W = 8, H = 8, RB = W * 4 };
static uint8_t img[H * RB];
static uint8_t full[W * H];
static void clear(uint8_t v)
{
    memset(img, v, sizeof img);
}
static uint8_t *px(int x, int y)
{
    return img + y * RB + x * 4;
}

int main(void)
{
    memset(full, 255, sizeof full);
    // an even picture stays as it is
    clear(100);
    KPBlurBrushStamp(img, W, H, RB, full, W, H, 0, 0);
    CHECK(px(3, 3)[0] == 100 && px(3, 3)[3] == 100 && px(0, 0)[0] == 100);

    // one bright pixel with a full pad: its own value and its neighbours' share 1/9 each
    clear(0);
    px(4, 4)[0] = 255;
    px(4, 4)[1] = 90;
    px(4, 4)[2] = 9;
    px(4, 4)[3] = 255;
    uint8_t pad3[9];
    memset(pad3, 255, sizeof pad3);
    KPBlurBrushStamp(img, W, H, RB, pad3, 3, 3, 3, 3); // covers (3..5, 3..5)
    CHECK(px(4, 4)[0] == 28 && px(4, 4)[1] == 10 && px(4, 4)[2] == 1 &&
          px(4, 4)[3] == 28); // 255/9 = 28.33, 90/9 = 10, 9/9 = 1
    CHECK(px(3, 3)[0] == 28 && px(5, 5)[0] == 28 && px(3, 5)[0] == 28);
    CHECK(px(2, 2)[0] == 0 && px(6, 6)[0] == 0 && px(4, 2)[0] == 0); // outside the pad: untouched

    // the neighbours are read from before the stamp: the blur does not spread inside one stamp
    // (pixel (3,4) sees only the original bright pixel at (4,4), once, so it too is 28; had (4,4) been written first it
    // would be larger)
    CHECK(px(3, 4)[0] == 28 && px(5, 4)[0] == 28);

    // partial coverage: out = avg * m/255 + pixel * (1 - m/255)
    clear(0);
    px(4, 4)[0] = 200;
    uint8_t half[1] = {128};
    KPBlurBrushStamp(img, W, H, RB, half, 1, 1, 4, 4);
    float w = 128 / 255.0f;
    int want = (int)((200 / 9.0f) * w + 200 * (1 - w) + 0.5f);
    CHECK(px(4, 4)[0] == want);
    // coverage 0 leaves the pixel
    clear(0);
    px(4, 4)[0] = 200;
    uint8_t none[1] = {0};
    KPBlurBrushStamp(img, W, H, RB, none, 1, 1, 4, 4);
    CHECK(px(4, 4)[0] == 200);

    // the outermost row and column are left alone, parts outside the picture are ignored
    clear(0);
    for (int i = 0; i < W; i++) {
        px(i, 0)[0] = 255;
        px(0, i)[0] = 255;
        px(i, H - 1)[0] = 255;
        px(W - 1, i)[0] = 255;
    }
    KPBlurBrushStamp(img, W, H, RB, full, W, H, 0, 0);
    CHECK(px(0, 0)[0] == 255 && px(W - 1, 3)[0] == 255 && px(3, 0)[0] == 255 && px(3, H - 1)[0] == 255);
    CHECK(px(1, 1)[0] > 0 && px(1, 1)[0] < 255); // the ring beside the edge does blur
    clear(50);
    KPBlurBrushStamp(img, W, H, RB, full, W, H, -20, -20); // wholly outside: nothing, and no crash
    KPBlurBrushStamp(img, W, H, RB, full, W, H, 30, 30);
    CHECK(px(3, 3)[0] == 50);
    KPBlurBrushStamp(img, W, H, RB, full, W, H, -3, -3); // half outside: the inside part blurs (evenly: unchanged)
    CHECK(px(1, 1)[0] == 50);

    // repeated stamps blur progressively
    clear(0);
    px(4, 4)[0] = 255;
    KPBlurBrushStamp(img, W, H, RB, pad3, 3, 3, 3, 3);
    int once = px(3, 3)[0]; // 28; the block is even in the middle, but its corner has bare neighbours
    KPBlurBrushStamp(img, W, H, RB, pad3, 3, 3, 3, 3);
    CHECK(px(3, 3)[0] == 12 && px(3, 3)[0] < once && px(4, 4)[0] == 28); // (4*28)/9 = 12.4

    printf(fails ? "%d failures\n" : "all passed\n", fails);
    return fails != 0;
}
