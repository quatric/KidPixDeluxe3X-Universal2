#ifndef RLEAF191_H
#define RLEAF191_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf151.h"

/* Hundred-and-ninety-first batch: a display depth check, a text draw wrapper and a window record release. */

/* FUN_0022effe (register arguments eax = request, edx = out): main = getMainDevice(); out word +0 = main, short +4 =
 * width and short +6 = height from the device record words +0x24 / 0x28 and +0x22 / 0x26 (right - left, bottom - top),
 * short +8 = the pixel size at word (word (rec + 0x16)) + 0x20; a request of word +4 == -1 (width / height both 0xffff)
 * with short +8 == -1 is met at once. Otherwise a requested depth up to 8 stays, up to 16 becomes 16, above that 32,
 * and when hasDepth(main, depth, 0, 0) is non-zero it replaces the out depth; the result is true when each of request
 * width (+4), height (+6) and depth (+8) is 0xffff or at most the out value. */
int RDisplayMeets(const RGuest70 *g, uint32_t req, uint32_t out, RCall8 getMainDevice, RCall8 hasDepth);
/* FUN_00107102: a drawable (word p + 0x1c) in a live state (byte p + 4) with more than one character makes str =
 * createString(chars, length); m = measure(word p + 0x1c, str, 0, 0, 0, gGlobal, 0) returns (lo, hi) whose hi < 1 calls
 * plain(p, p4) and otherwise styled(p, str, p4, p5, p6, p7, p8, p9) (shorts sign-extended); the string is released;
 * word p + 0x10 = p10; returns 0. */
uint32_t RDrawMeasuredText(const RGuest70 *g, uint32_t p, uint32_t chars, uint32_t length, uint32_t p4, uint32_t p5,
                           int16_t p6, int16_t p7, uint32_t p8, int16_t p9, uint32_t p10, uint32_t gGlobal,
                           RCall8 createString, RCallPair151 measure, RCall8 plain, RCall8 styled, RCall8 release);
/* FUN_000afc34: n = nodes in the circular list at p + 0x34, flag = n != 0, clearList(list); with word p + 0x28 (obj)
 * null the flag is returned. Otherwise, with short p + 0x2e == 0 and p2 != 0, probe(obj) non-zero keeps its value as
 * the result and leaves local = 0, else local = 0; with short p + 0x2e non-zero local = enter(1) and the flag is kept;
 * r = close(word p + 0x28, short p + 0x30 != 0 && short p + 0x2e == 0, short p + 0x2e); a non-zero short p + 0x2e then
 * calls leave(local); r == 0 runs finish(p + 4, p + 0x20); a zero result takes r; short p + 0x30 and word p + 0x28 are
 * cleared; the (short) result is returned. */
int32_t RReleaseWindowRecord(const RGuest70 *g, uint32_t p, int16_t p2, RCall8 clearList, RCall8 probe, RCall8 enter,
                             RCall8 closeF, RCall8 leave, RCall8 finish);
#endif
