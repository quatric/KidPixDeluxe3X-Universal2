#ifndef RLEAF105_H
#define RLEAF105_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-fifth batch: callback setters, a four-character-code formatter, a rectangle copy, path forwarders and a
 * deferred change-user request. Callees are RCall8; ivar offsets come from the class dump
 * (analysis/objc-KidPix3D.json). */

/* FUN_001b9443 (RSlideShowFloatingWindowController setEventsHandler:context:): word +44 = handler; word +48 = context.
 */
void RSetEventsHandler(const RGuest70 *g, uint32_t self, uint32_t handler, uint32_t context);
/* FUN_001bcb09 (RPrefPanelWindowController setDelegatesCallBack:context:): word +120 = callback; word +124 = context.
 */
void RSetFontMenuCallback(const RGuest70 *g, uint32_t self, uint32_t callback, uint32_t context);
/* FUN_001cdda1: the four bytes of a four-character code as "%c%c%c%c" (high byte first); out takes five bytes. */
void RFourCCString(uint32_t code, char out[5]);
/* FUN_001b2675 (RFrameItem frame): the four floats at self + 12 copied to out (x, y, width, height). */
void RFrameItemRect(const RGuest70 *g, uint32_t self, uint32_t out);
/* FUN_001cdc7a (KPResourceChunksGroup type): the identifier and category words of the type at self + off (as lo, hi).
 */
void RChunkGroupType(const RGuest70 *g, uint32_t self, uint32_t off, uint32_t *identifier, uint32_t *category);
/* FUN_00260d9c: add(word (word p + 0x2c + word p + 0x38 * 4), 0, x, y): path add-line on the current path of the table.
 */
void RPathAddLine(const RGuest70 *g, uint32_t p, int32_t x, int32_t y, RCall8 add);
/* FUN_00260d36: add(path, 0, x1, y1, x2, y2, x3, y3): path add-curve on the current path of the table. */
void RPathAddCurve(const RGuest70 *g, uint32_t p, int32_t x1, int32_t y1, int32_t x2, int32_t y2, int32_t x3,
                   int32_t y3, RCall8 add);
/* FUN_001a86b4 (RYouTubePublishWindowController windowDidBecomeKey:): when the word at gAddr is 0 and bit 0 of byte
 * +152 is clear: perform(self, 0, 0). Returns 1 when requested. */
int RRequestChangeUser(const RGuest70 *g, uint32_t self, uint32_t gAddr, RCall8 perform);
#endif
