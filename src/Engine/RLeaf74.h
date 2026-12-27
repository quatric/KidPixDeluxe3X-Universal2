#ifndef RLEAF74_H
#define RLEAF74_H
#include <stdint.h>
#include <stddef.h>
#include "RLeaf70.h"

/* Seventy-fourth batch: hand-ported field copies and virtual-call wrappers over the RGuest70 accessor; virtual and
 * direct callees are passed in. */

/* FUN_0008f77a: the shorts at +0xea and +0xde copy the shorts at +0x78 and +0x7a of the object at word +0xcc, then
 * call() runs. */
void RCopyShortsFromLink(const RGuest70 *g, uint32_t obj, void (*call)(void));
/* FUN_0006b28c: the words at src + 0x20 and +0x24 go to +0x108/+0x10c and +0x144/+0x148, the word at src + 0x60 to
 * +0x140, then call() runs. */
void RCopyPairFrom(const RGuest70 *g, uint32_t obj, uint32_t src, void (*call)(void));
/* FUN_0003023a: the short at +0xb96 is cleared, reset(obj + 0x248) runs, the short at +0x68 becomes (word +0x24c - word
 * +0x248) >> 2, then redraw(obj) and notify(obj, 7). */
void RResetListView(const RGuest70 *g, uint32_t obj, void (*reset)(uint32_t f), void (*redraw)(uint32_t obj),
                    void (*notify)(uint32_t obj, int k));
/* FUN_000431f4: the short at +0x228 becomes 1, call(0, 0, 0, 0x21) runs, returns 0. */
int RSetFlagAndPost(const RGuest70 *g, uint32_t obj, void (*call)(int a, int b, int c, int d));
/* FUN_00040972: the short at +0x14a of the object returned by find(obj, item) becomes 1. */
void RMarkFound(const RGuest70 *g, uint32_t obj, uint32_t item, uint32_t (*find)(uint32_t obj, uint32_t item));
/* FUN_0006494e: call(obj, item, short +0x14a). */
uint32_t RCallWithFlagShort(const RGuest70 *g, uint32_t obj, uint32_t item,
                            uint32_t (*call)(uint32_t obj, uint32_t item, int16_t s));
/* FUN_0008ba86: first(obj, item) then second(). */
void RCallPair2(uint32_t obj, uint32_t item, void (*first)(uint32_t obj, uint32_t item), void (*second)(void));
/* FUN_0006509e: the 64-bit result of getter(obj) goes to the words at +0x144 and +0x148 and call() runs. */
void RStoreWide(const RGuest70 *g, uint32_t obj, uint64_t (*getter)(uint32_t obj), void (*call)(void));
/* FUN_000766b8: call(obj, item, obj + 0x54, obj + 0x72). */
void RCallWithFieldAddrs(uint32_t obj, int16_t item, void (*call)(uint32_t obj, int item, uint32_t a, uint32_t b));
/* FUN_00093ba0: u = name(obj, item); post(word +8, word +4, u, p, 0x802, 0). */
void RPostNamed(const RGuest70 *g, uint32_t obj, uint32_t item, uint32_t p,
                uint32_t (*name)(uint32_t obj, uint32_t item),
                void (*post)(uint32_t a, uint32_t b, uint32_t u, uint32_t p, int k, int z));
/* FUN_0001b992: prep(obj, word +0x20, p, obj + 0x1a0) then returns next(obj, item, p). */
uint32_t RPrepThenNext(const RGuest70 *g, uint32_t obj, uint32_t item, uint32_t p,
                       void (*prep)(uint32_t obj, uint32_t w, uint32_t p, uint32_t f),
                       uint32_t (*next)(uint32_t obj, uint32_t item, uint32_t p));
/* FUN_000a1ed2: init(obj + 0x30, item) and the word at +0x268 becomes obj + 0x30. */
void RInitSubAndLink(const RGuest70 *g, uint32_t obj, uint32_t item, void (*init)(uint32_t f, uint32_t item));
/* FUN_00017ab8: block = 2 << ((short +0x15c - 1) & 31); u = (-2 * block & addr) + block; the word at u - ((u / word
 * +0x100) % block) * (word +0x100), rounded down to 4, goes to the word at addr. */
void RAlignedWordLookup(const RGuest70 *g, uint32_t obj, uint32_t addr);
/* FUN_0005629c: call(short +0xe0, short +0xe2, word +200, word at (word +0xcc) + 0xb0, 9, 0). */
void RCallWithOwnerFields(const RGuest70 *g, uint32_t obj,
                          void (*call)(int a, int b, uint32_t c, uint32_t d, int e, int f));
#endif
