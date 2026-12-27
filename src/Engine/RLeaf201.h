#ifndef RLEAF201_H
#define RLEAF201_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf113.h"

/* Two-hundred-and-first batch: a progress indicator initialiser and the edit key-filter installer. */

/* FUN_001c2006 (RProgressIndicator initWithFrame:): after the NSView super init (obj, 0 when it fails) the bundle of
 * the object's class is asked for the image resource path; with no path word +0x54 = 0. Otherwise the image is
 * allocated, initialised from the path and named, word +0x54 = image, and when it exists setFrameSize: is sent with the
 * image size, word +0x58 = width, +0x5c = height (bit patterns of floats from size()) and word +0x64 = (int)(width /
 * height) as floats. */
uint32_t RProgressIndicatorInit(const RGuest70 *g, uint32_t obj, uint32_t bundleCls, uint32_t imageCls,
                                uint32_t resName, RMsg113 msg, void (*size)(uint32_t img, uint32_t *w, uint32_t *h));
/* FUN_001549ea: asserts the control and the filter proc (RAssertFail127-style reports through fail(line, expr)), stores
 * the 0x1c-byte record (control, flags short, filter, word (b8 << 8 | b4), p5, p9, p10) at rec as control property
 * 0x454b4663/0x454b4669, a non-empty (count > 0) user data pointer as 0x454b4664 and installs the event handler fn (6
 * events) on the control's event target. */
void RInstallEditKeyFilter(const RGuest70 *g, uint32_t control, uint16_t flags, uint32_t filter, uint8_t b4,
                           uint32_t p5, uint32_t userData, int32_t userCount, uint8_t b8, uint32_t p9, uint32_t p10,
                           uint32_t rec, uint32_t handlerFn, uint32_t eventSpec, RCall8 setProp, RCall8 getTarget,
                           RCall8 install, void (*fail)(uint32_t line, const char *expr));
#endif
