// The blur brush's stamp (RBlurBrush slot 19, FUN_00121e00). The brush pad's coverage byte m at a pixel (0 none, 255
// full) blends that pixel toward the average of its 3x3 neighbourhood: out = avg * (m / 255) + pixel * (1 - m / 255),
// per channel, rounded
// (+ 0.5, then clamped to 0...255). The neighbours are read from the picture as it was before the stamp, so one stamp
// does not smear into itself, and a pad pixel on the outermost row or column of the picture is left alone (the
// original's loops stop one pixel short of the picture's edge). Every stamp of a stroke blends again, so a slow stroke
// blurs more. The original's pixels are opaque and it writes alpha 0xff; here the alpha channel is blended like the
// colours, which is the same on an opaque picture.
#ifndef KPBLURBRUSH_H
#define KPBLURBRUSH_H
#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

// `pixels` is a 4 byte per pixel picture (width x height, rows rowBytes apart, row 0 on top); `pad` is padWidth x
// padHeight coverage bytes whose top left corner goes at (left, top); parts outside the picture are ignored.
void KPBlurBrushStamp(uint8_t *pixels, int width, int height, size_t rowBytes, const uint8_t *pad, int padWidth,
                      int padHeight, int left, int top);

#ifdef __cplusplus
}
#endif
#endif
