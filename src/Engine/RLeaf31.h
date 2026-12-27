#ifndef RLEAF31_H
#define RLEAF31_H
#include <stdint.h>
#include <stddef.h>

/* Thirty-first batch: slot swaps, small-item push_back, reference release, tagged dispatch, pair tables and bounds;
 * callees are passed in. */

/* FUN_00062f7a: like RSwapSlotWords with the slots at +200 + 4 * index and four slots (indices below 4): swaps two
 * non-zero slot words, then refresh(slot[a], 0) and finish(). */
void RSwapSlotWordsAt(uint8_t *obj, unsigned a, unsigned b, int base, unsigned limit,
                      void (*refresh)(uint32_t h, int z), void (*finish)(void));
/* FUN_00072bfa: stores the three words at +0x188, +0x18c, +0x190 and, with a non-zero short id at +0x180 and a non-null
 * get(id), runs act(). */
void RStoreThreeThenAct(uint8_t *obj, uint32_t a, uint32_t b, uint32_t c, void *(*get)(int id), void (*act)(void));
/* FUN_0008f32a (2 byte items), FUN_000b5dc0 (8, also FUN_0027406a, FUN_0026d4d2, FUN_0016d75a), FUN_001411b8 and
 * FUN_0018c2d2 (0xc): push_back by copying: when end == cap runs grow(vec, item), else copies stride bytes to end (when
 * non-null) and advances. */
typedef struct {
    uint8_t *begin;
    uint8_t *end;
    uint8_t *cap;
} RVecCopy;
void RPushBackCopy(RVecCopy *v, size_t stride, const uint8_t *item, void (*grow)(RVecCopy *v, const uint8_t *item));
/* FUN_0016d5d0: copy of an 8 byte item vector: initN(dst, n, src) with n the item count, then copies the items and sets
 * dst->end after the last. */
void RCopyVector8(RVecCopy *dst, const RVecCopy *src, void (*initN)(RVecCopy *dst, size_t n, const RVecCopy *src));
/* FUN_001034f6: runs copy(dst, src) and returns dst. */
void *RCopyReturnDst(void *dst, const void *src, void (*copy)(void *dst, const void *src));
/* FUN_001507fe: reference count at +4: a count of 1 runs destroy(obj) and returns 0, otherwise decrements and returns
 * the new count. */
int RReleaseRef(uint32_t *obj, void (*destroy)(uint32_t *obj));
/* FUN_0015614f: first byte 'F' runs f(p, q), 'R' runs r(p, q), anything else gives 1; returns the short result. */
int RTaggedDispatch(const char *p, void *q, short (*f)(const char *p, void *q), short (*r)(const char *p, void *q));
/* FUN_00162c0c: when the short at +0xde is non-zero copies the two shorts after the first of each 6 byte triple
 * (starting there) into dst, until a triple starts with zero. */
void RCopyPairTable(const uint8_t *obj, int16_t *dst);
/* FUN_00169a3c: upper bound over 0x18 byte entries: the first entry in [first, last) for which less(*key, word at entry
 * + 4) is true. */
const uint8_t *RUpperBound24(const uint8_t *first, const uint8_t *last, const uint32_t *key,
                             char (*less)(uint32_t key, uint32_t w));
/* FUN_001fb20e: returns call(word at +0x1c) when the byte at +0xfa is set, else 0. */
uint32_t RWordIfByte(const uint8_t *obj, uint32_t (*call)(uint32_t h));
/* FUN_000ef03a: stores v in the word at +200 of the block, divides it by ten until it is below 100, then refresh(block,
 * 0, 0, 0). */
void RStoreTwoDigits(uint8_t *block, uint32_t v, void (*refresh)(uint8_t *block, int a, int b, int c));
/* FUN_001e7766: base(obj), then virt(obj), then clears the byte at +0x10c and the word at +0x108. */
void RResetAfterBase(uint8_t *obj, void (*base)(uint8_t *obj), void (*virt)(uint8_t *obj));
#endif
