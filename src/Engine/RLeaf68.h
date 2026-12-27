#ifndef RLEAF68_H
#define RLEAF68_H
#include <stdint.h>
#include <stddef.h>

/* Sixty-eighth batch: hand-ported deque distance, counter stepping, result checks and gated calls; callees are passed
 * in and guest fields use memcpy at the original offsets. */

/* FUN_001b64ba: distance between two deque positions given as words {cur, first, last, node}: (a.node - b.node) / 4 *
 * 0x20 - 0x20 + (b.last - b.cur) / 16 + (a.cur - a.first) / 16, all in 32-bit arithmetic with arithmetic shifts. */
int32_t RDequeDistance(const uint32_t a[4], const uint32_t b[4]);
/* FUN_001f7b12: when the word at rd(word +8) + 0x20 is 0 the word at +0xc is incremented, else it becomes 0; returns
 * whether the word at +0x10 is not above the new value. */
int RStepCounter(uint8_t *obj, uint32_t (*rd)(uint32_t addr));
/* FUN_001af154: runs call(obj, item) and stores the short at +0xc. */
void RCallStoreShort(uint8_t *obj, uint32_t item, int16_t v, void (*call)(uint8_t *obj, uint32_t item));
/* FUN_001f3dfc: r = call(); when r is 0, the byte at +0xf9 is set and *a differs from *b then notify(obj, 3, 0, 0)
 * runs; returns r. */
int RCallThenNotifyOnDiff(uint8_t *obj, const int32_t *a, const int32_t *b, int (*call)(void),
                          void (*notify)(uint8_t *obj, int k, int x, int y));
/* FUN_001f5946: alt() when the word at +0x58 is 0, else the word at that address + 0xc4 through rd. */
uint32_t RWordOrAlt(const uint8_t *obj, uint32_t (*rd)(uint32_t addr), uint32_t (*alt)(void));
/* FUN_001f97fc: reset(obj + 0xb8, 0); a set byte at +0xb5 sets the byte at +0xb6; then apply(obj + 0x1c, obj, byte at
 * +0xb5 ^ 1). */
void RResetAndApply(uint8_t *obj, void (*reset)(uint8_t *f, int v), void (*apply)(uint8_t *f, uint8_t *obj, int v));
/* FUN_00206448: 0 when !a() and (!b() or t < the double at +0x164), else 1. */
int RDoubleGate(const uint8_t *obj, double t, char (*a)(void), char (*b)(void));
/* FUN_001edf58: runs call(obj + 4, item, 0) twice (the two members of an init pair) and copies the word at item + 0x18
 * to +0x24. */
void RInitPairThenCopy(uint8_t *obj, const uint8_t *item, void (*first)(uint8_t *f, const uint8_t *item, int z),
                       void (*second)(uint8_t *f, const uint8_t *item, int z));
#endif
