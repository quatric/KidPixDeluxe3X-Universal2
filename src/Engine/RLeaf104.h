#ifndef RLEAF104_H
#define RLEAF104_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-fourth batch: node and window constructors, window destructors, ten-word fetches, tree visits and small
 * state machines. Callees are RCall8, virtual calls RVcall75 (slot = byte offset); vt and global values are resolved
 * guest values. */

/* FUN_00149eb0: word p = 0x355a20; word +4 = e; short +0x10 = s6; word +0x14 = (name null or empty) ? 0 : copy(name);
 * short +0x18 = s8; word +8 = c; word +0xc = d; d's word +8 = p; c's word +0xc = p; link() when s7. */
void RInitNamedNode(const RGuest70 *g, uint32_t p, uint32_t name, uint32_t c, uint32_t d, uint32_t e, int16_t s6,
                    int16_t s7, int16_t s8, RCall8 copy, RCall8 link);
/* FUN_001b573c: a and b set: slot 0x54 of each pointer of the vector (words b + 4 .. b + 8), end = begin; short b
 * non-zero: i = word (a + 8): f(i, 0) when short i + 0x7a, gg(i) when short i + 0x78, short b = 0. */
void RResetGroup(const RGuest70 *g, uint32_t a, uint32_t b, RCall8 f, RCall8 gg, RVcall75 vc);
/* FUN_0023c8ac: f(word p + 0x158, q, 2, 0); the ten words at q copied to r and s; tail(). */
void RFetchTenTwice(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t r, uint32_t s, RCall8 f, RCall8 tail);
/* FUN_0026ad46: f(word p + 0x20, q, 1, 0); the ten words at q copied to s and r; gg(word p + 0x20, r, 2, 0); gg(word p
 * + 0x18, r, 2, 0); tail(). */
void RFetchTenPublish(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t r, uint32_t s, RCall8 f, RCall8 gg,
                      RCall8 tail);
/* FUN_001fd390: when byte +0x2c is 0: addl(word +0x14, 8, 0x1fcff2, p); f(p, p + 0x30, 2, c); byte +0x2c = 1; the ten
 * words at p + 0x30 copied to q. */
void RFetchTenCached(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t c, RCall8 addl, RCall8 f);
/* FUN_001629ad: p null: walks the chain from f() (words +0x10, +0x14 as next link and back) calling gg(short (node +
 * 0x38), 1, 1) for each linked node; else gg(short p, 1, 1) when short p and short p = 0. */
void RReleaseSlots(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg);
/* FUN_0024e248: for the nodes of the ring at word (p + 8), object o = word +8: when (short)slot 0xcc(o, 0x20) and
 * (short)slot 0xcc(o, 0x10) are 0 and (short)slot 0x58(o): a = f(o, recurse(o, a)); returns a. */
uint32_t RVisitTree(const RGuest70 *g, uint32_t p, uint32_t a, RCall8 f, RVcall75 vc);
/* FUN_001ec1ec: byte +0x290: chk(p + 0x134, 1) ? pri(.., 2) : alt(.., 2); word +0x294 = q(p + 0x210); when not 0 or
 * -0x72: refresh(p), word +0x294 = q(p + 0x210); byte +0x290: chk(.., 3) ? pri(.., 0) : alt(.., 0). */
void RRunQuery(const RGuest70 *g, uint32_t p, RCall8 chk, RCall8 alt, RCall8 pri, RCall8 q, RCall8 refresh);
/* FUN_0004c884: for n records of 0xb8 bytes from a: i = word +0x98; when word i + 0x158 == word pp: u = (short i +
 * 0x150 + 2) | (short i + 0x152 + 2) << 16; slot 0x20(q, 0xffff, u, 0, cursor), slot 0x24(q, 0xffff, u) for q = word i
 * + 0x1b0. */
void RNotifyBoxes(const RGuest70 *g, uint32_t a, int16_t n, uint32_t pp, uint32_t cursor, RVcall75 vc);
/* FUN_0004dacc, FUN_00177d2a, FUN_000525f0: vts = five table addresses for words +0, +0x14, +0x48, +0x50, +0x55c; words
 * offs[0]: when set and word +0x214: f(word +0x214, it); short +0x220 == 0: slot 4 of the words at off1, off2
 * (cleared), pre(preArg), e(); gg(p + 0x55c); hh(p); tail(). */
void RDtorWindow(const RGuest70 *g, uint32_t p, const uint32_t vts[5], uint32_t offOwner, const uint32_t *offs,
                 unsigned n, RCall8 pre, uint32_t preArg, RCall8 e, RCall8 f, RCall8 gg, RCall8 hh, RCall8 tail,
                 RVcall75 vc);
/* FUN_00271ad0: word p = 0x362be8; word +4 = word gAddr; word +8 = 0; byte +0xc = 0; words +0x10..+0x24, +0x2c..+0x3c =
 * 0; bytes +0x28, +0x40, +0x41 = 0; words +0x44..+0x68 = 0. */
void RInitCounters(const RGuest70 *g, uint32_t p, uint32_t gAddr);
/* FUN_000b0f54: word p = 0x34b740 and the shorts/words of the record cleared or set to 1 as in the decompile; words +4,
 * +8 = words +0xc, +0x10. */
void RInitIndex(const RGuest70 *g, uint32_t p);
/* FUN_00004ca0: words +4, +0xc, +0x1c = b, d, e; short +8 = c; short +0x28 = 2, +0x2a = 7; bytes +0x2d, +0x2f = 1;
 * other bytes/shorts 0; word p = 0x34bd38; f(p + 0x38). */
void RInitFlags(const RGuest70 *g, uint32_t p, uint32_t b, int16_t c, uint32_t d, uint32_t e, RCall8 f);
/* FUN_00101f6c: the record init with the pair at gAddr copied to +0x2a/+0x2e, words +0x14 = 0x100, +0x18 and +0x20 =
 * word (hAddr + 0x40). */
void RInitSelection(const RGuest70 *g, uint32_t p, uint32_t gAddr, uint32_t hAddr);
/* FUN_000fcc62: the record init with short +0x22 = b, short +0x26 = 300, word +0x58 = word (word appAddr + 4). */
void RInitPageState(const RGuest70 *g, uint32_t p, int16_t b, uint32_t appAddr);
/* FUN_0008d072: as RShowRows without the flags: b = b or word +0x200; two passes over the short +0x6a rows (the second
 * clamped from max(short +0x68 - short +0x6c, 0)). */
void RShowRowsClamped(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 gg, RCall8 k, RCall8 m);
/* FUN_001e2db2: when word (q + 8) is 0x6c70636d and bit 0x20 of byte q + 0xc: u = word q + 0x1c else 1; word p + 0x10 <
 * u: realloc(word p + 8, u * 0xc + 4); u *= (r * word q + 0x18 + 15) & ~15; when word p + 0x18 < u: byte p + 4 set:
 * cleared, word +0xc = 0; realloc(word p + 0xc, u); word p = 0; word p + 0x14 = r. */
void RSizeBuffers(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t r, RCall8 reallocf);
/* FUN_00082460: s = short +0x62; != -1: b -= short +0x6c; out of the short +0x6a rows (or short +0x68 < 1): slot 4 of
 * word +0x70, cleared; no word +0x70: word +0x70 = h(f(word +0x220, b + s, 0)); else k(word +0x70, b + s, 0, 1). */
void RUpdateSlot(const RGuest70 *g, uint32_t p, int16_t b, RCall8 f, RCall8 h, RCall8 k, RVcall75 vc);
/* FUN_0008a762: short +0xa6 and word +0xdc: type != 5: s = (short)gg(f(word +0xe0)); 0 returns; i = hh(s), word out =
 * i; i: m = lock(i); memmove(m, word +0xe0, s); unlock(); type 5: memmove(word +0xdc, word +0xe0, s); otherwise word
 * out = 0. */
void RCopyToHandle(const RGuest70 *g, uint32_t p, uint32_t out, RCall8 f, RCall8 gg, RCall8 hh, RCall8 lock,
                   RCall8 unlock, RCall8 movef);
/* FUN_0026d1e6: slot 0x34(p); c and b are mapped through the scale words (+0x58 / +0x60, +0x56 / +0x5c) and offsets
 * (+0x26/+0x2a, +0x24/+0x28) with sc(delta, scale); mv(b, c); slot 0x38(p). */
void RMoveToScaled(const RGuest70 *g, uint32_t p, int16_t b, int16_t c, RCall8 sc, RCall8 mv, RVcall75 vc);
/* FUN_000a0fa2: q, i = word (q + 0x20), o = word (i + 200) set: the pair r copied to q + 0x10, shorts i + 0x60, i +
 * 0x62, words i + 0xa0 and o + 0x20; slot 0x2c(o). */
void RSetPoint(const RGuest70 *g, uint32_t q, uint32_t r, RVcall75 vc);
/* FUN_000b6d42: for the pointers of the vector (words +8 .. +0xc) and word +4: b == 0: slot 0x54, else slot 0x58(c);
 * the word +4 object also gets slot 0x40 when short + 0x34 is 0; returns the old short +0x7e (set to b). */
int RShowAll(const RGuest70 *g, uint32_t p, int16_t b, uint16_t c, RVcall75 vc);
/* FUN_00255e9e: word +0x38 += 1; b == 0xffff: b = short (word +0x14 + 0x30) - 1; b above it: word +4 = 7; else when b <
 * ushort +0x28: f(words +0xc, +0x10), ushort +0x28 = 0, words +0x2c, +0x34 = 0; word +4 = 0; h(p) until it is non-zero
 * or ushort +0x28 >= b; word +0x38 -= 1; returns word +4. */
uint32_t RAdvanceTo(const RGuest70 *g, uint32_t p, uint16_t b, RCall8 f, RCall8 h);
#endif
