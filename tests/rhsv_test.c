#include <stdio.h>
#include <stdlib.h>
#include "../src/Engine/RHsv.h"
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            exit(1);                                                                                                   \
        }                                                                                                              \
    } while (0)
int main(void)
{
    uint8_t r, g, b;
    int16_t h, s;
    uint16_t v;
    CHECK(RHsvToRgb(0, 255, 255, &r, &g, &b) == 0 && r == 255 && g == 0 && b == 0);
    CHECK(RHsvToRgb(120, 255, 255, &r, &g, &b) == 0 && r == 0 && g == 255 && b == 0);
    CHECK(RHsvToRgb(240, 255, 255, &r, &g, &b) == 0 && r == 0 && g == 0 && b == 255);
    CHECK(RHsvToRgb(60, 255, 255, &r, &g, &b) == 0 && r == 255 && g == 255 && b == 0);
    CHECK(RHsvToRgb(90, 0, 100, &r, &g, &b) == 0 && r == 100 && g == 100 && b == 100);
    CHECK(RHsvToRgb(360, 255, 255, &r, &g, &b) == -1 && RHsvToRgb(-60, 255, 255, &r, &g, &b) == -1 &&
          RHsvToRgb(-1, 255, 255, &r, &g, &b) == 0);
    RRgbToHsv(255, 0, 0, &h, &s, &v);
    CHECK(h == 0 && s == 255 && v == 255);
    RRgbToHsv(0, 255, 0, &h, &s, &v);
    CHECK(h == 120 && s == 255 && v == 255);
    RRgbToHsv(0, 0, 255, &h, &s, &v);
    CHECK(h == 240 && s == 255 && v == 255);
    RRgbToHsv(255, 255, 0, &h, &s, &v);
    CHECK(h == 60);
    RRgbToHsv(255, 0, 255, &h, &s, &v);
    CHECK(h == 301); // truncating division of the negative sum, as in the original
    RRgbToHsv(90, 90, 90, &h, &s, &v);
    CHECK(h == 0 && s == 0 && v == 90);
    RRgbToHsv(0, 0, 0, &h, &s, &v);
    CHECK(s == 0 && v == 0);
    /* round trip stays within a few units */
    for (int ri = 0; ri < 256; ri += 51)
        for (int gi = 0; gi < 256; gi += 51)
            for (int bi = 0; bi < 256; bi += 51) {
                RRgbToHsv((uint8_t)ri, (uint8_t)gi, (uint8_t)bi, &h, &s, &v);
                CHECK(h >= 0 && h < 360);
                CHECK(RHsvToRgb(h, s, (int16_t)v, &r, &g, &b) == 0);
                CHECK(abs((int)r - ri) <= 8 && abs((int)g - gi) <= 8 && abs((int)b - bi) <= 8);
            }
    RRainbowPen pen = {255, 0, 0, 5};
    RRainbowStep(&pen, &r, &g, &b);
    CHECK(r == 255 && g == 0 && b == 0 && pen.counter == 5);
    pen.counter = 11;
    RRainbowStep(&pen, &r, &g, &b);
    CHECK(pen.counter == 0 && r == 255 && g > 0 && g < 20 && b == 0);
    pen.r = 255;
    pen.g = 0;
    pen.b = 17;
    pen.counter = 11; /* hue ~358 wraps around past 360 */
    RRainbowStep(&pen, &r, &g, &b);
    CHECK(r == 255 && pen.counter == 0);
    printf("rhsv ok\n");
    return 0;
}
