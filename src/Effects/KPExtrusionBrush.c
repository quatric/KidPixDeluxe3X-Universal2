#include "KPExtrusionBrush.h"

void KPExtrusionBrushStamp(uint8_t *pixels, int width, int height, size_t rowBytes, const uint8_t *pad, int padWidth,
                           int padHeight, const uint8_t *glint, int glintWidth, int glintHeight, int highlightOffset,
                           const uint8_t color[3], int left, int top)
{
    for (int y = 0; y < padHeight; y++) {
        int py = top + 3 + y;
        if (py < 0 || py >= height) continue;
        for (int x = 0; x < padWidth; x++) {
            int px = left + 3 + x;
            uint8_t m = pad[(size_t)y * (size_t)padWidth + (size_t)x];
            if (px < 0 || px >= width || !m) continue;
            uint8_t *out = pixels + (size_t)py * rowBytes + (size_t)px * 4;
            float f = 1.0f - (float)m * 0.0001968504f;
            for (int k = 0; k < 3; k++)
                out[k] = (uint8_t)((int)((float)out[k] * f) & 0xff);
        }
    }
    if (glint) {
        for (int y = 0; y < padHeight && y < glintHeight; y++) {
            int py = top + highlightOffset + y;
            if (py < 0 || py >= height || y >= padHeight / 2 + 2) continue;
            for (int x = 0; x < padWidth && x < glintWidth; x++) {
                int px = left + highlightOffset + x;
                uint8_t m = glint[(size_t)y * (size_t)glintWidth + (size_t)x];
                if (px < 0 || px >= width || !m || x >= padWidth / 2 + 2) continue;
                uint8_t *out = pixels + (size_t)py * rowBytes + (size_t)px * 4;
                float a = (float)m * 0.001968504f, keep = 1.0f - a, white = a * 255.0f;
                for (int k = 0; k < 3; k++)
                    out[k] = (uint8_t)((int)(white + keep * (float)out[k] + 0.5f) & 0xff);
            }
        }
    }
    for (int y = 0; y < padHeight; y++) {
        int py = top + y;
        if (py < 0 || py >= height) continue;
        for (int x = 0; x < padWidth; x++) {
            int px = left + x;
            uint8_t m = pad[(size_t)y * (size_t)padWidth + (size_t)x];
            if (px < 0 || px >= width || !m) continue;
            uint8_t *out = pixels + (size_t)py * rowBytes + (size_t)px * 4;
            float a = (float)m * 0.003937008f, keep = 1.0f - a;
            for (int k = 0; k < 3; k++) {
                float v = (float)color[k] * a + (float)out[k] * keep + 0.5f;
                out[k] = (uint8_t)(v <= 0.0f ? 0 : v >= 255.0f ? 255 : (int)v);
            }
            float v = 255.0f * a + (float)out[3] * keep + 0.5f;
            out[3] = (uint8_t)(v >= 255.0f ? 255 : (int)v);
        }
    }
}
