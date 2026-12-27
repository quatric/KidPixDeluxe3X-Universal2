#ifndef RLEAF170_H
#define RLEAF170_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf113.h"

/* Hundred-and-seventieth batch: a pop-up cell draw that clips image-only items and a lazily loaded category dictionary.
 */

/* FUN_001bc8fa (RFontPopUpButtonCell drawImageWithFrame:inView:): item = msg(self, "menuItem"); image = msg(item,
 * "image"); title = msg(msg(self, "menuItem"), "title"); an item with an image and an empty title (msg(title, "length")
 * == 0) saves the graphics state, fetches inView's bounds (stret(scratch, inView); floats x, y, w, h), clips (x, y
 * + 3.0, w, h - 7.0) with clip(xBits, yBits, wBits, hBits), calls super(self, x, y, w, h, inView) with the frame floats
 * (bit patterns f[0..3]) and restores; otherwise only the super draw runs. */
void RPopUpCellDrawImage(const RGuest70 *g, uint32_t self, const uint32_t f[4], uint32_t inView, uint32_t scratch,
                         RMsg113 msg, RCall8 stret, RCall8 clip, RCall8 superDraw);
/* FUN_000de218: returns the dictionary word at self + fieldOff (the Ghidra listing reads it through a section-relative
 * offset); when null, load(&plist) fetches the "StampsCategories.plist" dictionary, which is copied with copyDict(dict)
 * into the field; a missing or failed load leaves emptyDict() in the field. */
uint32_t RLoadStampCategories(const RGuest70 *g, uint32_t self, uint32_t fieldOff, RCall8 load, RCall8 copyDict,
                              RCall8 emptyDict);
#endif
