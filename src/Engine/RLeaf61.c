#include "RLeaf61.h"
#include <string.h>

uint8_t *RInsertShortAt(RVec61 *v, uint8_t *pos, const uint16_t *item,
                        void (*grow)(RVec61 *v, uint8_t *pos, const uint16_t *item))
{
    uint8_t *begin = v->begin;
    if (v->end == v->cap || v->end != pos) {
        grow(v, pos, item);
    } else {
        if (pos != NULL) memcpy(pos, item, 2);
        v->end += 2;
    }
    return begin + (((size_t)(pos - begin)) & ~(size_t)1);
}

void RGridReplace(int32_t *cells, uint16_t w, uint16_t h, int32_t v, int32_t match, int onlyMatch)
{
    for (uint16_t y = 0; y < h; y++)
        for (uint16_t x = 0; x < w; x++, cells++)
            if (!onlyMatch || *cells == match) *cells = v;
}

uint32_t RPointInRectOrHandle(const uint8_t *obj, const int16_t *pt, uint32_t (*call)(uint32_t h, const int16_t *pt))
{
    uint32_t h;
    int16_t l, t, r, b;
    memcpy(&h, obj + 0x14c, 4);
    if (h != 0) return call(h, pt);
    memcpy(&l, obj + 0x150, 2);
    memcpy(&t, obj + 0x152, 2);
    memcpy(&r, obj + 0x154, 2);
    memcpy(&b, obj + 0x156, 2);
    if (pt[0] < l || r <= pt[0] || pt[1] < t) return 0;
    return (uint16_t)(pt[1] < b);
}

int RKeyToPost(int key, void (*post)(uint32_t msg))
{
    if (key == '\r')
        post(0x4a40);
    else if (key == 0x1b)
        post(0x4a3f);
    return 1;
}

uint32_t RBoundedCall(int idx, int count, uint32_t (*call)(void))
{
    if (idx >= 0 && idx < count) return call();
    return 0;
}
