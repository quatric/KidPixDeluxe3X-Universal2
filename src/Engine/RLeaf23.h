#ifndef RLEAF23_H
#define RLEAF23_H
#include <stdint.h>
#include <stddef.h>

/* Twenty-third batch: heap and introsort drivers, indexed vector lookups, short-field stores around calls and key
   dispatch; callees are passed in. Vectors of 32-bit items are modelled as [begin, end) arrays of host words. */

/* FUN_0002ad26, FUN_0018fdc6, FUN_0008ef0f and FUN_000a4a9a (the same body over another sift): make_heap over [first,
 * last): sift(first, i, n, first[i]) for i = (n - 2) / 2 down to 0 when n > 1. */
void RMakeHeapWords(uint32_t *first, uint32_t *last, void *cmp,
                    void (*sift)(uint32_t *first, int i, int n, uint32_t value, void *cmp));
/* FUN_0002ae33, FUN_0008f01c, FUN_000a4ba7 and FUN_0018fecf (the same body over other helpers): introsort loop: while
   the range holds more than 16 words: when depth is 0 runs heapSort(), else picks the median of first, middle and last
   - 1 with median3, partitions with partition(first, last, pivotValue, cmp), recurses on the upper part and continues
   on the lower. */
void RIntroLoopWords(uint32_t *first, uint32_t *last, int depth, void *cmp,
                     uint32_t *(*median3)(uint32_t *a, uint32_t *b, uint32_t *c, void *cmp),
                     uint32_t *(*partition)(uint32_t *first, uint32_t *last, uint32_t pivot, void *cmp),
                     void (*heapSort)(void));
/* FUN_00029c86: for a valid index (0 <= idx < count) caches items[idx] in *cache and, when non-null, returns the word
 * at +0x200 of resolve(item); else 0. */
uint32_t RItemFieldAt(uint8_t *const *begin, uint8_t *const *end, int idx, uint8_t **cache,
                      const uint8_t *(*resolve)(const uint8_t *item));
/* FUN_00029cd8: caches each item in turn and returns the first index (as a short) whose word at +0x200 matches key via
 * match(key, word); -1 when none or key is zero. */
int RFindItemIndex(uint8_t *const *begin, uint8_t *const *end, uint32_t key, uint8_t **cache,
                   const uint8_t *(*resolve)(const uint8_t *item), char (*match)(uint32_t key, uint32_t word));
/* FUN_00029d5e: for a valid index with a non-null item runs set(item, 0x2000, 1) and set(item, 0x2002, 1) and stores
 * idx in the short at +0x6f2 of the owner. */
void RSelectItem(uint8_t *owner, uint8_t *const *begin, uint8_t *const *end, int idx,
                 void (*set)(uint8_t *item, int what, int v));
/* FUN_00029908: calls act(i) for each item whose resolved name equals name (case-insensitive); the vector is re-read
 * after each item. */
void RForEachNameMatch(uint8_t *const **begin, uint8_t *const **end, const char *name,
                       const char *(*resolve)(const uint8_t *item), void (*act)(unsigned i));
/* FUN_0002b9ce: when v is non-zero grows the table (grow(table, idx)) and stores v at items[idx]; returns 1 when the
 * stored value changed. */
int RStoreTableWord(uint32_t **table, int idx, uint32_t v, void (*grow)(uint32_t **table, int idx));
/* FUN_0002b552, FUN_0002b5aa: when the short at +0x22a is non-zero calls notify(short + 2, 0, 1, 0, 0, 0); then runs
 * base(). */
void RNotifyThenBase(const uint8_t *obj, void (*notify)(int id, int a, int b, int c, int d, int e), void (*base)(void));
/* FUN_0002b2fa, FUN_0002b34c: stores the short at +0x22a and returns the sign-extended short result of call(). */
int RStoreShortThenCall(uint8_t *obj, int16_t v, short (*call)(void));
/* FUN_0002b830: after base(), sets the shorts at +0x224, +0x226 and (when the short at +0x22a is non-zero) +0x228: with
   s = short at +0x22a and b = short at +0x5e, +0x224 = s ? s : b + 3, +0x226 = s ? s + 1 : b, +0x228 = lookup(0x808031,
   s + 2, 0) when s != 0. */
void RSetPaneIds(uint8_t *obj, void (*base)(void), int16_t (*lookup)(uint32_t kind, int id, int z));
/* FUN_0000f5d8: true when call() returns a positive short. */
int RPositiveShort(short (*call)(void));
/* FUN_00020b76: copies *src and passes the copy to call(copy). */
void RCallWithCopy(const uint32_t *src, void (*call)(uint32_t *copy));
/* FUN_000249d2: when the handle at +0x3c is set and v non-zero sets the control data with set(h, v) and, when it
 * returns 0, redraws. */
void RSetDataThenDraw(const uint8_t *obj, uint32_t v, short (*set)(uint32_t h, uint32_t v), void (*draw)(uint32_t h));
/* FUN_000269e6: key dispatch: Return (13) posts command 0x574 and Escape (27) 0x573 with post(target, short at +0xb4,
 * &cmd); other keys go to forward(handle at +0xa4, key) when set. Always returns 1. */
int RKeyDispatch(const uint8_t *obj, uint16_t key, void (*post)(uint32_t target, int id, const uint32_t *cmd),
                 void (*forward)(uint32_t h, uint16_t key));
#endif
