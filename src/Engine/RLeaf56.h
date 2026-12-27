#ifndef RLEAF56_H
#define RLEAF56_H
#include <stdint.h>
#include <stddef.h>

/* Fifty-sixth batch: hand-ported lazy fields, guarded calls and delete-if-set helpers; callees are passed in and guest
 * fields use memcpy at the original offsets. */

/* FUN_0014d02a: when the word at +8 is zero and the word at +4 is set, +8 becomes make(word at +4); returns the word at
 * +8. */
uint32_t RLazyWord8(uint8_t *obj, uint32_t (*make)(uint32_t h));
/* FUN_0014cefe: when the word at +8 is set runs release(word at +4) and clears it. */
void RReleaseWhenWord8(uint8_t *obj, void (*release)(uint32_t h));
/* FUN_0014cde1: allocates size bytes with alloc(size) and clears them when the allocation succeeded. */
void *RAllocZeroed(size_t size, void *(*alloc)(size_t size));
/* FUN_001835de: the short at +0xe times 0x30 plus 2, or 0 when it is zero. */
int RTableBytes(const uint8_t *obj);
/* FUN_00130cfc: when the word at +0xf0 is not -1 runs del(word at +0xf0, word at +0xf4) and sets it to -1. */
void RDeleteListsIf(uint8_t *obj, void (*del)(uint32_t first, uint32_t count));
/* FUN_00160ba6, FUN_0018de0e: when *slot is set runs fn(*slot, 1, 1) (the first form) and clears the slot. */
void RReleaseSlotBoth(uint32_t *slot, void (*fn)(uint32_t h, int a, int b));
/* FUN_0010c514: n = *count (0 means the stored count); *count = the ushort at +0xfa48; allocates n * 2 bytes with alloc
 * and copies them from +0x48; returns the copy. */
void *RDupShortsAt(const uint8_t *obj, uint16_t *count, void *(*alloc)(size_t bytes));
/* FUN_001287f6: *out = word at +0x18; for a negative word at +0x1c adds ((short at +2 - short at +6) + 1) * that word.
 */
void RRowStart(const uint8_t *blk, uint32_t *out);
/* FUN_001326d6: runs call(), stores the short 2 at +0x30 and the float bits 0x3ecccccd (word at +8 equal 0x1e) or
 * 0x40400000 at +0xf4. */
void RSetModeFloatBits(uint8_t *obj, void (*call)(void));
/* FUN_0014f288: the text read by a lookup that returned status: -1 on failure; 1 for "TRUE" (any case), 2 for "TRUE_2",
 * else 0. */
int RParseTrueText(int status, const char *text);
/* FUN_000e2d68: the word at +0x48 of the found object, or 0 when find() gives none. */
uint32_t RFoundWord48(const uint8_t *found);
/* FUN_000fd176: 1 when the word at +4 is zero, else run(). */
uint32_t RGuardedRunOr1(const uint8_t *obj, uint32_t (*run)(void));
/* FUN_000d8d02: runs call() when the word at +0x174 is set; returns 0. */
int RCallIfWord174(const uint8_t *obj, void (*call)(void));
/* FUN_000eea24: runs call(0) when the short at +0xd2 is set. */
void RCallIfShortD2(const uint8_t *obj, void (*call)(int v));
/* FUN_0012d2a4: runs call() when the short at +0x5b4 is set. */
void RCallIfShort5b4(const uint8_t *obj, void (*call)(void));
/* FUN_0011e722: runs second() when first() returned zero. */
void RSecondIfFirstZero(int (*first)(void), void (*second)(void));
/* FUN_0017f044: when the word at +0x1c is zero and create is non-zero it becomes make(); returns the word. */
uint32_t RLazyCreate1c(uint8_t *obj, int create, uint32_t (*make)(void));
/* FUN_000d0c30, FUN_0003175b, FUN_0014cdcf, FUN_00153779: runs del(p) when p is set. */
void RDeleteIfSet(void *p, void (*del)(void *p));
/* FUN_00159106: runs del on the word at +0x2c when set; the word is cleared. */
void RDeleteAndClear2c(uint8_t *obj, void (*del)(uint32_t h));
#endif
