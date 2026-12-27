#ifndef RLEAF85_H
#define RLEAF85_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Eighty-fifth batch: slot forwarders, field setters and the vptr-storing constructors of the 0x200000 classes. Callees
 * are RCall8, virtual calls RVcall75 (slot = byte offset). "vt" is the guest address of the imported vtable symbol; the
 * constructors store vt + 8. "argaddr" is the guest address of the incoming stack argument the decompile passes by
 * address. */

/* FUN_00120974 (flag 0) / FUN_00133120 (flag 1): slot 0x50(obj, obj + 0x20, argaddr, b, flag). */
void RSlot50Fwd(uint32_t obj, uint32_t argaddr, uint32_t b, uint32_t flag, RVcall75 vc);
/* FUN_00160002: word +0x48 = word at (word at the global) + 0x90 + word +0x4c. */
void RSetFromGlobalPlus(const RGuest70 *g, uint32_t obj, uint32_t global);
/* FUN_001832fc: byte at (word +8) + 0x26 = v. */
void RSetInnerByte26(const RGuest70 *g, uint32_t obj, uint8_t v);
/* FUN_00188f56: slot 0x98(obj, 0x2718). */
void RSlot98Const(uint32_t obj, RVcall75 vc);
/* FUN_002182d8: slot 0x54(word at holder, a, 0, 4). */
void RSlot54Holder(const RGuest70 *g, uint32_t holder, uint32_t a, RVcall75 vc);
/* FUN_002183ec: slot 0x24 of the object in the global word. */
void RSlot24Global(const RGuest70 *g, uint32_t global, RVcall75 vc);
/* FUN_0021ccd4: slot 0x24 of the word at +0x3c. */
void RSlot24Member3c(const RGuest70 *g, uint32_t obj, RVcall75 vc);
/* FUN_0004a9a6: a(p); b(). */
void RCallPairArg(uint32_t p, RCall8 a, RCall8 b);
/* FUN_00086d18: slot 0x30(obj + 0x34, -1); word +0x7c = word at the global. */
void RSlot30ThenCopy(const RGuest70 *g, uint32_t obj, uint32_t global, RVcall75 vc);
/* FUN_001ba782: short at p = 1; global word = p. */
void RRegisterShort(const RGuest70 *g, uint32_t p, uint32_t global);
/* FUN_00203842: quadword at p = quadword at p + 8; a(). */
void RCopyQwordThen(const RGuest70 *g, uint32_t p, RCall8 a);
/* FUN_00203cc4, FUN_002079ba, FUN_002079ea, FUN_00207acc, FUN_00207afc, FUN_0020de8a: base(obj); vptr = vt + 8. */
void RBaseThenVptr(const RGuest70 *g, uint32_t obj, uint32_t vt, RCall8 base);
/* FUN_002069fc, FUN_00206a3a: base(obj, a, b); vptr = vt + 8. */
void RBase2ThenVptr(const RGuest70 *g, uint32_t obj, uint32_t a, uint32_t b, uint32_t vt, RCall8 base);
/* FUN_0020fbf8, FUN_0020fc38, FUN_0020fc78: base(obj, a, 0); vptr = vt + 8. */
void RBaseZeroThenVptr(const RGuest70 *g, uint32_t obj, uint32_t a, uint32_t vt, RCall8 base);
/* FUN_00215dd4: base(obj, a); slot 0x10(obj + 0x80, 0, 0x3fd00000). */
void RBaseThenSlot10Quarter(uint32_t obj, uint32_t a, RCall8 base, RVcall75 vc);
/* FUN_00215e1c (+0x80) / FUN_002164ea (+100): slot 0x10(obj + off, 0, 0xbff00000); then a(). */
void RSlot10MinusOneThen(uint32_t obj, uint32_t off, RCall8 a, RVcall75 vc);
/* FUN_0021cfc0: f(word +0x3c, 0); short +0x24 = 1. */
void RCallMemberThenFlag(const RGuest70 *g, uint32_t obj, RCall8 f);
/* FUN_00257e34: with s = word +0x48: slot 0xc(s, a); slot 8(s, d, c); returns 0. */
uint32_t RTwoSlotsMember48(const RGuest70 *g, uint32_t obj, uint32_t a, uint32_t c, uint32_t d, RVcall75 vc);
/* FUN_0002b3f8: slot 0x24 of the word at +500 with (s, c); returns the short. */
int16_t RSlot24Member1f4(const RGuest70 *g, uint32_t obj, int16_t s, uint32_t c, RVcall75 vc);
/* FUN_000624c2: slot 100(obj, a) as a short. */
int16_t RSlot100Short(uint32_t obj, uint32_t a, RVcall75 vc);
/* FUN_00084ece: slot 0x18(obj, b, 0, 0) as a short. */
int16_t RSlot18Byte(uint32_t obj, uint8_t b, RVcall75 vc);
/* FUN_00092854: slot 8(obj, s) as a short, sign-extended. */
int RSlot8Short(uint32_t obj, int16_t s, RVcall75 vc);
/* FUN_00098862: base(obj); global word = word +0xc; a(). */
void RBaseSaveWordThen(const RGuest70 *g, uint32_t obj, uint32_t global, RCall8 base, RCall8 a);
/* FUN_00108a96: byte +0xfa70 = b; byte at (word +0x3c) + 4 = b; a(). */
void RSetTwoBytesThen(const RGuest70 *g, uint32_t obj, uint8_t b, RCall8 a);
/* FUN_0007042e: when word +0x54 is set: f(it, argaddr, 4, 0, obj + 0x58). */
void RCallWithArgAddr(const RGuest70 *g, uint32_t obj, uint32_t argaddr, RCall8 f);
/* FUN_000665a0: the two longs at the global as four shorts; the first two are decreased and the last two increased by
 * one, repacked into a quadword. */
uint64_t RInflatedRect(const RGuest70 *g, uint32_t global);
#endif
