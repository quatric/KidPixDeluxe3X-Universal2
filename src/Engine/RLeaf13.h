#ifndef RLEAF13_H
#define RLEAF13_H
#include <stdint.h>
#include <stddef.h>

/* Thirteenth batch: map clear instances, record copies, and a few state setters built on ported callees. */

/* FUN_00205816, FUN_00206b54, FUN_0020d372, FUN_0020d784, FUN_0020ece8, FUN_002118f4, FUN_0021278c, FUN_00213134,
   FUN_00213824: the clear() of an ordered map. Erases the tree under the root (erase(map, root)) and resets the header:
   the leftmost and rightmost pointers (+0xc, +0x10) point at the header (+4), root and count are 0. */
typedef struct RMapHeader {
    void *compare;
    void *header;
    void *root;
    void *leftmost, *rightmost;
    uint32_t count;
} RMapHeader;
void RMapClear(RMapHeader *m, void (*erase)(RMapHeader *m, void *root));
/* FUN_0007f329 and FUN_001c2d9a: copy 16 byte records forward ([first, last) to dst, returns the end); FUN_000d6560:
 * backward (dst is the end, returns the new start). */
uint8_t *RCopyRecords16(const uint8_t *first, const uint8_t *last, uint8_t *dst,
                        void (*copy)(void *dst, const void *src));
uint8_t *RCopyRecords16Backward(const uint8_t *first, const uint8_t *last, uint8_t *dstEnd,
                                void (*copy)(void *dst, const void *src));
/* FUN_0015556e: like RCharClassOr4 with the delimiters ',' '.' '/' ':' and tab. */
int RCharClassOr4Wide(int c, int (*fallback)(void));
/* FUN_001035b6: the word at +4 of the node found by a lookup, 0 when there is none. */
uint32_t RWord4OfFound(const uint8_t *found);
/* FUN_00222de7: swaps a value into the second word (+0x28) of the current thread record and returns the old one. */
uint32_t RSwapWord28(uint8_t *record, uint32_t v);
/* FUN_00202880: runs copy(dst, src) only when src is non-null. */
void RCopyIfSrc(void *dst, const void *src, void (*copy)(void *dst, const void *src));
/* FUN_000c189e: replaces the pointer at +0x48, releasing the previous one with release(); nothing when it is unchanged.
 */
void RReplaceReleasing(uint8_t *obj, void *newValue, void (*release)(void *old));
/* FUN_0018213e: when v is non-null, calls fn(owner + 0x10, &v). */
void RCallIfNonNull(uint8_t *owner, uintptr_t v, void (*fn)(uint8_t *at, uintptr_t *v));
/* FUN_001ee21a: clears two words (+0x124, +0x148) then runs the base init. */
void RClearTwoThenInit(uint8_t *obj, void (*init)(uint8_t *obj));
/* FUN_00183586: clears three words and two shorts (+0xc, +0xe) then runs the base init. */
void RClearHeaderThenInit(uint32_t *w, void (*init)(uint32_t *w));
/* FUN_00203da0: runs the base init then clears +0x20 (word), +0x24 (byte) and +0x28..+0x38 (five words). */
void RInitThenClear203da0(uint8_t *obj, void (*init)(uint8_t *obj));
/* FUN_001f3d86: for kind 0x15 or 0x1d with zero flags: sets *flag = 1, *out = 4 and returns 0; otherwise the fallback.
 */
int RSpecialKind(int kind, int flags, uint32_t *out, uint8_t *flag, int (*fallback)(void));
/* FUN_0013513a: after a base reset, runs fn on every element of the chain starting at +0x18c after clearing that
 * element's word at +0x2c. */
void RResetChain(uint8_t *obj, void (*base)(uint8_t *obj), void (*fn)(uint8_t *obj, uint8_t *elem));
#endif
