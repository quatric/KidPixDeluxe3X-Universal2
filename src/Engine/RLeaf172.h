#ifndef RLEAF172_H
#define RLEAF172_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf111.h"
#include "RLeaf113.h"
#include "RLeaf151.h"

/* Hundred-and-seventy-second batch: a path animation milestone parser and a font menu control action. */

/* FUN_001dd533 (KPPathAnimationSubParserDelegate parseMilestoneWithElementName:): the name is compared with four
 * constant strings in turn, the compare "isEqualToString:" taking the string index 0..3 as its argument. 0: a scanner
 * is allocated, initWithString: the current string value, scanDouble:, the builder (word self + builderOff, vtable word
 * +0) slot 0x38 gets 0 and the scanner is released; 1: slot 0x3c gets the pair of NSPointFromString(current) (lo, hi);
 * 2: slot 0x40 gets floatValue of the current string; 3: slot 0x44 the same. No match does nothing. */
void RParseMilestone(const RGuest70 *g, uint32_t self, uint32_t builderOff, uint32_t name, RMsg113 msg, RVcall75 vcall,
                     RCallPair151 pointFromString, RDoubleCall111 floatValue);
/* FUN_00118b5e (font menu control hit): ref = op(1 GetControlReference, ctl); count = op(2 count, word ref + 0x28 (0
 * when null)). Part 5: an index (1-based, within count) fetches op(3 item at index - 1, array, i) and, when non-null,
 * stores it in scratch and calls op(4 SetControlData, word ref + 0x14, 0, 'cfst', 4, scratch) and op(5 UpdateControls,
 * word ref, 0). Part 7: creates a 'cmds' event with create(timeF(0), scratch) (0 on success, the event lands at
 * scratch) and fills a 14-byte command record at scratch + 8 (2, 'Chng', 0, 0) plus the key modifiers (op 8) at scratch
 * + 0x20, sets both parameters ('----' / 'hcmd' size 14, 'kmod' / 'magn' size 4: op 9), sends it to the window event
 * target (ops 10, 11, 12) and releases it (op 13). */
typedef uint32_t (*RCreateEvent172)(double time, uint32_t outAddr);
void RFontControlHit(const RGuest70 *g, uint32_t ctl, uint32_t index, int32_t part, uint32_t scratch, RCall8 op,
                     RDoubleCall111 timeF, RCreateEvent172 create);
#endif
