#ifndef RLEAF202_H
#define RLEAF202_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf113.h"

/* Two-hundred-and-second batch: a path animation parser end-element dispatch and a polyline draw. */

/* FUN_001dd318 (KPPathAnimationSubParserDelegate parser:didEndElement:): when the top element name equals sTop, an
 * element equal to sC calls builder slot 0xd, one equal to sTop calls slot 0x13, anything else sends
 * parseMilestoneWithElementName:; otherwise an element equal to sA calls slot 0x14 and one equal to sB slot 0x15 with
 * the boolValue of currentStringValue. call(slotIndex, self, arg) stands for the tail call through the builder's table.
 */
void RPathAnimEndElement(uint32_t self, uint32_t element, uint32_t sTop, uint32_t sA, uint32_t sB, uint32_t sC,
                         RMsg113 msg, void (*call)(uint32_t slot, uint32_t self, uint32_t arg));
/* FUN_00134580: draws the polyline of the stroke at self + 0x120 (points are packed short x | short y << 16 from
 * getPt(base, i)) relative to the origin (short word +0x6c, high short of word +0x70) into ctx with moveTo/lineTo
 * (float x = px - ox, y = oy - py). Short at flagOff != 0: only the last two points (count - 2, count - 1, count =
 * short at cntOff) are drawn, the rectangle at self + 0x108 is set to the second to last point (x at +0x108/+0x10c, y
 * at +0x10a/+0x10e) and fix() runs; otherwise every point is drawn and the 8 bytes at rectOff are copied to self +
 * 0x108. */
void RDrawStrokePolyline(const RGuest70 *g, uint32_t self, uint32_t ctx, uint32_t flagOff, uint32_t cntOff,
                         uint32_t rectOff, uint32_t (*getPt)(uint32_t base, int32_t idx),
                         void (*moveTo)(uint32_t ctx, float x, float y), void (*lineTo)(uint32_t ctx, float x, float y),
                         void (*fix)(void));
#endif
