#ifndef RLEAF102_H
#define RLEAF102_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-second batch: five-word copies, interface queries, release and dispatch helpers, a few constructors and
 * destructors. Callees are RCall8, virtual calls RVcall75 (slot = byte offset); vt and global values are resolved guest
 * values. */

/* FUN_001fa328, FUN_001fa50a, FUN_0023b7fe, FUN_0023b8a2, FUN_002692cc, FUN_001f797a, FUN_001f79ce, FUN_001fa4b6,
 * FUN_001f7912, FUN_001fa462, FUN_001fa53c, FUN_001fc9a2: the five words at src are copied to dst (the zeroing of some
 * of them first is overwritten). */
void RCopyFive(const RGuest70 *g, uint32_t dst, uint32_t src);
/* FUN_00150bd4, FUN_00254be6, FUN_0025bb1c, FUN_00150c1e: when word (req + 4) equals one of the n ids: word out = p +
 * that id's offset, slot(p) (add-ref); returns 0; else word out = 0, returns 8. */
uint32_t RQueryInterface(const RGuest70 *g, uint32_t p, uint32_t req, uint32_t out, unsigned n, const uint32_t *ids,
                         const uint32_t *offs, uint32_t slot, RVcall75 vc);
/* FUN_001d562f: word +4 decremented; when it reaches 0: ic(word +8, p). */
void RReleaseCallback(const RGuest70 *g, uint32_t p, RCall8 ic);
/* FUN_000c1aae: word p = 0x34bba8; short +0x10 decremented; when below 1 and word +0x28: free it, words +0x28, +0x2c =
 * 0; tail(). */
void RDtorCounted(const RGuest70 *g, uint32_t p, RCall8 freef, RCall8 tail);
/* FUN_001f7efc: i = f(vbase p, 0); when i == b: word o1 = slot 0x1c(p), word o2 = 0; returns i == b. */
uint32_t RMatchStatus(const RGuest70 *g, uint32_t p, uint32_t o1, uint32_t o2, int32_t b, RCall8 f, RVcall75 vc);
/* FUN_001f338e: when byte (word +4) + 0xd: b = b or word (word +4) + 0xa4; 0 unless slot 0x10(p); f(p + 0x5c, p + 0x34,
 * b). */
void RRefreshTarget(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RVcall75 vc);
/* FUN_001f257e: for the n 32-byte entries e: when word e + 0xc is 1: slot 0x44(p, e[2], e[0], e[1], e[5], e[4]); f(p +
 * 0xb8, e); returns 0. */
uint32_t RDispatchEntries(const RGuest70 *g, uint32_t p, uint32_t e, uint32_t n, RCall8 f, RVcall75 vc);
/* FUN_0003e538: word p = vt + 8; f(p + 8); word +4 = word (q + 4); gg(p + 8, q + 8). */
void RCopyConstruct(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t vt, RCall8 f, RCall8 gg);
/* FUN_00149fbe: word p = 0x355a20; unlinks p from the doubly linked chain through words +8, +0xc; words cleared; f(word
 * +0x14) when non-zero; tail(). */
void RDtorLinked(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 tail);
/* FUN_00239094: walks the pointers of the vector (words +4 .. +8 of the object at word vecAddr): r = slot 0x74(it, b);
 * the first non-zero r: word out = r, returns it; none: word out = 0, returns 0. */
uint32_t RFindHandler(const RGuest70 *g, uint32_t vecAddr, uint32_t out, uint16_t b, RVcall75 vc);
/* FUN_00218434: q == 0: 0xffffd96e; else slot 0x3c(q). */
uint32_t RForwardSlot3c(uint32_t q, RVcall75 vc);
/* FUN_001507da: when short q + 0x18: short = 0; slot 0x14(word q + 8). */
void RClearAndNotify(const RGuest70 *g, uint32_t q, RVcall75 vc);
/* FUN_000c58ca: when b != word +0x14: word +0x14 = b; slot 0x2c(p, 0). */
void RSetAndNotify(const RGuest70 *g, uint32_t p, uint32_t b, RVcall75 vc);
/* FUN_00106ef0: word p = 0x34da10; byte +4 = 0; words +8, +0xc = p + 8; words +0x10, +0x1c = 0; shorts +0x1a, +0x18,
 * +0x16, +0x14 = 0. */
void RInitEmptyRing(const RGuest70 *g, uint32_t p);
/* FUN_0026854e: n > 0xf: word out = 0x10 when out; returns mk(words 0..3 of p); else 0. */
uint32_t RUuidFromBytes(const RGuest70 *g, uint32_t p, uint32_t n, uint32_t out, RCall8 mk);
/* FUN_00255a80: word p = 0x363a60; word +0x14 = b; word +8 = c; word +0xc = c + 0x3c; word +0x10 = -1; the remaining
 * words +4, +0x18..+0x24, +0x2c..+0x34 and short +0x28 = 0. */
void RInitCursor(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c);
/* FUN_0015b71a: s = f(w0, w1) of the pair at p; 0: return; i = gg(w0, w1): h(i, 0) when non-zero; k(w0, w1, 0); the
 * pair = the two words at global. */
void RReleasePair102(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 f, RCall8 gg, RCall8 h, RCall8 k);
/* FUN_000cbab2: n = slot 8(p); word o2 = n; m = malloc(n + 4); word o1 = m; -1 when null; else word m + n - 1 =
 * 0x46454542, returns (short)f(p, m, o2). */
int RAllocRead(const RGuest70 *g, uint32_t p, uint32_t o1, uint32_t o2, RCall8 mallocf, RCall8 f, RVcall75 vc);
/* FUN_00150844: i = f(p, b, c, d, e); when 0: i = gg(p, p + 0x28, 4, 0); when 0: slot 8(word +0x28), short e = 1;
 * returns i. */
int RLoadAndRef(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t d, uint32_t e, RCall8 f, RCall8 gg,
                RVcall75 vc);
/* FUN_0025784e: word p = 0x363b48; f(p, 0); frees word (word +0x18 + 4 + 8 k) for k < ushort +0x14, then word +0x18;
 * tail(). */
void RDtorEntries(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 freef, RCall8 tail);
/* FUN_00190b84: word p = 0x357980; u = f(width, height, 0x20, 0, 0) of the rectangle q (shorts); word +4 = u; gg(u);
 * word +8 = h(u); short +0xc = 1. */
void RInitSurface(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f, RCall8 gg, RCall8 h);
#endif
