#include <string.h>
#include "RStampSets.h"

void RStampSetsInit(RStampSets *s)
{
    memset(s, 0, sizeof *s);
    for (int i = 0; i < RSTAMP_MAX_SETS; i++)
        s->selection[i] = -1;
}

int RStampSetsAdd(RStampSets *s, int size)
{
    if (s->count >= RSTAMP_MAX_SETS || size < 0) return -1;
    s->size[s->count] = size;
    return s->count++;
}

int RStampSetsShow(RStampSets *s, int set)
{
    if (set < 0 || set >= s->count) return -1;
    s->current = set;
    return s->selection[set];
}

int RStampSetsSelect(RStampSets *s, int index)
{
    if (s->count == 0 || index < 0 || index >= s->size[s->current]) return -1;
    return s->selection[s->current] = index;
}

int RStampSetsNext(RStampSets *s)
{
    if (s->count == 0) return -1;
    int cur = s->selection[s->current];
    if (cur < 0 || cur + 1 >= s->size[s->current]) return cur;
    return s->selection[s->current] = cur + 1;
}
