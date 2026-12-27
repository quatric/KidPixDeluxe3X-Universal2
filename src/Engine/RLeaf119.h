#ifndef RLEAF119_H
#define RLEAF119_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-nineteenth batch: an equal range under a comparator, a radial palette fill, a find-or-add node, a
 * quadword fan-out to controls and a reference-counted entry removal. */

typedef uint64_t (*RVcall64_119)(uint32_t self, uint32_t slot);

/* FUN_001d1e69: equal range of the word at keyp in the word array [first, last) under cmp(a, b) (low byte: a before b);
 * lo and hi are the partition callbacks. Returns the pair in out[0], out[1]. */
void REqualRangeCmp(const RGuest70 *g, uint32_t first, uint32_t last, uint32_t keyp, RCall8 cmp, RCall8 lo, RCall8 hi,
                    uint32_t out[2]);
/* FUN_0025d262: build(scratch, a, b) fills a 256-entry RGB palette at scratch; out (128 x 128 pixels of three bytes)
 * takes the entry at min(255, (int)(sqrtf(x*x + y*y) * 0.5)) for x, y from -64 to 63. */
void RRadialPaletteFill(const RGuest70 *g, uint32_t out, uint32_t a, uint32_t b, uint32_t scratch, RCall8 build);
/* FUN_001d9370: find(word p + 0x14, word p + 0x18, scratch) with the key stored at scratch; the end result adds a node
 * (alloc 0x1c: word p + 0x10, 0, key, val, key, val, 0 in word, word, key, val, key, val, byte 0) via insert(p + 0x14,
 * scratch + 4) and returns it, a found entry returns its first word. */
uint32_t RFindOrAddNode(const RGuest70 *g, uint32_t p, uint32_t key, uint32_t val, uint32_t scratch, RCall8 find,
                        RCall8 alloc, RCall8 insert);
/* FUN_00062b56: with words p + 0x80, 0x84, 0x88, 0x8c set: v = vcall(p, 0x30) is written to scratch and set(target,
 * scratch) as (word p + 0x84: low word), (word p + 0x88: top short << 16 | low short), (word p + 0x8c: shorts 1 and 2
 * of v), (word p + 0x80: high word); then vcall(p, 0xdc); the value of vcall(p, 0xbc) goes to every non-zero word p +
 * 0xc8 + 4 * i, i < 4. */
void RFanOutQuadword(const RGuest70 *g, uint32_t p, uint32_t scratch, RVcall64_119 vcall, RCall8 set);
/* FUN_001af9a6: find(word p + 4, word p + 8, a & 0xffff, b) not at the end: the entry's holder (find2(word p + 0x1c, p
 * + 0x14, a, b)) loses one reference at the short + 10 (fin and del at zero) and is erased with erase(p + 0x10, it);
 * then del(word of the entry) and erase2(p + 4, entry). Returns 1 when nothing was removed. */
uint32_t RRemoveEntry(const RGuest70 *g, uint32_t p, uint32_t a, uint32_t b, RCall8 find, RCall8 find2, RCall8 fin,
                      RCall8 del, RCall8 erase, RCall8 erase2);
#endif
