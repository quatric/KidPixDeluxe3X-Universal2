// The extrusion brush's stamp (RExtrusionBrush slot 19, FUN_0012597e). Three passes over the pad's rectangle, all
// clipped to the picture: (1) a shadow: the first pad's mask m at (+3, +3) scales the colour channels by 1 - m *
// 0.0001968504 (at most 5 percent darker); (2) a highlight: the second pad's mask at (+highlightOffset,
// +highlightOffset) (1, or 2 for a size index above 2), only for rows above half the height + 2 and columns left of
// half the width + 2, mixes toward white by m * 0.001968504; (3) the first pad at its own place mixes the brush colour
// in by m * 0.003937008 (full at 254). The original writes alpha 0xff in passes 1 and 2; here alpha is left alone in
// them (the same on an opaque picture) and mixed like the colours in pass 3.
#ifndef KPEXTRUSIONBRUSH_H
#define KPEXTRUSIONBRUSH_H
#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

// `pixels` is 4 bytes per pixel (red, green, blue, alpha), row 0 on top. `pad` is padWidth x padHeight, `glint` the
// second pad (glintWidth x glintHeight, normally the same size; a smaller one just covers less). (left, top) is the
// pad's corner.
void KPExtrusionBrushStamp(uint8_t *pixels, int width, int height, size_t rowBytes, const uint8_t *pad, int padWidth,
                           int padHeight, const uint8_t *glint, int glintWidth, int glintHeight, int highlightOffset,
                           const uint8_t color[3], int left, int top);

#ifdef __cplusplus
}
#endif
#endif
