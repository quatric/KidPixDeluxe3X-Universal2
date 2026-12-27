#ifndef RLEAF194_H
#define RLEAF194_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf111.h"
#include "RLeaf113.h"

/* Hundred-and-ninety-fourth batch: a sprite sheet progress indicator draw and a track record initialiser. */

/* FUN_001c2174 (RProgressIndicator drawRect:; _timer +80, _image +84, _imageSize +88 (w, h floats), _shift +96, _count
 * +100 as ints): super(self, the four dirty rect floats f); bounds = stret(scratch, self) (floats x, y, w, h at
 * scratch); with a timer the graphics state is saved, the image drawn with draw(image, scratch, scratch + 0x10, 2, 1.0)
 * where the source rect at scratch + 0x10 is (h * shift, 0, h, h) with h = image height; a shift below the count
 * advances afterwards, otherwise it wraps to 0 (and draws the first frame); the state is restored. */
void RProgressIndicatorDraw(const RGuest70 *g, uint32_t self, const uint32_t f[4], uint32_t scratch, RMsg113 msg,
                            RCall8 superDraw, RCall8 stret, RCall8 draw);
/* FUN_0021bde2 (a track record at p; src = 0 builds the default, otherwise copies src): default: word +4 = 'AOBJ'
 * (0x414f424a), +8 = 1, +0x14 = +0x18 = 0x10000, short +0x20 = short (getInfo() + 6), the member at word p + 0x3c is
 * set up with reset(m, 0), setA(m, (float) getA(m)), setB(m, (float) getB(m)), slot 0x44 of p runs and word +0x1c =
 * (uint32)(getB(m) / double (m + word (vtable m - 12) + 0x64) * 1000.0) clamped to the 32 bit range; copy: word +0x40 =
 * src, words +4 / +8 / +0x14 / +0x18 / +0x1c / +0x30 / +0x34 and shorts +0x20 .. +0x2c copied, setup(p, short src +
 * 0xd4, word src + 0xd8, word src + 0xdc) and slot 0x44. */
void RInitTrackRecord(const RGuest70 *g, uint32_t p, uint32_t src, RVcall75 vcall, RCall8 getInfo, RCall8 reset,
                      RDoubleCall111 getA, RDoubleCall111 getB, RCall8 setA, RCall8 setB, RCall8 setup);
#endif
