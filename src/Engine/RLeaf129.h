#ifndef RLEAF129_H
#define RLEAF129_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf113.h"
#include "RLeaf127.h"

/* Hundred-and-twenty-ninth batch: a rounded-rectangle path and an upload progress update. */

typedef void (*RArc129)(uint32_t path, float cx, float cy, float radius, float startAngle, float endAngle);
typedef void (*RSetDouble129)(uint32_t obj, double v);

/* FUN_001b2adf (NSBezierPath bezierPathWithRoundedRect:radius:): r = fmin(radius, fmin(width, height) * 0.5); path =
 * [self bezierPath]; four arcs of radius r about the corners (inset by r) from 180 to 270, 270 to 360, 0 to 90 and 90
 * to 180 degrees; closePath; returns the path. */
uint32_t RRoundedRectPath(uint32_t self, float x, float y, float w, float h, float radius, RArc129 arc, RMsg113 msg);
/* FUN_001a73a5 (RYouTubePublishWindowController ... hasDeliveredByteCount:ofTotalByteCount:): the progress indicator
 * (word +88) becomes determinate with max = total and value = delivered (unsigned 64-bit to double); at completion the
 * status label (word +92) takes the localized "publishing" string (when non-nil), the indicator turns indeterminate and
 * starts animating (the sender argument is not shown by the decompiler: self assumed). */
void RUploadProgress(const RGuest70 *g, uint32_t self, uint64_t delivered, uint64_t total, uint32_t bundleClass,
                     uint32_t keyPublishing, uint32_t emptyString, RSetDouble129 setMax, RSetDouble129 setValue,
                     RMsg113 msg, RMsg3_127 msg3);
#endif
