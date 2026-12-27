// The original's AnaglyphGenerator pixel step (AGPremultipliedARGB8888Processor, FUN_00216d45): given two same-size
// premultiplied ARGB8888 bitmaps (bytes A R G B per pixel, big-endian order), writes the left pixel where it differs
// from the right and clears the alpha byte where it does not. With threshold 0 any change in R, G or B counts;
// otherwise a difference of more than `threshold` (0 ... 1, fraction of 255) in any one of R, G, B does. A negative
// threshold, or a row narrower than the width, writes nothing. The library holds no red/cyan mix: the "anaglyph" it
// produces is this difference mask of the left picture against the right.
#ifndef KPANAGLYPH_H
#define KPANAGLYPH_H
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
// Returns 1 when it ran, 0 for a bad argument (NULL pointers, rows shorter than width * 4, negative threshold).
int KPAnaglyphDifference(const uint8_t *left, size_t leftRow, const uint8_t *right, size_t rightRow, size_t width,
                         size_t height, uint8_t *out, size_t outRow, double threshold);
#ifdef __cplusplus
}
#endif
#endif
