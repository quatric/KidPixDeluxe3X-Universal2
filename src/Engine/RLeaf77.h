#ifndef RLEAF77_H
#define RLEAF77_H
#include <stdint.h>
#include <stddef.h>
#include "RLeaf75.h"

/* Seventy-seventh batch: hand-ported handle-guarded toolbox wrappers, lazy singletons and members, member teardown
 * helpers and guarded slot calls over the RGuest70 accessor and the RVcall75 dispatch; callees are passed in. */

/* FUN_00245c66, FUN_00245d62, FUN_00245e18, FUN_00245f32 (handle at +4), FUN_0025fd72, FUN_0026050c, FUN_00260524,
 * FUN_00260e10 (handle at +0x30): call(handle) when the word at off is non-zero. */
void RCallIfHandleAt(const RGuest70 *g, uint32_t obj, uint32_t off, void (*call)(uint32_t h));
/* FUN_00245d92: call(handle at +4) or 0 when it is zero. FUN_00245c10: call(handle, *p, q) or 0. */
uint32_t RCallIfHandleRet(const RGuest70 *g, uint32_t obj, uint32_t (*call)(uint32_t h));
uint32_t RTrackIfHandle(const RGuest70 *g, uint32_t obj, const uint32_t *p, uint32_t q,
                        uint32_t (*call)(uint32_t h, uint32_t p, uint32_t q));
/* FUN_0016fb2b (size 0x48) and FUN_0016fc77 (size 0x10): *gl becomes alloc(size) initialised by init(p) when zero;
 * returns *gl. */
uint32_t RLazyObject(uint32_t *gl, uint32_t size, uint32_t (*alloc)(uint32_t size), void (*init)(uint32_t p));
/* FUN_0024379d, FUN_0024777c (4 byte cell zeroed) and FUN_0023e205 (0x70 byte block zeroed): *gl becomes alloc(size)
 * with zeroed memory when zero; returns *gl. */
uint32_t RLazyZeroed77(const RGuest70 *g, uint32_t *gl, uint32_t size, uint32_t (*alloc)(uint32_t size));
/* FUN_000340b4 (word +0x84, base obj + 8), FUN_0007750a (word +0x74, base obj): a zero member becomes alloc(0x58)
 * initialised by init(p, base, word at (link) + 4); returns the member. */
uint32_t RLazyMember(const RGuest70 *g, uint32_t obj, uint32_t off, uint32_t base, uint32_t link,
                     uint32_t (*alloc)(uint32_t size), void (*init)(uint32_t p, uint32_t base, uint32_t w));
/* FUN_00076668: a non-zero word at +0x5c gets slot 4 and is cleared; returns whether it was set. */
int RReleaseMember5c(const RGuest70 *g, uint32_t obj, RVcall75 vc);
/* FUN_0014cf28: a non-zero word at +4 gets slot 0xc of obj and free1(word); the word is cleared. FUN_0014d056: slot 0xc
 * of obj then free2(word) when non-zero; the word is cleared. */
void RCloseThenFree(const RGuest70 *g, uint32_t obj, RVcall75 vc, void (*free1)(uint32_t w));
void RSlotThenFreeWord(const RGuest70 *g, uint32_t obj, RVcall75 vc, void (*free2)(uint32_t w));
/* FUN_00241ca4: slot 4 of *gl when non-zero and *gl is cleared. */
void RSlotAndClearGlobal(uint32_t *gl, RVcall75 vc);
/* FUN_0024c1ec: *gl is cleared and takes a when flag is non-zero. FUN_0024c28a: 0 or slot 0x50 of target with a. */
void RSetGlobalIf(uint32_t *gl, uint32_t a, uint32_t flag);
uint32_t RSlot50OrZero(uint32_t a, uint32_t target, RVcall75 vc);
/* FUN_0024a566: the words at +0x18 and +0x1c of rec are cleared, +0x10 becomes 2 and *gl is cleared; returns 0. */
int RResetRec(const RGuest70 *g, uint32_t rec, uint32_t *gl);
/* FUN_001f25f0: slot 0x18 of obj when the byte at +0xd is set; the byte is cleared. */
void RSlotIfByteThenClear(const RGuest70 *g, uint32_t obj, RVcall75 vc);
/* FUN_0020e664: with the byte at +0x18 set and the word at +0x14 zero it takes slot 0x18 of obj. */
void RFillFromSlot(const RGuest70 *g, uint32_t obj, RVcall75 vc);
/* FUN_002177fa: *count is decremented and when it reaches 0 a non-zero *buf is released. */
void RDropCountAndFree(uint32_t *count, uint32_t *buf, void (*release)(uint32_t b));
/* FUN_0021908a: base(obj) then slot 0x114 of *gl with obj when *gl is non-zero. */
void RBaseThenSlotOfGlobal(uint32_t obj, const uint32_t *gl, RVcall75 vc, void (*base)(uint32_t obj));
/* FUN_001e049a: 0 when first equals second, else the word at second - 4. */
uint32_t RTopWord(const RGuest70 *g, uint32_t first, uint32_t second);
/* FUN_001f2cc6: 0xffffffce when obj is 0, else slot 0x44 of obj with the five arguments. */
uint32_t RSlot44OrError(uint32_t obj, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, RVcall75 vc);
/* FUN_000720e2: with the short at +0x146 equal to 1 whether slot 0x2c of obj with a is non-zero (as a short). */
int RSlotShortNonZero(const RGuest70 *g, uint32_t obj, uint32_t a, RVcall75 vc);
/* FUN_0024c910: with the short at +0x24 set show(word +0x2c, byte +0x1a) runs and the short is cleared. */
void RShowHideAndClear(const RGuest70 *g, uint32_t obj, void (*show)(uint32_t w, uint32_t b));
/* FUN_00138b10: the short at +0xec is saved, r = base(obj, a, b); when it was non-zero and is now zero slot 0x98 of obj
 * with 0 runs; returns r. */
uint32_t RBaseThenSlotOnChange(const RGuest70 *g, uint32_t obj, uint32_t a, uint32_t b, RVcall75 vc,
                               uint32_t (*base)(uint32_t obj, uint32_t a, uint32_t b));
#endif
