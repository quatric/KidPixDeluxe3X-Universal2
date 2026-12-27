#ifndef RLEAF99_H
#define RLEAF99_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Ninety-ninth batch: teardown helpers, table growth and chain walkers. Callees are RCall8, virtual calls RVcall75
 * (slot = byte offset). */

/* FUN_0021cd88: q = word +0x3c: when f(vbase q): clear its word +0x1c, gg(q, 0), hh(q, 0); slot 0x80(p, q); word +0x3c
 * = 0. Then slot 4 of word +0x44 (cleared); word +0x40: slot 8, word (it + 4) = 0, k(it), cleared. */
void RDetachChildren(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 hh, RCall8 k, RVcall75 vc);
/* FUN_0023e306: p with signature 0x4954736b: word +0x18 = b; word +0x20 = 0 or now() + b (b != -1) and the minimum word
 * (get() + 0x60); word (get() + 0x50) = 0, returns 0; else word (get() + 0x50) = 0x2714, returns it. */
uint32_t RSetTimerTarget(const RGuest70 *g, uint32_t p, int32_t b, RCall8 now, RCall8 get);
/* FUN_00255524: i = word +0x10 + 1; realloc word +0x24 to (b + i) * 0x24: failure word +8 = 2, returns 2; else word
 * +0x10 = b + i - 1, clears the new entries and chains them into the free list at word +0xc; word +8 = 0; returns 0. */
uint32_t RGrowTable(const RGuest70 *g, uint32_t p, int32_t b, RCall8 reallocf, RCall8 memsetf);
/* FUN_000320b0: f(word +500); t = gg(word +500, word +0x200); h/k over the short +0x6a rows from t, then h/m over the
 * rows from short +0x68 - short +0x6c; short +0x230 = 1; short +0x22a = 0. */
void RShowRows(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h, RCall8 k, RCall8 m);
/* FUN_0004708a: when (short)slot 0x44(p): f(1); u = gg(); slot 8(q, u) for the entries q (byte +4 & 8) of the vector at
 * global; when short +0x244: slot 0x98(p, 0, get(g2)); shorts +0x244, +0x242 = 0. */
void RTickAndDispatch(const RGuest70 *g, uint32_t p, uint32_t global, uint32_t g2, RCall8 f, RCall8 gg, RCall8 get,
                      RVcall75 vc);
/* FUN_001089f0: short +0x1f9aa = 0; for n from 1 while n <= the node count of the ring at word (word +0x3c) + 0xc: u =
 * f(word +0x3c + 8, n); when (short)gg(u, -1, 0xffff, 10) and word (h(word +0x3c, u) + 0xc): short +0x1f9aa = 1, stop.
 */
void RFindActiveEntry(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h);
/* FUN_001f4f82: when word +0xec is 0: i = f(p), the word = i; when i: slot 0x68(p, 0x17, 0, cb, i); q = slot 8(i); when
 * gg(p + 0xf0, q) is 0: ten words from q to +0xf0; hh(p, 8, 1, 0); returns 0. */
uint32_t RAttachItem(const RGuest70 *g, uint32_t p, uint32_t cb, RCall8 f, RCall8 gg, RCall8 hh, RVcall75 vc);
/* FUN_0014a1c2: node q of the chain at word +0x14 (next +0xc) with short +0x10 == b: unlink when first; f(q, 0, c);
 * when the list is empty and short +0x1a is 0: short +0x1a = short q + 0x18; else return when short q + 0x18; slot
 * 4(q). */
void RRemoveChainEntry(const RGuest70 *g, uint32_t p, int16_t b, uint16_t c, RCall8 f, RVcall75 vc);
#endif
