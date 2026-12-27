#ifndef RLEAF86_H
#define RLEAF86_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Eighty-sixth batch: forwarders with a computed argument, virtual-base adjusters and short pack helpers. Callees are
 * RCall8, virtual calls RVcall75 (slot = byte offset). "scratch" is a guest address the decompile used for a local. */

/* FUN_00219eae: base(p); slot 0x24(p); short +0x2a = 0. */
void RBaseSlot24Clear(const RGuest70 *g, uint32_t p, RCall8 base, RVcall75 vc);
/* FUN_00248030: slot 0x24(p) as a short. */
int16_t RSlot24Short(uint32_t p, RVcall75 vc);
/* FUN_00255362: slot 0x14 of the word at +4 with (word +0x10 * word +0x14, c * word +0x10, b). */
void RSlot14Scaled(const RGuest70 *g, uint32_t obj, uint32_t b, uint32_t c, RVcall75 vc);
/* FUN_00275193: a(word at q + 0x20); short at q + 0x4e -= 1; a(). */
void RDecrementShortCalls(const RGuest70 *g, uint32_t q, RCall8 a);
/* FUN_00054b5e: when the short at (word +0x70) + 0x84 is 1: f(that word, name, 1). */
void RLoadFrameworkIfOne(const RGuest70 *g, uint32_t obj, uint32_t name, RCall8 f);
/* FUN_000b7080: *scratch = 0; f(p, 0x74424d50, 1, scratch); returns *scratch. */
uint32_t RFetchTypeBMP(const RGuest70 *g, uint32_t p, uint32_t scratch, RCall8 f);
/* FUN_000c0024: word +4 = c; vptr = 0x34b7e8; a(p + 8); b(p + 8, bb). */
void RCtorEmbedded(const RGuest70 *g, uint32_t p, uint32_t bb, uint32_t c, RCall8 a, RCall8 b);
/* FUN_000eae5e: s = idx(obj, short +0xb4); f(s, 1, 0 ...). */
void RIndexThenCall(const RGuest70 *g, uint32_t obj, RCall8 idx, RCall8 f);
/* FUN_001315d4: when word +0xfc is set: slot 0x10 of word +0x118; then base(). */
void RSlot10IfSetThen(const RGuest70 *g, uint32_t obj, RVcall75 vc, RCall8 base);
/* FUN_0014d23a: vptr = 0x355aa8; f(word +4); word +4 = 0; vptr = 0x355b68. */
void RDtorTwoVptrs(const RGuest70 *g, uint32_t p, RCall8 f);
/* FUN_001af1c2: when the word at p is set: f(). */
void RCallIfSet86(const RGuest70 *g, uint32_t p, RCall8 f);
/* FUN_001afaea: vptr = 0x357e18; a(p); b(p + 0x10, word +0x18); c(). */
void RDtorMembers(const RGuest70 *g, uint32_t p, RCall8 a, RCall8 b, RCall8 c);
/* FUN_001c4427 / FUN_001c445d: *scratch (a byte) = 0; f(a, b, c, scratch); the first returns the byte == 0, the
 * second 1. */
int RCallOutByteIsZero(const RGuest70 *g, uint32_t a, uint32_t b, uint32_t c, uint32_t scratch, RCall8 f);
int RCallOutByteIgnored(const RGuest70 *g, uint32_t a, uint32_t b, uint32_t c, uint32_t scratch, RCall8 f);
/* FUN_001e504c: when the byte at flag is 0: gestalt(0x7174696d, valaddr), flag = 1; returns the word at valaddr >
 * 0x61fffff. */
int RQuickTimeNewEnough(const RGuest70 *g, uint32_t flag, uint32_t valaddr, RCall8 gestalt);
/* FUN_001f6820: f(vbase); when word +0xc is set: h(word +0xc, obj). FUN_001f77c4: the same in the other order. vbase =
 * obj + the word at (vptr - 0xc). */
void RVbaseThenOwner(const RGuest70 *g, uint32_t obj, RCall8 f, RCall8 h);
void ROwnerThenVbase(const RGuest70 *g, uint32_t obj, RCall8 f, RCall8 h);
/* FUN_001fcee6 (off 0x5c, flag 1) / FUN_001fcf36 (off 0x60, flag 0): init(scratch, word at vbase + off, flag, 1);
 * use(vbase, scratch). */
void RVbaseInitUse(const RGuest70 *g, uint32_t obj, uint32_t off, uint32_t flag, uint32_t scratch, RCall8 init,
                   RCall8 use);
/* FUN_001fde4e: a(obj, 1); b(vbase); slot 0x80(vbase). */
void RVbaseCloseSeq(const RGuest70 *g, uint32_t obj, RCall8 a, RCall8 b, RVcall75 vc);
/* FUN_00218ec0: when the short at the global is non-zero: f(). */
void RCallIfShortSet(const RGuest70 *g, uint32_t global, RCall8 f);
/* FUN_0021a336: *f() = 0; returns 0. */
uint32_t RClearReturnedWord(const RGuest70 *g, RCall8 f);
/* FUN_0021dde9: h(f(), b); returns 0. */
uint32_t RFeedResult(RCall8 f, RCall8 h, uint32_t b);
/* FUN_00237a96: base(p, s); slot 0x88(p). */
void RBaseThenSlot88(uint32_t p, int16_t s, RCall8 base, RVcall75 vc);
/* FUN_0023cc92: *out = *in * word +0x24; slot 0x10 of the word at +0x58. */
void RScaleThenSlot10(const RGuest70 *g, uint32_t obj, uint32_t in, uint32_t out, RVcall75 vc);
/* FUN_0024cdee: u = f(a); packs the shorts (low half: high(u) + low(b), high half: low(u) + high(b)). FUN_0024d20c: low
 * half: low(b) - high(u), high half: high(b) - low(u). */
uint32_t RAddPointFrom(uint32_t u, uint32_t b);
uint32_t RSubPointFrom(uint32_t u, uint32_t b);
/* FUN_00260ca6: a(obj, b, c * 0x18 + word +0x2c); then tail(). */
void RRecordThenTail(const RGuest70 *g, uint32_t obj, uint32_t b, uint32_t c, RCall8 a, RCall8 tail);
/* FUN_0009fc42: f(b, scratch, 0); h(a, scratch, c, s). FUN_000a0ace: init(scratch); h(a, b, scratch, s). */
void RBufferThenForward(uint32_t a, uint32_t b, uint32_t c, int16_t s, uint32_t scratch, RCall8 f, RCall8 h);
void RInitThenForward(uint32_t a, uint32_t b, int16_t s, uint32_t scratch, RCall8 init, RCall8 h);
/* FUN_000a1b9e: f(p, get(global)); returns p. FUN_000a9374: f(get(global), b). */
uint32_t RInitWithAppArg(uint32_t p, uint32_t global, RCall8 get, RCall8 f);
void RForwardAppFirst(uint32_t b, uint32_t global, RCall8 get, RCall8 f);
/* FUN_000a69de: f(word +0x4c, get()). FUN_0016432a: f(get()). */
void RForwardWordAndResult(const RGuest70 *g, uint32_t obj, RCall8 get, RCall8 f);
void RForwardResult(RCall8 get, RCall8 f);
/* FUN_001084d4: f(get(global), obj + 0x40, obj + 0x41, obj + 0x42, obj + 0x43). */
void RForwardColourBytes(uint32_t obj, uint32_t global, RCall8 get, RCall8 f);
#endif
