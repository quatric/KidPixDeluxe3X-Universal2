#ifndef RLEAF70_H
#define RLEAF70_H
#include <stdint.h>
#include <stddef.h>

/* Seventieth batch: hand-ported guarded guest-pointer chains. Guest objects are 32-bit addresses read and written
 * through a RGuest70 accessor (a flat guest memory in the tests); callees are passed in. */
typedef struct RGuest70 {
    uint32_t (*rd32)(uint32_t a);
    int16_t (*rd16)(uint32_t a);
    void (*wr32)(uint32_t a, uint32_t v);
    void (*wr16)(uint32_t a, int16_t v);
    void (*wr8)(uint32_t a, uint8_t v);
} RGuest70;

/* FUN_00034e50: call() when the word at +0xa0 is set and the short at that object + 0x146 is non-zero. FUN_00034e76:
 * the same with the signed word at +0x168 below 0x1c. */
void RCallIfOwnerShort(const RGuest70 *g, uint32_t obj, void (*call)(void));
void RCallIfOwnerSmall(const RGuest70 *g, uint32_t obj, void (*call)(void));
/* FUN_00054a88: call() when the word at +200 is set and that object's word at +0xd4 is obj. */
void RCallIfBackLink(const RGuest70 *g, uint32_t obj, void (*call)(void));
/* FUN_00054d52: when the word at +200 is set call1(obj) and call2() run. */
void RCallPairIfWord(const RGuest70 *g, uint32_t obj, void (*call1)(uint32_t obj), void (*call2)(void));
/* FUN_0007628a: call() when the short at (word +200) + 0x1a is non-zero. */
void RCallIfInnerShort(const RGuest70 *g, uint32_t obj, void (*call)(void));
/* FUN_000882ba: with the short at +0x11a set the short at (word +0x8c) + 0x72 becomes 1 and a non-zero short at +0xbc
 * is passed to call; returns 1. */
int RMarkAndCall(const RGuest70 *g, uint32_t obj, void (*call)(int16_t v));
/* FUN_00062f3e: base(obj), then a non-zero word at +0x144 goes to release(word +100, it) and is cleared. */
void RBaseThenRelease(const RGuest70 *g, uint32_t obj, void (*base)(uint32_t obj),
                      void (*release)(uint32_t a, uint32_t b));
/* FUN_000692b4: base(obj), then with the word at +0xfc and its +0x48 set the word at (that +0xff88) + 0x68 copies the
 * word at (word +0x7c) + 0x68. */
void RBaseThenCopyWord(const RGuest70 *g, uint32_t obj, void (*base)(uint32_t obj));
/* FUN_00065e12 (flag 1), FUN_000692ec (flag 0): with the word at +0xfc, its +0x48, the short at +0x14a and the target
 * at (+0x48) + 0xff88 all set call(target, flag, short at (word +0x7c) + 0x38) runs. */
void RCallIfChain(const RGuest70 *g, uint32_t obj, int flag, void (*call)(uint32_t target, int flag, int s));
/* FUN_0006c4d8: with pv and *pv set call(*pv, 0, short at (*pw) + 0x38) runs and *pw takes *pv. */
void RSwapIfSet(const RGuest70 *g, uint32_t pv, uint32_t pw, void (*call)(uint32_t v, int z, int s));
/* FUN_000a5992: with item set and its short at +0x3c zero call(item, a, b, c) runs and the short at +6 becomes 1. */
void RCallIfFresh(const RGuest70 *g, uint32_t item, uint32_t a, uint32_t b, uint32_t c,
                  void (*call)(uint32_t item, uint32_t a, uint32_t b, uint32_t c));
/* FUN_000a60f0: with item set its short +0x22 is cleared, call(word +0x4c) runs, the short +0x1e is cleared and the
 * word at (word +0x10) + 0x48 becomes 99999999 when that object exists. */
void RResetItem(const RGuest70 *g, uint32_t item, void (*call)(uint32_t w));
/* FUN_000a120a: with the object at (word (word +200) + 0x60) set its short +0x1a becomes 1 and the word at (its word
 * +0x20) + 0x48 becomes 999999 when present; then the short at +0x58 and the byte at +0x70 become 1 and call() runs. */
void RFlagAndCall(const RGuest70 *g, uint32_t obj, void (*call)(void));
/* FUN_00101436: with the word at +0x34 set r = a(word) unless b() is non-zero, which gives 0. FUN_0010146a: the same
 * with bit 3 of the result. */
uint32_t RQueryUnless(const RGuest70 *g, uint32_t obj, uint32_t (*a)(uint32_t w), int (*b)(void), int bit3);
/* FUN_0015ff1c: stores v in the short at (word +0x200) + 0x96 when present; FUN_0015ff38: in the short at (word +0x204)
 * + 4. */
void RStoreInner96(const RGuest70 *g, uint32_t obj, int16_t v);
void RStoreInner4(const RGuest70 *g, uint32_t obj, int16_t v);
/* FUN_00111146: call2(obj, 0, 0, 0, 0, 1) runs when probe(word +0xffa0, item) is 0. */
void RProbeThenCall(const RGuest70 *g, uint32_t obj, uint32_t item, int (*probe)(uint32_t w, uint32_t item),
                    void (*call2)(uint32_t obj, int a, int b, int c, int d, int e));
#endif
