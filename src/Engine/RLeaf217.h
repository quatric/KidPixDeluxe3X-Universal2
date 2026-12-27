#ifndef RLEAF217_H
#define RLEAF217_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Two-hundred-and-seventeenth batch: the menu key-spec modifier parser and the fit-rectangle transform builder. */

/* FUN_00240af8: parses the key specification text at buf (len bytes) into modifier flags: '+' 0x400, '!' 0x200, '?'
 * 0x800, '^' 0x100; the text "key" hands the rest to parseKey(buf + i, len - i, flagsAddr) which returns the bytes it
 * used (flagsAddr, a guest word, then holds the flag word); any other character becomes the low byte of the flags.
 * *idxOut ends as the number of bytes read. Returns the flags. */
uint32_t RParseKeySpec(const RGuest70 *g, uint32_t buf, int16_t len, uint32_t idxOut, uint32_t flagsAddr,
                       RCall8 parseKey);
/* FUN_0020c48c: the 6-float matrix at word(self + 4) is reset to identityAddr's 6 floats, scaled by (refWidth /
 * rectWidth, refHeight / rectHeight) of the rectangles at refRect and rect (x, y, w, h floats; sizes standardized),
 * translated by (-midX, -midY) of rect and, when flip is set, scaled by (1, -1) and translated by (0, -rectHeight).
 * Float arithmetic follows CGAffineTransformScale / Translate. */
void RBuildFitTransform(const RGuest70 *g, uint32_t self, uint32_t rect, uint32_t refRect, uint32_t identityAddr,
                        uint8_t flip);
#endif
