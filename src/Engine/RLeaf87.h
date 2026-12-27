#ifndef RLEAF87_H
#define RLEAF87_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Eighty-seventh batch: constructors and destructors that store vptrs, guarded callbacks, record helpers and
 * packed-short readers. Callees are RCall8, virtual calls RVcall75 (slot = byte offset). "vt" is the guest address of
 * an imported vtable symbol (the constructors store vt + 8 unless noted); "scratch" and "argaddr" are guest addresses
 * of locals and incoming stack arguments the decompile passes by address. */

/* FUN_000979e8: vptr = vt1 + 8; word +4 = b; vptr = vt2 + 8; a(p + 8); f(p + 8, c). */
void RCtorTwoVptrEmbedded(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t vt1, uint32_t vt2, RCall8 a,
                          RCall8 f);
/* FUN_0013f2e7: s1 = f(-s, s), s2 = f(-s, s); returns the point (high(p) - s2, low(p) - s1). */
uint32_t RShiftPointBy(uint32_t p, int16_t s, RCall8 f);
/* FUN_0014d1f6: vptr = 0x355aa8; f(word +4); word +4 = 0; vptr = 0x355b68; h(). */
void RDtorTwoVptrsThen(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h);
/* FUN_0016fa7b: when the byte at flag is 0: reg(callback); flag = 1; then f(list, argaddr). */
void RLazyRegisterThen(const RGuest70 *g, uint32_t flag, uint32_t callback, uint32_t list, uint32_t argaddr, RCall8 reg,
                       RCall8 f);
/* FUN_00187d94: when word at kind == 3 and word at (o + 0x58) is set: f(that + 4). */
void RCallIfKindThree(const RGuest70 *g, uint32_t kind, uint32_t o, RCall8 f);
/* FUN_001ac420: u = short at (word +8) + 0x46; f(word +8, short +0xc); short +0xc = u. */
void RSwapShortAround(const RGuest70 *g, uint32_t obj, RCall8 f);
/* FUN_001e7c54: *scratch = 0; slot 0x20(p, a, b, c, d, scratch). */
void RSlot20WithOutWord(const RGuest70 *g, uint32_t p, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t scratch,
                        RVcall75 vc);
/* FUN_001fb5a4: i = word at (vptr - 0xc); f(p); h(word +0xf0, p + i + 100, word +0xf4). */
void RBaseThenVbaseOwner(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h);
/* FUN_00201e5a (code 0x73666d74), FUN_0023d7c8 (code 0x6673697a): f(a, b, c, code); when code matches h(). */
void RForwardThenOnCode(uint32_t a, uint32_t b, uint32_t c, uint32_t code, uint32_t match, RCall8 f, RCall8 h);
/* FUN_00214440: the long at q replaces the one at p + 8 when either short differs and, with bit 0 of the byte +0x60
 * set, slot 0x38(p) runs; returns 1. */
uint32_t RSetPointNotify(const RGuest70 *g, uint32_t p, uint32_t q, RVcall75 vc);
/* FUN_00217ce8: u = f(short +10, 2); h(b, u); k(). */
void RFeedShortThen(const RGuest70 *g, uint32_t obj, uint32_t b, RCall8 f, RCall8 h, RCall8 k);
/* FUN_002211b0: u = alloc(0x20); ctor(u, a, s, c, d); reg(a, u); returns u. */
uint32_t RNewRegistered(uint32_t a, int16_t s, uint32_t c, uint32_t d, RCall8 alloc, RCall8 ctor, RCall8 reg);
/* FUN_0022b826: p when the short at p is 0x180 and the word at f() + 0xe4 is set, else 0. */
uint32_t RPassIfConfigured(const RGuest70 *g, uint32_t p, RCall8 f);
/* FUN_0023a86e: i = word at (word at (word +0x18)); the four shorts +10, +8, +0xe, +0xc packed low to high. */
uint64_t RPackRectShorts(const RGuest70 *g, uint32_t obj);
/* FUN_002472f8: vptr = 0x363420; words +4 and +8 = 0; word +0xc = word at q + 0xc; f(). */
void RCtorCopyOwner(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f);
/* FUN_0024e2ce: f3(a, f2(f1())). */
void RChainThree(uint32_t a, RCall8 f1, RCall8 f2, RCall8 f3);
/* FUN_002599f6: f(p, b); when word +0x28 is set: h(). */
void RForwardThenIfOwner(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 h);
/* FUN_0025ceb6: *out = f(c, (int)double[0], (int)double[1]) of the doubles at p. */
void RStoreFromDoubles(const RGuest70 *g, uint32_t p, uint32_t out, uint32_t c, RCall8 f);
/* FUN_002621e6 (kind 2) / FUN_00262236 (kind 1): r = word +0x38 * 0x18 + word +0x2c; *scratch = kind; f(r, scratch);
 * h(r + 0xc, argaddr). */
void RRecordKindThen(const RGuest70 *g, uint32_t obj, uint32_t kind, uint32_t scratch, uint32_t argaddr, RCall8 f,
                     RCall8 h);
/* FUN_00269b3a: f(obj); *scratch = 0 (byte); h(word +0x108, 0xfa04, 0, 0, scratch, 1). */
void RBaseThenSendByte(const RGuest70 *g, uint32_t obj, uint32_t scratch, RCall8 f, RCall8 h);
/* FUN_0026b272 (flag 0, slot 0xb0) / FUN_0026cd98 (flag 1, slot 0xb4, store at +0x132): long at q to p + 0x12e (or
 * +0x132); byte +0x12c = flag; when word +0x128 is set: slot. */
void RStoreLongFlagNotify(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t dstOff, uint8_t flag, uint32_t slot,
                          RVcall75 vc);
/* FUN_0026bd90, FUN_0026be44, FUN_002719ee: u = f(); base(p, u); vptr = vt + 8. */
void RCtorFromResult(const RGuest70 *g, uint32_t p, uint32_t vt, RCall8 f, RCall8 base);
/* FUN_0026f07e, FUN_0026f0ee: vptr = vt; words 1..3 = 0; f(p + 0x10, name). */
void RCtorGuarded(const RGuest70 *g, uint32_t p, uint32_t vt, uint32_t name, RCall8 f);
/* FUN_0027012e, FUN_002705c8: vptr = vt; a(p + 0x94); b(p + 0x7c, word +0x84); c(p + 0x64, word +0x6c); d(). */
void RDtorLists(const RGuest70 *g, uint32_t p, uint32_t vt, RCall8 a, RCall8 b, RCall8 c, RCall8 d);
/* FUN_000106c8: unless s is 0xd3 or 0xdc: inner = slot 0x30 of word +0x48; slot 0x10(inner, s << 16 | 1, 0, 1). */
void RSelectUnlessSpecial(const RGuest70 *g, uint32_t obj, int16_t s, RVcall75 vc);
/* FUN_0002b3a8: slot 0x20 of the word at +500 with (s, c, d, e) as a short. */
int16_t RSlot20Member1f4(const RGuest70 *g, uint32_t obj, int16_t s, uint32_t c, int16_t d, uint32_t e, RVcall75 vc);
/* FUN_00054d0a: the command in word q + 4 is enabled when word +0xc4 is 0, else disabled; returns 1. */
uint32_t RToggleMenuCommand(const RGuest70 *g, uint32_t obj, uint32_t q, RCall8 enable, RCall8 disable);
/* FUN_0009cf4d: slot 8(p) when p is non-NULL. */
void RReleaseIfSet87(uint32_t p, RVcall75 vc);
/* FUN_000a0b0c: base(p, a, b, c, d); vptr = vt + 8; when s != 0: h(p). */
void RCtorThenMaybeInit(const RGuest70 *g, uint32_t p, uint32_t a, uint32_t b, uint32_t c, int16_t s, uint16_t d,
                        uint32_t vt, RCall8 base, RCall8 h);
/* FUN_000a1c6c: s = short q + 0x10; i = slot 0(word q + 8); f(word +0x268, i + 4, q + 0x14, s); returns 0. */
uint32_t RRecordSlot0Then(const RGuest70 *g, uint32_t obj, uint32_t q, RCall8 f, RVcall75 vc);
/* FUN_000afd66: f(p); short *out = 0; when word +0x28 is set: h(it, b, callback, out), *out += 1. */
void RCountEnumerated(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t out, uint32_t callback, RCall8 f, RCall8 h);
/* FUN_0002e166: base(p); slot 0x9c(p); when the short at +0xb94 is 0x47b7: f(p, 1). */
void RBaseSlot9cThenCheck(const RGuest70 *g, uint32_t p, RCall8 base, RVcall75 vc, RCall8 f);
/* FUN_00077688: a = get(global); v = slot 0x30(a); slot 0x10(v, 0xd70001, b, 1). */
void RSlot30ThenSlot10(uint32_t b, uint32_t global, RCall8 get, RVcall75 vc);
/* FUN_00270828: f(vbase); slot 0x80(p); h(p, word +0x128); k(). */
void RVbaseSlot80Then(const RGuest70 *g, uint32_t p, RCall8 f, RVcall75 vc, RCall8 h, RCall8 k);
/* FUN_0026ed44: vptr = 0x35f46c; word +0x16c = 0x35f5d0; a(p, 0x35f6e4); b(). FUN_0026edc0: a(p + 0x16c, 0); b(p,
 * 0x35f6e4); vptr = 0x35f46c; word +0x16c = 0x35f5d0. */
void RCtorWindowA(const RGuest70 *g, uint32_t p, RCall8 a, RCall8 b);
void RDtorWindowA(const RGuest70 *g, uint32_t p, RCall8 a, RCall8 b);
/* FUN_00257b2e: f(p, 0x200); vptr = 0x363b68; word +0x18 = 0x16; word +0x14 = name; short +0x1c = 1. */
void RCtorSizedName(const RGuest70 *g, uint32_t p, uint32_t name, RCall8 f);
/* FUN_001fdb10: vptr = 0x35d62c; word +0x140 = 0x35d7c8; a(p + 0x11c); b(p, 0x35d5fc); c(). */
void RDtorStreamB(const RGuest70 *g, uint32_t p, RCall8 a, RCall8 b, RCall8 c);
/* FUN_0026e7a0: vptr = vt + 0xc; word +0x120 = vt + 0x210; word +0x108 = vt + 0xb8; f(p, pt + 4); h(). */
void RCtorMultiVptr(const RGuest70 *g, uint32_t p, uint32_t vt, uint32_t pt, RCall8 f, RCall8 h);
#endif
