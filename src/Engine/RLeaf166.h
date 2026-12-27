#ifndef RLEAF166_H
#define RLEAF166_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-sixty-sixth batch: a polyline segment append that merges collinear axis-aligned points, a style table
 * lookup and a locked sample render loop. Stack locals are scratch guest addresses. */

/* FUN_0016edda: for the two points (x1, y1) and (x2, y2) in turn: with fewer than two points in the vector (words +0 /
 * +4 of vec, eight bytes per point) the point is pushed with push(vec, address of the pair at scratch); otherwise it
 * replaces the last point when the last two points and the new one share an x or share a (non-NaN) y, else it is
 * pushed. */
void RAppendPolylinePoints(const RGuest70 *g, uint32_t vec, float x1, float y1, float x2, float y2, uint32_t scratch,
                           RCall8 push);
/* FUN_0019b32d: table of eight-byte entries (key word at +4); without bit 1 of word out + 4: no style (word obj null,
 * short obj + 0x28 below 1 or above the count) clears bits 0 to 3 of the flags, else index = short obj + 0x28 - 1 and
 * flag bits 0, 2, 3 come from the bytes +0x33, +0x34, +0x35; word out = word entry + 4 of the entry at index (default
 * idx when none); with bit 1 set the table is searched backwards for the key word out; a miss returns the eight bytes
 * at defaultEntry. Returns the entry's eight bytes (low word first). */
uint64_t RStyleEntryLookup(const RGuest70 *g, uint32_t table, uint32_t count, int16_t idx, uint32_t obj, uint32_t out,
                           uint32_t defaultEntry);
/* FUN_001ea476: with the lock object at p + 0x1c4 (vcall slot 8 reads its held state, 0xc releases), done = pos(p +
 * 0x14) below limit: the remaining span / word p + 0x10 steps each run render(p, scratch + 0x40, scratch [= qword p +
 * 0x1c], word p + 0x10) under the second lock (p + 0x16c) unless busy(p + 0x15c), byte p + 0x218 clear or byte p +
 * 0x219 set stops the loop. */
void RRenderSampleSteps(const RGuest70 *g, uint32_t p, uint32_t limit, uint32_t scratch, RVcall75 vcall, RCall8 init,
                        RCall8 pos, RCall8 busy, RCall8 render);
#endif
