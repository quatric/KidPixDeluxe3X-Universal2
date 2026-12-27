#ifndef RLEAF14_H
#define RLEAF14_H
#include <stdint.h>
#include <stddef.h>

/* Fourteenth batch: small branching functions, with their callees passed in as functions so the rebuilt engine can
 * supply the real ones. */

/* FUN_000878e2: when the word at +0x70 is nonzero runs act(obj); returns whether it was nonzero. */
int RActIfSet70(const uint8_t *obj, void (*act)(const uint8_t *obj));
/* FUN_0000467c and FUN_00098d5c: gets a node from alloc(owner, 1, 0) and when its payload (node + 0x10) exists runs
 * init(payload, arg); returns the node. */
void *RAllocAndInit(void *owner, void *(*alloc)(void *owner, int count, int hint),
                    void (*init)(void *payload, void *arg), void *arg);
/* FUN_000c896a, FUN_001646fe: gets a node from alloc(owner, 1, 0) and stores *value at +0x10 unless the node is the
 * sentinel (-0x10 as an offset, i.e. null payload). */
void *RAllocAndStore(void *owner, void *(*alloc)(void *owner, int count, int hint), const uint32_t *value);
/* FUN_001ba9ec: erase of one element of a vector of 4 byte items: moves the tail down when the next element is not the
 * end, then shrinks the end by 4. Returns pos. */
uint8_t *RVectorErase4(uint8_t **end, uint8_t *pos, void (*move)(uint8_t *from, uint8_t *to, uint8_t *dst));
/* FUN_00064ac2: copies the short at +0x70 to +0x72, then runs the base call and returns its result. */
int RMirrorShortThen(uint8_t *obj, int (*base)(uint8_t *obj));
/* FUN_00144c12: calls probe(a, b); a nonzero result also runs react(). Returns the probe result. */
int16_t RProbeThenReact(int16_t (*probe)(void *a, void *b), void *a, void *b, void (*react)(void));
/* FUN_001f2dca and FUN_001f3146: looks something up with find(obj, key); when that gives 0 runs fallback(obj, 0).
 * Returns the result. */
int RFindOrFallback(void *obj, int key, int (*find)(void *obj, int key), void (*fallback)(void *obj, int arg));
/* FUN_000c4602 / FUN_000c4642: runs set(get(1), value, flag) and stores the flag as a short at +0x34 (flag 0 or 1). */
void RSetModeFlag(uint8_t *obj, int flag, void *(*get)(int one), void (*set)(void *h, uint32_t value, int flag));
/* FUN_000200e8: for any code except 'not!' (0x6e6f7421) the fallback decides; for that code the answer is 0. */
int RUnlessNot(uint32_t code, int (*fallback)(void));
/* FUN_001e04b2: the lookup result, or `dflt` when it is 0. */
int RLookupOr(int (*lookup)(void), int dflt);
/* FUN_001d1d22: calls act() only when the vector {begin, end} is non-empty and the flag is set; otherwise 0. */
int RActIfNonEmpty(const uint32_t range[2], int flag, int (*act)(void));
#endif
