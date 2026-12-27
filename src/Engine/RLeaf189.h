#ifndef RLEAF189_H
#define RLEAF189_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf113.h"
#include "RLeaf127.h"

/* Hundred-and-eighty-ninth batch: an indexed glyph rectangle lookup with its two callers and a resource chunk append.
 * The Ghidra listing prints the two big-endian table offsets as section-relative symbols, so they are the offA / offB
 * parameters (word tables at table + offA + i * 4 and table + offB + i * 4). */

/* FUN_0015f439: out (four shorts) cleared; for an index below 14 with check1(word table + 0x94 + i * 8, word table +
 * 0x98 + i * 8) non-zero and 0 < idx <= short (word table + 0x104 + i * 4): when check2(+0x2280 / +0x2284 words) is
 * non-zero the point (x, y) is first moved by the byte-swapped shorts at idx * 2 of the two offset tables; the record
 * at (list + word (list + 4 + idx * 4)) is placed with adjust(record, x, y, 8) and out = (x, y, x + swapped width, y +
 * swapped height) as (left 0, top 1, right 2, bottom 3). */
void RGlyphRect(const RGuest70 *g, uint32_t table, uint32_t offA, uint32_t offB, uint16_t index, int16_t idx, int16_t x,
                int16_t y, uint32_t out, RCall8 check1, RCall8 check2, RCall8 adjust);
/* FUN_0003004c: after pre(p), with a = word (word p + 200), b = word (word p + 200) + 4: a non-null b with short b +
 * 0xb4e set, u = ushort a + 0x15c <= (short b + 0x68) - (short b + 0x6c), word b + 0xb58 == 0 and u == (short b +
 * 0x232) - (short b + 0x6c) calls RGlyphRect(i = sel(5000), 3, x = swap16 of the first table's short at +6 + short b +
 * 0x74 + u * 8, y likewise from the second table + short b + 0x76 + u * 8). */
void RGlyphPlaceSmall(const RGuest70 *g, uint32_t p, uint32_t table, uint32_t offA, uint32_t offB, uint32_t scratch,
                      RCall8 pre, RCall8 sel, RCall8 rect);
/* FUN_0002ff32: the same lookup for glyph 0x87 (shorts at +0x10e, plus short b + 0x6ec / 0x6ee + u * 8) when a is
 * non-null, word b + 0xb58 == 0, u == (short b + 0x232) - (short b + 0x6c) and short b + 0xb94 == 0x47b7; pre(p) runs
 * whenever b is set up with short b + 0xb4e non-zero. */
void RGlyphPlaceLarge(const RGuest70 *g, uint32_t p, uint32_t table, uint32_t offA, uint32_t offB, uint32_t scratch,
                      RCall8 pre, RCall8 sel, RCall8 rect);
/* FUN_001cfa5d (KPResource appendResourceChunk:type:; _resourceChunks +20, _chunksLock +24): a nil or composite chunk
 * or a zero type identifier gives 0; under the lock a missing dictionary reports assertFail(self, 0x11c), the group for
 * the identifier comes from dictGet or is created with initWithType:startIdentifier: (typeId, category, 1) and stored
 * with dictSet; the group's appendChunk: result (short) non-zero returns fmt(), else 0. */
uint32_t RAppendResourceChunkTo(const RGuest70 *g, uint32_t self, uint32_t chunk, uint32_t typeId, uint32_t category,
                                RMsg113 msg, RMsg3_127 msg3, RAssertFail127 assertFail, RCall8 dictGet, RCall8 dictSet,
                                RCall8 fmt);
#endif
