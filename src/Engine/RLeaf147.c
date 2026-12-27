#include "RLeaf147.h"

void RScaleRecordsShift(const RGuest70 *g, uint32_t p, uint32_t a, uint32_t b, uint32_t shift, RDouble2_118 get,
                        RApply146 apply)
{
    uint32_t cur = p + 4, end = cur + g->rd32(p) * 12, unit = 1u << shift;
    float f = (float)get(a, b);
    for (; cur != end; cur += 12) {
        uint32_t n = g->rd32(cur), s = g->rd32(cur + 8), m = g->rd32(cur + 4) >> shift;
        if (m != 0 && s != 0) {
            uint32_t t = s + m * unit;
            for (uint32_t k = 0; k < n; k++) {
                apply(s, t, n, f);
                t += unit;
                s += unit;
            }
        }
    }
}
