#ifndef RLEAF144_H
#define RLEAF144_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf113.h"
#include "RLeaf127.h"

/* Hundred-and-forty-fourth batch: the video-capture device list update and the device setters of a video recording
 * window (RVideoRecordingWindowController; flags byte +184, ivar offsets from analysis/objc-KidPix3D.json; the
 * selectors keep the decompiler's RVideoRecordingWindowController_ prefix). */

/* FUN_001a13ff (videoCaptureDeviceListDidUpdateElement:): the video twin of FUN_001a12cf: popup word +104, list +108,
 * device +128; no device sets the one at the index; a disconnected or non-false-attribute device (keyAttr) with the
 * preview shown (content view word +44 = word +56) stops the run (word +100, or finishRecord when bit 3 of the flags is
 * set), stops the preview, shows the placeholder (word +48) and disables the record button (word +68); a connected
 * device whose attribute is false restarts the preview when the session (word +136) is idle. */
void RVideoDeviceListChanged(const RGuest70 *g, uint32_t self, uint32_t note, uint32_t keyIndex, uint32_t keyAttr,
                             RMsg113 msg);
/* FUN_001a16fc (setAudioCaptureDevice:): a different device stops the run or finishes the recording (+ validate), is
 * retained (old released, word +132) and, with a session, gets its input (word +144) reinitialised and the
 * voice-quality compression options (identifier idTok, connection media type mediaTok, class cls) applied to the
 * matching output connection. */
void RSetAudioCaptureDevice(const RGuest70 *g, uint32_t self, uint32_t dev, uint32_t mediaTok, uint32_t idTok,
                            uint32_t cls, RMsg113 msg, RMsg3_127 msg3);
/* FUN_001a191c (setVideoCaptureDevice:): the same for the video device (word +128, input +140), also stopping a shown
 * preview first, with the SD 480 MPEG-4 options; a null device clears the preview box, otherwise the preview is
 * restarted; then validate. */
void RSetVideoCaptureDevice(const RGuest70 *g, uint32_t self, uint32_t dev, uint32_t mediaTok, uint32_t idTok,
                            uint32_t cls, RMsg113 msg, RMsg3_127 msg3);
#endif
