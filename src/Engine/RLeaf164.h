#ifndef RLEAF164_H
#define RLEAF164_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-sixty-fourth batch: a custom window destructor, a control's label width, and a counted stream read. Stack
 * locals are scratch guest addresses. */

/* FUN_00023db0 (CustomWindow): vtables vt0 / vt4 at +0 / +4; a notify handle (word +0x34) is removed with
 * removeNotify(handle, scratch [0, 2 stored at scratch + 0 / + 4]) and cleared; word +0x28 is freed with freeObj and
 * cleared; the timer (word +0x2c) is removed and word +0x2c / +0x30 cleared; the region (word +0x20) is disposed and
 * cleared; base(p), delete(p). */
void RDestroyCustomWindow(const RGuest70 *g, uint32_t p, uint32_t vt0, uint32_t vt4, uint32_t scratch,
                          RCall8 removeNotify, RCall8 freeObj, RCall8 removeTimer, RCall8 disposeRgn, RCall8 base,
                          RCall8 deleteP);
/* FUN_0001e858: 0 without the label word +0x1c; else with the port saved around (save(), restore()): bounds(word +0x10,
 * scratch) gives the control rectangle (left at +2, right at +6), layout(p), themeDims(label, 200, 1, 0, scratch + 8,
 * scratch + 12) fills the point (width short at +10); a zero status returns width - right + 32 + left, else 0. */
int32_t RLabelExtraWidth(const RGuest70 *g, uint32_t p, uint32_t scratch, RCall8 save, RCall8 restore, RCall8 bounds,
                         RCall8 layout, RCall8 themeDims);
/* FUN_001e6100: no stream (word p1 + 0xa8) calls fail(0xffffff8e) and returns; else check() is run, byte p1 + 0xbc
 * cleared, vcall slot 0x10 on the stream with (p1 + 4, p2, p3, p4); a second check() true zeroes word p2; the double at
 * p1 + 4 grows by the unsigned word p2; returns 0xffffffd9 when it is zero, else 0. */
uint32_t RCountedStreamRead(const RGuest70 *g, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4, RCall8 check,
                            RVcall75 vcall, RCall8 fail);
#endif
