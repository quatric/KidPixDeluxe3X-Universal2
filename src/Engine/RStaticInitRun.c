#include "RStaticInit.h"

int RStaticInitRun(uint32_t function, int phase, int flag, uint8_t *image, size_t imageSize, uint32_t base)
{
    for (int i = 0; i < RStaticInitCount; i++) {
        if (RStaticInits[i].function != function) continue;
        if (phase != 1 || flag != 0xffff) return 0;
        for (int k = 0; k < RStaticInits[i].count; k++) {
            const RStaticWrite *w = &RStaticWrites[RStaticInits[i].first + k];
            if (w->address < base || (size_t)(w->address - base) + w->width > imageSize) return -1;
            uint8_t *p = image + (w->address - base);
            for (int b = 0; b < w->width; b++)
                p[b] = (uint8_t)(w->value >> (8 * b)); /* little endian, like the x86 build */
        }
        return RStaticInits[i].count;
    }
    return -1;
}
