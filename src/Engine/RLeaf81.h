#ifndef RLEAF81_H
#define RLEAF81_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Eighty-first batch: guarded window setup, wave-in helpers and small state scripts from 0xd2000-0xe4000. Callees are
 * RCall8; virtual calls go through RVcall75; globals are guest addresses. */

/* FUN_000d2032: when short +0x3da is 0: s = make(0x400000, 0x47c8, 0); store s; r = get(s); init(r, 0, 0, 0); word r +
 * 200 = obj. */
void RLazyWindowId(const RGuest70 *g, uint32_t obj, RCall8 make, RCall8 get, RCall8 init);
/* FUN_000d2446: when short +0x3dc is 0x59 and test(p, 0x2000, 0xff, 10, 0) is set return special(obj, p), else return
 * plain(obj, s, p). */
uint32_t RPickByMode(const RGuest70 *g, uint32_t obj, uint32_t s, uint32_t p, RCall8 test, RCall8 special,
                     RCall8 plain);
/* FUN_000d67aa: for the word at p2 and then for p2 itself: when lookup(x) is set call reset(r, 0), then release(r). */
void RResetTwice(const RGuest70 *g, uint32_t p2, RCall8 lookup, RCall8 reset, RCall8 release);
/* FUN_000d6866: pre(); when bit 1 of byte +0x10 of rec is set and unprepare(word obj + 4, rec, 0x20) is non-zero,
 * log(msg, tag, 4) and return 1; else 0. */
uint32_t RUnprepare(const RGuest70 *g, uint32_t obj, uint32_t rec, uint32_t msg, uint32_t tag, RCall8 pre,
                    RCall8 unprepare, RCall8 log);
/* FUN_000d6c90: when word +4 is 0 call open(obj + 4, 0xffff, obj + 8, cb, obj, 0x30000); a non-zero short logs and
 * returns 1. */
uint32_t ROpenRecord(const RGuest70 *g, uint32_t obj, uint32_t cb, uint32_t msg, uint32_t tag, RCall8 open, RCall8 log);
/* FUN_000d6cfc: when open(obj) and prepare(obj) both return 0 call start(). */
void RRecordStart(uint32_t obj, RCall8 open, RCall8 prepare, RCall8 start);
/* FUN_000d6fb7: pre(0); when word f0 is set: on message 0x3c0 decrement f4 and at 0 clear f0 and set the short at
 * doneflag to 1; then post(). */
void RRecordCallback(const RGuest70 *g, int16_t msg, uint32_t f0, uint32_t f4, uint32_t doneflag, RCall8 pre,
                     RCall8 post);
/* FUN_000d7576: constructor script: stores vptr 0x34c0c8 at +0, callback 0xd67a2 at word 0x11, zeros at words 1, 10-14,
 * 16 and the counter f4. */
void RRecordInit(const RGuest70 *g, uint32_t obj, uint32_t f4);
/* FUN_000d78e2: the short result of slot 0xac. */
int RShortSlotAc(uint32_t obj, RVcall75 vc);
/* FUN_000d822a: base(obj); the word p at +0xcc, when set, gets slot 0x84(word p + 0x38c, word p + 0x390). */
void RRefreshAfterBase(const RGuest70 *g, uint32_t obj, RCall8 base, RVcall75 vc);
/* FUN_000d83fa: when word +0x388 is set: f1(w, short slot 0xcc), f2(w, short slot 0xcc). */
void RApplySlotTwice(const RGuest70 *g, uint32_t obj, RCall8 f1, RCall8 f2, RVcall75 vc);
/* FUN_000e29f8: dispose words f0 and f4 when set, then zero f0, f4 and f8. */
void RDisposeTwoGlobals(const RGuest70 *g, uint32_t f0, uint32_t f4, uint32_t f8, RCall8 dispose);
/* FUN_000e2d1c: a = get(global); i = word(word a + 8) + 0x80; the dynamic cast of i, or 0 when any link is null. */
uint32_t RCastRecordLink(const RGuest70 *g, uint32_t global, uint32_t t1, uint32_t t2, RCall8 get, RCall8 cast);
/* FUN_000d4426: short word 0xf7 == 0x58 ? a(obj) : (b(obj, 0), c(obj)); then slot 0x40. */
void RModeThenSlot40(const RGuest70 *g, uint32_t obj, RCall8 a, RCall8 b, RCall8 c, RVcall75 vc);
/* FUN_000d454e: when word +0x3ec, global e8 and short(word +0x3ec + 0xc)==0: a(obj); when global ec is set clear it and
 * call b(). */
void RMaybeFlush(const RGuest70 *g, uint32_t obj, uint32_t e8, uint32_t ec, RCall8 a, RCall8 b);
#endif
