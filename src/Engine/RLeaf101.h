#ifndef RLEAF101_H
#define RLEAF101_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-first batch: constructors and destructors that store a vtable address, small global-callback helpers. vt
 * is the resolved class data pointer; base/tail callees are RCall8. */

/* FUN_0020c068: base(p); word +0x58 = 0; word p = vt + 8; words +0x5c, +0x60 = 0. */
void RInitDerived(const RGuest70 *g, uint32_t p, uint32_t vt, RCall8 base);
/* FUN_0020c96e: base(p, b, 0); as RInitDerived; ext(p, b, c). */
void RInitDerivedArgs(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t vt, RCall8 base, RCall8 ext);
/* FUN_0021db26: cb = word cbAddr: when non-zero word p = ic(cb, word argAddr); returns cb == 0. */
uint32_t RFetchCallbackResult(const RGuest70 *g, uint32_t p, uint32_t cbAddr, uint32_t argAddr, RCall8 ic);
/* FUN_00245522, FUN_001ae658: word p = vt; q = word +off: slot 4(q) when non-zero; tail(). */
void RDtorSlot4(const RGuest70 *g, uint32_t p, uint32_t vt, uint32_t off, RCall8 tail, RVcall75 vc);
/* FUN_002090a6: pushes node onto the singly linked list head (compare-and-swap loop collapsed). */
void RPushNode(const RGuest70 *g, uint32_t head, uint32_t node);
/* FUN_0020796a, FUN_00207a7c: words +0xc, +0x10 = 3, +0x18, +0x1c = 0, +4 = 0x3f000000, +8 = 0x3f800000, word p = vt
 * + 8. */
void RInitFloatDefaults(const RGuest70 *g, uint32_t p, uint32_t vt);
/* FUN_001d2370: words +0..+0x10 = 0, word +0x14 = vt + 0xc; f(p, b) when b. */
void RInitStringBuf(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t vt, RCall8 f);
/* FUN_0014cf5a: pv = f(n); word +4 = pv; word p = 0x355b28; memset(pv, 0, n) when pv. */
void RInitZeroBuffer(const RGuest70 *g, uint32_t p, uint32_t n, RCall8 f, RCall8 memsetf);
/* FUN_0014d15a: word p = 0x355ae8; word +8: f(word +4), cleared; word +4: gg(it), cleared; tail(). */
void RDtorBuffer(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 tail);
/* FUN_000c4d7a: word p = 0x34b9a8; f(p, 1); gg(p, 0); word +0x48: h(it), cleared; k(p); tail(). */
void RDtorPair(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h, RCall8 k, RCall8 tail);
/* FUN_000c1ed0: word p = 0x34b928; slot 4 of word +0x3c; word +0x40: h(it); k(p); tail(). */
void RDtorOwner(const RGuest70 *g, uint32_t p, RCall8 h, RCall8 k, RCall8 tail, RVcall75 vc);
/* FUN_001d81ce: word p = b; byte +4 = 0; words +8, +0xc = 0; word +0x10 = v; words +0x14..+0x24 = 0. */
void RInitHeader(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t v);
/* FUN_0011fda6: base(p, b); word p = vt + 8; word +0xf0 = vt + 0xe4; words +0x118, +0x11c, +0x120 = 0. */
void RInitWindow(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t vt, RCall8 base);
/* FUN_001d3b20: words +0, +4 = vt + 0xc; words +8, +0xc, +0x10 = 0; short +0x14 = 0; words +0x18, +0x1c, +0x20 = 0. */
void RInitRing(const RGuest70 *g, uint32_t p, uint32_t vt);
/* FUN_00259606: short +4 = b; words +8, +0xc, +0x10 = 0; word p = 0x363cf8; f(p + 0x1c); words +0x14, +0x18 = 0; short
 * +0x2c = 0. */
void RInitNode(const RGuest70 *g, uint32_t p, int16_t b, RCall8 f);
/* FUN_0014a8f8: word p = 0x355a10; f(p + 4, 1); gg(p, 0); h(word +8) and h(word +0xc) when non-zero; k(p + 4); tail().
 */
void RDtorLists101(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h, RCall8 k, RCall8 tail);
/* FUN_00215390: when word a is 0: gest(0x73797331, a), gest(0x73797332, a + 4), gest(0x73797333, a + 8); words p + 0..8
 * = words a + 0..8; returns p. */
uint32_t RSystemVersion(const RGuest70 *g, uint32_t p, uint32_t a, RCall8 gest);
/* FUN_0023871c: when (char)slot 0x18(p) and q: v = f(p + 4); word q = v, word q + 4 = v >> 31; tail(). */
void RStoreSigned64(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f, RCall8 tail, RVcall75 vc);
/* FUN_00212bea: c = (char)slot 8(p + 0x4c); f(p); slot 0xc(p + 0x4c) when c. */
void RGuardedCall(const RGuest70 *g, uint32_t p, RCall8 f, RVcall75 vc);
/* FUN_0000f15e: word (p + 0xb4) and i = dyn(it) and word i + 0x80: returns word (that + 0x80); else 0. */
uint32_t RCastedField(const RGuest70 *g, uint32_t p, RCall8 dyn);
/* FUN_00063d08, FUN_00063dfc: i = f(global); r = i ? dyn(i) : 0; h(word r + 0x80); short (word g2) + 0x4c = v (0 or 1).
 */
void RToggleActive(const RGuest70 *g, uint32_t global, uint32_t g2, uint16_t v, RCall8 f, RCall8 dyn, RCall8 h);
#endif
