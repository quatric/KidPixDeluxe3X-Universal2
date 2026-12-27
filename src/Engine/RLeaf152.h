#ifndef RLEAF152_H
#define RLEAF152_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-fifty-second batch: the reference-counted parameter-object invocation shared by two script command
 * thunks. Stack locals are scratch guest addresses. */

/* FUN_00095c30 (target = word (word p2 + 0xc) + 8) and FUN_00095f92 (target = word (word p2 + 0xc) + 0): a guard record
 * at scratch + 0 / + 4 / + 8 chains to the previous word at gAddr (stored at scratch + 12) and becomes the current one;
 * the parameter object o = alloc(12) gets the vtable vt1 and count 1, is registered with reg(word gAddr, scratch + 16
 * [holding o]) when a current guard exists, then takes vt2, word +8 = p3 and count + 1; vcall slot 0x10 of the target
 * (p1, scratch + 20 [holding o], 0); the count is dropped and a zero count calls vcall slot 4 on the object;
 * cleanup(scratch) closes the guard; returns p1. */
uint32_t RInvokeWithParam(const RGuest70 *g, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t targetOff, uint32_t vt1,
                          uint32_t vt2, uint32_t gAddr, uint32_t scratch, RCall8 alloc, RCall8 reg, RVcall75 vcall,
                          RCall8 cleanup);
#endif
