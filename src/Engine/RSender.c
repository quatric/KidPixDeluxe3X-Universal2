#include "RSender.h"
#include <string.h>

void RSenderBuildExtra(RSenderEvent *e, uint32_t source, uint32_t target, uint32_t value, uint16_t code, uint32_t extra)
{
    memset(e, 0, sizeof *e);
    e->what = 0xffff;
    e->target = target;
    e->targetCopy = target;
    e->source = source;
    e->value = value;
    e->code = code;
    e->extra = extra;
}

void RSenderBuild(RSenderEvent *e, uint32_t source, uint32_t target, uint32_t value, uint16_t code)
{
    RSenderBuildExtra(e, source, target, value, code, 0);
}
