#ifndef RLEAF185_H
#define RLEAF185_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf113.h"
#include "RLeaf151.h"

/* Hundred-and-eighty-fifth batch: a recursive folder delete (two layouts), a deque range copy and a pop-up cell image
 * rect. */

/* FUN_000cfc67 and FUN_000ce41d (register argument edx = ctx; the two differ only in layout: err short at errOff, entry
 * count word at countOff, flag short at flagOff): open(scratch [iterator]) opens the iterator; every entry fetched with
 * bulk(iter, ctx) (a failure ends the walk, a count other than 1 repeats) is recursed into when its flag has 0x10 set,
 * has its read-only flag (1) cleared with setInfo(ctx) and is removed with del(ctx), whose failure ends the walk; the
 * error 0xfa77 (no more entries) is cleared and the iterator closed with close(iter). */
void RDeleteFolderTree(const RGuest70 *g, uint32_t ctx, uint32_t errOff, uint32_t countOff, uint32_t flagOff,
                       uint32_t scratch, RCall8 open, RCall8 bulk, RCall8 setInfo, RCall8 del, RCall8 close);
/* FUN_001b69db (std::deque<16-byte element> copy; buffers of 0x200 bytes): the destination iterator (cur, first, last,
 * node words at destIt) is copied to out; elements from the source cur (src) to srcEnd are copied to the destination (a
 * null cur skips the store), stepping to the next source buffer (node pointer srcNode, word at node) when the source
 * buffer end srcBufEnd is reached and to the next destination buffer (word at node + 4) when the destination fills.
 * Returns out. */
uint32_t RDequeCopy16(const RGuest70 *g, uint32_t out, uint32_t src, uint32_t srcBufEnd, uint32_t srcNode,
                      uint32_t srcEnd, uint32_t destIt);
/* FUN_001bc796 (RFontPopUpButtonCell imageRectForBounds:): with a menu item image and an empty title, bounds =
 * stret(scratch, controlView) (x, y, w, h floats), (iw, ih) = size(image) and out = (9.0, (ih - bounds.h) * -0.5,
 * min(bounds.w - (bounds.h + 12.0), iw), ih); otherwise super(out, the four bounds floats f). */
void RPopUpImageRect(const RGuest70 *g, uint32_t out, uint32_t self, const uint32_t f[4], uint32_t scratch, RMsg113 msg,
                     RCall8 stret, RCallPair151 size, RCall8 superRect);
#endif
