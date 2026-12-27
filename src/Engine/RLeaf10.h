#ifndef RLEAF10_H
#define RLEAF10_H
#include <stdint.h>
#include <stddef.h>

/* Tenth batch: comparisons, byte swaps, fills and list searches from the larger call-free functions. */

/* FUN_0017539c and FUN_0018df52: true when the word at +8 of an object is one of three kinds (0x74535741, 0x74535746,
 * 0x74334441). */
int RIsStreamKind(uint32_t kind);
/* FUN_0019ca1e: two objects are equal when they are the same or their words at +4 are equal. */
int RSameOrEqualAt4(const void *a, const void *b, uint32_t wordA, uint32_t wordB);
/* FUN_001cdc61: three-way compare of unsigned values: -1, 0 or 1. */
int RCmp3(uint32_t a, uint32_t b);
/* FUN_001d6356: the same with the first argument byte swapped (16 bit); FUN_001d631e: 32 bit. */
int RCmp3Swap16(const uint16_t *a, const uint16_t *b);
int RCmp3Swap32(const uint32_t *a, const uint32_t *b);
/* FUN_001d1507: the word at +0x14 of an object, 0 for null. */
uint32_t RWord14OrZero(const uint8_t *obj);
/* FUN_0020314c (10 words) and FUN_00205a2a (16 words): clear a block of words. */
void RZeroWords(uint32_t *p, int n);
/* FUN_00203270: fills n words with *v and returns the end. */
uint32_t *RFillWords(uint32_t *p, int n, const uint32_t *v);
/* FUN_002073fc: multiplies `count` strided floats by k in place (count elements apart by `stride`; the original ends at
 * base + count). */
void RScaleStrided(float *p, int count, float k, int stride);
/* FUN_00226b96: float to 16.16 fixed with the upper clamp at 0x7fffffff. */
int RFloatToFixed(float f);
/* FUN_0025675a: clears a short and reports whether it was already 0. */
int RTakeZero(int16_t *s);
/* FUN_0027275a and FUN_00272786: circular list search by value at +8 (list head is its own end marker); the node found
 * (or the head) is returned in *out. */
typedef struct RCNode {
    struct RCNode *next;
    struct RCNode *prev;
    uint32_t value;
} RCNode;
int RCircularFind(RCNode *head, const uint32_t *value, RCNode **out);
/* FUN_001b5b16 and FUN_00182a36-style tree header: an empty header whose min and max (+0xc, +0x10) point at the header
 * itself (+4). */
void RInitTreeHeader(uint32_t *base);
/* FUN_001aee2c: stores four words. */
void RSet4(uint32_t *p, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
/* FUN_0020925c, FUN_0020927c: null-guarded three word copies. FUN_0020baf0, FUN_00211106, FUN_00211376, FUN_00212c70:
 * null-guarded two word copies. */
void RCopy3IfDst(uint32_t *dst, const uint32_t *src);
void RCopy2IfDst(uint32_t *dst, const uint32_t *src);
/* FUN_00229b24: a tag byte becomes -1 (0xff), 0 (0x80), 2 (bit 4 clear) or 1 (bit 4 set). */
int RTagDirection(uint8_t b);
/* FUN_002683be: a countdown that advances a cursor by 2 while the count is nonzero. */
int RCountdownAdvance(int32_t *count, uint8_t **cursor);
/* FUN_000a566e: copies a word and three shorts between two non-null objects (+0x28, +0x2c, +0x32, +0x34). */
void RCopyFields28(uint8_t *dst, const uint8_t *src);
/* FUN_0015ff52: each non-null pointer replaces its slot (+0x2c, +0x30). */
void RSetPtrsIfNonNull(uint32_t *slot2c, uint32_t *slot30, uint32_t a, uint32_t b);
/* FUN_0024c2ba: true when `target` appears in the chain starting after `head` (links at +4). */
typedef struct RChain4 {
    void *pad;
    struct RChain4 *next;
} RChain4;
int RChainContains(const RChain4 *head, const RChain4 *target);
/* FUN_0024ef40: rounds a bit position (byte at +8, bit at +0xc) up to a multiple of `align` bits. */
void RAlignBitPos(uint32_t *bytePos, uint32_t *bitPos, uint32_t align);
/* FUN_0021eb5f: scans back from a position to the start of the line (after \r or \n) but not before 0. Returns the new
 * position. */
int RLineStart(const char *text, int pos);
/* FUN_00272352, FUN_00275062 (+0 word, +4 short, +6 short) and FUN_00274fb8, FUN_00275010 (+0 word, +4 short, +0xc
 * short): byte swap record fields in place. */
void RSwapRecordA(uint8_t *p);
void RSwapRecordB(uint8_t *p);
/* FUN_002736ae: clears six words. */
void RZero6(uint32_t *p);
#endif
