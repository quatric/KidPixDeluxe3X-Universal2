#ifndef RLEAF141_H
#define RLEAF141_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-forty-first batch: a bitmap-mask hit test over a shape list, the insertion-sort tail of an introspective
 * sort and a menu localization pass. Stack locals are scratch guest addresses. */

/* FUN_001600ef: the point (x low, y high) hit-tests the six-byte shape entries (index short at +0, x short +2, y short
 * +4, from p1 + 0xde until a zero index; -1 skipped) against the swapped-size bitmaps of the resource table word (word
 * tableAddr) + 0x104 + 4 * word-or-short index (shorts +0x3e / +0x40 of p1, both -1 returns 0): inside the bitmap,
 * hitMask(bitmap, x, y) > 0 returns 1. */
uint32_t RShapeHitTest(const RGuest70 *g, uint32_t p1, uint32_t pt, uint32_t tableAddr, RCall8 hitMask);
/* FUN_00190146: sorts the words [first, last) with cmp(a, b) (the less-than on element addresses): depth = 2 *
 * log2(count) is handed to loop(first, last, depth); up to 16 elements are finished by tail(first, last, cmp), more by
 * tail over the first 16 and then a guarded insertion of every later word (the value is held at scratch). */
void RIntroSortFinish(const RGuest70 *g, uint32_t first, uint32_t last, RCall8 cmp, uint32_t scratch, RCall8 loop,
                      RCall8 tail);
/* FUN_002409e0: localizes the menu item texts of menu (one item, or all when item is 0xffff using count(menu); item 0
 * means the title only) and the title when flag is set or item is 0: text = copy(menu, item, scratch) is replaced by
 * localized(main(), text, text, 0) via set(menu, item, loc) with both strings released; the title uses copyTitle /
 * setTitle likewise. */
void RLocalizeMenu(const RGuest70 *g, uint32_t menu, uint16_t item, uint8_t flag, uint32_t scratch, RCall8 count,
                   RCall8 copy, RCall8 mainBundle, RCall8 localized, RCall8 release, RCall8 set, RCall8 copyTitle,
                   RCall8 setTitle);
#endif
