#ifndef RLEAF41_H
#define RLEAF41_H
#include <stdint.h>
#include <stddef.h>

/* Forty-first batch: more shared-body pairs; callees are passed in and the per-member constants are noted. */

/* Field equals: FUN_000d795c, FUN_001d8efe: true when the word at +8 of other equals the word of obj at off (0x3a0 and
 * 4). */
int RWordEqualsOther(const uint8_t *obj, size_t off, const uint8_t *other);
/* Byte through a base: FUN_0026e3b2, FUN_0026e3d4: calls slot on the base object found at the inner pointer plus the
 * base offset, returning the byte. */
uint8_t RBaseSlotByte(const uint8_t *inner, int32_t baseOff, uint8_t (*slot)(const uint8_t *base));
/* Digit reduce and refresh: FUN_000d8aa2, FUN_000f8d5e: stores v in the word, divides it by 10 while it is 100 or more,
 * then runs refresh(owner, 0, 0, 0). Owner offsets 0x178 and 0xb0, word at +200. */
void RDigitReduceRefresh(uint32_t *word, uint32_t v, void (*refresh)(void *owner, int a, int b, int c), void *owner);
/* Flagged run: FUN_001fc940, FUN_001fa718: when the flag byte is set runs run(&done) with done cleared and, if done
 * became set, notify(). */
void RFlaggedRun(uint8_t flag, void (*run)(uint8_t *done), void (*notify)(void));
/* Span in words: FUN_0026fe78, FUN_0026fec4: lock(), reads end and begin, unlock() when lock returned non-zero, returns
 * (end - begin) >> 2. */
int RSpanWordsLocked(int32_t begin, int32_t end, uint8_t (*lock)(void), void (*unlock)(void));
/* Slot or direct: FUN_0024c734, FUN_0024c77e: with no inner object builds a temp with make(&tmp, p) and runs
 * viaSelf(tmp); otherwise runs direct(inner, p). */
void RSlotOrDirect(void *inner, uint32_t p, uint32_t (*make)(uint32_t p), void (*viaSelf)(uint32_t tmp),
                   void (*direct)(void *inner, uint32_t p));
/* Swap, call, restore: FUN_0011ba10, FUN_0012e144: v = swap(word) then call(a, b), and swap(v) puts the previous value
 * back. */
void RSwapCallRestore(uint32_t *word, uint32_t (*swap)(uint32_t h), void (*call)(void));
/* Cached lookup index: FUN_00228b58, FUN_002286a7, FUN_0022842b: the one-based slot sVar of the table (count short then
 * pointer at +4): out of range or empty sets the error word to 0x2a73 and returns it; else err = fn(item, p) stored and
 * returned. */
int32_t RIndexedCallErr(int16_t slot, const int16_t *table, int32_t (*fn)(void *item, uint32_t p), uint32_t p,
                        int32_t *errOut);
#endif
