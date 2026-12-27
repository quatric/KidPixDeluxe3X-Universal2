// Brush pads: the 8-bit coverage masks of Data/Tools/Brushes.MHK ('tBMP' resources 1001...1060, 8-bit indexed, the
// pixel value is the coverage 0...255). The engine picks the pad of brush `brushID` for a size index 0...2 as the
// resource brushID + size index (the shell's guess at how the size index is chosen: see KPPadSizeIndex).
#ifndef KPPads_h
#define KPPads_h

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    int width, height;
    const uint8_t *coverage; // width * height bytes, row by row, top down; valid while the archive stays open
} KPPad;

// Opens Brushes.MHK (the path of the file). Returns 0 on success.
int KPPadsOpen(const char *path);
void KPPadsClose(void);
// The pad of a resource id; returns 0 and fills pad, or -1 when there is no such pad or no archive is open.
int KPPadGet(int resourceID, KPPad *pad);
// The pad of a brush at a size index (0 small, 1 medium, 2 large).
int KPPadForBrush(int brushID, int sizeIndex, KPPad *pad);
// The size index the shell uses for a brush size in bitmap pixels.
int KPPadSizeIndex(double brushSize);

#ifdef __cplusplus
}
#endif

#endif
