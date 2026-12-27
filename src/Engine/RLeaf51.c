#include "RLeaf51.h"
#include <string.h>

void RAppendLinked(RHead51 *h, RNode51 *node)
{
    if (h->head == NULL) {
        h->head = node;
    } else {
        RNode51 *n = h->head;
        while (n->next != NULL)
            n = n->next;
        n->next = node;
    }
    node->next = NULL;
}

static int16_t rd16(const uint8_t *o, size_t off)
{
    int16_t v;
    memcpy(&v, o + off, 2);
    return v;
}
static uint32_t rd32(const uint8_t *o, size_t off)
{
    uint32_t v;
    memcpy(&v, o + off, 4);
    return v;
}

void RMapPointScaled(const uint8_t *blk, int16_t *pt, int16_t (*scale)(int32_t v, uint32_t factor))
{
    if (rd16(blk, 0x56) == 0)
        pt[0] = (int16_t)(pt[0] + rd16(blk, 0x28) - rd16(blk, 0x24));
    else
        pt[0] = (int16_t)(scale((int32_t)pt[0] - rd16(blk, 0x24), rd32(blk, 0x5c)) + rd16(blk, 0x28));
    if (rd16(blk, 0x58) == 0)
        pt[1] = (int16_t)(pt[1] + rd16(blk, 0x2a) - rd16(blk, 0x26));
    else
        pt[1] = (int16_t)(scale((int32_t)pt[1] - rd16(blk, 0x26), rd32(blk, 0x60)) + rd16(blk, 0x2a));
}

static void signExtend(int32_t *v, uint32_t bits)
{
    if (((*v >> ((bits - 1) & 0x1f)) & 1) != 0) *v = (int32_t)(((uint32_t)-1 << (bits & 0x1f)) | (uint32_t)*v);
}

int32_t RReadSignedQuad(int32_t *state, int32_t (*read)(uint32_t bits, int32_t *out), int32_t *q)
{
    int32_t w = 0;
    int32_t r = read(5, &w);
    if (r != 0) return *state;
    static const int order[4] = {0, 2, 1, 3};
    uint32_t bits = (uint32_t)w;
    for (int i = 0; i < 4; i++) {
        r = read(bits, &q[order[i]]);
        if (r == 0) signExtend(&q[order[i]], bits);
        if (*state != 0) return *state;
    }
    *state = 0;
    return 0;
}

int RMarkerSpan(const int16_t *block, int status, uint32_t *spanOut)
{
    if (status == 0) {
        const int16_t *p = block;
        while (*p != -0x27)
            p++;
        do {
            p++;
        } while (*p != -0x28);
        *spanOut = (uint32_t)((const uint8_t *)p - (const uint8_t *)block);
    }
    return status;
}

int32_t RNullErr(uint32_t arg, int32_t *errOut)
{
    *errOut = arg == 0 ? 9 : 0x28d5;
    return *errOut;
}

uint32_t RCallOrErr(const void *obj, uint32_t *errOut, uint32_t (*call)(void))
{
    if (obj == NULL) {
        *errOut = 0x27a7;
        return 0x27a7;
    }
    *errOut = 0;
    return call();
}

int RCallOrErrBool(const void *obj, uint32_t *errOut, uint32_t (*call)(void))
{
    if (obj == NULL) {
        *errOut = 0x27a7;
        return 0;
    }
    return call() != 0;
}
