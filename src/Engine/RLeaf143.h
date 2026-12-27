#ifndef RLEAF143_H
#define RLEAF143_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf113.h"
#include "RLeaf127.h"

/* Hundred-and-forty-third batch: the recording-started flag and the count-down-ended start of a video recording window
 * (RVideoRecordingWindowController; flags word +184, ivar offsets from analysis/objc-KidPix3D.json). */

/* FUN_001a0df8 (captureOutput:didStartRecordingToOutputFileAtURL:forConnections:): bit 0 of word self + 184 is set. */
void RRecordingStarted(const RGuest70 *g, uint32_t self);
/* FUN_001a31ad (countDownDidEnd:): when the session (word +136) is not running bit 3 of the flags is cleared; else the
 * output (word +148) gets the delegate self, bits 0 and 1 are cleared, it records to the movie URL (word +164, buffer
 * 1), the record button (word +68) takes the stop image (word +76) and is enabled and made first responder of the
 * window, the double now() is stored at +152 / +156, the time label (word +96) is zeroed through the
 * setTimeInterval:forTextField: selector, the update timer is installed with selector timerSel and bit 3 is set. */
void RCountDownEnded(const RGuest70 *g, uint32_t self, uint32_t timerSel, uint32_t nowLo, uint32_t nowHi, RMsg113 msg,
                     RMsg3_127 msg3);
#endif
