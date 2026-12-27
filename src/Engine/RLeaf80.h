#ifndef RLEAF80_H
#define RLEAF80_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Eightieth batch: dialog-window helpers, multi-vptr destructors and guarded calls from the 0x20000-0x28000 range.
 * Callees are passed in as RCall8; virtual calls go through RVcall75 with byte-offset slots. */

/* FUN_000230ca (two vptrs, base FUN_000228f6, delete), FUN_000230f6 (same, no delete), FUN_00028632 / FUN_00028666
 * (three vptrs, FUN_0002b8a0), FUN_00025654 (four vptrs, FUN_0004cd38), FUN_0002561a (as 25654 then FUN_0014cdcf, no
 * delete): store each (offset, vptr) pair, call the base, the optional post call, the optional delete. */
void RVptrsDtor(const RGuest70 *g, uint32_t obj, const uint32_t *offs, const uint32_t *vals, int n, RCall8 base,
                RCall8 post, RCall8 del);
/* FUN_00020d0c: for each of +0x4c, +0x50, +0x54 that is set call(p, 1, 1). */
void RDisposeThree(const RGuest70 *g, uint32_t obj, RCall8 call);
/* FUN_00020cec: if short +0x84 is set call(obj); returns 0. */
uint32_t RCallIfShort8480(const RGuest70 *g, uint32_t obj, RCall8 call);
/* FUN_00024314: if p is set, release the word at p + 4 when set, then free p. */
void RFreeContextRec(const RGuest70 *g, uint32_t p, RCall8 release, RCall8 freep);
/* FUN_00020ba2: if slot 0xc of the singleton returns non-zero, call slot 0x10 on a fresh lookup; returns 0. */
uint32_t RSingletonNotify(RCall8 getsingleton, RVcall75 vc);
/* FUN_00023ad0: parts 5 and 0x20-0x21 copy the region at +0x20 into rgn, part 0x23 empties it, others call
 * fallback(obj, part); returns 0. */
uint32_t RWindowRegion(const RGuest70 *g, uint32_t obj, uint16_t part, uint32_t rgn, RCall8 copy, RCall8 empty,
                       RCall8 fallback);
/* FUN_00023578: 'ok  ' -> 1, 'not!' -> 2 stored at +0x38 and the modal loop at +0x10 quit, returns 0; any other code
 * returns 0xffffd96e. */
uint32_t RDialogResult(const RGuest70 *g, uint32_t obj, uint32_t code, RCall8 quit);
/* FUN_00020f52: 'clos' stores 3 at +0x38 and quits, else RDialogResult. FUN_0002451c: 'not!' sets byte +0x54, else
 * RDialogResult. */
uint32_t RDialogClose(const RGuest70 *g, uint32_t obj, uint32_t code, RCall8 quit);
uint32_t RDialogNot(const RGuest70 *g, uint32_t obj, uint32_t code, RCall8 quit);
/* FUN_000247e4: when the short is 0x17 call(0x2921a2); returns 0. */
uint32_t RBackColorOn23(int16_t what, RCall8 call);
/* FUN_000249d2: when the word at +0x3c and value are set, call set(ctl, 0, 'cfst', 4, value); if it returns 0 call
 * draw(ctl). */
void RSetFontStyle(const RGuest70 *g, uint32_t obj, uint32_t value, RCall8 set, RCall8 draw);
/* FUN_0002301a: r = call(a, b, c); then slot 0x54(0, 0xfffffffb) on the word at +0x44 when set; returns r. */
uint32_t RCallThenPane54(const RGuest70 *g, uint32_t obj, uint32_t b, uint32_t c, RCall8 call, RVcall75 vc);
/* FUN_00022fb6: new 0x88, ctor(p, a, b, c, d), slot 0x68 when p is set; returns p. */
uint32_t RNewThenSlot68(uint32_t a, uint32_t b, uint32_t c, uint32_t d, RCall8 alloc, RCall8 ctor, RVcall75 vc);
/* FUN_000234f6: new 0x88, ctor, store vptrs 0x347d28 / 0x347da0 at +0 / +4, post(p); returns p. */
uint32_t RNewDialog(const RGuest70 *g, uint32_t a, uint32_t b, uint32_t c, int16_t d, RCall8 alloc, RCall8 ctor,
                    RCall8 post);
/* FUN_00023cd4: if the window at +0x10 is set: show it, call(word +0x28, 1) when set, run the modal loop, hide it;
 * returns short +0x38. */
int RRunModal(const RGuest70 *g, uint32_t obj, RCall8 show, RCall8 focus, RCall8 run, RCall8 hide);
/* FUN_000288ce: when short(word global + 0x84) and word +0x238 are set, slot 0x124(word238, c); returns 0. */
uint32_t RForwardIfEnabled(const RGuest70 *g, uint32_t global, uint32_t obj, uint32_t c, RVcall75 vc);
/* FUN_00025a7c: call(obj + 0x48, s); if call2() > 2 and s and word +0xa4 are set call3(); */
void RSetThenMaybe(const RGuest70 *g, uint32_t obj, int16_t s, RCall8 call, RCall8 call2, RCall8 call3);
/* FUN_00026054: dispose word +0xa4 when set; if short(call(global) + 0x236) is 0, call(global) then call2(). */
void RDisposeThenIdle(const RGuest70 *g, uint32_t obj, uint32_t global, RCall8 dispose, RCall8 getrec, RCall8 idle);
/* FUN_00020b2e: slot 0x50(2 - (byte(word global + 4) == 0), 0x2200000, 1, s1, s2). */
void RAlertSlot50(const RGuest70 *g, uint32_t obj, uint32_t global, uint32_t s1, uint32_t s2, RVcall75 vc);
#endif
