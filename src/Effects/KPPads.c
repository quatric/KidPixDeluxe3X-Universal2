#include "KPPads.h"
#include "../MHK/MHK.h"

static MHKArchive *gArchive;

int KPPadsOpen(const char *path)
{
    KPPadsClose();
    gArchive = MHKArchiveOpen(path);
    return gArchive ? 0 : -1;
}

void KPPadsClose(void)
{
    if (gArchive) MHKArchiveClose(gArchive);
    gArchive = NULL;
}

int KPPadGet(int resourceID, KPPad *pad)
{
    if (!gArchive || resourceID < 0 || resourceID > 0xffff) return -1;
    size_t length;
    const uint8_t *d = MHKArchiveResourceData(gArchive, MHK_TYPE('t', 'B', 'M', 'P'), (uint16_t)resourceID, &length);
    if (!d || length < 8) return -1;
    int w = (d[0] << 8) | d[1], h = (d[2] << 8) | d[3], rowBytes = (d[4] << 8) | d[5], format = (d[6] << 8) | d[7];
    if (format != 2 || rowBytes != w || w <= 0 || h <= 0 || length < (size_t)8 + (size_t)w * (size_t)h)
        return -1; // pads are 8-bit indexed without packing, rows as wide as the bitmap
    pad->width = w;
    pad->height = h;
    pad->coverage = d + 8;
    return 0;
}

int KPPadForBrush(int brushID, int sizeIndex, KPPad *pad)
{
    return KPPadGet(brushID + (sizeIndex < 0 ? 0 : sizeIndex > 2 ? 2 : sizeIndex), pad);
}

int KPPadSizeIndex(double brushSize)
{
    return brushSize < 16 ? 0 : brushSize < 25 ? 1 : 2; // the tray's sizes 8, 18 and 32 (KPSizeScaled's steps)
}
