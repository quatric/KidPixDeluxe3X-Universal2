#ifndef RLEAF179_H
#define RLEAF179_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf113.h"
#include "RLeaf118.h"
#include "RLeaf178.h"

/* Hundred-and-seventy-ninth batch: two more debug printers, a float property read with a slot-0x4c fallback and a time
 * text field setter. */

/* FUN_001dccc8: text (when non-null), "{width = ", the width, ", color = {", color(out, p1 + 24), "}" and a line end
 * when text was given. */
void RPrintColorBox(uint32_t p1, uint32_t out, const char *text, uint32_t width, RPuts178 puts, RPutNum178 putNum,
                    RCall8 color, RCall8 endl);
/* FUN_001da8aa: text, "Remove Object Action: ", dump(p1, out, 0), ", object identifier = " and the identifier only when
 * hasId (byte p1 + 10), ", depth = " and the depth, then a line end when text was given. */
void RPrintRemoveAction(uint32_t p1, uint32_t out, const char *text, int hasId, uint32_t identifier, uint32_t depth,
                        RPuts178 puts, RPutNum178 putNum, RCall8 dump, RCall8 endl);
/* FUN_001f0694: mode 3 hands over to slot 0x4c of the object (self, p2, 3, p4, out) and returns its result; any other
 * mode stores (float)lookup(conv(self, mode, p4), p2) at out and returns 0. */
uint32_t RReadFloatProperty(const RGuest70 *g, uint32_t self, uint32_t p2, int32_t mode, uint32_t p4, uint32_t out,
                            RVcall75 vcall, RCall8 conv, RDouble2_118 lookup);
/* FUN_001a30d8 (RVideoRecordingWindowController setTimeInterval:forTextField:): a fresh date components object gets
 * setSecond: floor(interval); the current calendar's dateFromComponents: result, when non-nil, becomes the text field's
 * object value; the components are released. */
void RSetTimeIntervalField(uint32_t field, double interval, RMsg113 msg);
#endif
