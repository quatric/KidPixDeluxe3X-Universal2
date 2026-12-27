#include "RLeaf48.h"
#include <string.h>

static uint32_t rd32(const uint8_t *o, size_t off)
{
    uint32_t v;
    memcpy(&v, o + off, 4);
    return v;
}

void RAddDoubleAt8(uint8_t *obj, double d)
{
    double v;
    memcpy(&v, obj + 8, 8);
    v = d + v;
    memcpy(obj + 8, &v, 8);
}

uint32_t RMaxWordOrField(const uint8_t *obj)
{
    uint32_t u1 = rd32(obj, 0x1c);
    uint32_t u2 = u1 != 0 ? u1 : rd32(obj, 0x18);
    if (u2 < u1) u2 = rd32(obj, 0x18);
    return u2;
}

void RSetRetained6c(uint8_t *obj, uint32_t h, void (*release)(uint32_t h, int v), void (*retain)(uint32_t h, int v))
{
    uint32_t old = rd32(obj, 0x6c);
    if (old != 0) release(old, 0);
    memcpy(obj + 0x6c, &h, 4);
    if (h != 0) retain(h, 1);
}

int32_t RStoreErr(int32_t *errOut, int32_t v)
{
    *errOut = v;
    return v;
}

uint32_t RGuardedAdd(uint32_t handle, const uint32_t *p, void (*add)(uint32_t h, uint32_t w))
{
    if (handle == 0 || *p == 0) return 0x284e;
    add(handle, *p);
    return 0;
}

void RClearFlag16c(uint8_t *obj, void (*first)(void), void (*second)(void))
{
    if (obj[0x16c] != 0) {
        obj[0x16c] = 0;
        first();
        second();
    }
}

uint32_t RComposeWith(uint32_t p, uint32_t (*first)(void), uint32_t (*second)(uint32_t v, uint32_t p))
{
    return second(first(), p);
}

RChain48 *RLastAfter(RChain48 *node)
{
    RChain48 *n = node->next;
    if (n == NULL) return NULL;
    while (n->next != NULL)
        n = n->next;
    return n;
}

int RStepFourBytes(uint8_t *b, int withAlpha, int (*step)(int one, uint8_t *byte))
{
    b[3] = 0xff;
    if (step(1, b) == 0 && step(1, b + 1) == 0 && step(1, b + 2) == 0) {
        if (withAlpha == 0) return 0;
        return step(1, b + 3) != 0;
    }
    return 1;
}
