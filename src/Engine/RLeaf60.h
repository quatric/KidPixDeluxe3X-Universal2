#ifndef RLEAF60_H
#define RLEAF60_H
#include <stdint.h>
#include <stddef.h>

/* Sixtieth batch: hand-ported table scans, partition, silence fill and strided copies; host pointers stand in for the
 * original addresses and callees are passed in. */

/* FUN_000eac88: when has is set stores v in the word, divides it by 10 while it is 100 or more, then runs refresh(). */
void RDigitReduceGuarded(int has, uint32_t *word, uint32_t v, void (*refresh)(void));
/* FUN_0014fea5: pos += 2; n = base[pos]; pos += 1 (from the original pos + 3); then pos += 2 for each of the n entries.
 */
void RSkipPairEntries(const uint8_t *base, uint32_t *pos);
/* FUN_0017dcfa, FUN_0017efb8, FUN_0026e0f2: finds v among the words [b, e); when found runs erase(at) and, when v
 * equals *current, clears *current (FUN_0026e0f2 only erases). */
void RRemoveWordClear(uint32_t *b, uint32_t *e, uint32_t v, uint32_t *current, void (*erase)(uint32_t *at));
/* FUN_0018f6a0: finds the entry (three shorts: id, a, b) with the id; copies a and b out and returns 0, else -1.
 * FUN_0018f636: sets a and b (a zero keeps the old value), marks *dirty = 1 and returns 0, else -1. */
int RGetEntry3(int16_t *const *items, uint32_t count, int16_t id, int16_t *a, int16_t *b);
int RSetEntry3(int16_t *const *items, uint32_t count, int16_t id, int16_t a, int16_t b, int16_t *dirty);
/* FUN_0018fbe1: Hoare partition of the words [first, last) around pivot with less(a, b): returns the split position. */
uint32_t *RPartitionWords(uint32_t *first, uint32_t *last, uint32_t pivot,
                          char (*less)(const uint32_t *a, const uint32_t *b));
/* FUN_001e4464: silence-fills each buffer of the table: bytes[i] bytes of 0x80 when (flags & 5) is zero, else 0.
 * FUN_001e43f4 (first loop form) is the same with the size scaled to channels * frames. */
typedef struct {
    uint32_t channels;
    uint32_t bytes;
    uint8_t *data;
} RBufDesc;
void RSilenceFill(RBufDesc *d, uint32_t count, uint32_t flags);
void RSilenceFillScaled(RBufDesc *d, uint32_t count, uint32_t flags, uint32_t frames, uint32_t frameSize);
/* FUN_00218035: lower-cases the string in place and returns it. */
char *RToLowerInPlace(char *s);
/* FUN_00240c6b: the index of the first backslash in s[0..n), or n when there is none. */
int RFindBackslash(const char *s, int n);
/* FUN_002554fc: the depth of the chain of word links (table entries of 0x24 bytes, next at +4) starting at idx while
 * idx + 1 is above 1. */
int RChainDepth36(const uint8_t *table, uint32_t idx);
/* FUN_00274a5e: copies the 0x18 byte items of [first, last) backward ending at destEnd with copy(dst, src); returns the
 * new start. */
uint8_t *RCopyBackward24(const uint8_t *first, const uint8_t *last, uint8_t *destEnd,
                         void (*copy)(uint8_t *dst, const uint8_t *src));
/* FUN_0016b520 (0x18 byte items), FUN_0016d3d6 and FUN_002740aa (8 byte items): the block from alloc is filled with the
 * items of [b, e) (the storage must hold them) and its start is returned. */
uint8_t *RAllocThenCopy(uint8_t *block, const uint8_t *b, const uint8_t *e, size_t stride);
/* FUN_00275028 (swapFirst set: the two header words are byte swapped first, then entry() runs for each of the swapped
 * count entries of 0xf shorts) and FUN_00274fd0 (clear: entry() runs for each entry by the current count first, then
 * both header words are byte swapped). */
void RSwapHeaderEntries(uint16_t *h, void (*entry)(uint16_t *e), int swapFirst);
#endif
