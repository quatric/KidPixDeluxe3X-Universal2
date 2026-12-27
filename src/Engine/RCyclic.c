#include "RCyclic.h"

void RCyclicInit(RCyclic *c)
{
    c->frame = 1;
    c->set = -1;
    c->last = 0;
    c->setId = 0;
    c->loadedId = 0;
}

int RSetIndexOf(const short ids[14], short id)
{
    if (id == 0) return -1;
    for (int i = 0; i < 14; i++)
        if (ids[i] == id) return i;
    return -1;
}

void RCyclicChooseSet(RCyclic *c, const short ids[14])
{
    c->set = (short)RSetIndexOf(ids, c->setId);
}

short RCyclicBitmapId(RCyclic *c, short base)
{
    c->loadedId = (short)(base + c->last);
    return c->loadedId;
}

void RCyclicRemember(RCyclic *c)
{
    if (c->loadedId != 0) c->last = c->loadedId;
}

void RCyclicAfterStamp(RCyclic *c, short count, RRandomPool *rng)
{
    c->frame = (short)RRandomRange(rng, 1, count - 1);
}

void RCyclicSize(unsigned short wBE, unsigned short hBE, float sx, float sy, float out[2])
{
    out[0] = (float)(unsigned short)(wBE << 8 | wBE >> 8) * sx;
    out[1] = (float)(unsigned short)(hBE << 8 | hBE >> 8) * sy;
}
