#ifndef RLEAF72_H
#define RLEAF72_H
#include <stdint.h>
#include <stddef.h>
#include "RLeaf70.h"

/* Seventy-second batch: hand-ported short call sequences with field stores over the RGuest70 accessor; callees are
 * passed in. */

/* FUN_00054d82: s = short (word +200) + 0xdc; table(word +200 + 0x118, s) runs and the short at +0xe4 takes the short
 * at (word at that +0x118) + s * 2; done() runs. */
void RLoadTableEntry(const RGuest70 *g, uint32_t obj, void (*table)(uint32_t t, int s), void (*done)(void));
/* FUN_000c17b8 (on 1) and FUN_000c3516 (on 0): the short at (word +0x48) + 0x18 takes on, mark(word at that + 0xff88,
 * on, 0) runs (off also runs refresh(item, 1, 1, 0) afterwards) and the short at +0x34 takes on. */
void RToggleItem(const RGuest70 *g, uint32_t obj, int on, void (*mark)(uint32_t t, int on, int z),
                 void (*refresh)(uint32_t item, int a, int b, int c));
/* FUN_000e2a40: first(word +0x54) then second(word at that + 0xa0, word at that + 0xa4). */
void RNotifyOwnerPair(const RGuest70 *g, uint32_t obj, void (*first)(uint32_t w),
                      void (*second)(uint32_t a, uint32_t b));
/* FUN_0011a4ce: release(word +0x2f8), the word is cleared and next(obj, a, b) is returned. */
uint32_t RReleaseThenNext(const RGuest70 *g, uint32_t obj, uint32_t a, uint32_t b, void (*release)(uint32_t w),
                          uint32_t (*next)(uint32_t obj, uint32_t a, uint32_t b));
/* FUN_000c2e92: w = word +0x60; a = getter(); use(a, w), base(obj) and the short at +100 is cleared. */
void RDropAndClear(const RGuest70 *g, uint32_t obj, uint32_t (*getter)(void), void (*use)(uint32_t a, uint32_t w),
                   void (*base)(uint32_t obj));
/* FUN_0021ceec: the short at +0x24 is cleared, set(word +0x3c, short +0x22 != 0) and finish(word +0x3c) run. */
void RClearAndSet(const RGuest70 *g, uint32_t obj, void (*set)(uint32_t w, int f), void (*finish)(uint32_t w));
/* FUN_00227113: call(word at ctx() + 0x94, a, 0, 0x21); FUN_00227145: the same word is read, cleared at ctx() + 0x94
 * and call(w, 0, 0, 0x21) runs. */
void RSendFromContext(const RGuest70 *g, uint32_t a, uint32_t (*ctx)(void),
                      void (*call)(uint32_t w, uint32_t a, int z, int k));
void RTakeContextWord(const RGuest70 *g, uint32_t (*ctx)(void), void (*call)(uint32_t w, uint32_t a, int z, int k));
/* FUN_00200464: clear(obj + 0xc0), the word at +0xb0 is zeroed, setA(obj + 0x1d0, obj, 0) and setB(obj + 0x1d0, obj, 0)
 * run and the word at +0x240 is zeroed. */
void RResetBlock(const RGuest70 *g, uint32_t obj, void (*clear)(uint32_t f),
                 void (*setA)(uint32_t f, uint32_t obj, int z), void (*setB)(uint32_t f, uint32_t obj, int z));
/* FUN_00258882: base(obj, a, item, b) runs, the word at item + 0x20 becomes 5, init(obj + 0x28, 0) and finish() run. */
void RSetStateFive(const RGuest70 *g, uint32_t obj, uint32_t a, uint32_t item, uint32_t b,
                   void (*base)(uint32_t o, uint32_t a, uint32_t item, uint32_t b), void (*init)(uint32_t f, int z),
                   void (*finish)(void));
/* FUN_0002e132: first(obj), mid(obj) and last(obj, 1) in order. */
void RThreeStep(uint32_t obj, void (*first)(uint32_t o), void (*mid)(uint32_t o), void (*last)(uint32_t o, int one));
#endif
