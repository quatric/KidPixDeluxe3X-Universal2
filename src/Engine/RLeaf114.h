#ifndef RLEAF114_H
#define RLEAF114_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf111.h"

/* Hundred-and-fourteenth batch: a player dealloc chain, a key-modifier loop, a tree-key copy, a scroll-scale recompute
 * and text forwarders. */

/* FUN_001fd4cc, FUN_001fd7b0 (GenericPlayer dealloc): pl = word self + 4: slot 0x9c of pl; pl set: slot 4 of pl; cb =
 * word self + 8 set: slot 4 of cb; superDealloc(self). */
void RDeallocPlayer(const RGuest70 *g, uint32_t self, RVcall75 vc, RCall8 superDealloc);
/* FUN_0009315c: for count shorts from p: local = short; the modifiers = mods(); cb(0, local, scratch, mods) with the
 * short stored at scratch; non-zero: returns 0; all zero: 1. */
int RAllKeysAccepted(const RGuest70 *g, uint32_t p, int16_t count, uint32_t scratch, uint32_t (*mods)(void), RCall8 cb);
/* FUN_001f3708: byte p + 0x20 == 0: the words at node + 0x10 of each tree node from word p + 0x14 until p + 0xc
 * (next(node)) stored at out; else n = count(p + 0x24) and out[k] = k. */
void RCopyKeys(const RGuest70 *g, uint32_t p, uint32_t out, RCall8 next, RCall8 count);
/* FUN_0023c60c: s = (getA(p) - getB(p)) * 0.0009765625; pair = word (node(p) + 0xc); float p + 0x140 = ((float)short p
 * + 0x132 - float pair) / s; float p + 0x144 = ((float)short p + 0x134 - float pair + 4) / s; word p + 0x148 = 0;
 * set(node(p), 2). */
void RRecomputeScrollScale(const RGuest70 *g, uint32_t p, RFloatCall111 getA, RFloatCall111 getB, RCall8 node,
                           RCall8 set);
/* FUN_001d101f, FUN_001d0f60: target = getTarget(word self + 4); send(target, slot, text or "" when null) with slot
 * 0x10 (characters) or 0x14 (parse error). */
void RDeliverText(const RGuest70 *g, uint32_t self, const char *text, uint32_t slot, RCall8 getTarget,
                  void (*send)(uint32_t target, uint32_t slot, const char *text));
#endif
