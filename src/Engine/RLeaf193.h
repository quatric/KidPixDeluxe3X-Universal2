#ifndef RLEAF193_H
#define RLEAF193_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-ninety-third batch: two pointer handlers of a scroll control and a page count label. Callbacks are
 * op(code, a, b, c) dispatchers, codes below. */

/* FUN_0004050e (mouse move; p2 unused, pt = point word with x in the low and y in the high short) and FUN_000403ee
 * (mouse up; the same words). The view rect is shorts +0x6c / +0x6e / +0x70 / +0x72 (left, top, right, bottom), short
 * +0x82 = captured, short +0x80 = active, word +0x68 the hit region, word +0x74 the held value, word +0x80 (move) the
 * active word. Ops: 1 hit(region, ptAddr), 2 reset(p), 3 test(p, ptAddr), 4 make(x, y) with 5 value(addr) on the point
 * made, 6 post(p, record, 0), 7 release(p, value, 0). The post record is built at scratch (word +0 = 0, short +4 =
 * 0xffff, word +8 = 0x44ee, zero bytes / words, word +0x1c = pointer, shorts +0x20 / +0x22 = 0). Both return 1. */
uint32_t RScrollMouseMove(const RGuest70 *g, uint32_t p, uint32_t pt, uint32_t scratch, RCall8 op);
uint32_t RScrollMouseUp(const RGuest70 *g, uint32_t p, uint32_t pt, uint32_t scratch, uint32_t constPtr, RCall8 op);
/* FUN_0005746a: big = a > 99 || b > 99; a changed size class (short p + 0xa4) replaces the font word p + 0xa0
 * (release(old) when set, make(11 when big, else 13)) and stores the class; the format string for the page count is
 * fetched with getFmt(scratch) (a guest C string at the returned address), formatted with format(scratch + 0x20, 12,
 * fmt, a, b), the old text buffer (word p + 0x94) is freed with del(), a new one of strlen + 1 bytes comes from alloc()
 * and receives the text, and refresh(p) runs. */
void RSetPageCountLabel(const RGuest70 *g, uint32_t p, uint16_t a, uint16_t b, uint32_t scratch, RCall8 releaseFont,
                        RCall8 makeFont, RCall8 getFmt, RCall8 format, RCall8 del, RCall8 alloc, RCall8 refresh);
#endif
