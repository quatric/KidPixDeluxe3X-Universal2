#ifndef RLEAF91_H
#define RLEAF91_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Ninety-first batch: null-guarded slot calls, application-global lookups, list walkers and flag setters. Callees are
 * RCall8, virtual calls RVcall75 (slot = byte offset, the object is the self argument). "global" arguments are guest
 * addresses of data words; "g" is the guest accessor; vbase = obj + the word at (vptr - 0xc). */

/* FUN_0016954a: when word p + 4 != q + 0x18: f(q + 0x18, word p + 4, q); word p + 4 -= 0x18; h(it); returns q. */
uint32_t RPopRecordAt(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f, RCall8 h);
/* FUN_0017c212: a(p + 0x14, 1); s = f(p, get(global)); shorts +0xaa and +0x2e = s; returns s. */
int16_t RAdoptAppItem(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 a, RCall8 get, RCall8 f);
/* FUN_0017f004 (slot 0x10), FUN_0017f024 (slot 0x14): the short slot of the word at +0x1c, or 0 when it is NULL. */
int16_t RShortSlotOfMember1c(const RGuest70 *g, uint32_t p, uint32_t slot, RVcall75 vc);
/* FUN_0018450c: i = get(global); when set: word +0x7c = f(p, 0x5aa, i). */
void RStoreItemFromApp(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 get, RCall8 f);
/* FUN_0018b0d4: when b, c are set, differ and their shorts at +0xc differ and f(a, b) is non-zero: h(). */
void RCallIfDifferentItems(const RGuest70 *g, uint32_t a, uint32_t b, uint32_t c, RCall8 f, RCall8 h);
/* FUN_001943f4: i = f(get(global)); returns 0 when i is set and (word i + 0x24 - word i + 0x20) >> 2 as a short is
 * below 1, else i. */
uint32_t RNonEmptyListOrNull(const RGuest70 *g, uint32_t global, RCall8 get, RCall8 f);
/* FUN_001af378: i = f(word +0x1c, p + 0x14, s, c); returns word i + 0x14 unless i == p + 0x14 (then 0). */
uint32_t RFindValueInMap(const RGuest70 *g, uint32_t p, int16_t s, uint32_t c, RCall8 f);
/* FUN_001daf54: ch = f(q, p + 0x28); when it is 0: slot 0x10(p, q); then h(). */
void RAddIfMissing(uint32_t p, uint32_t q, RCall8 f, RVcall75 vc, RCall8 h);
/* FUN_001eefd0: i = 0; while (i = find(i)) != 0: unreg(i). */
void RUnregisterAllComponents(RCall8 find, RCall8 unreg);
/* FUN_001fa17a: a(p + 0x108); slot 4 of the word at +0x11c when set; word +0x11c = 0. */
void RReleaseMember11c(const RGuest70 *g, uint32_t p, RCall8 a, RVcall75 vc);
/* FUN_001fa5ce: when word +0xe4 is 0: it = self(); f(vbase, b, c, d, e, h). */
void RRememberThreadThenForward(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t d, uint32_t e,
                                uint32_t h, RCall8 self, RCall8 f);
/* FUN_002064f6: when (char)f(a) is non-zero: u = g(); k(u, a). */
void RApplyIfAccepted(uint32_t a, RCall8 f, RCall8 g, RCall8 k);
/* FUN_00206ec0: ch = slot 8(p + 0x134); u = byte +0x130; when ch is set: slot 0xc(p + 0x134); returns u. */
uint8_t RReadByteLocked(const RGuest70 *g, uint32_t p, RVcall75 vc);
/* FUN_0020f778 (slot 0xc), FUN_00210292 (slot 8): when word p and the byte +4 are set: slot of the object in word p,
 * else 0. */
uint32_t RSlotOfHeldResult(const RGuest70 *g, uint32_t p, uint32_t slot, RVcall75 vc);
/* FUN_002147f6: when (char)f(word +0xc): slot 0x70(p); h(word +0x4c); word +0x4c = 0. */
void RStopTimerIfVisible(const RGuest70 *g, uint32_t p, RCall8 f, RVcall75 vc, RCall8 h);
/* FUN_00216941 (slot 0x3c), FUN_0021695e (0x30, a), FUN_002169ff (0x1c, a, byte), FUN_00216a26 (0x18, a, b),
 * FUN_00216a54 (8, a, s): q = f(); the slot of q, or 0 when q is NULL. */
uint32_t RSlotOfFetched(RCall8 f, RVcall75 vc, uint32_t slot, uint32_t a, uint32_t b);
/* FUN_002192b0: a(s); when s is 0: h(); when the short at g1 != s: it = s; slot 0x14(word g2, s). */
void RSetCursorState(const RGuest70 *g, int16_t s, uint32_t g1, uint32_t g2, RCall8 a, RCall8 h, RVcall75 vc);
/* FUN_00222e38: p = f(); when the short at p is 0: 300 bytes at f() = 0. */
void RClearBlockIfEmpty(const RGuest70 *g, RCall8 f);
/* FUN_0022452e: when a is set and q = f(a, b) non-NULL: u = h(q); free(q); returns u; else 0. */
uint32_t RTakeAndRelease(uint32_t a, uint32_t b, RCall8 f, RCall8 h, RCall8 release);
/* FUN_00224f5a: when q is NULL: f(0xffffffce); else when word p and word (word p + 4) are set: 0x50 bytes at q = 0,
 * h(word (word p) + 4, q); then k(). */
void RFillInfoRecord(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f, RCall8 h, RCall8 k);
/* FUN_0022cb52: 9 when b is NULL; else 0 when f(word +4, b) is 0, 0x2a37 when it is not. */
uint32_t RCreateContextStatus(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f);
/* FUN_00238171: when the word at global is set and s = f() is 0: h(a, b); returns 0. */
uint32_t RForwardIfIdle(const RGuest70 *g, uint32_t global, uint32_t a, uint32_t b, RCall8 f, RCall8 h);
/* FUN_0023d976: when the word at global is 0: i = alloc(0x174); ctor(i); the global = i; f(the global); returns the
 * global. */
uint32_t RLazySingleton174(const RGuest70 *g, uint32_t global, RCall8 alloc, RCall8 ctor, RCall8 f);
/* FUN_0023da73: the short returned by f(). */
int16_t RShortResult(RCall8 f);
/* FUN_00245c40: 0 when word +4 is NULL, else the short f(word +4, word at q). */
int RTestControlHit(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f);
/* FUN_0024c438: when short +0x24 is 0: short +0x1a = slot 0x58(p); slot 0xc4(p); short +0x24 = 1. */
void RLazyInitWindow(const RGuest70 *g, uint32_t p, RVcall75 vc);
/* FUN_0024e60c: for each node of the list at global: slot 0x120(word node + 8); then f(). */
void RBroadcastCursorReset(const RGuest70 *g, uint32_t global, RVcall75 vc, RCall8 f);
/* FUN_0026b202: dispatches to slot 0xb8 or 0xbc with (a, b) depending on byte +0x12c and word +0x128. */
void RDispatchByMode(const RGuest70 *g, uint32_t p, uint32_t a, uint32_t b, RVcall75 vc);
/* FUN_0026c290: u1 = slot 4(p); u2 = slot 0(p); u3 = f(); h(u3, b, u2, u1). */
void RForwardSlotPair(uint32_t p, uint32_t b, RVcall75 vc, RCall8 f, RCall8 h);
/* FUN_0026ec2c: when byte +0xfc: q = f(p); slot 0x14(p, word q + (word (word q) - 0xc) + 0x5c). */
void RForwardVbaseWord(const RGuest70 *g, uint32_t p, RCall8 f, RVcall75 vc);
/* FUN_0000db0a: when word +300 = w is set: s = short w + 4; short +0xfa = s; when the word at global is set: short at
 * it + 0x6c = s. */
void RCopyShortToApp(const RGuest70 *g, uint32_t p, uint32_t global);
/* FUN_00016246: three colour conversions through f and h over the words at global and fields around +0x1f4..+0x204. */
void RConvertColourFields(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 f, RCall8 h);
/* FUN_00026c2e: when word +0xa4: f(it, argaddr) with *argaddr = c; slot 0x24 of the object at word (word (word (word
 * +0xb0) + 0x98) + 0x1b0) and of the one via +0x150, each with (s, *argaddr); returns 1. */
uint32_t RBroadcastToTwoViews(const RGuest70 *g, uint32_t p, int16_t s, uint32_t c, uint32_t argaddr, RCall8 f,
                              RVcall75 vc);
/* FUN_00044d14: when word +0x230 is 0 and s is 0x80: i = alloc(8); ctor(i, 0x80); word +0x230 = i; slot 0xac(p, i);
 * then h(p, s); returns 1. */
uint32_t RLazyMakeItem(const RGuest70 *g, uint32_t p, int16_t s, RCall8 alloc, RCall8 ctor, RVcall75 vc, RCall8 h);
/* FUN_0005482e: 0 when word +0x88 is NULL, else slot 0x30(q); then the short slot 0x2c(q). */
int16_t RTwoSlotsOfMember88(const RGuest70 *g, uint32_t p, RVcall75 vc);
/* FUN_00062396: when short +0x126 is 0: slot 200(p); when byte +0x128: slot 0xd0(p). */
void RCloseIfIdle(const RGuest70 *g, uint32_t p, RVcall75 vc);
/* FUN_00086d46: a(p + 0x94, name); s = f(0x8000, 0x5dc, 0); u = h(s); word +0xa4 = u; k(u, 1, 10); m(). */
void RCtorSmallPicker(const RGuest70 *g, uint32_t p, uint32_t name, RCall8 a, RCall8 f, RCall8 h, RCall8 k, RCall8 m);
/* FUN_00088390: when word +0xd0 != word +0xd4 and word +0xe0: f(p, x, y); byte +0x70 of h(short +0xc6) and of h(short
 * +200) = 1. */
void RMarkTwoItems(const RGuest70 *g, uint32_t p, int16_t x, int16_t y, RCall8 f, RCall8 h);
/* FUN_000886ea: when s is -2 and the short slot 0x38 of word +200 is non-zero: f(). */
void RCallIfSlot38(const RGuest70 *g, uint32_t p, int16_t s, RVcall75 vc, RCall8 f);
/* FUN_0008d112: s == 7: f(p, word +0x200); slot 0xa4(p); otherwise slot 0xa8(p); h(). */
void RSelectOrClear(const RGuest70 *g, uint32_t p, int16_t s, RCall8 f, RCall8 h, RVcall75 vc);
/* FUN_0009d328: when b is 2: i = f(); when i > 4 and word q + 8 != 0x6e756c6c: h(). */
void RCallIfNotNull4cc(const RGuest70 *g, uint32_t q, uint32_t b, RCall8 f, RCall8 h);
/* FUN_000a2c82: s = short q + 0x10; i = slot 0(word q + 8); f(p); words +0x268 = p + 0x30, +0x26c = p + 0x14c; h(p +
 * 0x30, i + 4, q + 0x14, s); returns 0. */
uint32_t RInitPaneFromRecord(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f, RCall8 h, RVcall75 vc);
/* FUN_000a68c0: i = word +0x30, or slot 0(word +4) when it is NULL; slot 0x28(i). */
void RSlot28OfOwnerOrFallback(const RGuest70 *g, uint32_t p, RVcall75 vc);
/* FUN_000d24ce: when short +0x3dc is 0x59 and f(c, 0x2000, 0xff, 10, 0) is non-zero: returns h(p, c); else k(p, s, c,
 * d, word at global). */
uint32_t RRouteTextEvent(const RGuest70 *g, uint32_t p, uint32_t s, uint32_t c, uint32_t d, uint32_t global, RCall8 f,
                         RCall8 h, RCall8 k);
/* FUN_000e40ad: when the word at g1 is set: when it != word g2: g2 = g1, a(); b(word (word g1) + 0x48, s1, s1 + s2);
 * then m(app); n(). */
void RSyncActiveItem(const RGuest70 *g, uint32_t g1, uint32_t g2, int16_t s1, int16_t s2, uint32_t app, RCall8 a,
                     RCall8 b, RCall8 m, RCall8 n);
/* FUN_000f46d2: i = f(p, s); when i is 0: h(t, 1, 1), h(t, 0, 1), h(t + 0xb8, 1, 1), h(t + 0xb8, 0, 1) with t = word
 * +0x54; returns i. */
int RInitThenResetPair(const RGuest70 *g, uint32_t p, int16_t s, RCall8 f, RCall8 h);
/* FUN_00101836: when f(p) is 0: slot 0x50(p). */
void RSlot50IfNotReady(uint32_t p, RCall8 f, RVcall75 vc);
/* FUN_00101efe: w = word +0x40; r = w + 4 when byte w + 0xc else 0; f(b, c, d, word w, r). FUN_00101f3c: f(b, word w,
 * r). */
void RForwardWithOptionalPair5(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t d, RCall8 f);
void RForwardWithOptionalPair3(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f);
/* FUN_00103a3e: byte +0x24 = b; returns the short of deact(word +0x20) when b is 0, else act(word +0x20). */
int RToggleDocument(const RGuest70 *g, uint32_t p, uint8_t b, RCall8 act, RCall8 deact);
/* FUN_0011152e: byte +0x45 = b; i = get(global); when set: u = f(i, 0); h(p, u, 0). */
void RRefreshForApp(const RGuest70 *g, uint32_t p, uint8_t b, uint32_t global, RCall8 get, RCall8 f, RCall8 h);
/* FUN_0011a404: slot 0x18 of the word at +0xb0 when it is set and its short +0xc is non-zero. */
void RSlot18IfHolderEnabled(const RGuest70 *g, uint32_t p, RVcall75 vc);
/* FUN_0011e752: short +0x48 = 0; short (word (word global) + 0x56) = 0; slot 0x24(word +0x70, 1) when set; f(). */
void RResetPanel(const RGuest70 *g, uint32_t p, uint32_t global, RVcall75 vc, RCall8 f);
/* FUN_0012d65a: when word +0x19c = i is set and its short +0x18 is non-zero: f(i); short +0x5b4 = 0; returns the short
 * of h(p, b, c). */
int16_t RClearThenForwardShort(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, RCall8 f, RCall8 h);
/* FUN_0014cea6: i = 0x27a7; when word +4: i = f(b, word +4, c); when i == 0 and s != 0: slot 0x14(p); returns i. */
int RCopyThenNotify(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, int16_t s, RCall8 f, RVcall75 vc);
/* FUN_0015167c: i = f(b); when i is set and i = h(b, 0, word g1, word g2) is non-zero: returns i; else k(a, b); returns
 * 0. */
int RValidateElseCopy(const RGuest70 *g, uint32_t a, uint32_t b, uint32_t g1, uint32_t g2, RCall8 f, RCall8 h,
                      RCall8 k);
/* FUN_00152c9c: f(a, 1); q = h(word global, s); returns the short at q, or 0 when q is NULL. */
int RLookupShort(const RGuest70 *g, uint32_t a, int16_t s, uint32_t global, RCall8 f, RCall8 h);
/* FUN_0015cd0c: when the word at global is set: a(); b(0, 0); c(word it + 0x60); c(word it + 0x5c); short it + 0x80 =
 * 0; d(). */
void RResetPaletteState(const RGuest70 *g, uint32_t global, RCall8 a, RCall8 b, RCall8 c, RCall8 d);
/* FUN_00170e1a: r = get(global); flags short +0xa2 when the point c lies outside the rectangle of four shorts at r;
 * slot 0x18(p, 0, 0, 0); returns 0. */
uint32_t RFlagIfOutsideBounds(const RGuest70 *g, uint32_t p, uint32_t c, uint32_t global, RCall8 get, RVcall75 vc);
/* FUN_0017de14: unless word q + 8 is 0x15d9: when it is 0x15dc: short +0x32 = short q + 0x20 != 0; else slot 0x44(p).
 */
void RHandleEventCode(const RGuest70 *g, uint32_t p, uint32_t q, RVcall75 vc);
/* FUN_0017de58: short +0x34 = 0; slot 0x20 of word +0x10 when set, clear it; short +0x1c = 0. */
void RReleaseMember10(const RGuest70 *g, uint32_t p, RVcall75 vc);
/* FUN_0017f09c: q = f(a, 0); slot 0xc(q) when set. */
void RSlotCOfLookup(uint32_t a, RCall8 f, RVcall75 vc);
/* FUN_001894dc: when short +0x30 != s: slot 0x2c(word p, 1, 0) when word p is set; short +0x30 = s. */
void RSetShortNotify91(const RGuest70 *g, uint32_t p, int16_t s, RVcall75 vc);
/* FUN_001b6054: u = f(p, 0, 0x3ff00000); when word +0x24 == word +0x28: h(p + 0xc) else word +0x24 -= 0x10; returns u.
 */
uint32_t RPopBackOrRecycle(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h);
/* FUN_001ba83e: slot 0x18 of the object at word (word g4 - 4) when the words g0 and g4 differ. */
void RSlot18OfTop(const RGuest70 *g, uint32_t g0, uint32_t g4, RVcall75 vc);
/* FUN_001d096b: looks a up in the five-pair table at 0x3582e0 (key at +0, a pointer to the value at +4); FUN_001d098f:
 * the reverse lookup. Both return a when absent. */
uint32_t RTranslateCodeForward(const RGuest70 *g, uint32_t a);
uint32_t RTranslateCodeBackward(const RGuest70 *g, uint32_t a);
/* FUN_001e86c0: i = slot 0xc(word +0xd4); when i is 0: slot 0xc(word +0xd8). */
void RSlotCChain(const RGuest70 *g, uint32_t p, RVcall75 vc);
/* FUN_001faab6: when word (word +0x18) + 0x14 == b: with c == 8 and d == 2: f(word +0xf0, vbase + 100, word +0xf4);
 * else when b == word (word +0x20) + 0x14, c == 8 and d == 1: k(vbase); then h(p + 0xc, p, b, c, d, e). */
void RDispatchFrameEvent(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t d, uint32_t e, RCall8 f,
                         RCall8 k, RCall8 h);
/* FUN_002050d0: when (char)f(p, b) is non-zero: slot 0xc(p). */
void RSlotCIfAccepted(uint32_t p, uint32_t b, RCall8 f, RVcall75 vc);
#endif
