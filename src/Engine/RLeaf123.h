#ifndef RLEAF123_H
#define RLEAF123_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-twenty-third batch: a window-list hit test and a stream-state constructor. */

typedef uint32_t (*RIndirect2_123)(uint32_t fn, uint32_t a, uint32_t b);
typedef float (*RRectMid123)(float x, float y, float w, float h);

/* FUN_00161997: walks the list from word (root + 0x10) by word +0x10; a window with flags (word +0x5c) of zero while
 * mask2 is zero is skipped; mask set: with invert == 0 only windows with (mask & flags) == want pass, else only those
 * with (mask & flags) != want; a passing window with a hook word at +0x34 is asked hook(w, pt) (short, non-zero hits);
 * without one the point (x low short, y high short) must lie inside the shorts +0xa0 (left), +0xa2 (top), +0xa4
 * (right), +0xa6 (bottom) with flag 0x100 clear, and the byte +0xc1 clear hits at once, else hit(w, pt) decides.
 * Returns the window or 0. */
uint32_t RFindWindowAt(const RGuest70 *g, uint32_t pt, uint32_t mask2, uint32_t mask, uint32_t want, int16_t invert,
                       uint32_t root, RIndirect2_123 hook, RCall8 hit);
/* FUN_001f648c: word this = word other; the word at this + word (word other - 0xc) = word other + 4; words +4, +8, +12,
 * +24 cleared; words +16 and +20 = f and f * f (float bits); byte +28 = flag; word +4 = alloc(0x18); word +8 =
 * alloc(0x10) filled with the four words at rect; word +12 = alloc(8) holding midX and midY of the rectangle's four
 * floats at its words 0 and 1 (midY computed first). */
void RInitStreamState(const RGuest70 *g, uint32_t self, uint32_t other, float f, uint8_t flag, uint32_t rect,
                      RCall8 alloc, RRectMid123 midY, RRectMid123 midX);
#endif
