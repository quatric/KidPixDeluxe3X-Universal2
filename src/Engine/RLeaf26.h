#ifndef RLEAF26_H
#define RLEAF26_H
#include <stdint.h>
#include <stddef.h>

/* Twenty-sixth batch: callback-slot starters, byte swaps, pending-node lookup and small setters; callees are passed in.
 */

/* FUN_001f76ac: runs test(sub); when it is non-zero runs act(sub); returns whether the word at +0x18 is non-zero. */
int RSubTestAct(const uint8_t *obj, void *sub, char (*test)(void *sub), void (*act)(void *sub));
/* FUN_001fa146: base(obj); then releases the object held in the slot with release(it), if any, and clears the slot. */
void RBaseThenReleaseSlot(void *obj, void **slot, void (*base)(void *obj), void (*release)(void *it));
/* FUN_001fb0a6: when the byte at +0xfb differs from v runs set(word at +0x1c, v) and stores v. */
void RSetByteIfChanged(uint8_t *obj, uint8_t v, void (*set)(uint32_t h, uint8_t v));
/* FUN_0020713a: maps the word at +0x10: 2 gives 3, 0 gives 1, anything else 0. */
uint8_t RModeToState(const uint8_t *obj);
/* FUN_00209754: copies 0xc byte items: while next(&first, &last) reports more runs copyOne(dst, first), advancing both
 * by 0xc; returns the final dst. */
uint8_t *RCopyItems12(uint8_t *first, uint8_t *last, uint8_t *dst, char (*next)(uint8_t **first, uint8_t **last),
                      void (*copyOne)(uint8_t *dst, const uint8_t *src));
/* FUN_002161a4 and FUN_00216260 (the same body over another base call): r = base(); when r is 0 or -0x2692 turns it
 * into -0x2692 when call(child, 0, 0x3fd00000) returns 0, else that result; returns r. */
int RRetryResult(int (*base)(void), int (*call)(int zero, uint32_t timeout));
/* Callback slot shared by FUN_0021a22a and FUN_0021d470. */
typedef struct {
    void (*cb)(void *obj, const uint16_t *code, void *arg);
    void *arg;
    int16_t done;
    int16_t active;
} RCallbackSlot;
/* FUN_0021a22a: stores cb/arg, marks active, runs start(obj); on 0 reports code 4 through the callback and zeroes *err,
 * else clears the active flag; returns *err. */
uint32_t RStartWithCallback(RCallbackSlot *s, void *obj, void (*cb)(void *, const uint16_t *, void *), void *arg,
                            int (*start)(void *obj), uint32_t *err);
/* FUN_0021d470: stops the owner with stop(), clears done, sets active and reports code 3 through the callback when set.
 */
void RFinishWithCallback(RCallbackSlot *s, void *obj, void (*stop)(void));
/* FUN_0021fd1c: calls call(obj, p, {word at +0x5c, word at +0x60}). */
void RCallWithWordPair(const uint8_t *obj, void *p, void (*call)(const uint8_t *obj, void *p, const uint32_t pair[2]));
/* FUN_00240c04: *pos = index of the first backslash in s[0..len) (or len); parses the Pascal string made from that
 * prefix with parse(pascal) and returns its result. */
int16_t RParseUntilBackslash(const char *s, int len, int *pos, int16_t (*parse)(const uint8_t *pascal));
/* FUN_00244fd6: swaps a record in place from big endian: word at +0, swapWord(p + 4), short at +0xc, short at +0xe,
 * then swapItem on each of the count (short at +0xe) items of 8 bytes from +0x10. */
void RByteSwapRecord(uint8_t *p, void (*swapWord)(uint8_t *at), void (*swapItem)(uint8_t *at));
/* FUN_0024beac: finds the first node whose key equals key and state is 0, sets its state to v and returns its key field
 * address; null when none. */
typedef struct RPendNode {
    struct RPendNode *next;
    int16_t state;
    uint32_t key;
} RPendNode;
uint32_t *RClaimPending(RPendNode *head, uint32_t key, int16_t v);
/* FUN_0025a7ce: when check(obj, p, word at +0x18, 0) returns 0 runs done(p, word at +0x18, word at +0x14). */
void RCheckThenDone(const uint8_t *obj, void *p, int (*check)(const uint8_t *obj, void *p, uint32_t w, int z),
                    void (*done)(void *p, uint32_t a, uint32_t b));
#endif
