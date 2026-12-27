#ifndef RLEAF12_H
#define RLEAF12_H
#include <stdint.h>
#include <stddef.h>

/* Twelfth batch: template instances and small functions built on ported callees. */

/* FUN_00209304 (stride 0xc), FUN_0020963a (0x20), FUN_0020a74a (0x18): uninitialized_copy of fixed size records: copies
   [first, last) record by record with the element copy function and returns the end of the destination. */
uint8_t *RUninitCopyStride(const uint8_t *first, const uint8_t *last, uint8_t *dst, size_t stride,
                           void (*copy)(void *dst, const void *src));
/* FUN_0020d1f8: calls fn(self, self + 4, item) for every item in [first, last) (stride 4). */
void RForEachWithSelf(uint8_t *self, const uint8_t *first, const uint8_t *last, size_t stride,
                      void (*fn)(void *self, void *self4, const void *item));
/* FUN_00009ebe, FUN_002029da, FUN_002059e6, FUN_00206c1c, FUN_00209388, FUN_0020bce0, FUN_0020cf2e, FUN_0020d2be: build
   a temporary of the value (with make), run use(self, temp, count) on it, destroy it (with destroy). */
void RWithTemp(void *self, uintptr_t count, uintptr_t value, void (*make)(void *tmp, uintptr_t v),
               void (*use)(void *self, void *tmp, uintptr_t count), void (*destroy)(void *tmp));
/* FUN_001b660e: fills [first, last) with successive results of next(ctx). */
void RFillFromGenerator(uint32_t *first, uint32_t *last, uint32_t (*next)(void *ctx), void *ctx);
/* FUN_00153ed2: a character class: '/' ':' and tab give 4, anything else the fallback class. */
int RCharClassOr4(int c, int (*fallback)(void));
/* FUN_001495ce: midpoint of two packed points ((v << 16) | h): v and h averaged separately (truncating division). */
uint32_t RMidPackedPoint(uint32_t a, uint32_t b);
/* FUN_00137240: loads a big endian pair of shorts from a table: sets the table pointer and the host order pair. */
void RLoadBEPair(const uint16_t *table, const uint16_t **tableOut, uint16_t *a, uint16_t *b);
/* FUN_000725d6: when the owner's pointer (+0x220) is set, calls fn(obj, 3); returns whether it was set. */
int RNotifyIfSet(void *obj, void (*fn)(void *obj, int what));
/* FUN_00204cd2: true when the found object (via lookup) exists and its word at +0x78 is nonzero. */
int RHasNonzero78(const uint8_t *found);
/* FUN_0019b9ca: true when a stored byte is neither 0 nor 4. */
int RByteNotZeroOrFour(uint8_t b);
/* FUN_00131eb4: after the base init, sets word +0xf0 = 0x28 and +0xfc = 0.5f (0x3f000000). */
void RSetDefaults131eb4(uint8_t *obj);
/* FUN_001e7736: after the base init, clears the byte at +0x10c and the word at +0x108. */
void RClearTail1e7736(uint8_t *obj);
/* FUN_00208baa and FUN_00209208: swaps the two words of a pair into (b, a) records before a call. */
void RSwapPair(const uint32_t in[2], uint32_t out[2]);
#endif
