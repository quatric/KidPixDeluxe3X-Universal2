#include "KPWarpEffects.h"
#include <math.h>

#define KP_PI 3.1415927f

void KPWarpPoint(KPWarp warp, int strength, int alternate, float radius, float *x, float *y)
{
    float px = *x, py = *y;
    if (px == 0 && py == 0) return;
    float r = sqrtf(px * px + py * py);
    float angle = atan2f(py, px);
    switch (warp) {
    case KPWarpPinch: {
        // The distance becomes the geometric mean of itself and the radius (towards the edge).
        float pinched = sqrtf(r * radius);
        if (pinched < radius) {
            *x = cosf(angle) * pinched;
            *y = pinched * sinf(angle);
        }
        break;
    }
    case KPWarpSpherize:
        // Inside the radius the distance becomes r * r / radius (towards the centre).
        if (r < radius) {
            float pulled = (r * r) / radius;
            *x = cosf(angle) * pulled;
            *y = pulled * sinf(angle);
        }
        break;
    case KPWarpRipple:
        if (!strength) break;
        if (!alternate) {
            float period = (8.0f / (float)strength) * KP_PI;
            float nx = cosf(py / period) * KP_PI + px;
            *x = nx;
            *y = py + sinf(nx / period) * KP_PI;
        } else {
            float period = (float)strength * 5.0f;
            float v = py / period;
            float nx =
                sinf(v) * period + cosf(v) * period + sinf(px / period) * period + cosf(px / period) * period + px;
            *x = nx;
            float w = nx / period;
            *y = py + (cosf(w) * period + sinf(v) * period + cosf(v) * period + sinf(w) * period);
        }
        break;
    case KPWarpWhirl: {
        if (!strength) break;
        // The twist grows towards the centre: sqrt(r * radius) / r * pi / (6 / strength).
        float twist = ((sqrtf(r * radius) / r) * KP_PI) / (6.0f / (float)strength);
        float turned = alternate ? angle - twist : angle + twist;
        *x = cosf(turned) * r;
        *y = r * sinf(turned);
        break;
    }
    case KPWarpBubbles: {
        // RBubbles (FUN_00015b9a): y moves by 4 n sin(y / n) cos(x / n); in the alternate mode with p = 4 n it
        // moves by 4 p sin(y / p) cos(x / p). x stays. (The engine divides by n = 0 into NaN; a zero strength
        // leaves the point alone here.)
        if (!strength) break;
        float n = (float)strength;
        if (!alternate)
            *y = py + (n * 4.0f) * sinf(py / n) * cosf(px / n);
        else {
            float p = n * 4.0f;
            *y = py + p * 4.0f * sinf(py / p) * cosf(px / p);
        }
        break;
    }
    case KPWarpBurlap: {
        // RBurlap (FUN_00015f34): a weave. With m = 6 n (alternate 24 n; n of 0 counts as 1 here), x moves by
        // (x mod m) * cos(x mod m), and y by (y mod m) * sin(y mod m) + n / 2, the remainders taken on the
        // truncated 16-bit coordinates like C does (the sign follows the dividend).
        int n = strength ? strength : 1;
        short m = (short)(n * (alternate ? 24 : 6));
        float fx = (float)((int)(short)(int)px % (int)m);
        *x = px + fx * cosf(fx);
        float fy = (float)((int)(short)(int)py % (int)m);
        *y = py + fy * sinf(fy) + (float)strength * 0.5f;
        break;
    }
    case KPWarpWavelet: {
        // RWavelet (FUN_0001bf30): inside the radius the angle is turned by n sin(2 pi r / R) / (2 pi), the
        // other way in the alternate mode; the distance stays.
        if (r < radius) {
            float turned =
                angle + (float)strength * (sinf((r * 6.2831855f) / radius) / (alternate ? -6.2831855f : 6.2831855f));
            *x = cosf(turned) * r;
            *y = r * sinf(turned);
        }
        break;
    }
    case KPWarpKaleidoscope: {
        // The angle is multiplied by 2n, the distance divided by n pi / 2 (alternate: n pi / 3), and the
        // point is read from the rotated-and-scaled direction (cos + sin, sin - cos) (alternate: (cos - sin, sin +
        // cos)).
        float n = (float)strength;
        float phi = angle * n + angle * n;
        float scaled = alternate ? r / ((n * KP_PI) / 3.0f) : r / (n * KP_PI * 0.5f);
        float c = cosf(phi), sn = sinf(phi);
        if (alternate) {
            *x = (c - sn) * scaled;
            *y = scaled * (sn + c);
        } else {
            *x = (c + sn) * scaled;
            *y = scaled * (sn - c);
        }
        break;
    }
    case KPWarpPulse: {
        // Wavy bands: x moves by pi * cos(y / (x pi / k)), then y by pi * sin(x' / (y pi / k)), with k = 10 n
        // (alternate 100 n). Points on the vertical axis stay; a zero y makes the second step undefined,
        // and the engine then reads from the centre row.
        if (px == 0) break;
        float k = (float)strength * (alternate ? 100.0f : 10.0f);
        float nx = cosf(py / ((px * KP_PI) / k)) * KP_PI + px;
        *x = nx;
        *y = py + sinf(nx / ((py * KP_PI) / k)) * KP_PI;
        break;
    }
    }
}

// The engine keeps coordinates as 16-bit integers: a float that does not fit an int becomes
// INT_MIN (as the x86 conversion does), and the int is cut to 16 bits.
static int shortOf(float f)
{
    int i = (f > -2147483648.0f && f < 2147483648.0f) ? (int)f : (int)0x80000000;
    return (int16_t)i;
}

void KPWarpImage(const uint32_t *src, uint32_t *dst, int width, int height, size_t rowWords, KPWarp warp, int strength,
                 int alternate, int cx, int cy, uint32_t outside)
{
    int side = width > height ? width : height;
    float radius = (float)(side >> 1);
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            float fx = (float)(x - cx), fy = (float)(y - cy);
            KPWarpPoint(warp, strength, alternate, radius, &fx, &fy);
            int sx = (int16_t)(shortOf(fx) + cx), sy = (int16_t)(shortOf(fy) + cy);
            if (sx < width && sx >= 1 && sy < height && sy >= 1)
                dst[(size_t)y * rowWords + x] = src[(size_t)sy * rowWords + sx];
            else
                dst[(size_t)y * rowWords + x] = outside;
        }
    }
}

void KPShearImage(const uint32_t *src, uint32_t *dst, int width, int height, size_t rowWords, int strength,
                  int alternate, double (*random01)(void))
{
    int reach = strength * (alternate ? 12 : 3);
    for (int y = 0; y < height; y++) {
        int shift = (int)((float)(2 * reach) * (float)random01() + 0.5f) - reach;
        for (int x = 0; x < width; x++) {
            int target = x + shift;
            if (target >= 0 && target < width) dst[(size_t)y * rowWords + target] = src[(size_t)y * rowWords + x];
        }
    }
}

void KPFlipImage(const uint32_t *src, uint32_t *dst, int width, int height, size_t rowWords, int alternate)
{
    for (int y = 0; y < height; y++)
        for (int x = 0; x < width; x++) {
            int sx = alternate ? x : width - 1 - x;
            int sy = alternate ? height - 1 - y : y;
            dst[(size_t)y * rowWords + x] = src[(size_t)sy * rowWords + sx];
        }
}
