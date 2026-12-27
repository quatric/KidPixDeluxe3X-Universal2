#ifndef RLEAF200_H
#define RLEAF200_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf113.h"

/* Two-hundredth batch: a selection toggle over a list of items and a frame-collection setFrameSize. */

/* FUN_001ad388: the item records at self + 0x14 .. self + 0x18 are (id word, short index) pairs of 8 bytes. The last
 * pair is looked up with find(doc = word self + 8, id, index, outSlot); when found, the flag short is word +0x34 of
 * that item and enter(app) runs. Each pair is looked up in turn; an item that is found and is not of type 0x74424d50
 * with subtype 1 (words +8 and short +12) gets vtable slot 0x40 and add(doc, item) when the flag is 0, or slot 0x44 and
 * addB(doc, item) otherwise. Then leave(app) and finish(self) run; finish also runs when the last lookup failed. app is
 * passed (the cast result of the application object; 0 when there is none). */
void RToggleItemsSelection(const RGuest70 *g, uint32_t self, uint32_t app, uint32_t outSlot, RCall8 find, RCall8 enter,
                           RCall8 leave, RCall8 add, RCall8 addB, RCall8 finish, RVcall75 vc);
/* FUN_001b2027 (RFrameCollectionView setFrameSize:): adjustSizeToFit:; when an enclosing scroll view exists the height
 * becomes the larger of adjustedHeight and the height float of documentVisibleRect (rectScratch +12); NSView
 * setFrameSize:(width, height) is sent to super; then layout. Heights are 32-bit floats given by bit pattern. */
void RFrameCollectionSetSize(const RGuest70 *g, uint32_t self, uint32_t width, uint32_t adjustedHeight,
                             uint32_t rectScratch, RMsg113 msg, void (*stretRect)(uint32_t scroll, uint32_t out),
                             void (*superSetSize)(uint32_t self, uint32_t w, uint32_t h));
#endif
