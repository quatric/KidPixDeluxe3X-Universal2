// The stamp of the engine's real brush (RRealBrush slot FUN_001297a8): a pad of 8-bit coverages is laid down in up
// to three passes, a shadow, a glint and the paint. Per pixel with coverage c (255 counts as 254) the picture is
// mixed with a colour by the factor c / d: the shadow is black with d = 254 * shadowBias (pass 1, offset +shadowOffset
// right and down), the glint white with d = 254 * glintBias (pass 2, offset -glintOffset), the paint the brush colour
// with d = 254 * densityBias (254 for 0; the airbrush picks a random multiple per pixel instead). A pixel is only
// touched when a random number in 0...spatter is 0. A pass with offset 0 is skipped (shadowOffset and glintOffset
// of 0 mean no shadow and no glint). Settings come from the tool's section of KPD3.cfg.
#ifndef KPRealBrush_h
#define KPRealBrush_h

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    int brushID, spacing, spatter, densityBias, textureBias, smearBias, oscillation;
    int shadowOffset, shadowBias, glintOffset, glintBias;
    int dryOutRate, dryOutThreshold;
    int style; // the tool's own stamp: KPRealBrushPlain, or the Crayon's or the Marker's (not in the cfg: their classes
               // override the stamp)
} KPRealBrushSettings;

enum {
    KPRealBrushPlain = 0,
    // RCrayon (slot 19, FUN_00122ec2): no shadow or glint; each pad pixel of coverage c is painted only when a random
    // number in 0...3 is 0, with the factor c / 254, or with a texture (t + 96) / 508 whatever the coverage; the grain
    // of a crayon
    KPRealBrushCrayon = 1,
    // RMarker (blend slot 66, FUN_001279f0): the factor c / d as the plain brush (with a texture (c + t / textureBias)
    // / (d + 254)), but a channel never gets lighter, min(picture, mix): ink over ink darkens. Its press (slot 6,
    // FUN_00127988) makes the spacing 1.5 times
    KPRealBrushMarker = 2,
};

// Reads the settings of the tool section from a KPD3.cfg (missing keys take the constructor's defaults of FUN_00129368:
// brushID 1001, spacing 1, densityBias 1, textureBias 1, everything else 0).
struct KPConfig;
void KPRealBrushSettingsFromConfig(const struct KPConfig *config, const char *section, KPRealBrushSettings *settings);

// Texture (FUN_0012a9cc with its texture argument): when set, the paint pass looks up a byte t of an 8-bit texture at
// the pixel, the texture stretched over the picture (it is the original's page size; 255 - t when `invert`, the Option
// key's flag), and mixes with (coverage + t * textureBias) / (d + 254) instead of coverage / d. Pass NULL to switch it
// off. The texture is not copied.
void KPRealBrushSetTexture(const uint8_t *texture, int width, int height, int invert);

// The brush's paint load for the smear (RRealBrush, smearBias of its section): padWidth x padHeight x 3 bytes (R, G, B
// for each pad pixel), filled with the colour at the press; while set, the paint pass lays the load instead of the
// colour and the load takes up smearBias per cent of each painted pixel it passes over. Pass NULL (or a bias of 0) to
// switch it off.
void KPRealBrushSetCarry(uint8_t *carry, int smearBias);

// Stamps the pad with its top-left corner at (left, top) of a premultiplied RGBA picture (width x height pixels, rows
// rowBytes apart, row 0 on top, byte order R, G, B, A as Core Graphics' premultiplied-last). The paint is opaque
// (r, g, b); random01 returns [0, 1).
// Dry-out: while painting (dryOutRate != 0) every dryOutRate-th touched pixel of the paint pass whose pad coverage is
// above dryOutThreshold loses 1 of its coverage, so the pad wears down; the pad is therefore changed in place (the
// engine reloads it at the start of each stroke) and *dryCounter counts the touched pixels (reset it with the pad).
void KPRealBrushStamp(uint8_t *pixels, int width, int height, size_t rowBytes, uint8_t *pad, int padWidth,
                      int padHeight, int left, int top, const KPRealBrushSettings *settings, const uint8_t rgb[3],
                      double (*random01)(void), unsigned *dryCounter);

#ifdef __cplusplus
}
#endif

#endif
