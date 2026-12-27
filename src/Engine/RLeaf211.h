#ifndef RLEAF211_H
#define RLEAF211_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Two-hundred-and-eleventh batch: a matrix property getter and the key-step cursor of a motion path. */

/* FUN_001e973a: property id 0xfa01 fills 16 words at out from the double getScale(self + 0xec) through fillMatrix(buf,
 * d); 64000 stores word +0xf8 of self; 0xfa02 fills 4 words from fillRect(buf, self + 0xec); 0xfa03 stores byte +0x308;
 * every other id goes to base(...) whose result is returned. Returns 0 for the handled ids. */
uint32_t RGetLayerProperty(const RGuest70 *g, uint32_t self, uint32_t id, uint32_t a, uint32_t b, uint32_t out,
                           uint32_t buf, double (*getScale)(uint32_t at),
                           void (*fillMatrix)(const RGuest70 *g, uint32_t buf, double d),
                           void (*fillRect)(const RGuest70 *g, uint32_t buf, uint32_t at), RCall8 base);
/* FUN_0018988c: out = {short dx, short dy, float scale (+4), float rotation (+8)} starts as {0, 0, 1.0, 0}. When the
 * cursor word at obj + 0x10 is inside the keyframe vector (begin word +4, end word +8, 12-byte entries) the current
 * keyframe is copied (or, when the path is at its first key with the start flag short +0x30 set, the end flag +0x32
 * clear and an accumulated offset (shorts +0x14 / +0x16) pending, the saved triple at +0x14 is used and cleared); a
 * reversed path (short +0x34) negates the offsets, inverts the scale and flips the sign of the rotation. The
 * accumulated offset takes the deltas away, the cursor steps (or wraps) and the flag short +0x34 flips at the ends;
 * short +0x36 clears. A non-null atEnd receives 1 when the end was reached. Returns out. */
uint32_t RMotionPathStep(const RGuest70 *g, uint32_t out, uint32_t obj, uint32_t atEnd);
#endif
