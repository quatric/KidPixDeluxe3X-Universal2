#ifndef RLEAF190_H
#define RLEAF190_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf113.h"
#include "RLeaf127.h"
#include "RLeaf151.h"

/* Hundred-and-ninetieth batch: glyph slot layout helpers and an archive chunk lookup. offA / offB are the two
 * section-relative table offsets Ghidra prints symbolically (see batch 189). */

/* FUN_001c63b6 (KPArchiveResourceContainer chunkOfType:identifier:; _archive +4, _isForReading byte +8): with an
 * archive open for reading the "%@/%c%c%c%c" style name is made by fmt(identifier, type bytes) and msg(name,
 * "UTF8String") gives the key; find(scratch [four words], archive, key) fills the entry record; a record with non-null
 * first and fourth words returns chunkWithBytesNoCopy:length:bytesOwner: (word 0, word 2, word 1); anything else gives
 * 0. */
uint32_t RArchiveChunkLookup(const RGuest70 *g, uint32_t self, uint32_t typeId, uint32_t identifier, uint32_t scratch,
                             RMsg113 msg, RMsg3_127 msg3, RCall8 fmt, RCall8 find);
/* FUN_00066ec2: a = short vcall(self, 0xb8), pt = vcall(self, 0xb8), step = short vcall(self, 0xd4); when short word
 * self + 0x124 is set the left half becomes (high - a) / (step * 2) (shorts) + low + vcall(self, 0xd8) in the first
 * copy and + low - vcall(self, 0xd8) in the second; the six slots at self + 0x98: slots 0, 1, 2 and 5 receive the first
 * copy, 3 and 4 the second, through apply(slot, address) (scratch words +0 / +4). */
void RPlaceSixSlots(const RGuest70 *g, uint32_t self, uint32_t scratch, RVcall75 vcall, RCall8 apply);
/* FUN_000624f4: the union box of the slots at self + 0x98 (n = short vcall(self, 0xd4) + 1 slots counted down; width =
 * sum of (short +0xac - short +0xa8), height = maximum of (short +0xae - short +0xaa)) placed against rect = pair(self,
 * 0x30): returns (lo, hi) words of four shorts. */
typedef uint64_t (*RVcallPair190)(uint32_t self, uint32_t slot);
uint64_t RMeasureSlotBox(const RGuest70 *g, uint32_t self, RVcall75 vcall, RVcallPair190 vpair);
/* FUN_001601e8: with the table at table (words +0x104 + i * 4 count list, offA / offB offset tables per index i = short
 * p + 0x40; nothing when short p + 0x3e and p + 0x40 are both -1): every triple of shorts from p + 0xde (index, x, y,
 * next index at the following +0; the walk ends on a zero index) with an index <= the count and not -1 moves x and y
 * down by the byte-swapped table values for that index. */
void RAdjustGlyphTriples(const RGuest70 *g, uint32_t p, uint32_t table, uint32_t offA, uint32_t offB);
#endif
