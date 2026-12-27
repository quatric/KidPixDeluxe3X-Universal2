// The engine page: host mouse events in, a stroke in the picture out, including the pad that wears down and is restored
// per stroke.
#include <stdio.h>
#include <string.h>
#include "../src/Engine/KPEnginePage.h"
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
enum { W = 100, H = 50, RB = W * 4 };
static uint8_t img[H * RB];
static uint8_t *px(int x, int y)
{
    return img + y * RB + x * 4;
}
static double zero(void)
{
    return 0;
}

int main(void)
{
    memset(img, 255, sizeof img);
    KPEnginePage page;
    KPEnginePageInit(&page, img, W, H, RB);
    uint8_t pad[25], blue[3] = {0, 0, 200};
    memset(pad, 254, sizeof pad);
    KPRealBrushSettings s = {0};
    s.spacing = 1;
    KPEnginePageSetRealBrush(&page, pad, 5, 5, &s, blue, zero);
    KPEnginePageMouseDown(&page, 20, 25);
    KPEnginePageMouseDragged(&page, 60, 25);
    KPEnginePageMouseDragged(&page, 60, 40);
    KPEnginePageMouseUp(&page, 60, 40);
    CHECK(px(20, 25)[2] == 200 && px(40, 25)[0] == 0 && px(60, 35)[0] == 0 && px(60, 40)[2] == 200);
    CHECK(px(40, 20)[0] == 255 && px(40, 30)[0] == 255 && px(70, 25)[0] == 255);
    // a second stroke starts afresh from its own press
    KPEnginePageMouseDown(&page, 80, 5);
    KPEnginePageMouseUp(&page, 80, 5);
    CHECK(px(80, 5)[0] == 0 && px(79, 20)[0] == 255);
    // a press outside the picture does not paint
    unsigned before = 0, after = 0;
    for (size_t i = 0; i < sizeof img; i++)
        before += img[i];
    KPEnginePageMouseDown(&page, 150, 5);
    KPEnginePageMouseUp(&page, 150, 5);
    for (size_t i = 0; i < sizeof img; i++)
        after += img[i];
    CHECK(before == after);
    // dry-out wears the pad within a stroke and a new press restores it
    memset(img, 255, sizeof img);
    s.dryOutRate = 1;
    s.dryOutThreshold = 0;
    KPEnginePageSetRealBrush(&page, pad, 5, 5, &s, blue, zero);
    KPEnginePageMouseDown(&page, 10, 10);
    for (int i = 0; i < 30; i++)
        KPEnginePageMouseDragged(&page, 10 + i, 10);
    KPEnginePageMouseUp(&page, 40, 10);
    int worn = page.pad[12] < 254;
    CHECK(worn);
    KPEnginePageMouseDown(&page, 10, 40);
    CHECK(page.pad[12] == 254 || page.pad[12] == 253);
    KPEnginePageMouseUp(&page, 10, 40);
    KPEnginePageFree(&page);

    printf(fails ? "%d failures\n" : "all passed\n", fails);
    return fails != 0;
}
