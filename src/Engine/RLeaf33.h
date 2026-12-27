#ifndef RLEAF33_H
#define RLEAF33_H
#include <stdint.h>
#include <stddef.h>

/* Thirty-third batch: converting loops, big-endian table walks, cached words and small setters; callees are passed in.
 */

/* FUN_0003e5c8: for each of count items runs conv(owner, *item, &out) until one reports non-zero, then returns
 * call(owner, item, out, arg); returns 1 when none did. */
int RFirstConvertible(void *owner, const uint32_t *items, int count, uint32_t arg,
                      short (*conv)(void *owner, uint32_t item, uint32_t *out),
                      uint32_t (*call)(void *owner, uint32_t item, uint32_t out, uint32_t arg));
/* FUN_000b272c: increments the short at +0x2c and returns 0. */
int RBumpShort(uint8_t *obj);
/* FUN_000936d6: stores the byte through the pointer slot when it is set. */
void RStoreByteVia(uint8_t *const *slot, uint8_t v);
/* FUN_00072eb6: stores 3 at +4; with a block from get() (the word at +0x220) clears the short at +0x144 of it and runs
 * tail(). */
void RSetThreeClear(uint8_t *obj, uint8_t *block, void (*tail)(void));
/* FUN_000c1924: when v differs from the word at +0x50 releases the old one (non-zero with a zero reference count) and
 * stores v. */
void RSwapRefWord(uint8_t *obj, uint32_t v, short (*refs)(uint32_t h), void (*release)(uint32_t h));
/* FUN_00143284: r = call(); 0x2968 and 0x296c clear the word at +0x14, any other non-zero r is returned; on success
 * clears the short at +0x12 and returns 0. */
int RStatusMapClear(uint8_t *obj, int (*call)(void));
/* FUN_00153636 and the same body over other apply callbacks (FUN_001536d6, FUN_000d0bd6, FUN_000b0d96): while *cur
 * differs from end: apply(next->value) and move *cur to next; returns the callback. */
typedef struct RChain {
    void *pad;
    struct RChain *next;
    uint32_t value;
} RChain;
void *RDrainChain(RChain **cur, RChain *const *end, void (*apply)(uint32_t value));
/* FUN_00168a9c: with flag and the byte at +0x35 set clears the words at +0x44 and +0x40 with a(obj, 1) and b(obj, 1)
 * between; returns the word at +0x38. */
uint32_t RClearBothReturn(uint8_t *obj, int flag, void (*a)(uint8_t *obj, int one), void (*b)(uint8_t *obj, int one));
/* FUN_001d6251: the payload address (+0x16) of a record whose first word is 'MRCK', else null. */
const uint8_t *RRecordPayload(const uint32_t *rec);
/* FUN_001d90de: fills the cached word at +0x14 with get(ctx) when it is zero and returns it. */
uint32_t RCachedWord(uint8_t *obj, void *ctx, uint32_t (*get)(void *ctx));
/* FUN_001dc47e: reads one byte with read(src, &b, 1): 0xff means a 16-bit value follows (read(src, &w, 2)); stores the
 * value in *out; returns 0, 2 on a first-read failure or 5 on a second. */
int RReadVarCount(const void *src, uint16_t *out, int (*read)(const void *src, void *dst, int n));
/* FUN_001e8ac4: runs resize(obj + 0x1a8, word at +0xcc * word at +0x84) and copies the word at +0x84 to +0x1c4. */
void RResizeFromWords(uint8_t *obj, void (*resize)(uint8_t *at, uint32_t n));
/* FUN_001efa28: stores v at +0xa4, runs refresh(obj) when the byte at +0xe4 is set, then notify(obj, 0xe, 0, 0). */
void RStoreThenNotify(uint8_t *obj, uint32_t v, void (*refresh)(uint8_t *obj),
                      void (*notify)(uint8_t *obj, int a, int b, int c));
/* FUN_001f393c: reads a big-endian record count and then that many big-endian pairs, running fn(owner, a, b) for each;
 * returns the position after the last pair. */
const uint32_t *RWalkBigEndianPairs(void *owner, const uint32_t *p, void (*fn)(void *owner, uint32_t a, uint32_t b));
/* FUN_001fa800: the result of call() ORed with 4. */
uint32_t ROrFour(uint32_t (*call)(void));
/* FUN_00162ad0: runs act() when a node with id is found: the same walk as RFindNodeById. */
void RFindThenAct(void *head, int id, int (*idOf)(const void *node), void *(*next)(const void *node),
                  void (*act)(void));
/* FUN_0006c706: for the escape key (0x1b) posts command 0x573 with post(obj, &cmd); returns 1. */
int REscapeCommand(void *obj, char key, void (*post)(void *obj, const uint32_t *cmd));
#endif
