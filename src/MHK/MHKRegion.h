// The cut shapes of Data/Tools/CutRgns.MHK ('MRGN' 13004 to 13013, the [CutPanel] of KPD3.cfg): 'rgnR', two zero words,
// the width and height (words at bytes 8 and 10), two more words (not read), the number of rows (byte 16), a zero word,
// then from byte 20 big endian (x, y) points: a run of edge points sorted by y, in which each row lists the x of its
// outline crossings, then a run sorted by x listing the y of the column crossings. The two kinds of crossing are filled
// between pairs (rows and columns that have them); 13004 and 13005 have no points and are the full rectangle.
#ifndef MHKRegion_h
#define MHKRegion_h

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Returns width * height bytes, 255 inside the shape and 0 outside, row 0 at the top (free it), or NULL for data that
// is not a region.
uint8_t *MHKRegionMask(const uint8_t *data, size_t length, int *width, int *height);

#ifdef __cplusplus
}
#endif

#endif
