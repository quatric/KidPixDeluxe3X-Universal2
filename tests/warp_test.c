#include "../src/Effects/KPWarpEffects.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)

static double zero(void)
{
    return 0;
}
static double one(void)
{
    return 0.999999;
}
static double half(void)
{
    return 0.5;
}

int main(void)
{
    int fails = 0;
    float x, y;
    // The centre never moves; points outside the radius are left alone by pinch and spherize.
    x = 0;
    y = 0;
    KPWarpPoint(KPWarpWhirl, 3, 0, 100, &x, &y);
    CHECK(x == 0 && y == 0);
    x = 150;
    y = 0;
    KPWarpPoint(KPWarpPinch, 1, 0, 100, &x, &y);
    CHECK(x == 150 && y == 0);
    x = 150;
    y = 0;
    KPWarpPoint(KPWarpSpherize, 1, 0, 100, &x, &y);
    CHECK(x == 150 && y == 0);
    // Pinch: sqrt(r * R); spherize: r * r / R, both along the same direction.
    x = 25;
    y = 0;
    KPWarpPoint(KPWarpPinch, 1, 0, 100, &x, &y);
    CHECK(fabsf(x - 50) < 0.01 && fabsf(y) < 0.01);
    x = 0;
    y = 50;
    KPWarpPoint(KPWarpSpherize, 1, 0, 100, &x, &y);
    CHECK(fabsf(x) < 0.01 && fabsf(y - 25) < 0.01);
    // Whirl turns by sqrt(r R) / r * pi / (6 / n); the distance stays.
    x = 100;
    y = 0;
    KPWarpPoint(KPWarpWhirl, 1, 0, 100, &x, &y);
    CHECK(fabsf(hypotf(x, y) - 100) < 0.01 && fabsf(atan2f(y, x) - 3.1415927f / 6) < 0.001);
    x = 100;
    y = 0;
    KPWarpPoint(KPWarpWhirl, 1, 1, 100, &x, &y);
    CHECK(fabsf(atan2f(y, x) + 3.1415927f / 6) < 0.001);
    x = 100;
    y = 0;
    KPWarpPoint(KPWarpWhirl, 0, 0, 100, &x, &y);
    CHECK(x == 100 && y == 0); // strength 0: unchanged
    // Ripple (first mode): x += cos(y / k) * pi, y += sin(x' / k) * pi with k = 8 / n * pi.
    {
        float k = (8.0f / 2) * 3.1415927f;
        x = 10;
        y = 20;
        KPWarpPoint(KPWarpRipple, 2, 0, 100, &x, &y);
        float ex = cosf(20 / k) * 3.1415927f + 10, ey = 20 + sinf(ex / k) * 3.1415927f;
        CHECK(fabsf(x - ex) < 1e-4 && fabsf(y - ey) < 1e-4);
    }
    {
        x = 10;
        y = 20;
        KPWarpPoint(KPWarpRipple, 2, 1, 100, &x, &y);
        CHECK(isfinite(x) && isfinite(y) && (x != 10 || y != 20));
    }

    // An image whose pixels hold their own coordinates shows where each pixel was read from.
    enum { W = 64, H = 48 };
    static uint32_t src[W * H], dst[W * H];
    for (int j = 0; j < H; j++)
        for (int i = 0; i < W; i++)
            src[j * W + i] = (uint32_t)(j << 16 | i);
    KPWarpImage(src, dst, W, H, W, KPWarpSpherize, 1, 0, 32, 24, 0xdeadbeef);
    CHECK(dst[24 * W + 32] == (uint32_t)(24 << 16 | 32)); // the centre reads itself
    // Radius 32: the pixel 16 right of the centre (r 16 < 32) reads r * r / 32 = 8 from the centre.
    CHECK(dst[24 * W + 48] == (uint32_t)(24 << 16 | 40));
    // The row y = 0 and column x = 0 are never read: a pixel mapped to them gets the outside value.
    KPWarpImage(src, dst, W, H, W, KPWarpPinch, 1, 0, 32, 24, 0xdeadbeef);
    int outside = 0;
    for (int i = 0; i < W * H; i++)
        outside += dst[i] == 0xdeadbeef;
    CHECK(outside > 0 && outside < W * H / 2);
    // Pinch pushes reads outwards: a pixel 8 right of the centre reads sqrt(8 * 32) = 16.
    KPWarpImage(src, dst, W, H, W, KPWarpPinch, 1, 0, 32, 24, 0);
    CHECK(dst[24 * W + 40] == (uint32_t)(24 << 16 | 48));

    // Pulse: the vertical axis stays; elsewhere x += pi * cos(y / (x pi / k)), y += pi * sin(x' / (y pi / k)), k = 10
    // n.
    x = 0;
    y = 30;
    KPWarpPoint(KPWarpPulse, 1, 0, 100, &x, &y);
    CHECK(x == 0 && y == 30);
    {
        float k = 10, px = 20, py = 30;
        x = px;
        y = py;
        KPWarpPoint(KPWarpPulse, 1, 0, 100, &x, &y);
        float ex = cosf(py / ((px * 3.1415927f) / k)) * 3.1415927f + px,
              ey = py + sinf(ex / ((py * 3.1415927f) / k)) * 3.1415927f;
        CHECK(fabsf(x - ex) < 1e-3 && fabsf(y - ey) < 1e-3);
    }
    {
        float k = 100, px = 20, py = 30;
        x = px;
        y = py;
        KPWarpPoint(KPWarpPulse, 1, 1, 100, &x, &y);
        float ex = cosf(py / ((px * 3.1415927f) / k)) * 3.1415927f + px;
        CHECK(fabsf(x - ex) < 1e-3);
    }
    // A point on the horizontal axis gives an infinite sine argument: NaN, read from the centre row as in the engine.
    x = 20;
    y = 0;
    KPWarpPoint(KPWarpPulse, 1, 0, 100, &x, &y);
    CHECK(isnan(y));
    KPWarpImage(src, dst, W, H, W, KPWarpPulse, 1, 0, 32, 24, 0);
    CHECK(dst[24 * W + 40] == src[24 * W + 43]); // x = 8: pi + 8 -> 11 right of the centre, on the centre row

    // Kaleidoscope: phi = 2 n angle, r' = r / (n pi / 2); the point becomes ((cos + sin), (sin - cos)) * r'.
    {
        float n = 3, px = 30, py = 40, r = 50, a = atan2f(40, 30), phi = a * n + a * n,
              rs = r / (n * 3.1415927f * 0.5f);
        x = px;
        y = py;
        KPWarpPoint(KPWarpKaleidoscope, 3, 0, 100, &x, &y);
        CHECK(fabsf(x - (cosf(phi) + sinf(phi)) * rs) < 1e-4 && fabsf(y - (sinf(phi) - cosf(phi)) * rs) < 1e-4);
        float rt = r / ((n * 3.1415927f) / 3.0f);
        x = px;
        y = py;
        KPWarpPoint(KPWarpKaleidoscope, 3, 1, 100, &x, &y);
        CHECK(fabsf(x - (cosf(phi) - sinf(phi)) * rt) < 1e-4 && fabsf(y - (sinf(phi) + cosf(phi)) * rt) < 1e-4);
    }
    x = 0;
    y = 0;
    KPWarpPoint(KPWarpKaleidoscope, 3, 0, 100, &x, &y);
    CHECK(x == 0 && y == 0);

    // Wavelet: turns by n sin(2 pi r / R) / (2 pi) inside the radius, leaves the distance, and does nothing outside.
    {
        float n = 3, px = 30, py = 40, r = 50, a = atan2f(40, 30), t = n * (sinf(r * 6.2831855f / 100) / 6.2831855f);
        x = px;
        y = py;
        KPWarpPoint(KPWarpWavelet, 3, 0, 100, &x, &y);
        CHECK(fabsf(x - cosf(a + t) * r) < 1e-3 && fabsf(y - r * sinf(a + t)) < 1e-3 && fabsf(hypotf(x, y) - r) < 1e-3);
        x = px;
        y = py;
        KPWarpPoint(KPWarpWavelet, 3, 1, 100, &x, &y);
        CHECK(fabsf(x - cosf(a - t) * r) < 1e-3);
        x = 120;
        y = 0;
        KPWarpPoint(KPWarpWavelet, 3, 0, 100, &x, &y);
        CHECK(x == 120 && y == 0);
    }
    // Burlap: x += (x mod 6n) cos(x mod 6n); y += (y mod 6n) sin(y mod 6n) + n / 2 (the C remainder keeps the sign).
    {
        x = 20;
        y = 13;
        KPWarpPoint(KPWarpBurlap, 2, 0, 100, &x, &y);
        float fx = 20 % 12, fy = 13 % 12;
        CHECK(fabsf(x - (20 + fx * cosf(fx))) < 1e-4 && fabsf(y - (13 + fy * sinf(fy) + 1.0f)) < 1e-4);
        x = -20;
        y = -13;
        KPWarpPoint(KPWarpBurlap, 2, 0, 100, &x, &y);
        fx = -20 % 12;
        fy = -13 % 12;
        CHECK(fabsf(x - (-20 + fx * cosf(fx))) < 1e-4 && fabsf(y - (-13 + fy * sinf(fy) + 1.0f)) < 1e-4);
        x = 20;
        y = 13;
        KPWarpPoint(KPWarpBurlap, 2, 1, 100, &x, &y); // alternate: m = 48
        CHECK(fabsf(x - (20 + 20 * cosf(20.0f))) < 1e-4 && fabsf(y - (13 + 13 * sinf(13.0f) + 1.0f)) < 1e-4);
        x = 0;
        y = 0;
        KPWarpPoint(KPWarpBurlap, 2, 0, 100, &x, &y);
        CHECK(x == 0 && y == 0);
    }
    // Bubbles: y += 4 n sin(y / n) cos(x / n), x unchanged; the alternate mode uses p = 4 n.
    {
        x = 30;
        y = 40;
        KPWarpPoint(KPWarpBubbles, 2, 0, 100, &x, &y);
        CHECK(x == 30 && fabsf(y - (40 + 8 * sinf(20.0f) * cosf(15.0f))) < 1e-3);
        x = 30;
        y = 40;
        KPWarpPoint(KPWarpBubbles, 2, 1, 100, &x, &y);
        CHECK(fabsf(y - (40 + 32 * sinf(40.0f / 8) * cosf(30.0f / 8))) < 1e-3);
        x = 30;
        y = 40;
        KPWarpPoint(KPWarpBubbles, 0, 0, 100, &x, &y);
        CHECK(x == 30 && y == 40);
    }
    // Flip mirrors left to right, or top to bottom with the alternate mode.
    KPFlipImage(src, dst, W, H, W, 0);
    CHECK(dst[5 * W + 3] == src[5 * W + W - 1 - 3] && dst[5 * W + 3] == (uint32_t)(5 << 16 | 60));
    KPFlipImage(src, dst, W, H, W, 1);
    CHECK(dst[5 * W + 3] == src[(H - 1 - 5) * W + 3] && dst[5 * W + 3] == (uint32_t)(42 << 16 | 3));

    // Shear with a constant 0.5 random leaves rows in place; the extremes move whole rows by +-3 * n.
    memcpy(dst, src, sizeof src);
    KPShearImage(src, dst, W, H, W, 2, 0, half);
    CHECK(memcmp(src, dst, sizeof src) == 0);
    memcpy(dst, src, sizeof src);
    KPShearImage(src, dst, W, H, W, 2, 0, zero);
    CHECK(dst[5 * W + 10] == src[5 * W + 16]); // shifted by -6: pixels move left
    CHECK(dst[5 * W + 4] == src[5 * W + 10]);
    memcpy(dst, src, sizeof src);
    KPShearImage(src, dst, W, H, W, 1, 1, one);
    CHECK(dst[5 * W + 20] == src[5 * W + 8]); // shifted right by 12
    printf(fails ? "%d failures\n" : "all passed\n", fails);
    return fails != 0;
}
