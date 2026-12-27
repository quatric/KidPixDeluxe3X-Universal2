#ifndef RLEAF18_H
#define RLEAF18_H
#include <stdint.h>
#include <stddef.h>

/* Eighteenth batch: sorting drivers, out-parameter adaptors, retained-pointer copies and node allocators; callees are
 * passed in. */

/* FUN_00242fb1: a short out-parameter adaptor: widens *out to an int, runs call(..., &wide, a, b) and narrows the
   result back into *out when the call returned 0. FUN_00243097: the same for an unsigned short. */
int RCallWithShortOut(int (*call)(int *wide), int16_t *out);
int RCallWithUShortOut(int (*call)(uint32_t *wide), uint16_t *out);
/* FUN_0026d828 (two words at +0x14, +0x10), FUN_0026f2ea (a short at +0x10 and a word at +0x14), FUN_00271bd4 (three
   words at +8, sentinel -8): gets a node from alloc(owner, 1, 0) and, unless it is the sentinel (-sentinelOff), copies
   n words from src to node + payloadOff. */
void *RAllocNodeAt(void *owner, void *(*alloc)(void *owner, int count, int hint), const uint32_t *src, int n,
                   int payloadOff, int sentinelOff);
/* FUN_00098cfe and FUN_00099e98: copies a retained pointer: dst->p = src->p with the target's count (+4) incremented
 * when it is non-null, then runs copy(dst + 1, rest). */
typedef struct RRetained {
    void *target;
    void *next;
} RRetained;
void RCopyRetained(RRetained *dst, const RRetained *src, void (*copyRest)(void *dst, const void *src));
/* FUN_0007398e: inserts `item` into a container list (+0x50): at the end when append is zero (insertEnd), else before
 * `where` (insertBefore); then sets the item's back pointer (+0x1b0). */
void RInsertAndLink(uint8_t *owner, uint8_t *item, int append, void (*insertEnd)(uint8_t *list, uint8_t **item),
                    void (*insertBefore)(uint8_t *list, void *where, uint8_t **item), void *where);
/* FUN_000d68f8: for every pointer in the vector {begin (+0x28), end (+0x2c) in the 32 bit original} runs a(obj, item)
 * then b(obj, item); then empties the vector (end = begin). */
typedef struct RPtrVec {
    void **begin, **end;
} RPtrVec;
void RDrainVector(uint8_t *obj, RPtrVec *v, void (*a)(uint8_t *obj, void *item), void (*b)(uint8_t *obj, void *item));
/* FUN_0016acb6: after the base call destroys the 0xc byte items of the vector {begin (+0x2c), end (+0x30) in the
 * original} with destroy(), then sets end = begin. */
typedef struct RByteVec {
    uint8_t *begin, *end;
} RByteVec;
void RDestroyItems12(uint8_t *obj, RByteVec *v, void (*base)(uint8_t *obj), void (*destroy)(uint8_t *item));
/* FUN_00180136 and FUN_0018044c: chunk insertion sort of 4 byte items: sorts every full chunk of `chunk` items with
 * sort(first, first + chunk), then the remainder. */
void RChunkInsertionSort(uint8_t *first, uint8_t *last, int chunk, void (*sort)(uint8_t *a, uint8_t *b));
/* FUN_00180945 and FUN_001812d0: the merge sort driver on a buffer: sorts chunks of 7, then repeatedly merges runs of
   doubling size from the array into the buffer and back (mergeA(first, last, buf, step) and mergeB(buf, bufEnd, first,
   step * 2)). */
void RMergeSortDriver(uint8_t *first, uint8_t *last, uint8_t *buf, void (*chunkSort)(uint8_t *a, uint8_t *b, int chunk),
                      void (*mergeA)(uint8_t *f, uint8_t *l, uint8_t *buf, int step),
                      void (*mergeB)(uint8_t *buf, uint8_t *bufEnd, uint8_t *f, int step));
/* FUN_0017fbc8 and FUN_00180030: initialises {count, hi, lo} for (end - begin) >> 2 items from an allocator pair result
 * {lo, hi}. */
void RInitSized4(uint32_t out[3], const uint8_t *begin, const uint8_t *end, uint64_t (*alloc)(int n, int hint));
/* FUN_000b78f4: the kind tag for a mode: 'tMHT' (0x7454484d) when mode == 1, else 'tATX' (0x74415458). */
uint32_t RKindForMode(int mode);
/* FUN_0023e5aa: swaps in a value at +0x38 of the current record and clears +0x50; returns the old value. */
uint32_t RSwapAndClear(uint8_t *record, uint32_t v);
#endif
