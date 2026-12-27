#ifndef RLEAF219_H
#define RLEAF219_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Two-hundred-and-nineteenth batch: the player virtual query, the two file-system path stores and the capture stop of
 * the video recorder. */

/* FUN_001fd5b8 (GenericPlayer), FUN_001fd89c (SAGenericPlayer): the same body. With player the address of the C++
 * player object and mutexBase the address of (&player->f9.mMutex - 1), the virtual base sub-object is at (word at
 * (vtable - 12) - 0xd) + mutexBase + 0x20 and the function at vtable(sub) + 0x94 is called with it; its result is
 * returned. */
uint32_t RPlayerVirtualQuery(const RGuest70 *g, uint32_t player, uint32_t mutexBase, RCall8 call);
/* FUN_0017a4f4: allocates 0x401 bytes, fills them from CFURLGetFileSystemRepresentation(url, 1, buf, 0x400) and, when
 * that succeeds, stores the buffer address in the map slot found for the name by slotFor(name); on failure frees the
 * buffer. */
void RStoreUrlPath(const RGuest70 *g, uint32_t name, uint32_t url, RCall8 alloc, RCall8 fsRepURL, RCall8 slotFor,
                   RCall8 release);
/* FUN_0017a41a: the CFString variant: nothing for a null string or a zero maximum size; allocates maxSize + 1 bytes
 * (nothrow, nothing when it fails), fills them from CFStringGetFileSystemRepresentation and stores the buffer address
 * in the slot for the name, or frees it when the call fails. */
void RStoreStringPath(const RGuest70 *g, uint32_t name, uint32_t str, RCall8 maxSize, RCall8 alloc, RCall8 fsRepString,
                      RCall8 slotFor, RCall8 release);

typedef struct {
    RCall8 stopRunning;      /* [session stopRunning] */
    RCall8 startRunning;     /* [session startRunning] */
    RCall8 recordToOutput;   /* [output recordToOutputFileURL:nil bufferDestination:2] (output, url, dest) */
    RCall8 runLoopBrief;     /* CFRunLoopRunInMode(default mode, 0.0125, true) */
    RCall8 recordedDuration; /* objc_msgSend_stret(ret, output, recordedDuration) */
    RCall8 setDelegate;      /* [output setDelegate:nil] (output, 0) */
} RCaptureStopOps;
/* FUN_001a2fe0: RVideoRecordingWindowController stop. Sets bit 4 of the flag word at flagsAddr, stops the session, asks
 * the output to stop recording (buffer destination 2), spins the run loop while (flags & 3) == 1, restarts the session,
 * clears bit 4, writes the recorded duration to ret, removes the output's delegate and clears bit 8. Returns ret. */
uint32_t RCaptureStop(const RGuest70 *g, uint32_t flagsAddr, uint32_t session, uint32_t output, uint32_t ret,
                      const RCaptureStopOps *ops);
#endif
