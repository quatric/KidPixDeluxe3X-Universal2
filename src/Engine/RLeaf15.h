#ifndef RLEAF15_H
#define RLEAF15_H
#include <stdint.h>
#include <stddef.h>

/* Fifteenth batch: copy_backward and list-copy template instances, error-code wrappers and small setters; callees are
 * passed in. */

typedef void (*RCopyFn)(void *dst, const void *src);
/* FUN_000972d2 (4 byte items), FUN_000b691a and FUN_001694c9 (0x18), FUN_0014161c, FUN_0016b6fe, FUN_0016d52e and
   FUN_001d1b67 (0xc): copy_backward of fixed size items with the element copy function; returns the new destination
   start. */
uint8_t *RCopyBackwardWith(const uint8_t *first, const uint8_t *last, uint8_t *dstEnd, size_t stride, RCopyFn copy);
/* FUN_001b530c (4 byte items) and FUN_00169509 (0x18): the forward copy (same as RUninitCopyStride of RLeaf12). */
uint8_t *RCopyForwardWith(const uint8_t *first, const uint8_t *last, uint8_t *dst, size_t stride, RCopyFn copy);
/* FUN_0003ed00: list copy constructor from a circular list: head->next = head->prev = head, then add(head, head, node +
   8) for every source node. FUN_0010751a and FUN_0018aaca: the same from a node range [first, last). */
typedef struct RListNode {
    struct RListNode *next, *prev;
} RListNode;
void RListCopyCircular(RListNode *head, const RListNode *srcHead,
                       void (*add)(RListNode *head, RListNode *where, const void *payload));
void RListCopyRange(RListNode *head, const RListNode *first, const RListNode *last,
                    void (*add)(RListNode *head, RListNode *where, const void *payload));
/* FUN_00097e96: destroys each pointer-sized item of a vector {begin, end} with destroy(), then releases the storage
 * with release(). */
void RVectorDestroyItems(void *const *begin, void *const *end, void (*destroy)(void *item), void (*release)(void));
/* FUN_00098156: 1 when dst is null; with a non-null src copies it with copy(src, dst); 0 otherwise. */
int RCopyChecked(void *dst, void *src, void (*copy)(void *src, void *dst));
/* FUN_00076506: stores a short at +0x1a and two words (from p) at +0x12 and +0x16, then runs the base call.
 * FUN_00120560: a word at +8 and two words at +0xc, +0x10. */
void RStoreAndBase76506(uint8_t *obj, const uint32_t p[2], int16_t s, void (*base)(void));
void RStoreAndBase120560(uint8_t *obj, uint32_t first, const uint32_t p[2], void (*base)(void));
/* FUN_000b49bc: -2048 when the lookup finds nothing, else the result of run(). FUN_001047c4: -50 (paramErr) when `ref`
 * is null, else run(). FUN_00104bc4: -50 when the object is null, else copies and runs. */
int32_t RRunOrError(int found, int32_t errorCode, int32_t (*run)(void));
/* FUN_0016efae: for code -2 and a non-null record resets it (short +0x74 = 0, release(record + 0x60), word +0x60 = 0).
 */
void RResetOnMinus2(uint8_t *owner, int code, void (*release)(uint8_t *at));
/* FUN_001d9a32: 5 when the argument is null, else 2 or 0 (0 when a comparison is 0, 2 otherwise). */
int RCompareResult(int arg, int cmp);
/* FUN_001ee03a: after the base result, code 2 with a zero result also registers an entry. */
int RBaseThenRegister(int code, int baseResult, void (*reg)(void));
/* FUN_0002451c: for any code but 'not!' the fallback decides; for 'not!' the byte at +0x54 is set and the answer is 0.
 * FUN_000200e8 is the variant with no flag. */
int RUnlessNotSetFlag(uint8_t *obj, uint32_t code, int (*fallback)(void));
/* FUN_001ffe22: when the count word at +0x4c is positive runs partial(); then always base(). */
void RPartialThenBase(const uint8_t *obj, void (*partial)(void), void (*base)(void));
/* FUN_0006c52e: when obj is set, runs a(obj, x), then b(obj) and c(result). */
void RChainIfSet(void *obj, void *x, void (*a)(void *obj, void *x), void *(*b)(void *obj), void (*c)(void *r));
#endif
