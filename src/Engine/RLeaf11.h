#ifndef RLEAF11_H
#define RLEAF11_H
#include <stdint.h>
#include <stddef.h>

/* Eleventh batch: the remaining call-free functions with some structure: guarded record copies, vector copy_backward
   instances, initialisers, a stream cursor and a few scans. */

/* FUN_0023a902: is the ushort at +0x1c below (a - b + extra + c) of the shorts at +0x20, +0x22 and +0x3c of the
 * pointee? */
int RBelowLimit(uint16_t cur, int16_t s20, int16_t s22, int extra, int16_t s3c);
/* FUN_0022ebb2: clears ten words and the short at +0x54 of an owner; returns 0. */
int RClearTen(uint8_t *owner, uint32_t words[10]);
/* FUN_00257e74: copies four words from the block the pointer at +0x2c refers to. */
void RCopy4Via(const uint32_t *src, uint32_t *dst);
/* FUN_001ad8f0: copy_backward of 8 byte records (a word and a short); FUN_002736df: of 52 byte records (13 words).
 * Returns the new destination end. */
uint8_t *RCopyBackward8(const uint8_t *first, const uint8_t *last, uint8_t *destEnd);
uint8_t *RCopyBackward52(const uint8_t *first, const uint8_t *last, uint8_t *destEnd);
/* FUN_00204e20: clears 16 words, sets word 7 to 1 and word 0 to v (in 8 byte units: element 0, 4 byte words below).
 * FUN_002037f2: clears 16 words, sets word 0xe = 2, word 2 = a, word 3 = b. */
void RInitBlockA(uint32_t w[16], uint32_t v);
void RInitBlockB(uint32_t w[16], uint32_t a, uint32_t b);
/* FUN_0020df32 and FUN_0020e026 (5 words), FUN_0020a684 and FUN_0020a6b6 (6), FUN_0020a6e8 (7), FUN_0020810a and
 * FUN_0020929c (8): null-guarded word-array copies. FUN_00205152: 16 words, unguarded. */
void RCopyWordsIfDst(uint32_t *dst, const uint32_t *src, int n);
void RCopy16(uint32_t *dst, const uint32_t *src);
/* FUN_00242ad5: swaps the bytes of four shorts. */
void RSwap4Shorts(uint16_t *p);
/* FUN_0015feb0: sets words +0x18, +0x1c, +0x28 when the matching argument is nonzero. FUN_0015fed8: clears them when
 * the flag is nonzero. */
void RSetThreeIfNonZero(uint8_t *obj, uint32_t a, uint32_t b, uint32_t c);
void RClearThreeIfFlag(uint8_t *obj, int a, int b, int c);
/* FUN_00072112: attaches (mode 1) or detaches an object: object's short at +0x148 = 1 or 0 and the owner's slot
 * (+0x21c) = object or null; nothing for a null object. */
void RAttachObject(void **ownerSlot, uint8_t *obj, int mode);
/* FUN_0014cc80: adds *delta to every big endian word of a table (count at +0xc, words from +0x10). Returns 0. */
int RAddToBEWords(const uint32_t *delta, uint8_t *table);
/* FUN_00198dfa: an empty list header: the two end pointers (fields 5 and 6) point at field 3. FUN_001dbe5a and
 * FUN_002543c0: clear records. */
typedef struct RListHeader {
    uint32_t f0, f1;
    void *pad;
    uint32_t f3, f4;
    void *end1, *end2;
    uint32_t f7;
    uint8_t b8;
    uint32_t f9, f10;
} RListHeader;
void RInitListHeader(RListHeader *h);
void RClearRecord1dbe5a(uint32_t w[10]);
void RClearRecord2543c0(uint32_t w[13]);
/* FUN_0026cf2e and FUN_002727b2: the nth node of a circular list (head returned when n is past the end). */
typedef struct RLNode {
    struct RLNode *next;
} RLNode;
RLNode *RListNth(RLNode *head, uint32_t n);
/* FUN_002751c4: copies two words byte swapped (from src to dst) when both are non-null and avail >= 8; returns 8 or 0.
 * FUN_002751f4: the same with the length second (returns 1 or 0). */
int RSwapCopy2(const uint32_t *src, uint32_t *dst, uint32_t avail);
int RSwapCopy2b(const uint32_t *src, uint32_t avail, uint32_t *dst);
/* FUN_001d65b6 and FUN_001d65e2: a bounded byte stream {base, size, cursor, ?, atEnd, error}: seek sets the cursor to
 * base + n (error 2 past the size); tell gives cursor - base (+1 when atEnd == 0 is false). */
typedef struct RByteStream {
    uint32_t base, size, cursor;
    uint32_t pad;
    uint8_t extra;
    uint32_t error;
} RByteStream;
int RStreamSeek(RByteStream *s, uint32_t n);
int RStreamTell(RByteStream *s, int32_t *out);
/* FUN_00223798: converts 0 or 1 to *out and 0, anything else -1; a null out is -1. */
int RBoolToOut(int v, int *out);
/* FUN_0010355e: finds the node of a circular list (nodes: next at 0, prev at 4, start at 0x10, length at 0x14)
 * containing pos; returns the node plus 8 or null. */
typedef struct RRangeNode {
    struct RRangeNode *next, *prev;
    uint32_t pad[2];
    uint32_t start, length;
} RRangeNode;
RRangeNode *RRangeNodeAt(RRangeNode *head, uint32_t pos);
/* FUN_001d6484: builds a record: word 0 = a, short +4 = b, flag word 0xc low bits cleared, optional six-word part (sets
 * bit 0) and optional four-word part (sets bit 1). */
void RBuildParts(uint32_t w[13], uint32_t a, uint16_t b, const uint32_t *part1, const uint32_t *part2);
/* FUN_0014fc3b: from the cursor in a byte stream skips 0xff fill and zero-length segments until the 0xd9 marker; the
 * cursor is restored (so the function only validates the walk). */
void RSkipToEndMarker(const uint8_t *data, uint32_t *cursor);
/* FUN_00153f60: is the character one of the delimiters (tab space quote parens + , - . / : ; = ? [ ] { }). */
int RIsDelimiter(int c);
/* FUN_001d40bb: appends a five word record to a vector {data, count, capacity}; returns 0, or 2 when full. */
typedef struct RRecVec {
    uint8_t *data;
    uint32_t count, capacity;
} RRecVec;
int RRecVecAppend(RRecVec *v, const uint32_t rec[5]);
/* FUN_000b6ed4: the pair of words describing a media object's extent, by its kind word: 'tMOV' reads +0xc and +0x10 of
   the pointer at +0x40, 'tSWF' / 't3DA' read +0x3e and +0x42 of the pointer at +0x3c, 'tTXT' reads +0xfa68 and +0xfa6c
   of the pointer at +0x48; zeros when the kind is unknown or the pointer null. */
void RMediaExtent(const uint8_t *obj, const uint8_t *ptrMov, const uint8_t *ptr3d, const uint8_t *ptrTxt,
                  uint32_t out[2]);
#endif
