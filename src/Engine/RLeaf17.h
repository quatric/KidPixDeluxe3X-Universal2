#ifndef RLEAF17_H
#define RLEAF17_H
#include <stdint.h>
#include <stddef.h>

/* Seventeenth batch: guarded range copies, node allocators, comparator scans and clamped calls; callees are passed in.
 */

typedef void (*RCopyFn17)(void *dst, const void *src);
/* FUN_0007f363, FUN_0007f44c (0x10 byte items), FUN_00097edc, FUN_001b5347 (4), FUN_00169c56 (0x18), FUN_0016b841,
   FUN_0016d9d0, FUN_001416ce (0xc): uninitialized_copy of [first, last) into dst, skipping the copy when the
   destination slot is null; returns the end of the destination. */
uint8_t *RUninitCopyGuarded(const uint8_t *first, const uint8_t *last, uint8_t *dst, size_t stride, RCopyFn17 copy);
/* FUN_0014165c: constructs n items of `stride` bytes starting at p from *value (skipping null slots). */
void RFillConstruct(uint8_t *p, int n, const void *value, size_t stride, RCopyFn17 copy);
/* FUN_000c0114, FUN_000c03f9, FUN_00192091: scans the circular list [first, last) for the first node whose payload
   (right after the two links: node + 8 in the 32 bit original, node + sizeof(RScanNode) here) satisfies cmp(temp,
   payload), where temp is made from `key` with make() and destroyed with destroy(); returns the node found or last. */
typedef struct RScanNode {
    struct RScanNode *next;
    struct RScanNode *prev;
} RScanNode;
RScanNode *RFindByTemp(RScanNode *first, RScanNode *last, const void *key, void (*make)(void *tmp, const void *key),
                       char (*cmp)(void *tmp, const void *payload), void (*destroy)(void *tmp));
/* FUN_0014d964, FUN_0018b3e2, FUN_001a007a, FUN_001b000c, FUN_001b5b9a: gets a node from alloc(owner, 1, 0) and, unless
   it is the sentinel (-0x10), copies n words from src to node + 0x10 (the original swaps the order of two stores for
   some instances; the result is the same). */
void *RAllocNodeCopyWords(void *owner, void *(*alloc)(void *owner, int count, int hint), const uint32_t *src, int n);
/* FUN_00062140 (limit 0x60, at +0x9c) and FUN_00062198 (limit 0x55, at +0x84): clamps n to limit then runs call(obj +
 * at, clamped, arg) and call2(). */
void RClampedCall(uint8_t *obj, int at, int limit, int n, intptr_t arg, void (*call)(uint8_t *at, int n, intptr_t arg),
                  void (*call2)(void));
/* FUN_000cdc9c: runs get(a, b, c, &out) and returns out, or 0xffff when it failed (nonzero result). */
uint16_t RGetOrFFFF(int (*get)(int a, int b, int c, uint16_t *out), int a, int b, int c);
/* FUN_001eaf52: for property 0xfa01 kind 1 stores the word at +0x1a4 in *out and returns -(0xffffd58b mask) when it is
 * 0, else 0 (-10869 when unset); other ids go to the fallback. */
int32_t RPropertyFA01(const uint8_t *obj, int id, int kind, uint32_t *out, int32_t (*fallback)(void));
/* FUN_001edafa: property 0x1a returns the word at +300; others the fallback. */
int32_t RProperty1A(const uint8_t *obj, int id, uint32_t *out, int32_t (*fallback)(void));
/* FUN_001edbbc (default name "Pan" at +0x104) and FUN_001f56e6 ("Duration" at +0x180): returns dst; with a zero value
 * sets the default name, otherwise copies the field. */
void *RNamedOrCopy(void *dst, const uint8_t *obj, int fieldOff, int value, void (*setName)(void *dst, int flag),
                   void (*copy)(void *dst, const uint8_t *field, int value));
/* FUN_002090d4 and FUN_00209116: stores a flag (1 or 0) and a two word value in a record (+4, +8, +0xc), then runs the
 * base. */
void RStoreFlagPair(uint32_t *rec, uint32_t flag, const uint32_t pair[2], void (*base)(void));
/* FUN_000a6cbb: five words copied into the record at +4. */
void RCopyFiveWords(uint32_t *rec, const uint32_t *src);
/* FUN_000bb012: runs the base, stores a short at +0x2a2, clears the short at +0x2a4; with a zero value runs visit(obj,
 * fn). Returns the base result. */
uint32_t RSetShortAndVisit(uint8_t *obj, int16_t v, uint32_t (*base)(void), void (*visit)(uint8_t *obj));
#endif
