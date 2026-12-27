#include <math.h>
#include "KPRainbow.h"

static const uint8_t kRamp[16][4] = {
    {0, 0, 0, 0},       {0, 0, 0, 0},     {0, 0, 0, 0},       {0, 0, 0, 0},     {127, 0, 127, 0},   {127, 0, 127, 255},
    {191, 0, 191, 255}, {0, 0, 255, 255}, {0, 191, 191, 255}, {0, 255, 0, 255}, {191, 255, 0, 255}, {255, 255, 0, 255},
    {255, 127, 0, 255}, {255, 0, 0, 255}, {255, 0, 0, 0},     {0, 0, 0, 0},
};

void KPRainbowRamp(double u, double rgba[4])
{
    double t = u * 16.0 - 0.5;
    if (t <= 0) t = 0;
    if (t >= 15) t = 15;
    int i = (int)floor(t);
    if (i > 14) i = 14;
    double f = t - i;
    for (int k = 0; k < 4; k++)
        rgba[k] = kRamp[i][k] * (1 - f) + kRamp[i + 1][k] * f;
}

void KPRainbowDraw(uint8_t *pixels, int width, int height, size_t rowBytes, int left, int top, int right, int bottom,
                   double inner, double alpha)
{
    double w = right - left, h = bottom - top;
    if (w <= 0 || h <= 0) return;
    for (int y = top < 0 ? 0 : top; y < bottom && y < height; y++) {
        double ny = (bottom - (y + 0.5)) / h; // 0 on the bottom edge, 1 at the apex
        for (int x = left < 0 ? 0 : left; x < right && x < width; x++) {
            double nx = ((x + 0.5) - left) / w * 2.0 - 1.0;
            double r = hypot(nx, ny);
            if (r > 1.0 || r < inner) continue;
            double u = 0.25 + (1.0 - r) / (1.0 - inner) * (0.9375 - 0.25), c[4];
            KPRainbowRamp(u, c);
            double a = c[3] / 255.0 * alpha;
            if (a <= 0) continue;
            uint8_t *p = pixels + (size_t)y * rowBytes + (size_t)x * 4;
            for (int k = 0; k < 3; k++)
                p[k] = (uint8_t)fmin(255.0, c[k] / 255.0 * a * 255.0 + p[k] * (1 - a) + 0.5);
            p[3] = (uint8_t)fmin(255.0, a * 255.0 + p[3] * (1 - a) + 0.5);
        }
    }
}
