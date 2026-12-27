#include "RLeaf35.h"
#include <string.h>

void RSetVtableThunk(void **dst, const void *vtable)
{
    *dst = (void *)vtable;
}

void RSetVtableThen(void **dst, const void *vtable, void (*base)(void))
{
    *dst = (void *)vtable;
    base();
}

void RVecEraseAll(RVecSE *v, void (*erase)(uint8_t **, uint8_t **, const void *), const void *tag)
{
    uint8_t *begin = v->begin, *end = v->end;
    erase(&end, &begin, tag);
    v->end = v->begin;
}

void RPostCommandRec(void *obj, uint32_t code, int16_t (*get)(void *), void (*post)(void *, const uint8_t[12]))
{
    uint8_t rec[12] = {0};
    int16_t val = get(obj);
    memcpy(rec, &code, 4);
    memcpy(rec + 4, &val, 2);
    post(obj, rec);
}

uint8_t *RSkipRangeBy(uint8_t *first, uint8_t *last, size_t stride, char (*next)(uint8_t **, uint8_t **))
{
    while (next(&first, &last) != 0)
        first += stride;
    return first;
}

uint8_t *RInsertAt4(RVec3 *v, uint8_t *pos, const uint32_t *item,
                    void (*insertGeneric)(RVec3 *, uint8_t *, const uint32_t *))
{
    uint8_t *oldBegin = v->begin;
    if (v->end == v->cap || v->end != pos) {
        insertGeneric(v, pos, item);
    } else {
        if (pos != NULL) memcpy(pos, item, 4);
        v->end += 4;
    }
    return v->begin + (((size_t)(pos - oldBegin)) & ~(size_t)3);
}

void RWalkAndFinish(RVecSE *v, size_t stride, void (*a)(uint8_t *, RVecSE *), void (*b)(uint8_t *), void (*c)(RVecSE *))
{
    uint8_t scratch[1];
    a(scratch, v);
    for (uint8_t *p = v->begin; p != v->end; p += stride) {
    }
    b(scratch);
    c(v);
}

int RVectorReserveWith(RVec3 *v, size_t n, size_t stride, size_t max,
                       uint8_t *(*relocate)(RVec3 *, size_t, uint8_t *, uint8_t *), void (*release)(uint8_t *))
{
    if (n > max) return -1;
    if ((size_t)(v->cap - v->begin) / stride < n) {
        uint8_t *oldBegin = v->begin, *oldEnd = v->end;
        uint8_t *nb = relocate(v, n, oldBegin, oldEnd);
        if (oldBegin != NULL) release(oldBegin);
        v->begin = nb;
        v->end = nb + (((size_t)(oldEnd - oldBegin)) & ~(stride - 1));
        v->cap = nb + n * stride;
    }
    return 0;
}

void RDestroyOwned(void *obj, void **member, void (*releaseMember)(void *), void (*base)(void *),
                   void (*freeObj)(void *))
{
    if (*member != NULL) releaseMember(*member);
    base(obj);
    freeObj(obj);
}
