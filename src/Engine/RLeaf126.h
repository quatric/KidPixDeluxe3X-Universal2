#ifndef RLEAF126_H
#define RLEAF126_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf113.h"

/* Hundred-and-twenty-sixth batch: Objective-C controller helpers with the message send passed in as RMsg113; ivar
 * offsets come from analysis/objc-KidPix3D.json. */

/* FUN_001b9511 (RSlideShowFloatingWindowController setInputOptions:): the shorts of options[keyW] and options[keyH]
 * must both be above 0 (as floats): canvas rect (floats at +56 x, +60 y, +64 width, +68 height) takes width, height,
 * then x from keyX and y from keyY; word +52 = the word at the bytes of options[keyRef]. */
void RSetCanvasFromOptions(const RGuest70 *g, uint32_t self, uint32_t options, uint32_t keyW, uint32_t keyH,
                           uint32_t keyX, uint32_t keyY, uint32_t keyRef, RMsg113 msg);
/* FUN_001a12cf (RVideoRecordingWindowController audioCaptureDeviceListDidUpdateElement:): index = options
 * userInfo[keyIndex] (unsigned) equal to the selected item of the popup (word +112) acts: no device (word +132):
 * setAudioCaptureDevice(list (word +116) deviceAtIndex); a connected device whose attribute keyAttr is false returns;
 * otherwise byte +184 & 8 clear: stopRun on word +100, else finishRecord. */
void RAudioDeviceListChanged(const RGuest70 *g, uint32_t self, uint32_t note, uint32_t keyIndex, uint32_t keyAttr,
                             RMsg113 msg);
/* FUN_001a7981 (RYouTubePublishWindowController signInSheetDidEnd:): flag bit 0 of word +152 set around orderOut;
 * return 0 with a username goes on to the pending error (word +140); return 1 without a pending error sets the user
 * label (word +52) to the username and validates; a pending error is presented, released and cleared; any other path
 * finishes the window with the code (the argument is not shown by the decompiler: the return code is assumed). */
void RSignInSheetEnded(const RGuest70 *g, uint32_t self, uint32_t sheet, int32_t returnCode, uint32_t global,
                       RMsg113 msg);
/* FUN_001c5205 (KPArchiveCompositeChunk enumerateChunks:): with a callback: for each key of the allKeys of the
 * dictionary (word +4): the chunk = objectForKey; none returns fail(3, 0); else byte at scratch = 0, cb(chunk, type,
 * identifier, scratch); a set byte stops with 0. */
uint32_t REnumerateComposite(const RGuest70 *g, uint32_t self, uint32_t scratch, RCall8 cb, RCall8 fail, RMsg113 msg);
#endif
