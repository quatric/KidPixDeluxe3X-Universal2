#ifndef RLEAF4_H
#define RLEAF4_H
#include <stdint.h>
#include <stddef.h>
#include "RLeaf3.h"

/* Fourth batch of small engine functions (see RLeaf.h, RLeaf2.h, RLeaf3.h). */

/* FUN_0000ba54: the writer matching RParseFloatTuple: "%2.2f,%2.2f,%u,%2.2f" into at most 28 characters; copies it to
   out when it fits in `cap` and returns its length, else -1 (also for NULL out or cap 0). */
int RFormatFloatTuple(const RFloatTuple *t, void *out, unsigned cap);

/* FUN_00019abe: the wobble step of a tool: with cw == 0 vx += pi * cos(vy / k), vy += pi * sin(vx / k) for k = 8 / n *
   pi; otherwise k = 5 * n and both are moved by sums of four sines and cosines (see the source). Does nothing when the
   velocity is 0. */
void RVelocityWobble(RVelocity *v, int16_t n, int16_t cw);

/* FUN_0001b792: address of a pixel row cell: base, or when stride < 0 the far end (base + (a - b + 1) * stride), plus y
 * * stride + x * 4. */
intptr_t RPixelAddress(intptr_t base, int32_t stride, int16_t a, int16_t b, int16_t x, int16_t y);

/* FUN_0006d92e and FUN_0007007a (the unrolled std::find_if): the first non-NULL object of the list whose id (+4) is
 * `id`; NULL when id is 0. */
typedef struct RIdObj {
    uint32_t pad;
    uint32_t id;
} RIdObj;
RIdObj *RFindById(RIdObj *const *list, size_t count, uint32_t id);

/* FUN_0007007a is the same search as an unrolled std::find_if over a slot range: returns the address of the first slot
 * whose object has `id`, or `end`. */
RIdObj *const *RFindSlotById(RIdObj *const *begin, RIdObj *const *end, uint32_t id);

/* FUN_0007f19c: selects index `i` when 0 <= i < count; returns 0 on success, 1 otherwise. */
int RSelectIndex(int *sel, int16_t i, size_t count);
/* FUN_00081dbc: span = a - b, limited to max (unsigned compare, so a negative span is limited too). FUN_0002c400
 * additionally multiplies it by 1 or 3 (3 when kind != 0x47b7). */
int RSpanLimit(int16_t a, int16_t b, uint16_t max);
int RSpanLimitScaled(int16_t a, int16_t b, uint16_t max, int16_t kind);
/* FUN_00081e98: the rect of entry i (0 <= i <= max) of a table, all zeros otherwise. */
RRect16 RRectFromTable(const RRect16 *table, int16_t i, int16_t max);
/* FUN_00081f7a: '&' (up arrow) calls move(0) and '(' (down arrow) move(1) when enabled; returns 1 when handled. */
int RArrowKey(int16_t enabled, char key, void (*move)(void *ctx, int down), void *ctx);

/* FUN_000663d4: hit test over several parts: 1 when the point is in any of `fixed` (a NULL pointer here never matches);
   else the answer of `slots` (scanned from the last one, NULL entries skipped) unless it is inside extra1 or extra2,
   which also give 1. */
typedef struct RHitGroup {
    const RRect16 *fixed[4];
    const RRect16 *slots[5];
    const RRect16 *extra1, *extra2;
} RHitGroup;
int RHitGroupTest(const RHitGroup *g, const int16_t pt[2]);

/* Message handlers that keep the last tool message and re-post it. Each returns whether it posted; `state` is the short
 * the handler keeps (+0x330 or +0x55c). */
/* FUN_00025748: 0x573 posts, 0x574 stores itself in state and posts. */
int RMsgFlipTool(int16_t *state, int32_t msg);
/* FUN_00053d0c: messages 0x573, 0x574, 0x6a6, 0x6a7 are stored in state and posted. */
int RMsgStoreTool(int16_t *state, int32_t msg);
/* FUN_0006c738: messages 0x640, 0x641, 0x573 are stored in state and posted. */
int RMsgStoreTool2(int16_t *state, int32_t msg);
/* FUN_0005396a: 0x573 and 0x574 post (0x574 stores itself in tool); 0x587, 0x588 (and below 0x589), 0x589, 0x5b6 flip
 * the four flags. */
int RMsgFlags(int16_t *tool, int16_t flags[4], int32_t msg);
#endif
