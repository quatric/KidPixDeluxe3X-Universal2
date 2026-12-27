#ifndef RLEAF176_H
#define RLEAF176_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-seventy-sixth batch: the main display size reporter. */

/* FUN_0021993c: with osVersion() below 4 the main device handle (getMainDevice) is followed (rec = word handle): depth
 * = ushort at (word (word rec + 0x16)) + 0x20 (the pixel map's pixel size, through two pointers), width = (short rec +
 * 0x28) - (short rec + 0x24), height = (short rec + 0x26) - (short rec + 0x22), all 16 bits; otherwise the main display
 * bounds are written by bounds(scratch) (floats x, y, w, h at scratch), the width and height are rounded to nearest
 * (ties to even) and the depth is bitsPerPixel(). Then report(gAddr, depth & 0xffff, width & 0xffff, height & 0xffff)
 * is called (the callback stored in the object at *gAddr). */
void RReportMainDisplay(const RGuest70 *g, uint32_t gAddr, uint32_t scratch, RCall8 osVersion, RCall8 getMainDevice,
                        RCall8 bounds, RCall8 bitsPerPixel, RCall8 report);
#endif
