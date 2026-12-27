#ifndef RLEAF76_H
#define RLEAF76_H
#include <stdint.h>
#include <stddef.h>
#include "RLeaf75.h"

/* Seventy-sixth batch: hand-ported global-variable helpers (lazy initialisers, test-and-set flags, global stores) and
 * guarded virtual calls. Globals are passed as pointers to 32-bit host variables, guest objects go through the RGuest70
 * accessor and virtual dispatch through RVcall75. */

/* FUN_00218834 (value 2) and FUN_00218864 (value 1): *g takes value, then the short result of call(a, b) is returned.
 */
int RSetGlobalThenCall(uint32_t *g, uint32_t value, uint32_t a, uint32_t b, uint32_t (*call)(uint32_t a, uint32_t b));
/* FUN_0021db00: g1 takes the word at p[1] and g0 the word at p[0]; returns 0. */
int RStorePairGlobals(uint32_t *g0, uint32_t *g1, const uint32_t p[2]);
/* FUN_0009e732: init() runs when *g is 0; returns *g. FUN_000a1a20: init(g) runs when *g is 0; returns *g. FUN_0016fcca
 * and FUN_002154a8: *g takes make() when 0; returns *g. */
uint32_t RLazyInit(uint32_t *g, void (*init)(void));
uint32_t RLazyInitWithAddr(uint32_t *g, void (*init)(uint32_t *g));
uint32_t RLazyMake(uint32_t *g, uint32_t (*make)(void));
/* FUN_00077494: when *g is 0 call() runs and *g becomes 1. */
void ROnceFlag(uint32_t *g, void (*call)(void));
/* FUN_00119e1a: when the byte flag is 0 it becomes 1 and then takes make(); returns whether it is non-zero. */
int RLazyByteFlag(uint8_t *flag, uint8_t (*make)(void));
/* FUN_0017431c: returns whether the byte was set, setting it; FUN_0017433c: returns whether it was set, clearing it. */
int RTestAndSet(uint8_t *flag);
int RTestAndClear(uint8_t *flag);
/* FUN_001088be: when *g is non-zero release(*g) runs and *g is cleared. FUN_00152c7c: call(*g) when *g is non-zero,
 * else 0. */
void RReleaseGlobal(uint32_t *g, void (*release)(uint32_t h));
uint32_t RCallIfGlobal(const uint32_t *g, uint32_t (*call)(uint32_t h));
/* FUN_0016fa2b (slot 0x18) and FUN_00245090 (slot 0x7c): the slot of the object held by *g runs when *g is non-zero. */
void RSlotOfGlobal(const uint32_t *g, uint32_t slot, RVcall75 vc);
/* FUN_00188448, FUN_001884da: r = find(obj + 4, item); a non-zero r gets the word at +0x28 set to *g; r is returned. */
uint32_t RFindAndTag(const RGuest70 *g, uint32_t obj, uint32_t item, uint32_t tag,
                     uint32_t (*find)(uint32_t f, uint32_t item));
/* FUN_0000dae8: the short at +0xfa and, when the link object is non-zero, its short at +0x6c take v. */
void RStoreShortAndLinked(const RGuest70 *g, uint32_t obj, int16_t v, uint32_t link);
/* FUN_000fcd56: a zero word at +0x58 takes the word at (value of link) + 4. */
void RDefaultFromLink(const RGuest70 *g, uint32_t obj, uint32_t link);
/* FUN_001021a0: first(h) and second(h) run on *g, *g is cleared and the short at +0x18 of obj is cleared. */
void RDropGlobalAndClear(const RGuest70 *g, uint32_t *h, uint32_t obj, void (*first)(uint32_t h),
                         void (*second)(uint32_t h));
/* FUN_0014bf10: call(obj + 0x852, 0) when the byte at +0x854 is non-zero. */
void RCallIfByte854(const RGuest70 *g, uint32_t obj, void (*call)(uint32_t f, int z));
/* FUN_00245dd4 (value 0) and FUN_00245df6 (value 0xff): call(word +4, value) when the word is non-zero. */
void RCallWithWord4(const RGuest70 *g, uint32_t obj, int value, void (*call)(uint32_t w, int v));
/* FUN_0000dabe: call(*g, 0, 0) when *g is non-zero. */
void RCallIfGlobalZeros(const uint32_t *g, void (*call)(uint32_t h, int a, int b));
/* FUN_000b8b2d: slot 0x2c with (0, 1) of obj when obj is non-zero and the short at +0x34 is 0. */
void RSlotIfShortZero(const RGuest70 *g, uint32_t obj, RVcall75 vc);
/* FUN_0013b2f4: slot 0x9c with (obj, item) of the object at word +0xcc when present. */
void RSlotOfLinkWith(const RGuest70 *g, uint32_t obj, uint32_t item, RVcall75 vc);
/* FUN_0009cf86: 0 or slot 0xc of target with a; FUN_0009cfa9: 1 or slot 0x10 of target with (a, b, c). */
uint32_t RSlotOrZero(uint32_t target, uint32_t a, RVcall75 vc);
uint32_t RSlotOrOne(uint32_t target, uint32_t a, uint32_t b, uint32_t c, RVcall75 vc);
/* FUN_000a5be0: slot 4 of the object returned by get(0) when non-zero. */
void RSlotOfGot(RVcall75 vc, uint32_t (*get)(int z));
#endif
