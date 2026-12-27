#ifndef RLEAF75_H
#define RLEAF75_H
#include <stdint.h>
#include <stddef.h>
#include "RLeaf70.h"

/* Seventy-fifth batch: hand-ported virtual-call sequences. The virtual dispatch is a callback vc(self, slot, a, b, c,
 * d, e) that stands for (*(*self + slot))(self, a, b, ...); guest fields go through the RGuest70 accessor. */
typedef uint32_t (*RVcall75)(uint32_t self, uint32_t slot, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e);

/* FUN_001264ea: slots 0x80 and 0x90 of obj, returns 1. */
int RTwoSlotsRet1(uint32_t obj, RVcall75 vc);
/* FUN_001f92b0: slots 0xb4, 0x64, 0xb8, then base(obj). FUN_001f9278: slot 0x48, base(obj), the byte at +0x24 cleared.
 */
void RFourStepClose(uint32_t obj, RVcall75 vc, void (*base)(uint32_t obj));
void RCloseAndClearByte(const RGuest70 *g, uint32_t obj, RVcall75 vc, void (*base)(uint32_t obj));
/* FUN_001f9e4e: slots 0xac, 0x60, 0xb0, then slot 0xdc with (obj + 0x3c, obj + 0x64, obj + 0x8c) and base(obj). */
void RFiveStepSetup(uint32_t obj, RVcall75 vc, void (*base)(uint32_t obj));
/* FUN_001fa590: slot 0x80 of obj then base(obj + vbase) where vbase is the word at (word obj) - 0xc. FUN_001f6786:
 * base(obj + vbase) and the word at +0x15c is cleared. */
void RSlotThenVirtualBase(const RGuest70 *g, uint32_t obj, RVcall75 vc, void (*base)(uint32_t obj));
void RVirtualBaseThenClear(const RGuest70 *g, uint32_t obj, void (*base)(uint32_t obj));
/* FUN_001f7a22: the word at +0x160 takes slot 0x38 of obj and then base() runs. */
void RStoreSlotResult(const RGuest70 *g, uint32_t obj, RVcall75 vc, void (*base)(void));
/* FUN_001ff11c: the word at +0x54 takes v, then slots 0xc and 0x20 of obj. */
void RStoreThenTwoSlots(const RGuest70 *g, uint32_t obj, uint32_t v, RVcall75 vc);
/* FUN_00126730: slot 0x11c of obj with (a, b) then base(). */
void RSlotThenBase(uint32_t obj, uint32_t a, uint32_t b, RVcall75 vc, void (*base)(void));
/* FUN_001708cc: base(obj, a, b, c), then slots 0x80 and 0x98 of obj. */
void RBaseThenTwoSlots(uint32_t obj, uint32_t a, uint32_t b, uint32_t c, RVcall75 vc,
                       void (*base)(uint32_t obj, uint32_t a, uint32_t b, uint32_t c));
/* FUN_001e417c: slot 0x2c of the embedded objects at obj + 0xc and obj + 0x28. */
void RCloseEmbedded(uint32_t obj, RVcall75 vc);
/* FUN_001339dc, FUN_0013499e: slot 0xbc of the object at word +0x114 with 1, base(obj, a, b, c), slot 0xbc again. */
void RBracketedBase(const RGuest70 *g, uint32_t obj, uint32_t a, uint32_t b, uint32_t c, RVcall75 vc,
                    void (*base)(uint32_t obj, uint32_t a, uint32_t b, uint32_t c));
/* FUN_0013a4fe: slot 0x24 of the object at word +0x108 with 1, then returns base(obj, a, b). */
uint32_t RSlotThenReturnBase(const RGuest70 *g, uint32_t obj, uint32_t a, uint32_t b, RVcall75 vc,
                             uint32_t (*base)(uint32_t obj, uint32_t a, uint32_t b));
/* FUN_0016c172: first(word +4, word +0x28) then slot 0xc of the object at word +4. */
void RFirstThenSlot(const RGuest70 *g, uint32_t obj, RVcall75 vc, void (*first)(uint32_t a, uint32_t b));
/* FUN_0017482e: slot 0x50 of obj with (2, 0x2200000, 1, a, b). */
void RAlertSlot(uint32_t obj, uint32_t a, uint32_t b, RVcall75 vc);
/* FUN_001e3672: slot 0x2c of target with (a, flag != 0, b); returns 0. FUN_001e3a6e: slot 0x28 of target with (a, b, c,
 * d, e); returns 0. */
int RSlotWithBool(uint32_t target, uint32_t a, char flag, uint32_t b, RVcall75 vc);
int RSlotFive(uint32_t target, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, RVcall75 vc);
/* FUN_001e6e30: slot 0x1c of obj with (a, b, c, d); the word at pOut takes the word at b; returns 0. */
int RSlotThenCopyWord(const RGuest70 *g, uint32_t obj, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t pOut,
                      RVcall75 vc);
/* FUN_001eccea: the short result of slot 0x10 of obj with a. FUN_00191fbe: slot 8 of the object at word +8 with a. */
int RSlotShort(uint32_t obj, uint32_t a, RVcall75 vc);
uint32_t RSlotOfLink(const RGuest70 *g, uint32_t obj, uint32_t a, RVcall75 vc);
/* FUN_001f9204: slot 0x40 of obj with (a, b, c, d); FUN_001f92fc: slot 0x44 with (a, b). */
void RSlot40(uint32_t obj, uint32_t a, uint32_t b, uint32_t c, uint32_t d, RVcall75 vc);
void RSlot44(uint32_t obj, uint32_t a, uint32_t b, RVcall75 vc);
/* FUN_001f6a8e: u = slot 0xe4 of obj + vbase, then base(obj + vbase, u). */
void RSlotThenBaseOnVirtual(const RGuest70 *g, uint32_t obj, RVcall75 vc, void (*base)(uint32_t o, uint32_t u));
/* FUN_0018716e: the word at +0x28 of the object returned by slot 0 of obj. FUN_00187184: slot 0x28 of that object. */
uint32_t RSlot0Field28(const RGuest70 *g, uint32_t obj, RVcall75 vc);
void RSlot0Then28(uint32_t obj, RVcall75 vc);
/* FUN_001f5962: u = slot 8 of obj; the word at +0x58 takes make(word +0x5c, u, obj + 4). */
void RStoreMade75(const RGuest70 *g, uint32_t obj, RVcall75 vc, uint32_t (*make)(uint32_t a, uint32_t u, uint32_t f));
#endif
