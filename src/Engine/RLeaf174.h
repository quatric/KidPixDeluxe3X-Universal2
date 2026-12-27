#ifndef RLEAF174_H
#define RLEAF174_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf113.h"

/* Hundred-and-seventy-fourth batch: a slide show floating window load handler and a file catalog info setter. */

/* FUN_001b97a7 (RSlideShowFloatingWindowController windowDidLoad; _canvasRect +56 (x, y, w, h floats),
 * _windowMouseEventHandlerRef +76, _previousButton +80, _nextButton +88): super windowDidLoad; window = msg(self,
 * "window"); setLevel(levelFor(5)); a hidden window is also made excluded from the windows menu, non-opaque with the
 * clear colour, updated, and the cells of the previous / next buttons get the disabled images ("imageNamed:" with 0 for
 * the previous, 1 for the next); then, when the window frame (stret at scratch) is not empty (width and height above
 * 0): an empty canvas rect takes the frame, the window origin is set to (canvas.x + (canvas.w - w) * 0.5, canvas.y +
 * (canvas.h - h) * 0.125) and the event handler ref is cleared. */
void RSlideShowWindowDidLoad(const RGuest70 *g, uint32_t self, uint32_t scratch, RMsg113 msg, RCall8 levelFor,
                             RCall8 frame, RCall8 setOrigin);
/* FUN_00224fe0: a null file object (word self) or a null path (word object + 4) reports 0x2843; stat(path, statBuf)
 * retried while it fails with errnoF() == 4 (any other failure reports lastError()); a directory (mode(statBuf) &
 * 0xf000 == 0x4000) sets errno 0x15 (setErrno) and reports lastError(); a regular file asks ref = refOf(statBuf) and,
 * unless resolve(self, ref) is non-zero (returns without reporting), fills the 0x90-byte catalog record at scratch with
 * get(ref, 0x800, scratch), stores the two words (p2, p3) at scratch + 0x48 / + 0x4c and writes it back with set(ref,
 * 0x800, scratch); a failure of either reports 0x2846. report(code) gets 0 on success. */
void RSetFileCatalogWords(const RGuest70 *g, uint32_t self, uint32_t p2, uint32_t p3, uint32_t scratch,
                          uint32_t statBuf, RCall8 statF, RCall8 errnoF, RCall8 setErrno, RCall8 lastError, RCall8 mode,
                          RCall8 refOf, RCall8 resolve, RCall8 get, RCall8 set, RCall8 report);
#endif
