#include "KPRealBrush.h"
#include "KPConfig.h"
#include "KPColorEffects.h"

void KPRealBrushSettingsFromConfig(const KPConfig *config, const char *section, KPRealBrushSettings *s)
{
    s->brushID = KPConfigGetInt(config, section, "brushID", 1001);
    s->spacing = KPConfigGetInt(config, section, "spacing", 1);
    s->spatter = KPConfigGetInt(config, section, "spatter", 0);
    s->densityBias = KPConfigGetInt(config, section, "densityBias", 1);
    s->textureBias = KPConfigGetInt(config, section, "textureBias", 1);
    s->smearBias = KPConfigGetInt(config, section, "smearBias", 0);
    s->oscillation = KPConfigGetInt(config, section, "oscillation", 0);
    s->shadowOffset = KPConfigGetInt(config, section, "shadowOffset", 0);
    s->shadowBias = KPConfigGetInt(config, section, "shadowBias", 0);
    s->glintOffset = KPConfigGetInt(config, section, "glintOffset", 0);
    s->glintBias = KPConfigGetInt(config, section, "glintBias", 0);
    s->dryOutRate = KPConfigGetInt(config, section, "dryOutRate", 0);
    s->dryOutThreshold = KPConfigGetInt(config, section, "dryOutThreshold", 0);
    s->style = KPRealBrushPlain;
}

// The engine's random integer in 0...n (FUN_00018659): round-half-up.
static int randomUpTo(int n, double (*random01)(void))
{
    return (int)((float)n * (float)random01() + 0.5f);
}

static const uint8_t *gTexture;
static int gTextureWidth, gTextureHeight, gTextureInvert;

void KPRealBrushSetTexture(const uint8_t *texture, int width, int height, int invert)
{
    gTexture = (texture && width > 0 && height > 0) ? texture : NULL;
    gTextureWidth = width;
    gTextureHeight = height;
    gTextureInvert = invert;
}

static uint8_t *gCarry;
static float gSmear;

void KPRealBrushSetCarry(uint8_t *carry, int smearBias)
{
    gCarry = carry && smearBias > 0 ? carry : NULL;
    gSmear = (float)smearBias * 0.01f;
}

// The texture byte at a picture pixel (stretched over the page, inverted with the Option flag); -1 without a texture.
static int textureAt(int px, int py, int width, int height)
{
    if (!gTexture) return -1;
    int tx = (int)((long)px * gTextureWidth / width) % gTextureWidth,
        ty = (int)((long)py * gTextureHeight / height) % gTextureHeight;
    int t = gTexture[(size_t)ty * gTextureWidth + tx];
    return gTextureInvert ? 255 - t : t;
}

// RCrayon's stamp (FUN_00122ec2): one pixel in four of the pad, at random, takes the colour by c / 254 ((t + 96) / 508
// on a texture).
static void crayonPass(uint8_t *pixels, int width, int height, size_t rowBytes, const uint8_t *pad, int pw, int ph,
                       int left, int top, const uint8_t rgb[3], double (*random01)(void))
{
    for (int y = 0; y < ph; y++)
        for (int x = 0; x < pw; x++) {
            uint8_t c = pad[y * pw + x];
            int px = left + x, py = top + y;
            if (!c || px < 0 || py < 0 || px >= width || py >= height) continue;
            if (randomUpTo(3, random01) != 0) continue;
            int t = textureAt(px, py, width, height);
            float f = t >= 0 ? (float)(t + 0x60) / 508.0f : (float)c / 254.0f;
            if (f > 1) f = 1;
            uint8_t *p = pixels + (size_t)py * rowBytes + (size_t)px * 4;
            for (int k = 0; k < 3; k++)
                p[k] = KPBlendBrushChannel(rgb[k], p[k], f);
            p[3] = KPBlendBrushChannel(255, p[3], f);
        }
}

// RMarker's blend (FUN_001279f0): the mix of the picture and the colour by c / d (with a texture (c + t / textureBias)
// / (d + 254)), each channel kept at most the picture's. The picture is the page as it shows, the shell's clear paint
// being white paper, and the result is opaque.
static void markerPass(uint8_t *pixels, int width, int height, size_t rowBytes, const uint8_t *pad, int pw, int ph,
                       int left, int top, float denominator, const uint8_t rgb[3], int textureBias)
{
    for (int y = 0; y < ph; y++)
        for (int x = 0; x < pw; x++) {
            uint8_t c = pad[y * pw + x];
            int px = left + x, py = top + y;
            if (!c || px < 0 || py < 0 || px >= width || py >= height) continue;
            int t = textureAt(px, py, width, height);
            float cov = (float)c, d = denominator;
            if (t >= 0) {
                cov += (float)(t / (textureBias ? textureBias : 1));
                d += 254.0f;
            }
            float f = d > 0 ? cov / d : 0;
            if (f > 1) f = 1;
            uint8_t *p = pixels + (size_t)py * rowBytes + (size_t)px * 4;
            for (int k = 0; k < 3; k++) {
                float shown = (float)p[k] + (float)(255 - p[3]); // premultiplied over white
                float mix = shown * (1 - f) + (float)rgb[k] * f + 0.5f;
                p[k] = (uint8_t)(mix < shown ? mix : shown);
            }
            p[3] = 255;
        }
}

static void pass(uint8_t *pixels, int width, int height, size_t rowBytes, uint8_t *pad, int pw, int ph, int left,
                 int top, float denominator, const uint8_t rgb[3], int spatter, double (*random01)(void), int dryRate,
                 int dryThreshold, unsigned *dryCounter, int textureBias, uint8_t *carry)
{
    for (int y = 0; y < ph; y++)
        for (int x = 0; x < pw; x++) {
            uint8_t c = pad[y * pw + x];
            int px = left + x, py = top + y;
            if (!c || px < 0 || py < 0 || px >= width || py >= height) continue;
            if (randomUpTo(spatter, random01) != 0) continue;
            uint8_t *p = pixels + (size_t)py * rowBytes + (size_t)px * 4;
            float f;
            if (gTexture) {
                // the texture is the original's page size (720 x 542) and covers the page whatever its pixel size (the
                // shell's page is twice as fine)
                int tx = (int)((long)px * gTextureWidth / width) % gTextureWidth,
                    ty = (int)((long)py * gTextureHeight / height) % gTextureHeight;
                int t = gTexture[(size_t)ty * gTextureWidth + tx];
                if (gTextureInvert) t = 255 - t;
                f = ((float)(c == 255 ? 254 : c) + (float)t * (float)textureBias) / (denominator + 254.0f);
                if (f > 1) f = 1;
            } else
                f = KPBrushFactor(c, denominator);
            if (carry) {
                // RRealBrush's stamp (FUN_00127f16): the paint is the brush's load at this pad pixel, and where the
                // picture under it was not white paper the load takes up smearBias per cent of what the pixel became,
                // so the brush muddies and runs pale over its own soft edges along the stroke
                uint8_t *load = carry + ((size_t)y * (size_t)pw + (size_t)x) * 3;
                int white = p[0] + 255 - p[3] >= 255 && p[1] + 255 - p[3] >= 255 && p[2] + 255 - p[3] >= 255;
                for (int k = 0; k < 3; k++)
                    p[k] = KPBlendBrushChannel(load[k], p[k], f);
                p[3] = KPBlendBrushChannel(255, p[3], f);
                if (!white)
                    for (int k = 0; k < 3; k++) {
                        float shown = (float)(p[k] + 255 - p[3]);
                        float v = shown * gSmear + (float)load[k] * (1.0f - gSmear) + 0.5f;
                        load[k] = (uint8_t)(v >= 255.0f ? 255 : v <= 0.0f ? 0 : (int)v);
                    }
            } else {
                for (int k = 0; k < 3; k++)
                    p[k] = KPBlendBrushChannel(rgb[k], p[k], f);
                p[3] = KPBlendBrushChannel(255, p[3], f);
            }
            if (dryRate && dryCounter) {
                if (*dryCounter % (unsigned)dryRate == 0 && dryThreshold < (int)c) pad[y * pw + x] = (uint8_t)(c - 1);
                (*dryCounter)++;
            }
        }
}

void KPRealBrushStamp(uint8_t *pixels, int width, int height, size_t rowBytes, uint8_t *pad, int pw, int ph, int left,
                      int top, const KPRealBrushSettings *s, const uint8_t rgb[3], double (*random01)(void),
                      unsigned *dryCounter)
{
    static const uint8_t black[3] = {0, 0, 0}, white[3] = {255, 255, 255};
    if (s->style == KPRealBrushCrayon) {
        crayonPass(pixels, width, height, rowBytes, pad, pw, ph, left, top, rgb, random01);
        return;
    }
    if (s->style == KPRealBrushMarker) {
        markerPass(pixels, width, height, rowBytes, pad, pw, ph, left, top,
                   s->densityBias ? (float)s->densityBias * 254.0f : 254.0f, rgb, s->textureBias);
        return;
    }
    if (s->shadowOffset)
        pass(pixels, width, height, rowBytes, pad, pw, ph, left + s->shadowOffset, top + s->shadowOffset,
             (float)s->shadowBias * 254.0f, black, s->spatter, random01, 0, 0, NULL, 0, NULL);
    if (s->glintOffset)
        pass(pixels, width, height, rowBytes, pad, pw, ph, left - s->glintOffset, top - s->glintOffset,
             (float)s->glintBias * 254.0f, white, s->spatter, random01, 0, 0, NULL, 0, NULL);
    pass(pixels, width, height, rowBytes, pad, pw, ph, left, top,
         s->densityBias ? (float)s->densityBias * 254.0f : 254.0f, rgb, s->spatter, random01, s->dryOutRate,
         s->dryOutThreshold, dryCounter, s->textureBias, gCarry);
}
