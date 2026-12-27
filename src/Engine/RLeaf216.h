#ifndef RLEAF216_H
#define RLEAF216_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Two-hundred-and-sixteenth batch: re-laying out the slot window items from a list of target positions. */

/* FUN_0002a0a6: the item vector of the window is the pointer vector at words +0x248 / +0x24c. The entries first ..
 * first + count - 1 of slots (8 bytes each: short x, short y, then two more shorts) at slots (the entry for item i is
 * slots + (i - first) * 8) give the item i its new position; the other items go to an empty rectangle at the origin.
 * Each item has its bounds rectangle at words +0xa0 (top-left) / +0xa4 (bottom-right), its position at +0xa8, a record
 * recOf(item) and a sub-record at word +0x98. The record's short +0x20c becomes i - first (0xffff outside the range)
 * and short +0x216 1 (0), the sub-record shorts +0xca and +0xdc become 0x97 (0xffff). When the position or rectangle
 * changed, move(item, pointScratch) with the shifted position and setBounds(item, rectScratch) with the new rectangle
 * (8 bytes, top-left word then bottom-right word shifted by the same offset) are called. */
void RLayoutSlotItems(const RGuest70 *g, uint32_t self, uint32_t slots, int16_t count, int16_t first,
                      uint32_t pointScratch, uint32_t rectScratch, RCall8 recOf, RCall8 move, RCall8 setBounds);
/* FUN_001b9c66: classifies the media object obj (type word +8). Types tSWA 0x74535741, tSWF 0x74535746 and t3DA
 * 0x74334441 need accept(owner, obj) (the owner vtable slot 0) to return non-zero; they fill outPair (8 bytes, when
 * non-null) from durationOf(slot 0x1c of obj) and give 1 | ((u & 1) << 1) | ((u & 1) << 2) with u = obj slot 0x48. tTXT
 * 0x74545854 also needs accept and a text record at word +0x48: outPair = the 8 bytes at its +0xfa68, flags 1 | ((u &
 * 1) << 1) | ((short +0xfa48 != 0) << 2). tMOV 0x744d4f56 needs accept: outPair = movieSize(word +0x40), flags 1 | ((u
 * & 1) << 1) | 4. Anything else (or a null obj) gives 0. */
uint32_t RClassifyMediaObject(const RGuest70 *g, uint32_t owner, uint32_t obj, uint32_t outPair, RVcall75 vc,
                              uint64_t (*durationOf)(uint32_t handle), uint64_t (*movieSize)(uint32_t handle));
#endif
