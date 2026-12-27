#ifndef RLEAF38_H
#define RLEAF38_H
#include <stdint.h>
#include <stddef.h>

/* Thirty-eighth batch: more groups of functions that share one body; the callee is passed in. The vtable-and-base
 * members FUN_00206fa2, FUN_001e72ee, FUN_00206f46, FUN_001f2f4c are covered by RSetVtableThen and the chain drains
 * FUN_001536d6, FUN_000d0bd6, FUN_000b0d96 by RDrainChain. */

/* Event callback: FUN_001b9424, FUN_001b9405, FUN_001b9476, FUN_001b9457: runs cb() when set. */
void RCallIfSet(void (*cb)(void));
/* List splice guard: FUN_001074f6, FUN_00169890, FUN_000d0c0c, FUN_00105584: with the node p4 distinct from p2 and its
 * successor not p2 runs transfer(p2, p4). */
typedef struct RSNode {
    struct RSNode *next;
} RSNode;
void RSpliceGuard(RSNode *p2, RSNode *p4, void (*transfer)(RSNode *p2, RSNode *p4));
/* Unregister every component matching the record {a, b, c, 0, 0}: FUN_0020f7ea, FUN_0020f9ae, FUN_0020f8cc,
 * FUN_0020fa90: loops id = findNext(id, rec) until 0, running unregister(id) for each. */
void RUnregisterAll(uint32_t a, uint32_t b, uint32_t c, uint32_t (*findNext)(uint32_t prev, const uint32_t rec[5]),
                    void (*unregister_)(uint32_t id));
/* Register a component: FUN_0020f9fe, FUN_0020fae0, FUN_0020f83a, FUN_0020f91c: runs clear(a, b, c), then id = reg(rec
 * {a, b, c, 0, 0}, 1, 0, 0, 0) and, for a non-zero id, setDefault(id, 7); returns id. */
uint32_t RRegisterDefault(uint32_t a, uint32_t b, uint32_t c, void (*clear)(uint32_t a, uint32_t b, uint32_t c),
                          uint32_t (*reg)(const uint32_t rec[5], int one, int z1, int z2, int z3),
                          void (*setDefault)(uint32_t id, int mode));
/* Swap-and-release: the old word is read at oldOff of the owner block (the object behind the handle at +0x14) and
 * compared with the stored word at storedOff of the object: FUN_001aa1a8, FUN_001aa114, FUN_001aa15e: when the old
 * value differs from the stored one runs retain(old), apply(owner, new) and release(new), then stores old. (Offsets of
 * the old and stored words differ per member: 0x50 and 0x1c, 0x58 and 0x28, 0x5c and 0x24.) */
void RSwapRetained(uint8_t *obj, const uint8_t *ownerBlock, size_t oldOff, size_t storedOff, void (*retain)(uint32_t h),
                   void (*apply)(uint32_t owner, uint32_t h), void (*release)(uint32_t h));
/* ATSU byte attribute: FUN_001048f2, FUN_0010497a, FUN_00104936: with a non-zero style asks get(style, tag (0x102,
 * 0x100, 0x101), 1, &buf, &len) and returns the byte, else 0. */
uint8_t RGetByteAttr(uint32_t style, int tag,
                     int (*get)(uint32_t style, int tag, int size, uint8_t *buf, uint32_t *len));
/* Clear a pair: FUN_0010154e, FUN_00101518, FUN_001014e2: when the short at +0x38 and the short at condOff are non-zero
 * runs call(word at +0x34) and stores a at +0xc and b at +0xe. */
void RClearPairIf(uint8_t *obj, size_t condOff, int16_t a, int16_t b, void (*call)(uint32_t h));
/* Choose by a global short: FUN_0015fdb8, FUN_0015fd2c, FUN_0015fd00: runs a() when the short is non-zero, else b(). */
void RChooseByShort(int16_t flag, void (*a)(void), void (*b)(void));
/* Two outputs then use: FUN_001726a8, FUN_00175948, FUN_0018e500: zeroes two shorts, runs ask(p, &second, &first,
 * (int)v) and then use(p, first). */
void RTwoOutThenUse(uint32_t p, int16_t v, void (*ask)(uint32_t p, int16_t *second, int16_t *first, int v),
                    void (*use)(uint32_t p, int first));
#endif
