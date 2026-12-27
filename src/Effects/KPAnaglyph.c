#include "KPAnaglyph.h"
#include <math.h>

int KPAnaglyphDifference(const uint8_t *left, size_t leftRow, const uint8_t *right, size_t rightRow, size_t width,
                         size_t height, uint8_t *out, size_t outRow, double threshold)
{
    size_t bytes = width * 4;
    if (!left || !right || !out || bytes > leftRow || bytes > rightRow || bytes > outRow || threshold < 0) return 0;
    for (size_t y = 0; y < height; y++) {
        const uint8_t *l = left + y * leftRow, *r = right + y * rightRow;
        uint8_t *o = out + y * outRow;
        for (size_t x = 0; x < bytes; x += 4) {
            int differs;
            if (threshold == 0)
                differs = l[x + 1] != r[x + 1] || l[x + 2] != r[x + 2] || l[x + 3] != r[x + 3];
            else
                differs = threshold < fabs((double)l[x + 1] - r[x + 1]) / 255.0 ||
                          threshold < fabs((double)l[x + 2] - r[x + 2]) / 255.0 ||
                          threshold < fabs((double)l[x + 3] - r[x + 3]) / 255.0;
            if (differs) {
                o[x] = l[x];
                o[x + 1] = l[x + 1];
                o[x + 2] = l[x + 2];
                o[x + 3] = l[x + 3];
            } else
                o[x] = 0;
        }
    }
    return 1;
}
